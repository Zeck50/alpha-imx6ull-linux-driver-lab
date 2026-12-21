#include "led.h"
#include "key.h"
#include "beep.h"
#include "bsp_uart.h"
#include "stdio.h"
#include "dfx_log.h"

static int init()
{
	USR_CHECK_RET_RETURN_FAILED(clk_init(), "clk init failed");
	USR_CHECK_RET_RETURN_FAILED(clk_enable(), "clk enable failed");
	uart_init();
	USR_CHECK_RET_RETURN_FAILED(led_init(), "led init failed");
	USR_CHECK_RET_RETURN_FAILED(beep_init(), "beep init failed");
	USR_CHECK_RET_RETURN_FAILED(key0_init(), "key0 init failed");

	return RESULT_SUCCESS;
}

int main()
{
	uint32_t i = 0;
	USR_CHECK_RET_RETURN_FAILED(init(), "init failed");
	USR_LOG_INFO("===Start===");

	while (1)
	{ /*
		 APP_LOG_INFO("--Loop[%u]:Enter", i);

		 led_set_status(LED_STATUS_ON);
		 delay_s(2);
		 APP_LOG_INFO("Loop[%u]:led_set_status LED_STATUS_ON", i);

		 led_set_status(LED_STATUS_OFF);
		 delay_s(2);
		 APP_LOG_INFO("Loop[%u]:led_set_status LED_STATUS_OFF", i);
		 */

		if (is_key0_pressed_debounce())
		{
			beep_status_set(BEEP_STATUS_ON);
			USR_LOG_INFO("Loop[%u]:beep_set_status BEEP_STATUS_ON", i);
		}
		else
		{
			beep_status_set(BEEP_STATUS_OFF);
			USR_LOG_INFO("Loop[%u]:beep_set_status BEEP_STATUS_OFF", i);
		}
		if (i == 50)
		{
			USR_CHECK_RET_RETURN_FAILED(led_status_toggle(), "Loop[%u]:led_toggle failed!", i);
			i = 0;
		}
		delay_ms(10);
		i++;
	}
	return 0;
}