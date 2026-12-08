#include "clk.h"

void clk_init()
{
}

static void delay_basic(uint32_t n)
{
	while (n--)
	{
	}
}

void delay_ms(uint32_t n)
{
	while (n--)
	{
		delay_basic(0x7ff);
	}
}

void delay_s(uint32_t n)
{
	while (n--)
	{
		delay_ms(1000);
	}
}
