// safety.c - контроль батареи/температуры и автовыключение по бездействию
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2023-2026 Potato Energy / ponfertato
#include "at32f4xx.h"
#include "defines.h"
#include "config.h"
#include "safety.h"
#include "motor.h"
#include "drive.h"
#include "system.h"

extern volatile adc_buf_t adc_buffer;

static uint32_t inactivity_counter = 0;
static float temp_adc_f = 0;
static float temp_deg_c = 25.0f;
static uint32_t tick_div = 0;

void safety_init(void)
{
  inactivity_counter = 0;
  temp_adc_f = (float)adc_buffer.temp;
}

void safety_activity_reset(void)
{
  inactivity_counter = 0;
}

uint8_t safety_button_pressed(void)
{
  return GPIO_ReadInputDataBit(BUTTON_PORT, BUTTON_PIN) ? 1 : 0;
}

uint8_t safety_inactivity_expired(void)
{
  int16_t l, r;
  drive_get_outputs(&l, &r);
  if (ABS(l) > 50 || ABS(r) > 50)
    inactivity_counter = 0;
  else
    inactivity_counter++;
  return inactivity_counter > (INACTIVITY_TIMEOUT * 60 * 1000) / (DELAY_IN_MAIN_LOOP + 1);
}

safety_state_t safety_tick(void)
{
  // Температура пересчитывается раз в 25 циклов, как в оригинале
  if (++tick_div % 25 == 0)
  {
    temp_adc_f = temp_adc_f * 0.99f + (float)adc_buffer.temp * 0.01f;
    temp_deg_c = ((float)TEMP_CAL_HIGH_DEG_C - (float)TEMP_CAL_LOW_DEG_C) /
                     ((float)TEMP_CAL_HIGH_ADC - (float)TEMP_CAL_LOW_ADC) * (temp_adc_f - (float)TEMP_CAL_LOW_ADC) +
                 (float)TEMP_CAL_LOW_DEG_C;
  }

  float bat = motor_battery_voltage();
  int spd = ABS(drive_get_speed());

  if ((TEMP_POWEROFF_ENABLE && temp_deg_c >= TEMP_POWEROFF && spd < 20) ||
      (bat < ((float)BAT_LOW_DEAD * (float)BAT_NUMBER_OF_CELLS) && spd < 20))
    return SAFETY_POWEROFF;
  if (TEMP_WARNING_ENABLE && temp_deg_c >= TEMP_WARNING)
    return SAFETY_TEMP_WARN;
  if (BAT_LOW_LVL2_ENABLE && bat < ((float)BAT_LOW_LVL2 * (float)BAT_NUMBER_OF_CELLS) &&
      bat > ((float)BAT_LOW_DEAD * (float)BAT_NUMBER_OF_CELLS))
    return SAFETY_LOWBAT2;
  if (BEEPS_BACKWARD && drive_get_speed() < -50)
    return SAFETY_BACKWARD;
  return SAFETY_OK;
}