#include "led.h"
#include "gpio.h"
#include "clk.h"
#include "dfx_log.h"
#include "common.h"

static uint32_t g_led_status = UINT32_MAX;

int led_init()
{
    int ret = RESULT_SUCCESS;
    gpio_io_config_t gpio_config = {
        .gpio_id = GPIO1_ID,
        .gpio_io_id = IO3_ID,
        .level = LEVEL_HIGH,
        .direction = DIRECTION_OUT,
        .gpio_io_pad_config_u.dse = DSE_6_R0_6,
        .gpio_io_pad_config_u.speed = SPEED_2_MEDIUM_100MHZ,
        .gpio_io_pad_config_u.pke = PKE_1_PULL_KEEPER_ENABLED,
    };
    ret = gpio_init(&gpio_config);
    DRV_CHECK_RET_RETURN_FAILED(ret, "GPIO init failed!");
    g_led_status = LED_STATUS_OFF;
    return ret;
}

int led_status_set(const uint32_t status)
{
    int ret = RESULT_SUCCESS;
    DRV_CHECK_ERROR_RETURN_VALUE(status == g_led_status || status >= LED_STATUS_END, RESULT_FAILED, "Invalid status:%u", status);
    uint32_t level = ((status == LED_STATUS_ON ? LEVEL_LOW : LEVEL_HIGH));
    ret = gpio_io_level_update(GPIO1_ID, IO3_ID, level);
    DRV_CHECK_RET_RETURN_FAILED(ret,"led gpio level update failed!");
    g_led_status = status;
    return ret;
}

int led_status_get(uint32_t *status_ptr)
{
    int ret = RESULT_SUCCESS;
    DRV_CHECK_NULL_RETURN_FAILED(status_ptr, "Invalid input status pointer!");
    (*status_ptr) = g_led_status;
    return ret;
}

int led_status_toggle()
{
    int ret = RESULT_SUCCESS;
    uint32_t status = g_led_status;
    ret = led_status_set(BIT_TOGGLE_VAR(status, 0x0U));
    DRV_CHECK_RET_RETURN_FAILED(ret, "led status update failed!");
    g_led_status = status;
    return ret;
}

#ifdef TEST
void test_led_set_status(uint32_t status)
{
    g_led_status = status;
}
#endif