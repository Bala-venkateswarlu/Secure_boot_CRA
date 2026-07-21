///*
// * boot.c
// *
// *  Created on: 30 Jun 2026
// *      Author: bala.v
// */
//
//#include "stdbool.h"
//#include <string.h>
//#include <stdio.h>
//
//#include "public_key.h"
//#include "config.h"
//#include "flash.h"
//#include "boot_state.h"
//#include "update_manager.h"
//
///* Bump this any time boot.c, boot_state.c, or update_manager.c change.
// * Printed first thing on every boot specifically so "is my fix actually
// * on the chip" is something you can read off the log instead of having
// * to infer it from symptoms. */
//#define BOOTLOADER_BUILD_ID  "2026-07-13-rev4-auto-confirm-fallback"
//
//static const char *ImageState_Name(ImageState s)
//{
//    switch (s)
//    {
//        case IMAGE_EMPTY:       return "EMPTY";
//        case IMAGE_DOWNLOADING: return "DOWNLOADING";
//        case IMAGE_PENDING:     return "PENDING";
//        case IMAGE_TESTING:     return "TESTING";
//        case IMAGE_CONFIRMED:   return "CONFIRMED";
//        case IMAGE_INVALID:     return "INVALID";
//        default:                return "UNKNOWN";
//    }
//}
//
//static char SlotChar(uint8_t slot)
//{
//    return (slot == SLOT_A) ? 'A' : 'B';
//}
//
///* Switches activeSlot to the other slot, IF that other slot is
// * CONFIRMED. This is the automatic-rollback path: it never erases or
// * modifies either slot's firmware - it only changes which one the
// * bootloader is about to jump into. */
//static bool RollbackToOtherSlot(BootState *state)
//{
//    uint8_t other = (state->activeSlot == SLOT_A) ? SLOT_B : SLOT_A;
//
//    if (state->imageState[other] != IMAGE_CONFIRMED)
//    {
//        printf("Rollback target (slot %c) is not CONFIRMED - no safe image available\r\n",
//               SlotChar(other));
//        return false;
//    }
//
//    printf("Rolling back: slot %c -> slot %c\r\n",
//           SlotChar(state->activeSlot), SlotChar(other));
//
//    state->activeSlot = other;
//    state->bootCount = 0;
//    BootState_Save(state);
//    return true;
//}
//
///* Returns true and fills *jumpAddr with the address to boot on
// * success. Returns false if there is no bootable firmware at all
// * (should only happen on a device that has never had a valid image
// * installed in either slot). */
//bool Bootloader_Main(uint32_t *jumpAddr)
//{
//    printf("\r\n");
//    printf("Secure Bootloader (dual-slot A/B) build %s\r\n", BOOTLOADER_BUILD_ID);
//
//    BootState state;
//
//    if (!BootState_Load(&state))
//    {
//        printf("No boot state found - initializing (both slots EMPTY)\r\n");
//        BootState_Init(&state);
//        BootState_Save(&state);
//    }
//
//    printf("Active slot: %c | A=%s B=%s | bootCount=%u\r\n",
//           SlotChar(state.activeSlot),
//           ImageState_Name((ImageState)state.imageState[SLOT_A]),
//           ImageState_Name((ImageState)state.imageState[SLOT_B]),
//           state.bootCount);
//
//    /* Check staging for a new update every boot. If one is installed,
//     * *state is updated (new slot active + PENDING) and saved inside
//     * this call - reload to pick that up cleanly below. */
//    if (UpdateManager_CheckAndInstall(&state))
//    {
//        BootState_Load(&state);
//    }
//
//    ImageState current = (ImageState)state.imageState[state.activeSlot];
//
//    switch (current)
//    {
//        case IMAGE_PENDING:
//            printf("Slot %c is PENDING - attempting first boot\r\n",
//                   SlotChar(state.activeSlot));
//            state.imageState[state.activeSlot] = IMAGE_TESTING;
//            state.bootCount = 1;
//            BootState_Save(&state);
//            break;
//
//        case IMAGE_TESTING:
//            state.bootCount++;
//            printf("Slot %c still TESTING - attempt %u of %u\r\n",
//                   SlotChar(state.activeSlot), state.bootCount, MAX_BOOT_ATTEMPTS);
//
//            if (state.bootCount >= MAX_BOOT_ATTEMPTS)
//            {
//                /* Weaker, bootloader-only fallback for apps that don't
//                 * call Firmware_Confirm(): it never crash-looped, made
//                 * it back here MAX_BOOT_ATTEMPTS times clean - treat
//                 * that as "doesn't immediately crash", NOT as "actually
//                 * functions correctly". An app that boots fine but has
//                 * a silent logic bug would still pass this. Prefer a
//                 * real Firmware_Confirm() call in the application
//                 * wherever that's an option; this exists for when it
//                 * isn't, yet. */
//                printf("Reached %u clean boots without Firmware_Confirm() - "
//                       "auto-confirming (crash-loop check only, not a "
//                       "functional health check)\r\n", MAX_BOOT_ATTEMPTS);
//                state.imageState[state.activeSlot] = IMAGE_CONFIRMED;
//                state.bootCount = 0;
//            }
//
//            BootState_Save(&state);
//            break;
//
//        case IMAGE_CONFIRMED:
//            if (state.bootCount != 0)
//            {
//                state.bootCount = 0;
//                BootState_Save(&state);
//            }
//            break;
//
//        case IMAGE_EMPTY:
//        case IMAGE_DOWNLOADING:
//        case IMAGE_INVALID:
//        default:
//            printf("Active slot is not bootable (%s)\r\n", ImageState_Name(current));
//            if (!RollbackToOtherSlot(&state))
//            {
//                printf("FATAL: no valid firmware available\r\n");
//                return false;
//            }
//            break;
//    }
//
//    *jumpAddr = Slot_GetStartAddr(state.activeSlot);
//
//    printf("Booting slot %c at 0x%08lX\r\n",
//           SlotChar(state.activeSlot), (unsigned long)*jumpAddr);
//
//    return true;
//}


/*
 * boot.c
 *
 *  Created on: 30 Jun 2026
 *      Author: bala.v
 */

#include "stdbool.h"
#include <string.h>
#include <stdio.h>

#include "public_key.h"
#include "config.h"
#include "flash.h"
#include "boot_state.h"
#include "update_manager.h"

/* Bump this any time boot.c, boot_state.c, or update_manager.c change.
 * Printed first thing on every boot specifically so "is my fix actually
 * on the chip" is something you can read off the log instead of having
 * to infer it from symptoms. */
#define BOOTLOADER_BUILD_ID  "2026-07-13-rev4-auto-confirm-fallback"

static const char *ImageState_Name(ImageState s)
{
    switch (s)
    {
        case IMAGE_EMPTY:       return "EMPTY";
        case IMAGE_DOWNLOADING: return "DOWNLOADING";
        case IMAGE_PENDING:     return "PENDING";
        case IMAGE_TESTING:     return "TESTING";
        case IMAGE_CONFIRMED:   return "CONFIRMED";
        case IMAGE_INVALID:     return "INVALID";
        default:                return "UNKNOWN";
    }
}

static char SlotChar(uint8_t slot)
{
    return (slot == SLOT_A) ? 'A' : 'B';
}

/* Switches activeSlot to the other slot, IF that other slot is
 * CONFIRMED. This is the automatic-rollback path: it never erases or
 * modifies either slot's firmware - it only changes which one the
 * bootloader is about to jump into. */
static bool RollbackToOtherSlot(BootState *state)
{
    uint8_t other = (state->activeSlot == SLOT_A) ? SLOT_B : SLOT_A;

    if (state->imageState[other] != IMAGE_CONFIRMED)
    {
        printf("Rollback target (slot %c) is not CONFIRMED - no safe image available\r\n",
               SlotChar(other));
        return false;
    }

    printf("Rolling back: slot %c -> slot %c\r\n",
           SlotChar(state->activeSlot), SlotChar(other));

    state->activeSlot = other;
    state->bootCount = 0;
    BootState_Save(state);
    return true;
}

/* Returns true and fills *jumpAddr with the address to boot on
 * success. Returns false if there is no bootable firmware at all
 * (should only happen on a device that has never had a valid image
 * installed in either slot). */
bool Bootloader_Main(uint32_t *jumpAddr)
{
    printf("\r\n");
    printf("Secure Bootloader (dual-slot A/B) build %s\r\n", BOOTLOADER_BUILD_ID);

    BootState state;

    if (!BootState_Load(&state))
    {
        printf("No boot state found - initializing (both slots EMPTY)\r\n");
        BootState_Init(&state);
        BootState_Save(&state);
    }

    printf("Active slot: %c | A=%s B=%s | bootCount=%u\r\n",
           SlotChar(state.activeSlot),
           ImageState_Name((ImageState)state.imageState[SLOT_A]),
           ImageState_Name((ImageState)state.imageState[SLOT_B]),
           state.bootCount);

    /* Check staging for a new update every boot. If one is installed,
     * *state is updated (new slot active + PENDING) and saved inside
     * this call - reload to pick that up cleanly below. */
    if (UpdateManager_CheckAndInstall(&state))
    {
        BootState_Load(&state);
    }

    ImageState current = (ImageState)state.imageState[state.activeSlot];

    switch (current)
    {
        case IMAGE_PENDING:
            printf("Slot %c is PENDING - attempting first boot\r\n",
                   SlotChar(state.activeSlot));
            state.imageState[state.activeSlot] = IMAGE_TESTING;
            state.bootCount = 1;
            BootState_Save(&state);
            break;

        case IMAGE_TESTING:
            state.bootCount++;
            printf("Slot %c still TESTING - attempt %u of %u\r\n",
                   SlotChar(state.activeSlot), state.bootCount, MAX_BOOT_ATTEMPTS);

            if (state.bootCount >= MAX_BOOT_ATTEMPTS)
            {
                /* Weaker, bootloader-only fallback for apps that don't
                 * call Firmware_Confirm(): it never crash-looped, made
                 * it back here MAX_BOOT_ATTEMPTS times clean - treat
                 * that as "doesn't immediately crash", NOT as "actually
                 * functions correctly". An app that boots fine but has
                 * a silent logic bug would still pass this. Prefer a
                 * real Firmware_Confirm() call in the application
                 * wherever that's an option; this exists for when it
                 * isn't, yet. */
                printf("Reached %u clean boots without Firmware_Confirm() - "
                       "auto-confirming (crash-loop check only, not a "
                       "functional health check)\r\n", MAX_BOOT_ATTEMPTS);
                state.imageState[state.activeSlot] = IMAGE_CONFIRMED;
                state.bootCount = 0;
            }

            BootState_Save(&state);
            break;

        case IMAGE_CONFIRMED:
            if (state.bootCount != 0)
            {
                state.bootCount = 0;
                BootState_Save(&state);
            }
            break;

        case IMAGE_EMPTY:
        case IMAGE_DOWNLOADING:
        case IMAGE_INVALID:
        default:
            printf("Active slot is not bootable (%s)\r\n", ImageState_Name(current));
            if (!RollbackToOtherSlot(&state))
            {
                printf("FATAL: no valid firmware available\r\n");
                return false;
            }
            break;
    }

    *jumpAddr = Slot_GetStartAddr(state.activeSlot);

    printf("Booting slot %c at 0x%08lX\r\n",
           SlotChar(state.activeSlot), (unsigned long)*jumpAddr);

    return true;
}
