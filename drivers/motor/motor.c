// motor.c - FOC-драйвер моторов: DMA ISR, токовая отсечка, буззер, батарея
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2023-2026 Potato Energy / ponfertato
#include "at32f4xx.h"
#include "defines.h"
#include "setup.h"
#include "config.h"
#include "motor.h"
#include "ui.h"
#include "BLDC_controller.h"
#include "rtwtypes.h"

RT_MODEL rtM_Left_;
RT_MODEL rtM_Right_;
RT_MODEL* const rtM_Left = &rtM_Left_;
RT_MODEL* const rtM_Right = &rtM_Right_;
P rtP;
DW rtDW_Left;
ExtU rtU_Left;
ExtY rtY_Left;
DW rtDW_Right;
ExtU rtU_Right;
ExtY rtY_Right;

volatile int pwml = 0;
volatile int pwmr = 0;
uint8_t enable = 0;

extern volatile adc_buf_t adc_buffer;
extern volatile uint8_t buzzerFreq;
extern volatile uint8_t buzzerPattern;
static uint32_t buzzerTimer = 0;

// Исправление оригинала: период считаем от реальной частоты таймеров (72 МГц),
// иначе нейтраль уезжает с 50% duty и моторы дёргаются от токовой отсечки
static const uint16_t pwm_res = MOTOR_TIMER_CLK_HZ / 2 / PWM_FREQ;

static int offsetcount = 0;
static int offsetrl1 = 2000;
static int offsetrl2 = 2000;
static int offsetrr1 = 2000;
static int offsetrr2 = 2000;
static int offsetdcl = 2000;
static int offsetdcr = 2000;

volatile uint8_t hall_idx_left;
volatile uint8_t hall_idx_right;

static float batteryVoltage = BAT_NUMBER_OF_CELLS * 4.0f;

float motor_battery_voltage(void)
{
  return batteryVoltage;
}

void motor_set_output(int16_t left, int16_t right)
{
  pwml = left;
  pwmr = right;
}

void motor_enable(uint8_t on)
{
  enable = on;
}

// Перестановка фаз Холла под одну из 6 раскладок
static void hall_map(uint8_t* hall_values, uint8_t mapping)
{
  uint8_t out[3];
  switch (mapping)
  {
  case 0:
    out[0] = hall_values[0];
    out[1] = hall_values[1];
    out[2] = hall_values[2];
    break;
  case 1:
    out[0] = hall_values[0];
    out[1] = hall_values[2];
    out[2] = hall_values[1];
    break;
  case 2:
    out[0] = hall_values[1];
    out[1] = hall_values[0];
    out[2] = hall_values[2];
    break;
  case 3:
    out[0] = hall_values[1];
    out[1] = hall_values[2];
    out[2] = hall_values[0];
    break;
  case 4:
    out[0] = hall_values[2];
    out[1] = hall_values[0];
    out[2] = hall_values[1];
    break;
  case 5:
    out[0] = hall_values[2];
    out[1] = hall_values[1];
    out[2] = hall_values[0];
    break;
  default:
    out[0] = hall_values[0];
    out[1] = hall_values[1];
    out[2] = hall_values[2];
    break;
  }
  hall_values[0] = out[0];
  hall_values[1] = out[1];
  hall_values[2] = out[2];
}

void motor_init_models(void)
{
  hall_idx_left = CONFIG_HALL_IDX_LEFT;
  hall_idx_right = CONFIG_HALL_IDX_RIGHT;

  rtP.z_ctrlTypSel = CTRL_TYP_SEL;
  rtP.b_phaAdvEna = PHASE_ADV_ENA;

  rtM_Left->defaultParam = &rtP;
  rtM_Left->dwork = &rtDW_Left;
  rtM_Left->inputs = &rtU_Left;
  rtM_Left->outputs = &rtY_Left;
  rtM_Right->defaultParam = &rtP;
  rtM_Right->dwork = &rtDW_Right;
  rtM_Right->inputs = &rtU_Right;
  rtM_Right->outputs = &rtY_Right;

  BLDC_controller_initialize(rtM_Left);
  BLDC_controller_initialize(rtM_Right);
}

// ISR ADC DMA: калибровка offset, батарея, токовая отсечка, буззер, FOC-шаг
void DMA1_Channel1_IRQHandler(void)
{
  DMA1->ICLR = DMA_ICLR_CTCIF1;

  if (offsetcount < 1000)
  {
    offsetcount++;
    offsetrl1 = (adc_buffer.rl1 + offsetrl1) / 2;
    offsetrl2 = (adc_buffer.rl2 + offsetrl2) / 2;
    offsetrr1 = (adc_buffer.rr1 + offsetrr1) / 2;
    offsetrr2 = (adc_buffer.rr2 + offsetrr2) / 2;
    offsetdcl = (adc_buffer.dcl + offsetdcl) / 2;
    offsetdcr = (adc_buffer.dcr + offsetdcr) / 2;
    return;
  }

  if (buzzerTimer % 1000 == 0)
  {
    batteryVoltage = batteryVoltage * 0.99f +
                     ((float)adc_buffer.batt1 * ((float)BAT_CALIB_REAL_VOLTAGE / (float)BAT_CALIB_ADC)) * 0.01f;
  }

  // Токовая отсечка и глобальное разрешение моторов
  if (ABS((adc_buffer.dcl - offsetdcl) * MOTOR_AMP_CONV_DC_AMP) > DC_CUR_LIMIT || enable == 0)
    TMR_CtrlPWMOutputs(LEFT_TIM, DISABLE);
  else
    TMR_CtrlPWMOutputs(LEFT_TIM, ENABLE);

  if (ABS((adc_buffer.dcr - offsetdcr) * MOTOR_AMP_CONV_DC_AMP) > DC_CUR_LIMIT || enable == 0)
    TMR_CtrlPWMOutputs(RIGHT_TIM, DISABLE);
  else
    TMR_CtrlPWMOutputs(RIGHT_TIM, ENABLE);

  // Меандр буззера формируется здесь, чтобы не нагружать основной цикл
  buzzerTimer++;
  if (buzzerFreq != 0 && (buzzerTimer / 5000) % (buzzerPattern + 1) == 0)
  {
    if (buzzerTimer % buzzerFreq == 0)
      GPIO_WriteBit(BUZZER_PORT, BUZZER_PIN, !GPIO_ReadOutputDataBit(BUZZER_PORT, BUZZER_PIN));
  }
  else
  {
    GPIO_WriteBit(BUZZER_PORT, BUZZER_PIN, 0);
  }

  static boolean_T OverrunFlag = false;
  if (OverrunFlag)
    return;
  OverrunFlag = true;

  int ul, vl, wl;
  int ur, vr, wr;
  uint8_t hall_sensors[3];

  // Левый мотор
  hall_sensors[0] = !(LEFT_HALL_U_PORT->IPTDT & LEFT_HALL_U_PIN);
  hall_sensors[1] = !(LEFT_HALL_W_PORT->IPTDT & LEFT_HALL_W_PIN);
  hall_sensors[2] = !(LEFT_HALL_V_PORT->IPTDT & LEFT_HALL_V_PIN);
  hall_map(hall_sensors, hall_idx_left);
  rtU_Left.b_hallA = hall_sensors[0];
  rtU_Left.b_hallB = hall_sensors[1];
  rtU_Left.b_hallC = hall_sensors[2];
  rtU_Left.r_DC = pwml;
  BLDC_controller_step(rtM_Left);
  ul = rtY_Left.DC_phaA;
  vl = rtY_Left.DC_phaB;
  wl = rtY_Left.DC_phaC;
  LEFT_TIM->LEFT_TIM_U = (uint16_t)CLAMP(ul + pwm_res / 2, 10, pwm_res - 10);
  LEFT_TIM->LEFT_TIM_V = (uint16_t)CLAMP(vl + pwm_res / 2, 10, pwm_res - 10);
  LEFT_TIM->LEFT_TIM_W = (uint16_t)CLAMP(wl + pwm_res / 2, 10, pwm_res - 10);

  // Правый мотор
  hall_sensors[0] = !(RIGHT_HALL_U_PORT->IPTDT & RIGHT_HALL_U_PIN);
  hall_sensors[1] = !(RIGHT_HALL_V_PORT->IPTDT & RIGHT_HALL_V_PIN);
  hall_sensors[2] = !(RIGHT_HALL_W_PORT->IPTDT & RIGHT_HALL_W_PIN);
  hall_map(hall_sensors, hall_idx_right);
  rtU_Right.b_hallA = hall_sensors[0];
  rtU_Right.b_hallB = hall_sensors[1];
  rtU_Right.b_hallC = hall_sensors[2];
  rtU_Right.r_DC = pwmr;
  BLDC_controller_step(rtM_Right);
  ur = rtY_Right.DC_phaA;
  vr = rtY_Right.DC_phaB;
  wr = rtY_Right.DC_phaC;
  RIGHT_TIM->RIGHT_TIM_U = (uint16_t)CLAMP(ur + pwm_res / 2, 10, pwm_res - 10);
  RIGHT_TIM->RIGHT_TIM_V = (uint16_t)CLAMP(vr + pwm_res / 2, 10, pwm_res - 10);
  RIGHT_TIM->RIGHT_TIM_W = (uint16_t)CLAMP(wr + pwm_res / 2, 10, pwm_res - 10);

  OverrunFlag = false;
}