/**
 * @file main.c
 * @brief ECE 528/L Lab 5 light detection application.
 *
 * The OPT3001 ambient light sensor is read over I2C. Motor speed is mapped
 * to the measured light level, with a low-light stop condition and a 70%
 * maximum duty cycle.
 *
 * @author Jose Flores and Erendira Miranda
 */

#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include "msp.h"
#include "inc/Clock.h"
#include "inc/CortexM.h"
#include "inc/GPIO.h"
#include "inc/EUSCI_A0_UART.h"
#include "inc/EUSCI_B1_I2C.h"
#include "inc/Motor.h"
#include "inc/Timer_A1_Interrupt.h"
#include "inc/OPT3001.h"

#define DEBUG_ACTIVE       1
#define LUX_STOP_THRESHOLD 500.0
#define LUX_START_THRESHOLD 5000.0
#define LUX_MAXIMUM        50000.0
#define PWM_PERIOD         15000U
#define PWM_MINIMUM        3750U
#define PWM_MAXIMUM        10500U

static OPT3001_Result Light;
static volatile double lux = 0.0;
static volatile uint16_t Duty_Cycle_Left = 0;
static volatile uint16_t Duty_Cycle_Right = 0;

void Controller_1(void);
void Timer_A1_Periodic_Task(void);
void Sample_Light_Sensor(void);

void Controller_1(void)
{
    double normalized_light;
    uint16_t duty_cycle;

    if (lux < LUX_STOP_THRESHOLD) {
        Duty_Cycle_Left = 0;
        Duty_Cycle_Right = 0;
        Motor_Stop();
        return;
    }

    if (lux <= LUX_START_THRESHOLD) {
        duty_cycle = PWM_MINIMUM;
    } else {
        normalized_light = (lux - LUX_START_THRESHOLD) /
                           (LUX_MAXIMUM - LUX_START_THRESHOLD);

        if (normalized_light > 1.0) {
            normalized_light = 1.0;
        }

        duty_cycle = (uint16_t)(PWM_MINIMUM +
                    normalized_light * (PWM_MAXIMUM - PWM_MINIMUM));
    }

    Duty_Cycle_Left = duty_cycle;
    Duty_Cycle_Right = duty_cycle;
    Motor_Forward(Duty_Cycle_Left, Duty_Cycle_Right);
}

void Timer_A1_Periodic_Task(void)
{
    Controller_1();
}

void Sample_Light_Sensor(void)
{
    Light = OPT3001_Read_Light();
    lux = 0.01 * pow(2.0, Light.Exponent) * Light.Result;
}

int main(void)
{
    Clock_Init48MHz();
    DisableInterrupts();

    LED1_Init();
    LED2_Init();
    Chassis_Board_LEDs_Init();
    EUSCI_A0_UART_Init_Printf();
    Timer_A1_Interrupt_Init(&Timer_A1_Periodic_Task,
                            TIMER_A1_INT_CCR0_VALUE);
    Motor_Init();

    EUSCI_B1_I2C_Init();
    P8->OUT |= 0x01;
    OPT3001_Init();
    P8->OUT &= ~0x01;

    EnableInterrupts();

    while (1) {
        Sample_Light_Sensor();

#if DEBUG_ACTIVE
        printf("\nLight Sensor Exponent: %d\n", Light.Exponent);
        printf("Light Sensor Mantissa: %d\n", Light.Result);
        printf("Light: %.2f lux\n", lux);
#endif

        Clock_Delay1ms(100);
    }
}
