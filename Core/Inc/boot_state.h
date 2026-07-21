///*
// * boot_state.h
// *
// *  Created on: 9 Jul 2026
// *      Author: bala.v
// *
// * Persistent record of which slot is active, each slot's ImageState,
// * and the boot attempt counter. Survives reset AND power loss.
// *
// * Stored as an append-only log within one flash sector rather than a
// * single fixed record: flash can only be written (bits cleared) after
// * an erase, and a single record updated in place would need a full
// * sector erase on every save - the exact window where a power loss
// * would corrupt the ONE copy of the state that exists. Appending a
// * new record on every save means a torn write only invalidates that
// * one new record (caught by its CRC); the previous valid record is
// * untouched and still readable.
// */
//
//#ifndef INC_BOOT_STATE_H_
//#define INC_BOOT_STATE_H_
//
//#include <stdint.h>
//#include <stdbool.h>
//#include "image_state.h"
//
//#define SLOT_A   0U
//#define SLOT_B   1U
//
//#define BOOT_STATE_MAGIC   0xB007B007U
//
//typedef struct __attribute__((packed))
//{
//    uint32_t magic;
//    uint32_t seq;            /* informational only - see boot_state.c */
//    uint8_t  activeSlot;      /* SLOT_A or SLOT_B */
//    uint8_t  imageState[2];   /* indexed by SLOT_A / SLOT_B */
//    uint8_t  _reserved0;
//    uint16_t bootCount;
//    uint16_t _reserved1;
//    uint8_t  _padding[12];
//    uint32_t crc;             /* CRC32 over every field above */
//} BootState;                  /* must total BOOT_STATE_RECORD_SIZE bytes */
//
///* Loads the most recent valid record from the log. Returns false if
// * the sector is blank (first-ever boot) or contains no valid record
// * at all - caller should then use BootState_Init(). */
//bool BootState_Load(BootState *out);
//
///* Appends a new record to the log (or reclaims the sector and starts
// * a fresh log if it's full). Always call this after mutating a
// * BootState you got from BootState_Load() or BootState_Init(). */
//bool BootState_Save(BootState *state);
//
///* Fills in sane defaults for a brand-new device: Slot A trusted as
// * the factory image, Slot B empty, nothing pending. */
//void BootState_Init(BootState *state);
//
//uint32_t Slot_GetStartAddr(uint8_t slot);
//uint32_t Slot_GetMetadataAddr(uint8_t slot);
//
//#endif /* INC_BOOT_STATE_H_ */
//















/*
 * boot_state.h
 *
 *  Created on: 9 Jul 2026
 *      Author: bala.v
 *
 * Persistent record of which slot is active, each slot's ImageState,
 * and the boot attempt counter. Survives reset AND power loss.
 *
 * Stored as an append-only log within one flash sector rather than a
 * single fixed record: flash can only be written (bits cleared) after
 * an erase, and a single record updated in place would need a full
 * sector erase on every save - the exact window where a power loss
 * would corrupt the ONE copy of the state that exists. Appending a
 * new record on every save means a torn write only invalidates that
 * one new record (caught by its CRC); the previous valid record is
 * untouched and still readable.
 */

#ifndef INC_BOOT_STATE_H_
#define INC_BOOT_STATE_H_

#include <stdint.h>
#include <stdbool.h>
#include "image_state.h"

#define SLOT_A   0U
#define SLOT_B   1U

#define BOOT_STATE_MAGIC   0xB007B007U

typedef struct __attribute__((packed))
{
    uint32_t magic;
    uint32_t seq;            /* informational only - see boot_state.c */
    uint8_t  activeSlot;      /* SLOT_A or SLOT_B */
    uint8_t  imageState[2];   /* indexed by SLOT_A / SLOT_B */
    uint8_t  _reserved0;
    uint16_t bootCount;
    uint16_t installAttempts; /* consecutive failed/interrupted install
                                * attempts for pendingVersion below -
                                * see MAX_INSTALL_ATTEMPTS in config.h */
    uint32_t pendingVersion;  /* version currently being attempted from
                                * staging - lets installAttempts reset
                                * to 0 when a genuinely NEW update
                                * appears, rather than inheriting an old
                                * count that belongs to a different image */
    uint8_t  _padding[8];
    uint32_t crc;             /* CRC32 over every field above */
} BootState;                  /* must total BOOT_STATE_RECORD_SIZE bytes */

/* Loads the most recent valid record from the log. Returns false if
 * the sector is blank (first-ever boot) or contains no valid record
 * at all - caller should then use BootState_Init(). */
bool BootState_Load(BootState *out);

/* Appends a new record to the log (or reclaims the sector and starts
 * a fresh log if it's full). Always call this after mutating a
 * BootState you got from BootState_Load() or BootState_Init(). */
bool BootState_Save(BootState *state);

/* Fills in sane defaults for a brand-new device: Slot A trusted as
 * the factory image, Slot B empty, nothing pending. */
void BootState_Init(BootState *state);

uint32_t Slot_GetStartAddr(uint8_t slot);
uint32_t Slot_GetMetadataAddr(uint8_t slot);

#endif /* INC_BOOT_STATE_H_ */
