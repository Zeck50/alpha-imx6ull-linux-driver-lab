#include "imx6ull.h"
#include "gpio.h"
#include "clk.h"

static uint32_t g_led_status;
static uint32_t g_beep_status;

static uint32_t is_key0_pressed()
{
    // Read GPIO1_DR[18] to get knowledge of key status. 1:released,0:pressed.
	return ((GPIO1_DR &= 0x40) == 0x0 ? 1 : 0);
}

void led_init()
{
    IOMUXC_SW_MUX_CTL_PAD_GPIO1_IO03 = 0x5;
    IOMUXC_SW_PAD_CTL_PAD_GPIO1_IO03 = 0x10B0;
    GPIO1_GDIR = 0x8;
    GPIO1_DR = 0X8;
    //GPIO1_GDIR |= (1<<3);
}

void key0_init()
{
    IOMUXC_SW_MUX_CTL_PAD_UART1_CTS_B = 0x5;
    IOMUXC_SW_PAD_CTL_PAD_UART1_CTS_B = 0xF080;
    GPIO1_GDIR &= ~(1<<18);
}

void beep_init()
{
    IOMUXC_SNVS_SW_MUX_CTL_PAD_SNVS_TAMPER1 = 0x5;
    IOMUXC_SNVS_SW_PAD_CTL_PAD_SNVS_TAMPER1 = 0x10B0;
    GPIO5_GDIR |=(1<<2);
}

void led_switch(uint32_t status)
{
    if(status==LED_ON)
    {
        GPIO1_DR &= ~(1<<3);
    }
    else{
        GPIO1_DR |= (1<<3);
    }
}

void beep_switch(uint32_t status)
{
    if(status==BEEP_ON)
    {
        GPIO5_DR &= ~(1<<1);
    }
    else{
        GPIO5_DR |= (1<<1);
    }
}

uint32_t is_key0_pressed_debounce()
{
    if(is_key0_pressed())
    {
        delay_ms(50);
        if(is_key0_pressed())
        {
            return 1;
        }
    }
    return 0;
}