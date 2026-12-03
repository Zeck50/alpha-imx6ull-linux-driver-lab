#ifndef __GPIO_H
#define __GPIO_H

#include "imx6ull.h"

#define LED_ON          0
#define LED_OFF         1

#define BEEP_ON         0
#define BEEP_OFF        1

#define KEY0_PRESSED    0
#define KEY0_RELEASED   1

void beep_init();
void key0_init();
void led_init();
void led_switch(uint32_t status);
uint32_t is_key0_pressed_debounce();

#endif

