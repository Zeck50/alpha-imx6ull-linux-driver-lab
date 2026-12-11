#ifndef __LED_H
#define __LED_H

#include <stdint.h>

typedef enum led_status
{
    LED_STATUS_ON,
    LED_STATUS_OFF,
    LED_STATUS_END,
} led_status_t;

int led_init();
int led_status_toggle();
int led_status_set(uint32_t status);
int led_status_get(uint32_t* status_ptr);

#ifdef TEST
void test_led_set_status(uint32_t status);
#endif

#endif