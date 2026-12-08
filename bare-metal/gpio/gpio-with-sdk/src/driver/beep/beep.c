#include "beep.h"
#include "gpio.h"
#include "clk.h"

static uint32_t g_beep_status = UINT32_MAX;

void beep_init()
{
    clk_init();
    gpio_io_config_t gpio_config = {0};
    gpio_config.gpio_id = GPIO5_ID;
    gpio_config.gpio_io_id = IO1_ID;
    gpio_config.level = LEVEL_HIGH;
    gpio_config.direction = DIRECTION_OUT;
    gpio_config.gpio_io_pad_config_u.dse = DSE_6_R0_6;
    gpio_config.gpio_io_pad_config_u.speed = SPEED_2_MEDIUM_100MHZ;
    gpio_config.gpio_io_pad_config_u.pke = PKE_1_PULL_KEEPER_ENABLED;
    gpio_init(&gpio_config);
    g_beep_status = BEEP_STATUS_OFF;
}

void beep_set_status(uint32_t status)
{
    if (status == g_beep_status || status >= BEEP_STATUS_END)
    {
        return;
    }
    gpio_io_config_t gpio_config = {0};
    gpio_config.gpio_id = GPIO5_ID;
    gpio_config.gpio_io_id = IO1_ID;
    gpio_config.level = ((status == BEEP_STATUS_ON ? LEVEL_LOW : LEVEL_HIGH));
    gpio_update_io_level(&gpio_config);
    g_beep_status = status;
}

uint32_t beep_get_status()
{
    return g_beep_status;
}

void beep_toggle()
{
    uint32_t status = g_beep_status;
    beep_set_status(BIT_TOGGLE_VAR(status, 0x0U));
    g_beep_status = status;
}

#ifdef TEST
void test_beep_set_status(uint32_t status)
{
    g_beep_status = status;
}
#endif