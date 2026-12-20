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
SemaphoreHandle_t buttonSemaphore;


static void IRAM_ATTR buttons_isr(void *arg){
	
	BaseType_t xHigherPriorityTaskWoken=false;
	xSemaphoreGiveFromISR(buttonSemaphore,&xHigherPriorityTaskWoken);	
	if(xHigherPriorityTaskWoken==pdTRUE){
		portYIELD_FROM_ISR();
	}
}

void gpio_init()
{
	gpio_reset_pin(ledpin);
	gpio_config_t led1conf = {
		.pin_bit_mask = (1UL<<ledpin),
		.mode=GPIO_MODE_OUTPUT,
		.pull_up_en=GPIO_PULLUP_DISABLE,
		.pull_down_en= GPIO_PULLDOWN_DISABLE
	}; 
	gpio_config(&led1conf);
	
	gpio_config_t butconf = {
		.pin_bit_mask = (1UL<<but1pin),
		.mode=GPIO_MODE_INPUT,
		.pull_up_en=GPIO_PULLUP_ENABLE,
		.pull_down_en= GPIO_PULLDOWN_DISABLE,
		.intr_type=GPIO_INTR_NEGEDGE
	}; 
	gpio_config(&butconf);
	
	gpio_install_isr_service(0);
	gpio_isr_handler_add(but1pin, buttons_isr,(void *)but1pin );
}


void butIdentiyTask(void *pvParam)
{
	while (true) {
		if(xSemaphoreTake(buttonSemaphore, portMAX_DELAY)){
			printf("TASK1: button 1 pressed.");
		}
	}
}


void app_main(void)
{
	gpio_init();
	buttonSemaphore= xSemaphoreCreateBinary();
	xTaskCreate(butIdentiyTask, "but_identiy", 2048, NULL, 5, NULL);
}
