// config.h - единая пользовательская конфигурация прошивки
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2023-2026 Potato Energy / ponfertato
#pragma once
#include "at32f4xx.h"

// Тактирование и ШИМ моторов (не менять без понимания последствий)
#define PWM_FREQ 16000
#define DEAD_TIME 32
#define DELAY_IN_MAIN_LOOP 5
#define TIMEOUT 5
// Должно совпадать с SystemCoreClock из vendor/Src/system_at32f4xx.c (72 МГц HSI PLL)
#define MOTOR_TIMER_CLK_HZ 72000000

// Батарея: калибровка по UART status (значение 5 -> BAT_CALIB_ADC)
#define BAT_CALIB_REAL_VOLTAGE 36.59
#define BAT_CALIB_ADC 1430
#define BAT_NUMBER_OF_CELLS 10
#define BAT_LOW_LVL1_ENABLE 0
#define BAT_LOW_LVL1 3.6
#define BAT_LOW_LVL2_ENABLE 1
#define BAT_LOW_LVL2 3.5
#define BAT_LOW_DEAD 3.37
#define DC_CUR_LIMIT 15

// Температура чипа: включать предупреждения только после калибровки
#define TEMP_CAL_LOW_ADC 1655
#define TEMP_CAL_LOW_DEG_C 35.8
#define TEMP_CAL_HIGH_ADC 1588
#define TEMP_CAL_HIGH_DEG_C 48.9
#define TEMP_WARNING_ENABLE 0
#define TEMP_WARNING 60
#define TEMP_POWEROFF_ENABLE 0
#define TEMP_POWEROFF 65
#define INACTIVITY_TIMEOUT 8

// Источник управления: CONTROL_PWM (DS600) или CONTROL_UART (текстовый протокол)
#define CONTROL_PWM
// #define CONTROL_UART
// Нужен для компиляции vendor/Src/uart.c в любом режиме
#define CONTROL_UART_BAUD 115200

// RC-ввод: границы и безопасность
#define RC_PULSE_MIN 900
#define RC_PULSE_MAX 2100
#define RC_CENTER_DEFAULT 1500
#define RC_DEADBAND 40
#define RC_ARM_BAND 60
#define RC_ARM_MS 600
#define RC_FAILSAFE_MS 150
#define RC_CH1_INVERT 0
#define RC_CH2_INVERT 0
#define RC_SWAP_CHANNELS 0
#define RC_MAX_SPEED 1000
#define RC_MAX_STEER 1000
// Максимальное изменение выхода за цикл основного цикла
#define OUTPUT_RAMP 25

// Метод управления моторами и опережение фазы
#define CTRL_TYP_SEL 3
#define PHASE_ADV_ENA 1

// Поведение: фильтр, микшер, реверсы моторов
#define FILTER 0.08f
#define SPEED_COEFFICIENT 0.5
#define STEER_COEFFICIENT 0.45
// #define INVERT_R_DIRECTION
// #define INVERT_L_DIRECTION
#define BEEPS_BACKWARD 0