#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "driver/gpio.h"
#include "hal/gpio_types.h"
#include "soc/gpio_num.h"

#define ledpin GPIO_NUM_2

void gpio_init()
{
	gpio_reset_pin(ledpin);
	gpio_config_t led1conf = {
		.mode=GPIO_MODE_OUTPUT,
		.pin_bit_mask = (1UL<<ledpin),
		.pull_up_en=GPIO_PULLUP_DISABLE,
		.pull_down_en= GPIO_PULLDOWN_DISABLE
	};
	gpio_config(&led1conf);
}


void hello_world_task(void *arg)
{
	static uint16_t count=0;
	while (true) {
		printf("hello world %d\n",count++);
		if(count==5){
			printf("Hello World deleting blink.\n");
			vTaskDelete(blink_task_handle);
		}
		else if (count==10) {
			printf("Hello World deleting itself.\n");
			vTaskDelete(NULL);
		}
		vTaskDelay(pdMS_TO_TICKS(2000));
	}
}

void blink_task(void *arg)
{
	while (true) {
		gpio_set_level(ledpin, true);
		vTaskDelay(pdMS_TO_TICKS(1000));
		gpio_set_level(ledpin, false);
		vTaskDelay(pdMS_TO_TICKS(1000));
	}	
}

void app_main(void)
{
	gpio_init();
	xTaskCreate(blink_task, "blink", 2048, NULL, 5, &blink_task_handle);
	xTaskCreate(hello_world_task, "helloWorld", 2048, NULL, 5, NULL);
	
}
