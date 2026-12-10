// setup.h - совместимый прототипный слой для vendor/Src/setup.c и uart.c
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2023-2026 Potato Energy / ponfertato
#pragma once
#include "at32f4xx.h"
#include "config.h"

void MX_GPIO_Init(void);
void MX_TIM_Init(void);
void MX_ADC1_Init(void);
void MX_ADC2_Init(void);
void UART_Init(void);

void consoleLog(char* message);
void setScopeChannel(uint8_t ch, int16_t val);
char* get_diagnostic_info(void);
void set_steer(int w);
void set_speed(int v);
void poweroff(void);
void update_timeout(void);