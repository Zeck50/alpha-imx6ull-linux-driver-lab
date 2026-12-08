#include "led.h"
#include "gpio.h"
#include "clk.h"

static uint32_t g_led_status = UINT32_MAX;

void led_init()
{
    clk_init();
    gpio_io_config_t gpio_config = {0};
    gpio_config.gpio_id = GPIO1_ID;
    gpio_config.gpio_io_id = IO3_ID;
    gpio_config.level = LEVEL_HIGH;
    gpio_config.direction = DIRECTION_OUT;
    gpio_config.gpio_io_pad_config_u.dse = DSE_6_R0_6;
    gpio_config.gpio_io_pad_config_u.speed = SPEED_2_MEDIUM_100MHZ;
    gpio_config.gpio_io_pad_config_u.pke = PKE_1_PULL_KEEPER_ENABLED;
    gpio_init(&gpio_config);
    g_led_status = LED_STATUS_OFF;
}

void led_set_status(uint32_t status)
{
    if (status == g_led_status || status >= LED_STATUS_END)
    {
        return;
    }
    gpio_io_config_t gpio_config = {0};
    gpio_config.gpio_id = GPIO1_ID;
    gpio_config.gpio_io_id = IO3_ID;
    gpio_config.level = ((status == LED_STATUS_ON ? LEVEL_LOW : LEVEL_HIGH));
    gpio_update_io_level(&gpio_config);
    g_led_status = status;
}

uint32_t led_get_status()
{
    return g_led_status;
}

void led_toggle()
{
    uint32_t status = g_led_status;
    led_set_status(BIT_TOGGLE_VAR(status, 0x0U));
    g_led_status = status;
}

#ifdef TEST
void test_led_set_status(uint32_t status)
{
    g_led_status = status;
}
#endif