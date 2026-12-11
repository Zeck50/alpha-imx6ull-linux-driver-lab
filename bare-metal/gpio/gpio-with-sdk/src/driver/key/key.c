#include "key.h"
#include "gpio.h"
#include "clk.h"
#include "dfx_log.h"

int key0_init()
{
    int ret = RESULT_SUCCESS;
    gpio_io_config_t gpio_config = {
        .gpio_id = GPIO1_ID,
        .gpio_io_id = IO18_ID,
        .level = LEVEL_HIGH,
        .direction = DIRECTION_IN,
        .gpio_io_pad_config_u.speed = SPEED_2_MEDIUM_100MHZ,
        .gpio_io_pad_config_u.pke = PKE_1_PULL_KEEPER_ENABLED,
        .gpio_io_pad_config_u.pue = PUE_1_PULL,
        .gpio_io_pad_config_u.pus = PUS_3_22k_OHM_PULL_UP,
    };

    ret = gpio_init(&gpio_config);
    DRV_CHECK_ERROR_RETURN_VALUE(ret != RESULT_SUCCESS, RESULT_FAILED, "GPIO init failed!");
    return ret;
}

static uint32_t is_key0_pressed()
{
    uint32_t level_ptr = 0;
    int ret = gpio_io_level_query(GPIO1_ID, IO18_ID, &level_ptr);
    DRV_CHECK_RET_RETURN_FAILED(ret, "GPIO level query failed!");
    return level_ptr == LEVEL_LOW ? KEY0_STATUS_PRESSED : KEY0_STATUS_RELEASED;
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