#ifndef M_H
#define M_H

#include "stm32f0xx.h"

// Mask macro
#define MASK(x) (1UL << (x))

// --- OLD DRIVER (REAR) ---
#define MOTOR_IN1_PORT   GPIOA
#define MOTOR_IN1_PIN    10
#define MOTOR_IN2_PORT   GPIOB
#define MOTOR_IN2_PIN    3
#define MOTOR_IN3_PORT   GPIOA
#define MOTOR_IN3_PIN    0
#define MOTOR_IN4_PORT   GPIOA
#define MOTOR_IN4_PIN    1

#define MOTOR_EN_PORT    GPIOB
#define MOTOR_EN_PIN     5
#define MOTOR_EN_PORT2   GPIOB
#define MOTOR_EN_PIN2    4

// --- NEW DRIVER (FRONT) ---
#define MOTOR2_IN1_PORT  GPIOA
#define MOTOR2_IN1_PIN   14
#define MOTOR2_IN2_PORT  GPIOA
#define MOTOR2_IN2_PIN   15
#define MOTOR2_IN3_PORT  GPIOA
#define MOTOR2_IN3_PIN   4
#define MOTOR2_IN4_PORT  GPIOB
#define MOTOR2_IN4_PIN   0

#define MOTOR2_EN_PORT   GPIOA
#define MOTOR2_EN_PIN    13
#define MOTOR2_EN_PORT2  GPIOC
#define MOTOR2_EN_PIN2   13

// Function prototypes
void motor_init(void);
void motor_forward(void);
void motor_reverse(void);
void motor_stop(void);
void motor_left(void);
void motor_right(void);
void motor_left2(void);
void motor_right2(void);


void motor_spin(void);
void delay_ms(int ms);

#endif
