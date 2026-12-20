#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "driver/gpio.h"
#include "hal/gpio_types.h"
#include "soc/gpio_num.h"
#include "esp_random.h"

#define ledpin GPIO_NUM_2
TaskHandle_t blink_task_handle;
QueueHandle_t randomNumberQueue;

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


void producer_task(void *pvParam){
 	uint16_t randomNumberGenerated;
	while (true) 
	{
		randomNumberGenerated = (uint16_t) (esp_random());
		if (xQueueSend(randomNumberQueue, &randomNumberGenerated, pdMS_TO_TICKS(1000))==pdPASS)
		{
			printf("Sent random number: %d to queue\n",randomNumberGenerated);
		}
		else {
			printf("Queue is full!\n");
		}
		vTaskDelay(pdMS_TO_TICKS(1000));
	}	
}


void consumer_task(void *pvParam)
{
	uint16_t randomNumberRecieved;
	bool isEven=0;
	while (true) {
		if(xQueueReceive(randomNumberQueue, &randomNumberRecieved, pdMS_TO_TICKS(5000))==pdPASS){
			isEven=!(randomNumberRecieved%2);
			printf("Recieved number: %d,",randomNumberRecieved);
			if(isEven){
				printf("is Even.\n");
			}
			else{
				printf("is Odd.\n");
			}
		}
		else {
			printf("Queue is empty!\n");
		}
	}
}

void app_main(void)
{
	gpio_init();
	//xTaskCreate(blink_task, "blink", 2048, NULL, 5, &blink_task_handle);
	//xTaskCreate(hello_world_task, "helloWorld", 2048, NULL, 5, NULL);
	randomNumberQueue= xQueueCreate(5, sizeof(int));
	xTaskCreate(producer_task, "producerTask", 2048, NULL, 5, NULL);
	xTaskCreate(consumer_task, "consumerTask", 2048, NULL, 5, NULL);	
}
