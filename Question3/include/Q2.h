
#ifndef Q2_H
#define Q2_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Start the FreeRTOS application. */
int q2_start(void);

/* Arduino functions used by the C application. */
void board_led_write(int on);
uint32_t board_time_us(void);
void board_status_print(void);

/* Logging functions for Question 3(b). */
void board_log_event(const char *message);
void board_log_wait_ms(const char *label, uint32_t wait_ms);

#ifdef __cplusplus
}
#endif

#endif
