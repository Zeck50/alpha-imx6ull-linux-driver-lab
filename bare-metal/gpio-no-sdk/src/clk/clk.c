#include "imx6ull.h"
#include "clk.h"

static void delay_basic(uint32_t n)
{
    while(n--)
    {}
}

void clk_init()
{
    // init clock
    CCM_CCGR0 = 0xFFFFFFFF;
    CCM_CCGR1 = 0xFFFFFFFF;
    CCM_CCGR2 = 0xFFFFFFFF;
    CCM_CCGR3 = 0xFFFFFFFF;
    CCM_CCGR4 = 0xFFFFFFFF;
    CCM_CCGR5 = 0xFFFFFFFF;
    CCM_CCGR6 = 0xFFFFFFFF;
}

void delay_ms(uint32_t n)
{
    while(n--)
    {
        delay_basic(0x7ff);
    }
}

void delay_s(uint32_t n)
{
    while(n--)
    {
        delay_ms(1000);
    }
}

