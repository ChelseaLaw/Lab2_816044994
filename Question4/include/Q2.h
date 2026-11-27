
#ifndef Q2_H
#define Q2_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Start the FreeRTOS application. */
int q2_start(void);

/* Arduino hardware interface functions. */
void board_led_write(int on);
uint32_t board_time_us(void);
void board_status_print(void);

/* Lab 2 Question 4: Assertion/Logging mechanism. */
void board_log_event(const char *message);

#ifdef __cplusplus
}
#endif

#endif
