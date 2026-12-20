#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "driver/gpio.h"
#include "hal/gpio_types.h"
#include "portmacro.h"
#include "soc/gpio_num.h"
#include "esp_random.h"

#define ledpin GPIO_NUM_2
#define but1pin GPIO_NUM_16
#define but2pin GPIO_NUM_17

TaskHandle_t blink_task_handle;
QueueHandle_t buttonQueue;



static void IRAM_ATTR buttons_isr(void *arg){
	uint32_t gpio_num = (uint32_t) arg;
	BaseType_t xHigherPriorityTaskWoken=false;
	xQueueSendFromISR(buttonQueue, &gpio_num, &xHigherPriorityTaskWoken);
	
	if(xHigherPriorityTaskWoken==pdTRUE){
		portYIELD_FROM_ISR();
	}
}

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
	
	gpio_config_t butconf = {
		.mode=GPIO_MODE_INPUT,
		.pin_bit_mask = (1UL<<but1pin)|(1UL<<but2pin),
		.pull_up_en=GPIO_PULLUP_ENABLE,
		.pull_down_en= GPIO_PULLDOWN_DISABLE,
		.intr_type=GPIO_INTR_NEGEDGE
	};
	gpio_config(&butconf);
	
	gpio_install_isr_service(0);
	gpio_isr_handler_add(but1pin, buttons_isr,(void *)but1pin );
	gpio_isr_handler_add(but2pin, buttons_isr,(void *)but2pin );
}


void butIdentiyTask(void *pvParam)
{
	uint32_t button_pin;
	while (true) {
		if(xQueueReceive(buttonQueue, &button_pin, portMAX_DELAY)==pdPASS){
			if(button_pin==but1pin){printf("button 1 pressed.");}
			else if(button_pin==but2pin){printf("button 2 pressed.");}
		}
	}
}

void app_main(void)
{
	gpio_init();
	buttonQueue= xQueueCreate(5, sizeof(uint32_t));
	xTaskCreate(butIdentiyTask, "but_identiy", 2048, NULL, 5, NULL);
}
