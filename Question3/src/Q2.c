
/*Name: Chelsea Law
Student ID: 816044994
 * Lab 2 - Question 3(b)
 * Different task priorities without priority inheritance.
 *
 * Task 1: Highest priority (3), LED ON
 * Task 2: Medium priority (2), LED OFF
 * Task 3: Lowest priority (1), serial status
 *
 * A binary semaphore protects the shared LED resource.
 * Unlike a mutex, it does not provide priority inheritance.
 *
 * The initial delays allow Task 3 to acquire the semaphore
 * before Task 1 and Task 2 become ready.
 */

#include <stddef.h>
#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "Q2.h"

static const int TASK1_PRIORITY = 3;
static const int TASK2_PRIORITY = 2;
static const int TASK3_PRIORITY = 1;

static SemaphoreHandle_t led_semaphore;

/* Active waiting without putting a task into Blocked state. */

static void active_wait_500ms(void)
{
    uint32_t start = board_time_us();

    while ((uint32_t)(board_time_us() - start) < 500000UL)
    {
        __asm__ volatile("nop");
    }
}


/* Task 1: High priority, LED ON. */
static void task1(void *parameters)
{
    (void)parameters;

    /* Allow the low-priority task to acquire the resource. */
    vTaskDelay(pdMS_TO_TICKS(100));

    for (;;)
    {
        board_log_event("Task 1 HIGH: requesting semaphore");

        uint32_t start = board_time_us();

        if (xSemaphoreTake(led_semaphore, portMAX_DELAY)
            == pdTRUE)
        {
            uint32_t waited_ms =
                (uint32_t)(board_time_us() - start) / 1000UL;

            board_log_wait_ms("Task 1 HIGH wait = ",
                              waited_ms);

            board_led_write(1);
            active_wait_us(500000UL);

            xSemaphoreGive(led_semaphore);

            board_log_event("Task 1 HIGH: released semaphore");
        }

        vTaskDelay(pdMS_TO_TICKS(2500));
    }
}

/* Task 2: Medium priority, LED OFF. */
static void task2(void *parameters)
{
    (void)parameters;

    vTaskDelay(pdMS_TO_TICKS(200));

    for (;;)
    {
        board_log_event("Task 2 MEDIUM: CPU work started");

        /* Keeps the medium-priority task Ready/Running. */
        active_wait_us(700000UL);

        board_log_event("Task 2 MEDIUM: CPU work finished");

        if (xSemaphoreTake(led_semaphore, portMAX_DELAY)
            == pdTRUE)
        {
            board_led_write(0);

            xSemaphoreGive(led_semaphore);

            board_log_event("Task 2 MEDIUM: LED OFF");
        }

        vTaskDelay(pdMS_TO_TICKS(1300));
    }
}

/* Task 3: Low priority, holds the shared resource. */
static void task3(void *parameters)
{
    (void)parameters;

    for (;;)
    {
        if (xSemaphoreTake(led_semaphore, portMAX_DELAY)
            == pdTRUE)
        {
            board_log_event("Task 3 LOW: acquired semaphore");

            /* Simulated critical-section processing. */
            active_wait_us(500000UL);

            xSemaphoreGive(led_semaphore);

            board_log_event("Task 3 LOW: released semaphore");
        }

        board_status_print();

        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}

int q2_start(void)
{
    /* Binary semaphore: no priority inheritance. */
    led_semaphore = xSemaphoreCreateBinary();

    if (led_semaphore == NULL)
    {
        return 0;
    }

    /* Newly created binary semaphores start empty. */
    xSemaphoreGive(led_semaphore);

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
