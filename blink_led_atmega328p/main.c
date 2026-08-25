#include <avr/io.h>
#include "FreeRTOS.h"
#include "task.h"

#define F_CPU 8000000UL

#define MS_TO_TICKS(ms) ((ms) / portTICK_PERIOD_MS)

#define mainLED_TASK_PRIORITY (tskIDLE_PRIORITY+1)

#define LED_PIN PC5

#define STACK_SIZE 64
StaticTask_t xTaskBuffer;
StackType_t xStack[STACK_SIZE];

void vLEDFlashTask(void *pvParms) {
    DDRC |= _BV(LED_PIN);

    for (;;) {
        PORTC |= _BV(LED_PIN);
        vTaskDelay(MS_TO_TICKS(125));

        PORTC &= ~_BV(LED_PIN);
        vTaskDelay(MS_TO_TICKS(500));
    }
}

portSHORT main(void) {
    xTaskCreateStatic(
        vLEDFlashTask, // fixme
        (int8_t *) "LED",
        STACK_SIZE,
        NULL,
        mainLED_TASK_PRIORITY,
        xStack,
        &xTaskBuffer
    );

    vTaskStartScheduler();

    return 0;
}
