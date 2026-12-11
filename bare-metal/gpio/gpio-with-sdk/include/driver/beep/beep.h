#ifndef __BEEP_H
#define __BEEP_H

#include <stdint.h>

typedef enum beep_status
{
    BEEP_STATUS_ON,
    BEEP_STATUS_OFF,
    BEEP_STATUS_END,
} beep_status_t;

int beep_init();
int beep_status_toggle();
int beep_status_set(const uint32_t status);
int beep_status_get(uint32_t *status_ptr);

#ifdef TEST
void test_beep_set_status(uint32_t status);
#endif

#endif