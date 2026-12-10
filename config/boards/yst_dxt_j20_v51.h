// yst_dxt_j20_v51.h - карта пинов YST-DXT-J20 V5.1 (колёса YST-APP-J20 V21)
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2023-2026 Potato Energy / ponfertato
#pragma once

// Датчики Холла левого мотора
#define LEFT_HALL_U_PIN GPIO_Pins_5
#define LEFT_HALL_V_PIN GPIO_Pins_6
#define LEFT_HALL_W_PIN GPIO_Pins_7
#define LEFT_HALL_U_PORT GPIOB
#define LEFT_HALL_V_PORT GPIOB
#define LEFT_HALL_W_PORT GPIOB

// Датчики Холла правого мотора
#define RIGHT_HALL_U_PIN GPIO_Pins_10
#define RIGHT_HALL_V_PIN GPIO_Pins_11
#define RIGHT_HALL_W_PIN GPIO_Pins_12
#define RIGHT_HALL_U_PORT GPIOC
#define RIGHT_HALL_V_PORT GPIOC
#define RIGHT_HALL_W_PORT GPIOC

// Силовой таймер левого моста
#define LEFT_TIM TMR8
#define LEFT_TIM_U CC1
#define LEFT_TIM_UH_PIN GPIO_Pins_6
#define LEFT_TIM_UH_PORT GPIOC
#define LEFT_TIM_UL_PIN GPIO_Pins_7
#define LEFT_TIM_UL_PORT GPIOA
#define LEFT_TIM_V CC2
#define LEFT_TIM_VH_PIN GPIO_Pins_7
#define LEFT_TIM_VH_PORT GPIOC
#define LEFT_TIM_VL_PIN GPIO_Pins_0
#define LEFT_TIM_VL_PORT GPIOB
#define LEFT_TIM_W CC3
#define LEFT_TIM_WH_PIN GPIO_Pins_8
#define LEFT_TIM_WH_PORT GPIOC
#define LEFT_TIM_WL_PIN GPIO_Pins_1
#define LEFT_TIM_WL_PORT GPIOB

// Силовой таймер правого моста
#define RIGHT_TIM TMR1
#define RIGHT_TIM_U CC1
#define RIGHT_TIM_UH_PIN GPIO_Pins_8
#define RIGHT_TIM_UH_PORT GPIOA
#define RIGHT_TIM_UL_PIN GPIO_Pins_13
#define RIGHT_TIM_UL_PORT GPIOB
#define RIGHT_TIM_V CC2
#define RIGHT_TIM_VH_PIN GPIO_Pins_9
#define RIGHT_TIM_VH_PORT GPIOA
#define RIGHT_TIM_VL_PIN GPIO_Pins_14
#define RIGHT_TIM_VL_PORT GPIOB
#define RIGHT_TIM_W CC3
#define RIGHT_TIM_WH_PIN GPIO_Pins_10
#define RIGHT_TIM_WH_PORT GPIOA
#define RIGHT_TIM_WL_PIN GPIO_Pins_15
#define RIGHT_TIM_WL_PORT GPIOB

// Токовые шунты и звено постоянного тока
#define LEFT_DC_CUR_PIN GPIO_Pins_0
#define LEFT_U_CUR_PIN GPIO_Pins_0
#define LEFT_V_CUR_PIN GPIO_Pins_3
#define LEFT_DC_CUR_PORT GPIOC
#define LEFT_U_CUR_PORT GPIOA
#define LEFT_V_CUR_PORT GPIOC
#define RIGHT_DC_CUR_PIN GPIO_Pins_1
#define RIGHT_U_CUR_PIN GPIO_Pins_4
#define RIGHT_V_CUR_PIN GPIO_Pins_5
#define RIGHT_DC_CUR_PORT GPIOC
#define RIGHT_U_CUR_PORT GPIOC
#define RIGHT_V_CUR_PORT GPIOC
#define DCLINK_PIN GPIO_Pins_2
#define DCLINK_PORT GPIOC

// Индикация, звук, кнопка, самоудержание питания, зарядка
#define LLED_PIN GPIO_Pins_9
#define LLED_PORT GPIOC
#define RLED_PIN GPIO_Pins_13
#define RLED_PORT GPIOC
#define BUZZER_PIN GPIO_Pins_4
#define BUZZER_PORT GPIOA
#define SWITCH_PIN GPIO_Pins_1
#define SWITCH_PORT GPIOA
#define OFF_PIN GPIO_Pins_5
#define OFF_PORT GPIOA
#define BUTTON_PIN GPIO_Pins_1
#define BUTTON_PORT GPIOA
#define CHARGER_PIN GPIO_Pins_12
#define CHARGER_PORT GPIOA

// RC-вход приёмника F-06A: CH1 поворот, CH2 газ
#define RC_CH1_PORT GPIOB
#define RC_CH1_PIN GPIO_Pins_10
#define RC_CH1_LINE EXTI_Line10
#define RC_CH1_SOURCE GPIO_PinsSource10
#define RC_CH2_PORT GPIOB
#define RC_CH2_PIN GPIO_Pins_11
#define RC_CH2_LINE EXTI_Line11
#define RC_CH2_SOURCE GPIO_PinsSource11
#define RC_PORT_SOURCE GPIO_PortSourceGPIOB
#define RC_RCC_GPIO RCC_APB2PERIPH_GPIOB

// Индексы коммутации Холла (подбираются MOTOR_TEST при другой раскладке)
#define CONFIG_HALL_IDX_LEFT 0
#define CONFIG_HALL_IDX_RIGHT 4