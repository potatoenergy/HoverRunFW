// rc_pwm.h - API прямого приёма PWM с приёмника HotRC F-06A
#pragma once
#include <stdint.h>

typedef enum
{
  RC_NOLINK = 0,
  RC_WAIT_NEUTRAL,
  RC_ARMED
} rc_status_t;

void rc_init(void);
rc_status_t rc_update(int16_t* steer, int16_t* speed);
uint16_t rc_pulse_us(uint8_t ch);