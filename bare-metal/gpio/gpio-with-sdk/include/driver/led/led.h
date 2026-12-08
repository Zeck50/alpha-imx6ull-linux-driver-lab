#ifndef __LED_H
#define __LED_H

#include <stdint.h>

typedef enum led_status
{
    LED_STATUS_ON,
    LED_STATUS_OFF,
    LED_STATUS_END,
} led_status_t;

void led_init();
void led_toggle();
void led_set_status(uint32_t status);
uint32_t led_get_status();

#ifdef TEST
void test_led_set_status(uint32_t status);
#endif

#endif