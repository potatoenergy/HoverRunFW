// drive.h - фильтр, микшер и рамп; совместимые хуки для vendor uart.c
#pragma once
#include <stdint.h>

void drive_init(void);
void drive_update(int16_t steer_cmd, int16_t speed_cmd, uint8_t armed);
void drive_get_command(int16_t* steer, int16_t* speed);
int drive_get_speed(void);
void drive_get_outputs(int16_t* left, int16_t* right);

void set_steer(int w);
void set_speed(int v);
void update_timeout(void);