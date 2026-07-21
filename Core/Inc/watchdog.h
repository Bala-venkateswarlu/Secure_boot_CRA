/*
 * watchdog.h
 *
 *  Created on: 16 Jul 2026
 *      Author: bala.v
 */

#ifndef INC_WATCHDOG_H_
#define INC_WATCHDOG_H_

#include <stdint.h>

/* LSI is nominally ~32kHz but can vary roughly 17-47kHz across parts
 * and temperature per the datasheet - this timeout is therefore
 * approximate, not precise. Sized generously (5s) relative to how
 * long a full 384KB chunked decrypt+flash-write pass actually takes,
 * so normal operation never trips it, only a genuine hang does. */
#define WATCHDOG_TIMEOUT_MS   5000U

/* Arms the watchdog. Call this ONCE, right before starting anything
 * that should be hang-protected (e.g. at the top of
 * UpdateManager_CheckAndInstall(), before touching staging). */
void Watchdog_Init(void);

/* Kicks the watchdog, resetting its countdown. Call this periodically
 * during any long-running operation - inside chunked loops (once per
 * chunk is fine), and after each major phase completes. */
void Watchdog_Refresh(void);

#endif /* INC_WATCHDOG_H_ */
