/*
 * watchdog.c
 *
 *  Created on: 16 Jul 2026
 *      Author: bala.v
 */


/*
 * watchdog.c
 *
 *  Created on: 13 Jul 2026
 *      Author: bala.v
 */

#include "watchdog.h"
#include "stm32f4xx.h"

/* IWDG always runs off the internal ~32kHz LSI, independent of the
 * main clock tree - no RCC/clock setup needed here.
 *
 * Prescaler /256 (PR = 6) gives a tick period of 256/32000 Hz = 8ms.
 * Reload value for ~5000ms: (5000ms / 8ms) - 1 = 624.
 * (LSI is only nominal, +/-~30% across parts/temperature per the
 * datasheet - this is intentionally sized with headroom, see the
 * comment in watchdog.h.) */
#define IWDG_PRESCALER_CODE   6U
#define IWDG_RELOAD_VALUE     624U

#define IWDG_KR_UNLOCK        0x5555U
#define IWDG_KR_START         0xCCCCU
#define IWDG_KR_REFRESH       0xAAAAU

#define IWDG_SR_PVU           (1U << 0)
#define IWDG_SR_RVU           (1U << 1)

void Watchdog_Init(void)
{
    /* Unlock PR/RLR for writing */
    IWDG->KR = IWDG_KR_UNLOCK;

    IWDG->PR  = IWDG_PRESCALER_CODE;
    IWDG->RLR = IWDG_RELOAD_VALUE;

    /* Wait for the prescaler/reload writes to actually take effect.
     * Bounded wait (not a bare while(1)) so a register fault here
     * can't itself hang the bootloader before the watchdog even
     * starts protecting anything. */
    for (volatile uint32_t i = 0; i < 100000U; i++)
    {
        if ((IWDG->SR & (IWDG_SR_PVU | IWDG_SR_RVU)) == 0U)
        {
            break;
        }
    }

    /* Reload the counter to its starting value, then start the
     * watchdog. Once started, it cannot be stopped or disabled by
     * software - only a reset (or letting it expire) ends it. */
    IWDG->KR = IWDG_KR_REFRESH;
    IWDG->KR = IWDG_KR_START;
}

void Watchdog_Refresh(void)
{
    IWDG->KR = IWDG_KR_REFRESH;
}
