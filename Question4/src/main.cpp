
/*
 * Lab 2 - Question 4
 * Mechanism: Assertion/Logging
 *
 * Arduino MKRZERO
 * FreeRTOS Task Blocking Analysis
 *
 * This program uses serial logging to monitor
 * task execution and blocking operations.
 *
 * A separate mutex protects the SerialUSB
 * output to prevent overlapping log messages.
 */

#include <Arduino.h>
#include <FreeRTOS_SAMD21.h>
#include "semphr.h"
#include "Q2.h"

// LED connected to digital pin 2
static const int LED_PIN = 2;

// Mutex used to protect serial logging
static SemaphoreHandle_t serialLogMutex = NULL;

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

/*
 * Log task events with timestamps.
 *
 * The logging mutex ensures that only one
 * task writes to SerialUSB at a time.
 */
extern "C" void board_log_event(const char *message)
{
    if (serialLogMutex != NULL)
    {
        if (xSemaphoreTake(
                serialLogMutex,
                portMAX_DELAY) == pdTRUE)
        {
            SerialUSB.print("[");
            SerialUSB.print(millis());
            SerialUSB.print(" ms] ");
            SerialUSB.println(message);

            xSemaphoreGive(serialLogMutex);
        }
    }
}

/* Print the status message for Task 3. */
extern "C" void board_status_print(void)
{
    // Hardware UART output
    Serial1.println("Task 3: system running");

    // Protected USB Serial Monitor output
    board_log_event("Task 3: system running");
}

/* Initialise hardware and start FreeRTOS. */
void setup(void)
{
    // Configure LED
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    // Initialise serial communication
    Serial1.begin(115200);
    SerialUSB.begin(115200);

    // Allow time for USB Serial Monitor
    unsigned long start = millis();

    while (!SerialUSB &&
           (millis() - start < 5000UL))
    {
    }

    // Configure FreeRTOS error reporting
    vSetErrorSerial(&SerialUSB);

    SerialUSB.println();
    SerialUSB.println(
        "================================"
    );
    SerialUSB.println(
        "LAB 2 - QUESTION 4"
    );
    SerialUSB.println(
        "Mechanism: Assertion/Logging"
    );
    SerialUSB.println(
        "Arduino MKRZERO - FreeRTOS"
    );
    SerialUSB.println(
        "================================"
    );

    SerialUSB.println(
        "Monitoring task blocking operations..."
    );

    /*
     * Create a separate mutex to protect
     * serial logging from concurrent access.
     */
    serialLogMutex = xSemaphoreCreateMutex();

    if (serialLogMutex == NULL)
    {
        SerialUSB.println(
            "ERROR: Logging mutex creation failed"
        );

        while (true)
        {
        }
    }

    SerialUSB.println(
        "Logging mutex created successfully."
    );

    SerialUSB.println(
        "Starting FreeRTOS Scheduler..."
    );

    /*
     * Create the three tasks and start
     * the FreeRTOS scheduler.
     */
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
