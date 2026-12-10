// diag.c - сборка строки телеметрии; буфер увеличен против оригинала (128 vs 100)
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2023-2026 Potato Energy / ponfertato
#include <stdio.h>
#include <string.h>
#include "diag.h"

static volatile int16_t ch_buf[11];
static char uart_buf[128];

void setScopeChannel(uint8_t ch, int16_t val)
{
  if (ch < 11)
    ch_buf[ch] = val;
}

char* get_diagnostic_info(void)
{
  snprintf(uart_buf, sizeof(uart_buf), "1:%i 2:%i 3:%i 4:%i 5:%i 6:%i 7:%i 8:%i 9:%i 10:%i 11:%i", ch_buf[0], ch_buf[1],
           ch_buf[2], ch_buf[3], ch_buf[4], ch_buf[5], ch_buf[6], ch_buf[7], ch_buf[8], ch_buf[9], ch_buf[10]);
  return uart_buf;
}