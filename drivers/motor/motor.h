// motor.h - API драйвера моторов: выходы, разрешение, телеметрия батареи
#pragma once
#include <stdint.h>

void motor_init_models(void);
void motor_set_output(int16_t left, int16_t right);
void motor_enable(uint8_t on);
float motor_battery_voltage(void);