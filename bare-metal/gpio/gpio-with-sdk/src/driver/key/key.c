#include "key.h"
#include "gpio.h"
#include "clk.h"

void key0_init()
{
    clk_init();
    gpio_io_config_t gpio_config = {0};
    gpio_config.gpio_id = GPIO1_ID;
    gpio_config.gpio_io_id = IO18_ID;
    gpio_config.level = LEVEL_HIGH;
    gpio_config.direction = DIRECTION_IN;
    gpio_config.gpio_io_pad_config_u.speed = SPEED_2_MEDIUM_100MHZ;
    gpio_config.gpio_io_pad_config_u.pke = PKE_1_PULL_KEEPER_ENABLED;
    gpio_config.gpio_io_pad_config_u.pue = PUE_1_PULL;
    gpio_config.gpio_io_pad_config_u.pus = PUS_3_22k_OHM_PULL_UP;
    gpio_init(&gpio_config);
}

static uint32_t is_key0_pressed()
{
    gpio_io_config_t gpio_io_config = {0};
    gpio_io_config.gpio_id = GPIO1_ID;
    gpio_io_config.gpio_io_id = IO18_ID;
    gpio_query_io_level(&gpio_io_config);
    return gpio_io_config.level == LEVEL_LOW ? KEY0_STATUS_PRESSED : KEY0_STATUS_RELEASED;
}

uint32_t is_key0_pressed_debounce()
{
    if (is_key0_pressed())
    {
        delay_ms(10);
        if (is_key0_pressed())
        {
            return 1;
        }
    }
    return 0;
}