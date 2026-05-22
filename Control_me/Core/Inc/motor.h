#ifndef MOTOR_H
#define MOTOR_H

#include "stm32f0xx.h"
#include <stdint.h>

// Rear drive motors
#define DRIVE_REAR_LEFT_IN1_PORT   GPIOA
#define DRIVE_REAR_LEFT_IN1_PIN    11
#define DRIVE_REAR_LEFT_IN2_PORT   GPIOA
#define DRIVE_REAR_LEFT_IN2_PIN    12
#define DRIVE_REAR_RIGHT_IN1_PORT  GPIOA
#define DRIVE_REAR_RIGHT_IN1_PIN   6
#define DRIVE_REAR_RIGHT_IN2_PORT  GPIOB
#define DRIVE_REAR_RIGHT_IN2_PIN   3

#define DRIVE_REAR_EN_PORT         GPIOC
#define DRIVE_REAR_EN_PIN          6
#define DRIVE_REAR_EN_PORT2        GPIOC
#define DRIVE_REAR_EN_PIN2         7

// Front drive motors
#define DRIVE_FRONT_LEFT_IN1_PORT  GPIOA
#define DRIVE_FRONT_LEFT_IN1_PIN   13
#define DRIVE_FRONT_LEFT_IN2_PORT  GPIOA
#define DRIVE_FRONT_LEFT_IN2_PIN   14
#define DRIVE_FRONT_RIGHT_IN1_PORT GPIOC
#define DRIVE_FRONT_RIGHT_IN1_PIN  13
#define DRIVE_FRONT_RIGHT_IN2_PORT GPIOA
#define DRIVE_FRONT_RIGHT_IN2_PIN  15

#define DRIVE_FRONT_EN_PORT        GPIOC
#define DRIVE_FRONT_EN_PIN         8
#define DRIVE_FRONT_EN_PORT2       GPIOC
#define DRIVE_FRONT_EN_PIN2        9

// Function Prototypes
void drive_setup(void);
void drive_forward(void);
void drive_reverse(void);
void drive_stop(void);
void drive_turn_left(void);
void drive_turn_right(void);
void delay_ms(int ms);

#endif
