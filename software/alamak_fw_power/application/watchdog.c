
#include "watchdog.h"

/* Internal watchdog state */
static volatile uint32_t g_msTicks = 0;
static volatile uint32_t g_lastRefresh = 0;

static volatile bool g_enabled = false;
static volatile bool g_started = false;
static volatile bool g_fault = false;


/**
 * @brief Initialize the watchdog module.
 */
void Watchdog_Init(void)
{
    g_msTicks = 0;
    g_lastRefresh = 0;

    g_enabled = false;
    g_started = false;
    g_fault = false;
}


/**
 * @brief Enable or disable the watchdog.
 *
 * Disabling the watchdog clears a previous fault.
 * Re-enabling starts a new monitoring session.
 */
void Watchdog_SetEnabled(bool enabled)
{
    if (!enabled)
    {
        g_enabled = false;
        g_started = false;
        g_fault = false;
    }
    else if (!g_enabled)
    {
        g_enabled = true;
        g_started = false;
        g_fault = false;
    }
}


/**
 * @brief Refresh the watchdog after receiving a motor command.
 */
void Watchdog_Refresh(void)
{
    if (g_enabled)
    {
        g_lastRefresh = g_msTicks;
        g_started = true;
        g_fault = false; // Reprise automatique sur nouvelle commande
    }
}


/**
 * @brief Update the internal millisecond counter.
 *
 * This function must be called every 1 ms from SysTick_Handler.
 */
void Watchdog_Tick1ms(void)
{
    g_msTicks++;
}


/**
 * @brief Check whether the watchdog timeout has expired.
 *
 * @return true if a timeout has occurred, false otherwise.
 */
bool Watchdog_Check(void)
{
    if (g_enabled && g_started && !g_fault)
    {
        if ((uint32_t)(g_msTicks - g_lastRefresh) >= WATCHDOG_TIMEOUT_MS)
        {
            g_fault = true;
        }
    }

    return g_fault;
}


/**
 * @brief Return the watchdog fault status.
 */
bool Watchdog_IsFault(void)
{
    return g_fault;
}

