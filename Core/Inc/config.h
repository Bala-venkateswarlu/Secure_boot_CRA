///*
// * config.h
// *
// *  Created on: 29 Jun 2026
// *      Author: bala.v
// *
// * Dual-slot (A/B) secure firmware update layout on the 2MB F429ZI.
// * See the memory-map diagram in the accompanying documentation for the
// * full picture; addresses below are the source of truth.
// */
//
//#ifndef INC_CONFIG_H_
//#define INC_CONFIG_H_
//
//#define FLASH_BASE_ADDR        0x08000000U
//
///* --- Bootloader: sectors 0-4 --- */
//#define BOOT_START_ADDR        0x08000000U
//#define BOOT_SIZE              (128U*1024U)
//
///* --- Common sizing shared by both app slots and staging --- */
//#define APP_SLOT_SIZE           (384U*1024U)
//#define TRAILER_SIZE             512U
//#define SLOT_METADATA_OFFSET    (APP_SLOT_SIZE - TRAILER_SIZE)
//
///* --- Slot A: sectors 5,6,7 (128KB each) --- */
//#define SLOT_A_START_ADDR       0x08020000U
//#define SLOT_A_METADATA_ADDR    (SLOT_A_START_ADDR + SLOT_METADATA_OFFSET)
//
///* --- Boot state: sector 8. Only a few dozen bytes are ever "in use"
// * at once, but flash erase granularity is per-sector, so this whole
// * 128KB sector is reserved for the persistent append-log. --- */
//#define BOOT_STATE_ADDR          0x08080000U
//#define BOOT_STATE_SECTOR        FLASH_SECTOR_8
//#define BOOT_STATE_REGION_SIZE   (128U*1024U)
//#define BOOT_STATE_RECORD_SIZE   32U
//
///* --- Slot B: sectors 17,18,19 (128KB each, Bank 2) --- */
//#define SLOT_B_START_ADDR       0x08120000U
//#define SLOT_B_METADATA_ADDR    (SLOT_B_START_ADDR + SLOT_METADATA_OFFSET)
//
///* --- Staging: sectors 20,21,22. Where app_signed.bin is flashed via
// * ST-Link (or, in future, received over the network). Neither app
// * slot's flash write ever needs to erase this region, so an update
// * that's only partially received/verified can safely be retried from
// * scratch on the next boot without losing anything. --- */
//#define STAGING_START_ADDR      0x08180000U
//#define STAGING_METADATA_ADDR   (STAGING_START_ADDR + SLOT_METADATA_OFFSET)
//
///* How many un-confirmed boot attempts a PENDING/TESTING image gets
// * before the bootloader gives up and rolls back automatically. */
//#define MAX_BOOT_ATTEMPTS        2U
//
//#endif /* INC_CONFIG_H_ */















/*
 * config.h
 *
 *  Created on: 29 Jun 2026
 *      Author: bala.v
 *
 * Dual-slot (A/B) secure firmware update layout on the 2MB F429ZI.
 * See the memory-map diagram in the accompanying documentation for the
 * full picture; addresses below are the source of truth.
 */

#ifndef INC_CONFIG_H_
#define INC_CONFIG_H_

#define FLASH_BASE_ADDR        0x08000000U

/* --- Bootloader: sectors 0-4 --- */
#define BOOT_START_ADDR        0x08000000U
#define BOOT_SIZE              (128U*1024U)

/* --- Common sizing shared by both app slots and staging --- */
#define APP_SLOT_SIZE           (384U*1024U)
#define TRAILER_SIZE             512U
#define SLOT_METADATA_OFFSET    (APP_SLOT_SIZE - TRAILER_SIZE)

/* --- Slot A: sectors 5,6,7 (128KB each) --- */
#define SLOT_A_START_ADDR       0x08020000U
#define SLOT_A_METADATA_ADDR    (SLOT_A_START_ADDR + SLOT_METADATA_OFFSET)

/* --- Boot state: sector 8. Only a few dozen bytes are ever "in use"
 * at once, but flash erase granularity is per-sector, so this whole
 * 128KB sector is reserved for the persistent append-log. --- */
#define BOOT_STATE_ADDR          0x08080000U
#define BOOT_STATE_SECTOR        FLASH_SECTOR_8
#define BOOT_STATE_REGION_SIZE   (128U*1024U)
#define BOOT_STATE_RECORD_SIZE   32U

/* --- Slot B: sectors 17,18,19 (128KB each, Bank 2) --- */
#define SLOT_B_START_ADDR       0x08120000U
#define SLOT_B_METADATA_ADDR    (SLOT_B_START_ADDR + SLOT_METADATA_OFFSET)

/* --- Staging: sectors 20,21,22. Where app_signed.bin is flashed via
 * ST-Link (or, in future, received over the network). Neither app
 * slot's flash write ever needs to erase this region, so an update
 * that's only partially received/verified can safely be retried from
 * scratch on the next boot without losing anything. --- */
#define STAGING_START_ADDR      0x08180000U
#define STAGING_METADATA_ADDR   (STAGING_START_ADDR + SLOT_METADATA_OFFSET)

/* How many un-confirmed boot attempts a PENDING/TESTING image gets
 * before the bootloader gives up and rolls back automatically. */
#define MAX_BOOT_ATTEMPTS        2U

/* How many times the bootloader will retry INSTALLING the same staged
 * version before giving up on it entirely (invalidating staging) and
 * falling back to booting whatever is already CONFIRMED. Without this
 * limit, a persistent problem (not a one-off power blip - a genuinely
 * bad connection, damaged wiring, a corrupt staged image) would cause
 * the bootloader to retry the install forever, on every single boot,
 * and never reach a working application at all - even though the
 * previous CONFIRMED image sits right there, untouched, the whole
 * time. This is a DIFFERENT counter from MAX_BOOT_ATTEMPTS above:
 * that one is about testing an image that already finished installing;
 * this one is about giving up on an install that never manages to
 * finish at all. */
#define MAX_INSTALL_ATTEMPTS     1U

#endif /* INC_CONFIG_H_ */
