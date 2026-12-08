#include "led.h"
#include "key.h"
#include "beep.h"

static void init()
{
	led_init();
	key0_init();
	beep_init();
}

int main()
{
	uint32_t i = 0;

	init();

	while (1)
	{
		
		led_set_status(LED_STATUS_ON);
		delay_s(2);

		led_set_status(LED_STATUS_OFF);
		delay_s(2);
		/*
		
		if (is_key0_pressed_debounce())
		{
			beep_set_status(BEEP_STATUS_ON);
		}
		else
		{
			beep_set_status(BEEP_STATUS_OFF);
		}
		if (i == 50)
		{
			led_toggle();
			i = 0;
		}
		delay_ms(10);
		i++;
		*/
	}
	return 0;
}