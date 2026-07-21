/*
 * firmware_confirm.h
 *
 *  Created on: 9 Jul 2026
 *      Author: bala.v
 *
 * Drop this file, firmware_confirm.c, boot_state.h/.c, image_state.h,
 * and the relevant SLOT_BOOT_STATE_* defines from config.h into the
 * APPLICATION project (App1 / App2) - it needs its own copy, since it
 * is a separate build from the bootloader.
 *
 */

#ifndef INC_FIRMWARE_CONFIRM_H_
#define INC_FIRMWARE_CONFIRM_H_

/* Call this once the application has convinced itself it's healthy -
 * whatever "healthy" means for this product (sensors initialized,
 * network reachable, a self-test passed, etc). Marks the currently
 * running slot CONFIRMED and resets the boot attempt counter.
 *
 * If this is never called, the bootloader will automatically roll
 * back to the previous working firmware after MAX_BOOT_ATTEMPTS
 * unconfirmed boots - so a newly-installed update that crashes,
 * hangs, or never reaches this call gets reverted on its own. */
void Firmware_Confirm(void);

#endif /* INC_FIRMWARE_CONFIRM_H_ */
