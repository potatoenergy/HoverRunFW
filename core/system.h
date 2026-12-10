// system.h - время, задержки, тактирование и аварийное выключение питания
#pragma once
#include <stdint.h>

extern volatile uint32_t systick_counter;

uint32_t millis(void);
void delay(uint32_t ms);
void SystemClock_Config(void);
void system_poweroff(void);