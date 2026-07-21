/*
 * update_manager.h
 *
 *  Created on: 10 Jul 2026
 *      Author: bala.v
 */

#ifndef INC_UPDATE_MANAGER_H_
#define INC_UPDATE_MANAGER_H_


#include <stdbool.h>
#include "boot_state.h"

/* Looks at STAGING_METADATA_ADDR for a new update. Does nothing (and
 * returns false) if staging is empty/invalid, or if its version is
 * not strictly newer than the currently CONFIRMED slot's version
 * (anti-rollback).
 *
 * If a genuinely new update is found: verifies it (SHA + ECDSA, against
 * the still-encrypted staging copy - nothing written to either app
 * slot yet), then installs it into whichever slot is NOT currently
 * active, read-back-verifies the installed copy, and marks that slot
 * PENDING with *state updated to point at it. The currently-active
 * slot is never erased or written by this function - if verification
 * fails at any point, it remains fully intact.
 *
 * Call once per boot, before acting on *state's activeSlot. */
bool UpdateManager_CheckAndInstall(BootState *state);


#endif /* INC_UPDATE_MANAGER_H_ */
