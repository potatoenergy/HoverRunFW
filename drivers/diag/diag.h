// diag.h - телеметрические каналы для UART-команды status
#pragma once
#include <stdint.h>

void setScopeChannel(uint8_t ch, int16_t val);
char* get_diagnostic_info(void);