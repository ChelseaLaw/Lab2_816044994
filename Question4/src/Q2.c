
/*
 * Lab 2 - Question 4
 * Mechanism: Assertion/Logging
 *
 * Compare equal and different task priorities.
 * Log task delays, mutex waits and task execution.
 */

#include <stddef.h>
#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "Q2.h"

/* 1 = Equal priorities, 0 = Different priorities */
#define EQUAL_PRIORITY_TEST 1

#if EQUAL_PRIORITY_TEST

static const int TASK1_PRIORITY = 1;
static const int TASK2_PRIORITY = 1;
static const int TASK3_PRIORITY = 1;

#else

static const int TASK1_PRIORITY = 1;
static const int TASK2_PRIORITY = 2;
static const int TASK3_PRIORITY = 3;

#endif

static SemaphoreHandle_t led_mutex;

/* Active waiting does NOT put a task into Blocked state. */

static void active_wait_500ms(void)
{
    uint32_t start = board_time_us();

    while ((uint32_t)(board_time_us() - start) < 500000UL)
    {
        __asm__ volatile("nop");
    }
}


/* Task 1: LED ON, active wait, then yield. */
static void task1(void *parameters)
{
    (void)parameters;

    for (;;)
    {
        board_log_event("Task 1: requesting LED mutex");

        /* Check whether the mutex is immediately available. */
        if (xSemaphoreTake(led_mutex, 0) != pdTRUE)
        {
            board_log_event("Task 1: waiting for mutex");

            /* May enter Blocked state until mutex is released. */
            xSemaphoreTake(led_mutex, portMAX_DELAY);
        }

        board_log_event("Task 1: acquired mutex");

        board_led_write(1);
        active_wait_500ms();

        xSemaphoreGive(led_mutex);

        board_log_event("Task 1: released mutex");
        board_log_event("Task 1: yielding (not blocking)");

        taskYIELD();
    }
}

/* Task 2: LED OFF and block for one second. */
static void task2(void *parameters)
{
    (void)parameters;

    for (;;)
    {
        board_log_event("Task 2: requesting LED mutex");

        if (xSemaphoreTake(led_mutex, 0) != pdTRUE)
        {
            board_log_event("Task 2: waiting for mutex");

            xSemaphoreTake(led_mutex, portMAX_DELAY);
        }

        board_log_event("Task 2: acquired mutex");

        board_led_write(0);
        xSemaphoreGive(led_mutex);

        board_log_event("Task 2: released mutex");

        board_log_event("Task 2: blocking for 1000 ms");

        vTaskDelay(pdMS_TO_TICKS(1000));

        board_log_event("Task 2: resumed after delay");
    }
}

/* Task 3: Print status and block for one second. */
static void task3(void *parameters)
{
    (void)parameters;

    for (;;)
    {
        board_log_event("Task 3: running");

        board_status_print();

        board_log_event("Task 3: blocking for 1000 ms");

        vTaskDelay(pdMS_TO_TICKS(1000));

        board_log_event("Task 3: resumed after delay");
    }
}

/* Create the three FreeRTOS tasks. */
int q2_start(void)
{
    led_mutex = xSemaphoreCreateMutex();

    if (led_mutex == NULL)
    {
        return 0;
    }

    if (xTaskCreate(task1, "LED_ON", 256, NULL,
                    TASK1_PRIORITY, NULL) != pdPASS)
    {
        return 0;
    }

    if (xTaskCreate(task2, "LED_OFF", 256, NULL,
                    TASK2_PRIORITY, NULL) != pdPASS)
    {
        return 0;
    }

    if (xTaskCreate(task3, "STATUS", 256, NULL,
                    TASK3_PRIORITY, NULL) != pdPASS)
    {
        return 0;
    }

    vTaskStartScheduler();

    return 0;
}
