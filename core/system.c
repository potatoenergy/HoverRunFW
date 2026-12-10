// system.c - реализация времени и самоудержания/сброса питания платы
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2023-2026 Potato Energy / ponfertato
#include "at32f4xx.h"
#include "defines.h"
#include "config.h"
#include "system.h"
#include "drive.h"
#include "ui.h"
#include "motor.h"

volatile uint32_t systick_counter;

uint32_t millis(void)
{
  return systick_counter;
}

void delay(uint32_t ms)
{
  uint32_t start = millis();
  while ((millis() - start) < ms)
  {
  }
}

void SystemClock_Config(void)
{
  // SysTick 1 мс от фактической частоты ядра
  SysTick_Config(SystemCoreClock / 1000);
  NVIC_SetPriority(SysTick_IRQn, 0);
}

void system_poweroff(void)
{
  // Выключаемся только почти без движения, чтобы не бросить райондера
  if (ABS(drive_get_speed()) < 20)
  {
    ui_set_buzzer(0, 0);
    motor_enable(0);
    for (int i = 0; i < 8; i++)
    {
      ui_set_buzzer(i, 0);
      delay(100);
    }
    GPIO_WriteBit(OFF_PORT, OFF_PIN, 0);
    while (1)
    {
    }
  }
}