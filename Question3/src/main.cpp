
/*
 * Lab 2 - Question 3(b)
 * FreeRTOS Task Priority Comparison
 * No Priority Inheritance
 *
 * Arduino MKRZERO
 *
 * Three FreeRTOS tasks with different priorities:
 * Task 1 - Highest priority
 * Task 2 - Medium priority
 * Task 3 - Lowest priority
 *
 * Serial logging is used to monitor task execution
 * and measure the time spent waiting for the
 * shared resource.
 */

#include <Arduino.h>
#include <FreeRTOS_SAMD21.h>
#include <stdint.h>

#include "Q2.h"

// LED connected to digital pin 2
static const int LED_PIN = 2;

/* Control the shared LED GPIO pin. */
extern "C" void board_led_write(int on)
{
    digitalWrite(LED_PIN, on ? HIGH : LOW);
}

/* Return elapsed time in microseconds. */
extern "C" uint32_t board_time_us(void)
{
    return micros();
}

/* Print the status message for Task 3. */
extern "C" void board_status_print(void)
{
    // Send message through hardware UART.
    Serial1.println("Task 3: system running");

    // Display message on USB Serial Monitor.
    SerialUSB.println("Task 3: system running");
}

/* Log task activity with a timestamp. */
extern "C" void board_log_event(const char *message)
{
    SerialUSB.print("[");
    SerialUSB.print(millis());
    SerialUSB.print(" ms] ");
    SerialUSB.println(message);
}

/* Log the time spent waiting for the semaphore. */
extern "C" void board_log_wait_ms(
    const char *label,
    uint32_t wait_ms)
{
    SerialUSB.print("[");
    SerialUSB.print(millis());
    SerialUSB.print(" ms] ");

    SerialUSB.print(label);
    SerialUSB.print(wait_ms);
    SerialUSB.println(" ms");
}

/* Initialise the hardware and start FreeRTOS. */
void setup(void)
{
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    // Initialise serial communication.
    Serial1.begin(115200);
    SerialUSB.begin(115200);

    // Allow time for the USB Serial Monitor.
    unsigned long start = millis();

    while (!SerialUSB && (millis() - start < 5000UL))
    {
    }

    // Configure error reporting.
    vSetErrorSerial(&SerialUSB);

    SerialUSB.println(
        "Lab 2 - Question 3(b)"
    );

    SerialUSB.println(
        "Different Task Priorities"
    );

    SerialUSB.println(
        "Priority Inheritance: DISABLED"
    );

    SerialUSB.println(
        "Task 1: HIGH Priority = 3"
    );

    SerialUSB.println(
        "Task 2: MEDIUM Priority = 2"
    );

    SerialUSB.println(
        "Task 3: LOW Priority = 1"
    );

    SerialUSB.println(
        "Starting FreeRTOS Scheduler..."
    );

    // Create tasks and start the scheduler.
    if (!q2_start())
    {
        SerialUSB.println(
            "ERROR: Task creation or scheduler failed"
        );

        while (true)
        {
        }
    }
}

/* FreeRTOS manages task execution. */
void loop(void)
{
    // No additional application code required.
}
