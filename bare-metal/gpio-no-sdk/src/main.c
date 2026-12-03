#include "clk.h"
#include "gpio.h"

int main()
{
	uint32_t led_status = LED_OFF;
	uint32_t i = 0;

    clk_init();
	led_init();
	key0_init();
	beep_init();

	while (1) {   
		if(is_key0_pressed_debounce())
		{
			delay_ms(10);
			if(is_key0_pressed_debounce())
			{
				beep_switch(BEEP_ON);
			}
			else{
				beep_switch(BEEP_OFF);
			}
		}

		if (i == 50) {
			led_switch(!led_status);
	        i = 0;
		}

		delay_ms(10);
		i++;
		
	}
    return 0;
}