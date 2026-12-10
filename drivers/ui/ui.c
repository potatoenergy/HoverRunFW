// ui.c - реализация индикации состояния прошивки
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2023-2026 Potato Energy / ponfertato
#include "at32f4xx.h"
#include "defines.h"
#include "ui.h"
#include "system.h"

volatile uint8_t buzzerFreq = 0;
volatile uint8_t buzzerPattern = 0;

void ui_set_buzzer(uint8_t freq, uint8_t pattern)
{
  buzzerFreq = freq;
  buzzerPattern = pattern;
}

void ui_set_leds(uint8_t left, uint8_t right)
{
  GPIO_WriteBit(LLED_PORT, LLED_PIN, left);
  GPIO_WriteBit(RLED_PORT, RLED_PIN, right);
}

void ui_boot_melody(void)
{
  for (int i = 8; i >= 0; i--)
  {
    ui_set_buzzer(i, 0);
    delay(100);
  }
  ui_set_buzzer(0, 0);
  ui_set_leds(1, 1);
}