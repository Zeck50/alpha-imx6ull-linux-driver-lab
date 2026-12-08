#ifndef __KEY_H
#define __KEY_H

#include <stdint.h>

typedef enum key0_status
{
    KEY0_STATUS_RELEASED,
    KEY0_STATUS_PRESSED,
    KEY0_STATUS_END,
} key0_status_t;

void key0_init();
uint32_t is_key0_pressed_debounce();

#endif