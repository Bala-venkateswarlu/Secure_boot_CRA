/*
 * firmware_confirm.c
 *
 *  Created on: 9 Jul 2026
 *      Author: bala.v
 *
 * Application-side counterpart to the bootloader's state machine.
 * Requires: boot_state.h/.c, image_state.h, and flash.h/.c (or
 * equivalents) linked into THIS project - see the note in
 * firmware_confirm.h.
 */

#include "firmware_confirm.h"
#include "boot_state.h"

#include <stdio.h>

void Firmware_Confirm(void)
{
    BootState state;

    if (!BootState_Load(&state))
    {
        printf("Firmware_Confirm: no boot state found - nothing to confirm\r\n");
        return;
    }

    if (state.imageState[state.activeSlot] == IMAGE_CONFIRMED)
    {
        return; /* already confirmed - nothing to do */
    }

    state.imageState[state.activeSlot] = IMAGE_CONFIRMED;
    state.bootCount = 0;

    if (BootState_Save(&state))
    {
        printf("Firmware confirmed (slot %c)\r\n",
               state.activeSlot == SLOT_A ? 'A' : 'B');
    }
    else
    {
        printf("Firmware_Confirm: failed to save boot state\r\n");
    }
}
