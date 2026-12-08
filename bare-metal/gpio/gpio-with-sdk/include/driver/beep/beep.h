#ifndef __BEEP_H
#define __BEEP_H

#include <stdint.h>

typedef enum beep_status
{
    BEEP_STATUS_ON,
    BEEP_STATUS_OFF,
    BEEP_STATUS_END,
} beep_status_t;

void beep_init();
void beep_toggle();
void beep_set_status(uint32_t status);
uint32_t beep_get_status();

#ifdef TEST
void test_beep_set_status(uint32_t status);
#endif

#endif