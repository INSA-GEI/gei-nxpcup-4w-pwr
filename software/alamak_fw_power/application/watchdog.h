
#ifndef WATCHDOG_H
#define WATCHDOG_H

#include <stdint.h>
#include <stdbool.h>

/* Watchdog timeout */
#define WATCHDOG_TIMEOUT_MS 100U

/* Initialize the watchdog module */
void Watchdog_Init(void);

/* Enable or disable the watchdog */
void Watchdog_SetEnabled(bool enabled);

/* Refresh the watchdog after a valid motor command */
void Watchdog_Refresh(void);

/* Called every 1 ms from SysTick */
void Watchdog_Tick1ms(void);

/* Check whether a timeout has occurred */
bool Watchdog_Check(void);

/* Return the watchdog fault status */
bool Watchdog_IsFault(void);

#endif /* WATCHDOG_H */
