// drive.c - плавный рамп вместо оригинального гейта скачков + команда UART
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2023-2026 Potato Energy / ponfertato
#include "defines.h"
#include "config.h"
#include "drive.h"
#include "motor.h"
#include "safety.h"

static volatile int16_t cmd_steer = 0;
static volatile int16_t cmd_speed = 0;

static float steer_f = 0;
static float speed_f = 0;
static int outL = 0;
static int outR = 0;

void drive_init(void)
{
  steer_f = 0;
  speed_f = 0;
  outL = 0;
  outR = 0;
}

void set_steer(int w)
{
  cmd_steer = (int16_t)w;
}

void set_speed(int v)
{
  cmd_speed = (int16_t)v;
}

void update_timeout(void)
{
  safety_activity_reset();
}

void drive_get_command(int16_t* steer, int16_t* speed)
{
  *steer = cmd_steer;
  *speed = cmd_speed;
}

int drive_get_speed(void)
{
  return (int)speed_f;
}

void drive_get_outputs(int16_t* left, int16_t* right)
{
  *left = (int16_t)outL;
  *right = (int16_t)outR;
}

void drive_update(int16_t steer_cmd, int16_t speed_cmd, uint8_t armed)
{
  int cmd1 = CLAMP(steer_cmd, -1000, 1000);
  int cmd2 = CLAMP(speed_cmd, -1000, 1000);

  // Низкочастотный фильтр команды
  steer_f = steer_f * (1.0f - FILTER) + (float)cmd1 * FILTER;
  speed_f = speed_f * (1.0f - FILTER) + (float)cmd2 * FILTER;

  // Микшер газ/поворот по колёсам
  int speedR = CLAMP(speed_f * (float)SPEED_COEFFICIENT + steer_f * (float)STEER_COEFFICIENT, -1000, 1000);
  int speedL = CLAMP(speed_f * (float)SPEED_COEFFICIENT - steer_f * (float)STEER_COEFFICIENT, -1000, 1000);

  // Рамп: при disarm останавливаемся вчетверо быстрее
  int ramp = armed ? OUTPUT_RAMP : OUTPUT_RAMP * 4;
  outR = STEP(outR, speedR, ramp);
  outL = STEP(outL, speedL, ramp);

  motor_set_output((int16_t)-outL, (int16_t)outR);
}