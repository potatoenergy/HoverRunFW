// ui.h - светодиоды и буззер (меандр буззера генерирует ISR моторов)
#pragma once
#include <stdint.h>

extern volatile uint8_t buzzerFreq;
extern volatile uint8_t buzzerPattern;

void ui_set_buzzer(uint8_t freq, uint8_t pattern);
void ui_set_leds(uint8_t left, uint8_t right);
void ui_boot_melody(void);