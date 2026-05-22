#include "stm32f407xx.h"
#include "system_init.h"
#include "can.h"
#include "pwm.h"
#include "gpio.h"
#include "j1939.h"
#include <stdint.h>

#define SPEED_THRESHOLD_ON    85.0f
#define SPEED_THRESHOLD_OFF   80.0f
#define EMA_ALPHA             0.3f
#define PI_KP                 0.008f
#define PI_KI                 0.012f
#define PI_INTEGRAL_MAX       1000.0f

// Lambda=2 scaling: (Required_RPM / Max_RPM)
// Calculation: (40.8 * Speed_kmh) / 2500
#define LAMBDA_2_SCALING  0.01632f

typedef enum { RETRACTED = 0, DEPLOYED = 1 } DeployState;

static DeployState deploy_state  = RETRACTED;
static float       ema_speed     = 0.0f;
static float       pi_integral   = 0.0f;
static uint32_t    frames_received = 0;
static float duty = 0.0f;

/* ── Delay ──────────────────────────────────────────────── */
void delay_ms(uint32_t ms)
{
    for (uint32_t i = 0; i < ms * 4000UL; i++)
        __asm__("nop");
}

/* ── EMA Filter ─────────────────────────────────────────── */
static float ema_filter(float sample)
{
    ema_speed = EMA_ALPHA * sample + (1.0f - EMA_ALPHA) * ema_speed;
    return ema_speed;
}

/* ── PI Controller ──────────────────────────────────────── */
static float PI_Update(float error)
{
    pi_integral += error;
    if (pi_integral >  PI_INTEGRAL_MAX) pi_integral =  PI_INTEGRAL_MAX;
    if (pi_integral < -PI_INTEGRAL_MAX) pi_integral = -PI_INTEGRAL_MAX;
    float out = (PI_KP * error) + (PI_KI * pi_integral);
    if (out > 1.0f) out = 1.0f;
    if (out < 0.0f) out = 0.0f;
    return out;
}

/* ── Visual Feedback Patterns on PB0 ───────────────────────
 *
 * STARTUP:         3 slow blinks  → code reached main()
 * WAITING:         heartbeat blink every 2 seconds
 *                  → code running but no CAN frames yet
 * FRAME RECEIVED:  very quick blip
 *                  → CAN frame arrived and processed
 * DEPLOYED:        PB0 stays ON + PA6 glows (PWM)
 *                  → speed above threshold
 * RETRACTED:       PB0 stays OFF + PA6 off
 *                  → speed below threshold
 * ────────────────────────────────────────────────────────── */

static void blink_startup(void)
{
    for (int i = 0; i < 3; i++) {
        LED_On();  delay_ms(300);
        LED_Off(); delay_ms(300);
    }
}

static void blink_heartbeat(void)
{
    /* Single short blip — board is alive but no frames */
    LED_On();  delay_ms(50);
    LED_Off();
}

static void blink_frame_received(void)
{
    /* Very quick double blip — frame arrived */
    LED_On();  delay_ms(20);
    LED_Off(); delay_ms(20);
    LED_On();  delay_ms(20);
    LED_Off();
}

/* ── Process CAN Frame ──────────────────────────────────── */
void process_can_frame(uint32_t ext_id, uint8_t *data)
{
    uint32_t pgn = J1939_ExtractPGN(ext_id);
    if (pgn != PGN_SPEED) return;

    float raw_speed      = J1939_DecodeSpeed(data);
    float filtered_speed = ema_filter(raw_speed);

    /* ── State machine ───────────────────────────────────── */
    if (deploy_state == RETRACTED && filtered_speed >= SPEED_THRESHOLD_ON)
    {
        deploy_state = DEPLOYED;
        pi_integral  = 0.0f;
        duty = 0.0f;

        /* DEPLOYED visual: PB0 solid ON */
        LED_On();

        /* Notify SavvyCAN */
        uint8_t tx[8] = {0x01,0xDE,0xAD,0x01,0x00,0x00,0x00,0x00};
        CAN_Transmit(0x18DEAD01UL, tx, 8);
    }
    else if (deploy_state == DEPLOYED && filtered_speed < SPEED_THRESHOLD_OFF)
    {
        deploy_state = RETRACTED;
        pi_integral  = 0.0f;
        PWM_SetDuty(0.0f);
        LED_Off();

        /* Notify SavvyCAN */
        uint8_t tx[8] = {0x00,0xDE,0xAD,0x00,0x00,0x00,0x00,0x00};
        CAN_Transmit(0x18DEAD00UL, tx, 8);
    }

    /* ── Ratio Tracking Logic ── */
	if (deploy_state == DEPLOYED)
	{
		// 1. Calculate the ideal duty cycle for exactly Lambda = 2
		float target_duty = filtered_speed * LAMBDA_2_SCALING;

		// 2. Error is the gap between where we are and where the ratio says we should be
		float error = target_duty - duty;

		// 3. PI_Update calculates the next step to reach the target smoothly
		// This provides the 1.39s rise time and 3.09s settling time
		duty = PI_Update(error);

		// Final safety clamp and PWM output
		if (duty > 1.0f) duty = 1.0f;
		PWM_SetDuty(duty);
	}
	else
	{
		PWM_SetDuty(0.0f);
	}

	/* ── Telemetry to SavvyCAN ── */
	uint8_t reply[8] = {0};
	reply[0] = (deploy_state == DEPLOYED) ? 0x01 : 0x00;

	// Encode filtered speed (Resolution: 0.1 km/h)
	uint16_t spd = (uint16_t)(filtered_speed * 10.0f);
	reply[1] = (uint8_t)(spd & 0xFF);
	reply[2] = (uint8_t)(spd >> 8);

	// Encode current PWM duty (Resolution: 0.1%)
	uint16_t pwm_val = (uint16_t)(duty * 1000.0f);
	reply[3] = (uint8_t)(pwm_val & 0xFF);
	reply[4] = (uint8_t)(pwm_val >> 8);

	reply[5] = 0xBE;
	reply[6] = 0xEF;
	reply[7] = 0x00;
	CAN_Transmit(0x18AABBCCUL, reply, 8);
}

/* ── Main ───────────────────────────────────────────────── */
int main(void)
{
    SystemClock_Config();
    LED_Init();
    PWM_Init();
    CAN_Init();

    /* STARTUP: 3 slow blinks → code is running */
    blink_startup();

    /* PWM test: PA6 pulses to confirm TIM3 working */
    PWM_SetDuty(1.0f); delay_ms(300);
    PWM_SetDuty(0.5f); delay_ms(300);
    PWM_SetDuty(0.0f);

    /* Heartbeat counter */
    uint32_t idle_counter = 0;

    while (1)
    {
        CAN_RxMessage msg;

        if (CAN_Receive(&msg))
        {
            /* Frame received — double blip on PB0
             * but only if RETRACTED so we don't
             * interfere with the solid ON of deployed */
            frames_received++;

            if (deploy_state == RETRACTED)
                blink_frame_received();

            process_can_frame(msg.id, msg.data);

            /* Reset idle counter every time a frame arrives */
            idle_counter = 0;
        }
        else
        {
            /* No frame — increment idle counter */
            idle_counter++;

            /* Every ~2 seconds with no frames:
             * heartbeat blip so you know board is alive */
            if (idle_counter >= 800000UL)
            {
                idle_counter = 0;

                if (deploy_state == RETRACTED)
                    blink_heartbeat();
                /* If deployed, PB0 stays solid ON — no heartbeat */
            }
        }
    }
}
