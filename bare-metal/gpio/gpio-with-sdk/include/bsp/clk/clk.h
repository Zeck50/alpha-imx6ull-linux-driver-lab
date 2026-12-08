#ifndef __clk_h
#define __clk_h

#include <stdint.h>

#define CCM_CCGR0 (*((uint32_t *)0X020C4068))
#define CCM_CCGR1 (*((uint32_t *)0X020C406C))
#define CCM_CCGR2 (*((uint32_t *)0X020C4070))
#define CCM_CCGR3 (*((uint32_t *)0X020C4074))
#define CCM_CCGR4 (*((uint32_t *)0X020C4078))
#define CCM_CCGR5 (*((uint32_t *)0X020C407C))
#define CCM_CCGR6 (*((uint32_t *)0X020C4080))

void clk_init();
void delay_ms(uint32_t n);
void delay_s(uint32_t n);

#endif