#include "stm32f0xx.h"
#include "lcd.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "timers.h"
#include "ADC.h"
#include "GPIO.h"
#include "IWDG.h"
#include "Power_Modes.h"
#include "PWM.h"
#include "UART.h"

volatile uint8_t system_in_low_power = 0;  // Global flag to track low-power state

// Task handles for managing FreeRTOS tasks
TaskHandle_t displayTaskHandle = NULL;
TaskHandle_t adcTaskHandle = NULL;
TaskHandle_t alarmTaskHandle = NULL;
TaskHandle_t powerTaskHandle = NULL;
TaskHandle_t uartTaskHandle = NULL;
TaskHandle_t heartbeatTaskHandle = NULL;
TaskHandle_t ledTaskHandle = NULL;
TaskHandle_t iwdgTaskHandle = NULL;

// Shared data between tasks; protected using critical sections
volatile uint16_t shared_avg_filtered = 0;
volatile uint8_t shared_pwm_percent = 0;
volatile uint8_t alarm_active = 0;

// Display state tracking for LCD
typedef enum {
    DISP_STARTUP,
    DISP_NORMAL,
    DISP_SLEEP,
    DISP_STOP,
    DISP_STANDBY,
} DisplayState_t;

volatile DisplayState_t display_state = DISP_STARTUP;

// Power mode flags
extern volatile uint8_t system_in_stop_mode;
volatile uint8_t enter_stop_mode = 0;


void Task_ADC_Reading(void *pvParameters) {
    // Notify via UART that ADC task is running
    UART_SendString("ADC started\r\n");

    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xFrequency = pdMS_TO_TICKS(100);  // Execute every 100ms

    while(1) {
        // Read ADC channels and apply smoothing filters
        ADC_Update_Filters();

        // Update shared filtered average safely
        taskENTER_CRITICAL();
        shared_avg_filtered = Average_smooth_ADC();
        taskEXIT_CRITICAL();

        // Delay until next scheduled read
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

void Task_LED_Control(void *pvParameters) {
    UART_SendString("LED started\r\n");

    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xFrequency = pdMS_TO_TICKS(300);  // Update every 300ms

    uint16_t avg_filt;
    uint8_t pwm_percent;

    while(1) {
        // Retrieve filtered average safely
        taskENTER_CRITICAL();
        avg_filt = shared_avg_filtered;
        taskEXIT_CRITICAL();

        // Map light sensor readings to LED brightness
        if(avg_filt < 300) pwm_percent = 100;
        else if(avg_filt > 1000) pwm_percent = 0;
        else pwm_percent = 100 - ((avg_filt - 300) * 100 / 700);

        // Apply brightness to PWM channel
        PWM_LED(pwm_percent);

        // Update shared PWM value and check alarm threshold
        taskENTER_CRITICAL();
        shared_pwm_percent = pwm_percent;
        alarm_active = (avg_filt < 300) ? 1 : 0;
        taskEXIT_CRITICAL();

        // Wait for next LED update
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

void Task_Heartbeat(void *pvParameters) {
    UART_SendString("Heartbeat started\r\n");

    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xFrequency = pdMS_TO_TICKS(2000);  // 2-second cycle

    while(1) {
        // Generate double-blink pattern for heartbeat LED
        Heartbeat_On();
        vTaskDelay(pdMS_TO_TICKS(100));
        Heartbeat_Off();
        vTaskDelay(pdMS_TO_TICKS(100));
        Heartbeat_On();
        vTaskDelay(pdMS_TO_TICKS(100));
        Heartbeat_Off();
        vTaskDelay(pdMS_TO_TICKS(100));

        // Wait remaining time to maintain consistent 2-second period
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

void Task_UART_Status(void *pvParameters) {
    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xFrequency = pdMS_TO_TICKS(500);

    uint16_t ldr1_filt, ldr2_filt, ldr3_filt, avg_filt;
    uint8_t pwm_percent;

    while(1) {
        // Check for incoming UART commands and process them
        UART_Request();

        // Read filtered LDR values
        ldr1_filt = LDR1_smooth_ADC();
        ldr2_filt = LDR2_smooth_ADC();
        ldr3_filt = LDR3_smooth_ADC();

        // Safely read shared data for transmission
        taskENTER_CRITICAL();
        avg_filt = shared_avg_filtered;
        pwm_percent = shared_pwm_percent;
        taskEXIT_CRITICAL();

        // Send formatted sensor and PWM status
        UART_ADC_Status(ldr1_filt, ldr2_filt, ldr3_filt, avg_filt, pwm_percent);

        // Wait for next UART update
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

void Task_Alarm(void *pvParameters) {
    UART_SendString("Alarm started\r\n");

    while(1) {
        if(alarm_active) {
            Buzzer_On();
            vTaskDelay(pdMS_TO_TICKS(1000));
            Buzzer_Off();
            vTaskDelay(pdMS_TO_TICKS(1000));
        } else {
            vTaskDelay(pdMS_TO_TICKS(400));  // Sleep briefly when inactive
        }
    }
}

void Task_IWDG_Service(void *pvParameters) {
    UART_SendString("IWDG started\r\n");

    // Initialize independent watchdog timer
    IWDG_Init();

    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xFrequency = pdMS_TO_TICKS(1000);  // Refresh every 1 second

    while(1) {
        // Reset watchdog to prevent system reset
        IWDG_Refresh();
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

void Task_Power_Monitor(void *pvParameters) {
    while(1) {
        if(requested_mode != MODE_NORMAL) {
            // Suspend tasks that may interfere with low-power entry
            vTaskSuspend(alarmTaskHandle);
            Buzzer_Off();
            PWM_LED(shared_pwm_percent);

            UART_SendString("\r\nEntering power mode...\r\n");

            // Handle specific low-power modes
            if(requested_mode == MODE_SLEEP) {
                display_state = DISP_SLEEP;
                system_in_low_power = 1;
                UART_SendString("System is in SLEEP, continue\n");
                requested_mode = MODE_NORMAL;

                vTaskDelay(pdMS_TO_TICKS(320));
                Sleep_Mode();
                display_state = DISP_NORMAL;

            } else if(requested_mode == MODE_STOP) {
                display_state = DISP_STOP;
                system_in_low_power = 1;
                UART_SendString("System in STOP, continue\r\n");
                requested_mode = MODE_NORMAL;

                vTaskDelay(pdMS_TO_TICKS(320));
                Stop_Mode();

                // Reinitialize system clock and UART after STOP wake-up
                SystemInit();
                UART_Init();

                display_state = DISP_NORMAL;

            } else if(requested_mode == MODE_STANDBY) {
                display_state = DISP_STANDBY;
                UART_SendString("System in Standby, RESET\n");

                // Ensure outputs are safe before entering STANDBY
                Buzzer_Off();
                PWM_LED(0);

                vTaskDelay(pdMS_TO_TICKS(50));
                Standby_Mode();   // Does not return
            }

            // Restore system state after wake-up
            system_in_low_power = 0;
            UART_SendString("System continuing\r\n");
            vTaskResume(alarmTaskHandle);
        }

        // Poll periodically for new mode requests
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

void Task_Display_Update(void *pvParameters) {
    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xFrequency = pdMS_TO_TICKS(500);  // Refresh every 500ms

    // Initialize and welcome screen on LCD
    lcd_init();
    lcd_clear();
    lcd_print_centered("Embedded Final", 0);
    lcd_print_centered("Ready", 1);
    vTaskDelay(pdMS_TO_TICKS(2000));
    lcd_clear();

    display_state = DISP_NORMAL;
    DisplayState_t last_state = DISP_STARTUP;

    while(1) {
        // Safely read shared sensor and system state
        taskENTER_CRITICAL();
        uint16_t avg = shared_avg_filtered;
        uint8_t pwm  = shared_pwm_percent;
        uint8_t alarm = alarm_active;
        DisplayState_t state = display_state;
        taskEXIT_CRITICAL();

        // Clear LCD only when display mode changes
        if(state != last_state) {
            lcd_gotoXY(0, 0);
            lcd_print_string("                ");
            lcd_gotoXY(0, 1);
            lcd_print_string("                ");
            last_state = state;
        }

        // Update LCD based on current display state
        switch(state) {
            case DISP_STARTUP:
                lcd_print_centered("Final Project", 0);
                lcd_print_centered("Continue", 1);
                break;

            case DISP_SLEEP:
                lcd_print_centered("SLEEP", 0);
                lcd_print_centered("Press Button", 1);
                break;

            case DISP_STOP:
                lcd_print_centered("STOP", 0);
                lcd_print_centered("Press Button", 1);
                break;

            case DISP_STANDBY:
                lcd_print_centered("STANDBY", 0);
                lcd_print_centered("Press Reset", 1);
                break;

            case DISP_NORMAL:
            default:
                // Display sensor averages and PWM
                lcd_gotoXY(0, 0);
                lcd_print_string("LDR:");
                lcd_print_uint_padded(avg, 4);
                lcd_print_string(" PWM:");
                if(pwm < 100) lcd_print_char(' ');
                if(pwm < 10)  lcd_print_char(' ');
                lcd_print_int(pwm);
                lcd_print_char('%');

                // Indicate alarm status
                lcd_gotoXY(0, 1);
                if(alarm)
                    lcd_print_string("DIM/DARK LIGHTS.");
                else
                    lcd_print_string("AVERAGE LIGHTING");
                break;
        }

        // Wait until next update cycle
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}


int main(void) {
    // Initialize all peripherals and configure interrupts
    GPIO_Init();
    Button_Interrupt();
    ADC_Init();
    ADC_Filters_Init();
    PWM_Init();
    UART_Init();

    // Begin ADC conversions continuously
    ADC_Start();

    // Notify via UART
    UART_SendString("Final Project- Smart Light Dimmer\n");

    // Startup audible feedback
    Buzzer_Beep(100);
    for(volatile uint32_t i = 0; i < 800000; i++);
    Buzzer_Beep(100);

    // Create FreeRTOS tasks with priorities
    xTaskCreate(Task_Display_Update,"Display",256, NULL, 2, &displayTaskHandle);
    xTaskCreate(Task_ADC_Reading,"ADC_Read", 128, NULL, 3, &adcTaskHandle);
    xTaskCreate(Task_Alarm, "Alarm", 500, NULL, 4, &alarmTaskHandle);
    xTaskCreate(Task_Power_Monitor, "Power Mode",500, NULL, 1, &powerTaskHandle);
    xTaskCreate(Task_UART_Status,"UART_Stat",256, NULL, 2, &uartTaskHandle);
    xTaskCreate(Task_Heartbeat,"Heartbeat", 128, NULL, 1, &heartbeatTaskHandle);
    xTaskCreate(Task_LED_Control,"LED_Ctrl",128, NULL, 2, &ledTaskHandle);
    xTaskCreate(Task_IWDG_Service, "IWDG_Svc",400,  NULL, 5, &iwdgTaskHandle);

    UART_SendString("All tasks created successfully!\n");

    // Start the RTOS scheduler; never returns if successful
    vTaskStartScheduler();

    // Fallback if scheduler fails
    while(1) {
        Heartbeat_Toggle();
        for(volatile uint32_t i = 0; i < 400000; i++);
    }
}


void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName) {
    // Enter infinite loop with fast heartbeat LED to signal stack overflow
    while(1) {
        Heartbeat_Toggle();
        for(volatile uint32_t i = 0; i < 100000; i++);
    }
}

void vApplicationMallocFailedHook(void) {
    // Enter infinite loop with very fast heartbeat to indicate malloc failure
    while(1) {
        Heartbeat_Toggle();
        for(volatile uint32_t i = 0; i < 50000; i++);
    }
}

void vApplicationIdleHook(void) {
    // Placeholder for low-power idle actions; currently does nothing
    __NOP();
}
