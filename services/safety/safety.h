// safety.h - батарея, температура, кнопка питания и таймер бездействия
#pragma once
#include <stdint.h>

typedef enum
{
  SAFETY_OK = 0,
  SAFETY_LOWBAT2,
  SAFETY_TEMP_WARN,
  SAFETY_BACKWARD,
  SAFETY_POWEROFF
} safety_state_t;

void safety_init(void);
void safety_activity_reset(void);
safety_state_t safety_tick(void);
uint8_t safety_button_pressed(void);
uint8_t safety_inactivity_expired(void);