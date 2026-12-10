// rc_pwm.c - захват импульсов EXTI+DWT, арминг по нейтрали, failsafe, маппинг
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2023-2026 Potato Energy / ponfertato
#include "at32f4xx.h"
#include "defines.h"
#include "config.h"
#include "rc_pwm.h"
#include "system.h"

static volatile uint32_t rc_start[2];
static volatile uint16_t rc_us[2] = {RC_CENTER_DEFAULT, RC_CENTER_DEFAULT};
static volatile uint32_t rc_ms[2];

static uint8_t armed = 0;
static uint32_t arm_timer = 0;
static uint16_t center[2] = {RC_CENTER_DEFAULT, RC_CENTER_DEFAULT};

uint16_t rc_pulse_us(uint8_t ch)
{
  return rc_us[ch & 1];
}

// ISR обеих линий EXTI10/11: фронт - метка, спад - ширина и отметка свежести
void EXTI15_10_IRQHandler(void)
{
  uint32_t now = DWT->CYCCNT;
  uint32_t div = SystemCoreClock / 1000000U;

  if (EXTI_GetIntStatus(RC_CH1_LINE) != RESET)
  {
    if (GPIO_ReadInputDataBit(RC_CH1_PORT, RC_CH1_PIN))
      rc_start[0] = now;
    else
    {
      uint32_t w = (now - rc_start[0]) / div;
      if (w >= RC_PULSE_MIN && w <= RC_PULSE_MAX)
      {
        rc_us[0] = (uint16_t)w;
        rc_ms[0] = systick_counter;
      }
    }
    EXTI_ClearIntPendingBit(RC_CH1_LINE);
  }

  if (EXTI_GetIntStatus(RC_CH2_LINE) != RESET)
  {
    if (GPIO_ReadInputDataBit(RC_CH2_PORT, RC_CH2_PIN))
      rc_start[1] = now;
    else
    {
      uint32_t w = (now - rc_start[1]) / div;
      if (w >= RC_PULSE_MIN && w <= RC_PULSE_MAX)
      {
        rc_us[1] = (uint16_t)w;
        rc_ms[1] = systick_counter;
      }
    }
    EXTI_ClearIntPendingBit(RC_CH2_LINE);
  }
}

void rc_init(void)
{
  GPIO_InitType g = {0};
  EXTI_InitType e = {0};

  RCC_APB2PeriphClockCmd(RC_RCC_GPIO | RCC_APB2PERIPH_AFIO, ENABLE);

  // Счётчик тактов ядра для микросекундных замеров без занятия таймеров
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DWT->CYCCNT = 0;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

  g.GPIO_Pins = RC_CH1_PIN | RC_CH2_PIN;
  g.GPIO_Mode = GPIO_Mode_IN_PD;
  g.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
  GPIO_Init(RC_CH1_PORT, &g);

  GPIO_EXTILineConfig(RC_PORT_SOURCE, RC_CH1_SOURCE);
  GPIO_EXTILineConfig(RC_PORT_SOURCE, RC_CH2_SOURCE);
  e.EXTI_Line = RC_CH1_LINE | RC_CH2_LINE;
  e.EXTI_Mode = EXTI_Mode_Interrupt;
  e.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
  e.EXTI_LineEnable = ENABLE;
  EXTI_Init(&e);

  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
  NVIC_SetPriority(EXTI15_10_IRQn, 2);
  NVIC_EnableIRQ(EXTI15_10_IRQn);
}

// Мёртвая зона, масштаб в -1000..1000, ограничение и реверс канала
static int16_t rc_map(uint16_t us, uint16_t cen, int16_t maxv, uint8_t inv)
{
  int32_t d = (int32_t)us - (int32_t)cen;
  if (d > -RC_DEADBAND && d < RC_DEADBAND)
    return 0;
  d += (d > 0) ? -RC_DEADBAND : RC_DEADBAND;
  int32_t span = (RC_PULSE_MAX - RC_PULSE_MIN) / 2 - RC_DEADBAND;
  int32_t v = CLAMP(d * 1000 / span, -1000, 1000);
  v = v * maxv / 1000;
  return (int16_t)(inv ? -v : v);
}

rc_status_t rc_update(int16_t* steer, int16_t* speed)
{
  uint32_t now = millis();
  uint8_t fresh = ((now - rc_ms[0]) < RC_FAILSAFE_MS) && ((now - rc_ms[1]) < RC_FAILSAFE_MS);

  *steer = 0;
  *speed = 0;

  if (!fresh)
  {
    armed = 0;
    arm_timer = 0;
    return RC_NOLINK;
  }

  if (!armed)
  {
    // Арминг: оба канала у стартового центра дольше RC_ARM_MS, затем запоминаем нейтраль
    int32_t d0 = (int32_t)rc_us[0] - RC_CENTER_DEFAULT;
    int32_t d1 = (int32_t)rc_us[1] - RC_CENTER_DEFAULT;
    if (ABS(d0) < RC_ARM_BAND && ABS(d1) < RC_ARM_BAND)
    {
      arm_timer += DELAY_IN_MAIN_LOOP;
      if (arm_timer >= RC_ARM_MS)
      {
        center[0] = rc_us[0];
        center[1] = rc_us[1];
        armed = 1;
      }
    }
    else
      arm_timer = 0;
    return armed ? RC_ARMED : RC_WAIT_NEUTRAL;
  }

#if RC_SWAP_CHANNELS
  *steer = rc_map(rc_us[1], center[1], RC_MAX_STEER, RC_CH1_INVERT);
  *speed = rc_map(rc_us[0], center[0], RC_MAX_SPEED, RC_CH2_INVERT);
#else
  *steer = rc_map(rc_us[0], center[0], RC_MAX_STEER, RC_CH1_INVERT);
  *speed = rc_map(rc_us[1], center[1], RC_MAX_SPEED, RC_CH2_INVERT);
#endif
  return RC_ARMED;
}