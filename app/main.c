// main.c - оркестратор: инициализация модулей и основной цикл управления
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2023-2026 Potato Energy / ponfertato
#include "at32f4xx.h"
#include "defines.h"
#include "setup.h"
#include "config.h"
#include "system.h"
#include "motor.h"
#include "ui.h"
#include "diag.h"
#include "drive.h"
#include "safety.h"
#ifdef CONTROL_PWM
#include "rc_pwm.h"
#else
#include "uart.h"
#endif

extern volatile adc_buf_t adc_buffer;

int main(void)
{
  RCC_APB2PeriphClockCmd(RCC_APB2PERIPH_AFIO, ENABLE);
  NVIC_SetPriority(SysTick_IRQn, 0);
  SystemClock_Config();
  RCC_AHBPeriphClockCmd(RCC_AHBPERIPH_DMA1, DISABLE);

  // Аппаратная инициализация из vendor/Src/setup.c
  MX_GPIO_Init();
  MX_TIM_Init();
  MX_ADC1_Init();
  MX_ADC2_Init();

#ifdef CONTROL_PWM
  rc_init();
#else
  uart_initialize();
#endif

  // Самоудержание питания и запуск ADC/DMA
  GPIO_WriteBit(OFF_PORT, OFF_PIN, 1);
  ADC_ExternalTrigConvCtrl(ADC1, ENABLE);
  ADC_SoftwareStartConvCtrl(ADC2, ENABLE);

  motor_init_models();
  ui_boot_melody();
  drive_init();
  safety_init();
  motor_enable(1);

  uint32_t beep_until = 0;
  uint8_t was_armed = 0;

  while (1)
  {
    delay(DELAY_IN_MAIN_LOOP);
    uint32_t now = millis();

    int16_t steer_cmd = 0;
    int16_t speed_cmd = 0;
    uint8_t armed = 1;
    uint8_t link = 1;

#ifdef CONTROL_PWM
    rc_status_t st = rc_update(&steer_cmd, &speed_cmd);
    armed = (st == RC_ARMED);
    link = (st != RC_NOLINK);
    if (armed)
      safety_activity_reset();
    // Индикация арминга: мигание до готовности, ровный свет после
    ui_set_leds(1, armed ? 1 : ((now / 250) & 1));
    if (armed && !was_armed)
      beep_until = now + 150;
    if (!armed && was_armed)
      beep_until = now + 400;
    was_armed = armed;
#else
    uart_handle_command();
    drive_get_command(&steer_cmd, &speed_cmd);
#endif

    drive_update(steer_cmd, speed_cmd, armed);

    // Телеметрия для UART status
    int16_t ol, orr;
    drive_get_outputs(&ol, &orr);
    setScopeChannel(0, orr);
    setScopeChannel(1, ol);
    setScopeChannel(2, steer_cmd);
    setScopeChannel(3, (int16_t)motor_battery_voltage());
    setScopeChannel(4, (int16_t)adc_buffer.batt1);
#ifdef CONTROL_PWM
    setScopeChannel(5, (int16_t)rc_pulse_us(0));
    setScopeChannel(6, (int16_t)rc_pulse_us(1));
#endif

    // Кнопка питания: ждём отпускания и выключаемся
    if (safety_button_pressed())
    {
      motor_enable(0);
      while (safety_button_pressed())
      {
      }
      system_poweroff();
    }

    // Приоритет звуков: события RC, затем безопасность
    safety_state_t sf = safety_tick();
    if (now < beep_until)
      ui_set_buzzer(4, armed ? 0 : 1);
#ifdef CONTROL_PWM
    else if (!armed && link)
      ui_set_buzzer(5, 42);
#endif
    else if (sf == SAFETY_POWEROFF)
      system_poweroff();
    else if (sf == SAFETY_TEMP_WARN)
      ui_set_buzzer(4, 1);
    else if (sf == SAFETY_LOWBAT2)
      ui_set_buzzer(5, 6);
    else if (sf == SAFETY_BACKWARD)
      ui_set_buzzer(5, 1);
    else
      ui_set_buzzer(0, 0);

    if (safety_inactivity_expired())
      system_poweroff();
  }
}