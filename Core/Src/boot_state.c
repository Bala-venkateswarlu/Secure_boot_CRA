///*
// * boot_state.c
// *
// *  Created on: 9 Jul 2026
// *      Author: bala.v
// */
//
//#include "boot_state.h"
//#include "config.h"
//#include "flash.h"
//#include "stm32f4xx_hal.h"
//
//#include <string.h>
//#include <stdio.h>
//
//extern CRC_HandleTypeDef hcrc;
//
//static uint32_t ComputeCRC(const BootState *s)
//{
//    /* CRC over every field except crc itself. sizeof(BootState) is
//     * guaranteed a multiple of 4 (packed struct, fields sized to add
//     * up cleanly) so this word count is exact. */
//    return HAL_CRC_Calculate(&hcrc, (uint32_t *)s,
//                             (sizeof(BootState) - sizeof(uint32_t)) / 4);
//}
//
//uint32_t Slot_GetStartAddr(uint8_t slot)
//{
//    return (slot == SLOT_A) ? SLOT_A_START_ADDR : SLOT_B_START_ADDR;
//}
//
//uint32_t Slot_GetMetadataAddr(uint8_t slot)
//{
//    return (slot == SLOT_A) ? SLOT_A_METADATA_ADDR : SLOT_B_METADATA_ADDR;
//}
//
//void BootState_Init(BootState *state)
//{
//    memset(state, 0, sizeof(BootState));
//    state->magic = BOOT_STATE_MAGIC;
//    state->seq = 0;
//    state->activeSlot = SLOT_A;
//    /* Neither slot is trusted by default - a brand-new device has had
//     * NOTHING verified yet. Marking a slot CONFIRMED here without ever
//     * having actually checked its contents would let the bootloader
//     * jump into whatever happens to be sitting in flash, verified or
//     * not. The first real firmware still has to come in through
//     * UpdateManager_CheckAndInstall() like every update after it. */
//    state->imageState[SLOT_A] = IMAGE_EMPTY;
//    state->imageState[SLOT_B] = IMAGE_EMPTY;
//    state->bootCount = 0;
//}
//
//bool BootState_Load(BootState *out)
//{
//    BootState record;
//    bool found = false;
//    uint32_t offset = 0;
//
//    /* Scan the whole log in address order. Records are appended in
//     * time order, so the LAST valid one we see, scanning low to high,
//     * is definitionally the most recent - no sequence-number
//     * comparison needed for correctness (seq is kept only for
//     * human-readable debug logging). */
//    while (offset + sizeof(BootState) <= BOOT_STATE_REGION_SIZE)
//    {
//        Flash_ReadBuffer(BOOT_STATE_ADDR + offset, (uint8_t *)&record, sizeof(BootState));
//
//        if (record.magic == BOOT_STATE_MAGIC && ComputeCRC(&record) == record.crc)
//        {
//            *out = record;
//            found = true;
//        }
//
//        offset += BOOT_STATE_RECORD_SIZE;
//    }
//
//    return found;
//}
//
//static bool IsErased(const uint8_t *bytes, uint32_t len)
//{
//    for (uint32_t i = 0; i < len; i++)
//    {
//        if (bytes[i] != 0xFF)
//        {
//            return false;
//        }
//    }
//    return true;
//}
//
//bool BootState_Save(BootState *state)
//{
//    state->magic = BOOT_STATE_MAGIC;
//    state->seq += 1;
//
//    BootState probe;
//    uint32_t offset = 0;
//
//    while (offset + sizeof(BootState) <= BOOT_STATE_REGION_SIZE)
//    {
//        Flash_ReadBuffer(BOOT_STATE_ADDR + offset, (uint8_t *)&probe, sizeof(BootState));
//
//        if (IsErased((uint8_t *)&probe, sizeof(BootState)))
//        {
//            state->crc = ComputeCRC(state);
//            return Flash_WriteBuffer(BOOT_STATE_ADDR + offset,
//                                     (uint8_t *)state, sizeof(BootState)) == HAL_OK;
//        }
//
//        offset += BOOT_STATE_RECORD_SIZE;
//    }
//
//    /* Log is full (thousands of boots) - reclaim the sector and start
//     * a fresh log with this record as the first entry. */
//    printf("Boot state log full - reclaiming sector\r\n");
//
//    if (Flash_EraseSector(BOOT_STATE_SECTOR) != HAL_OK)
//    {
//        return false;
//    }
//
//    state->crc = ComputeCRC(state);
//    return Flash_WriteBuffer(BOOT_STATE_ADDR, (uint8_t *)state, sizeof(BootState)) == HAL_OK;
//}











/*
 * boot_state.c
 *
 *  Created on: 9 Jul 2026
 *      Author: bala.v
 */

#include "boot_state.h"
#include "config.h"
#include "flash.h"
#include "stm32f4xx_hal.h"

#include <string.h>
#include <stdio.h>

extern CRC_HandleTypeDef hcrc;

static uint32_t ComputeCRC(const BootState *s)
{
    /* CRC over every field except crc itself. sizeof(BootState) is
     * guaranteed a multiple of 4 (packed struct, fields sized to add
     * up cleanly) so this word count is exact. */
    return HAL_CRC_Calculate(&hcrc, (uint32_t *)s,
                             (sizeof(BootState) - sizeof(uint32_t)) / 4);
}

uint32_t Slot_GetStartAddr(uint8_t slot)
{
    return (slot == SLOT_A) ? SLOT_A_START_ADDR : SLOT_B_START_ADDR;
}

uint32_t Slot_GetMetadataAddr(uint8_t slot)
{
    return (slot == SLOT_A) ? SLOT_A_METADATA_ADDR : SLOT_B_METADATA_ADDR;
}

void BootState_Init(BootState *state)
{
    memset(state, 0, sizeof(BootState));
    state->magic = BOOT_STATE_MAGIC;
    state->seq = 0;
    state->activeSlot = SLOT_A;
    /* Neither slot is trusted by default - a brand-new device has had
     * NOTHING verified yet. Marking a slot CONFIRMED here without ever
     * having actually checked its contents would let the bootloader
     * jump into whatever happens to be sitting in flash, verified or
     * not. The first real firmware still has to come in through
     * UpdateManager_CheckAndInstall() like every update after it. */
    state->imageState[SLOT_A] = IMAGE_EMPTY;
    state->imageState[SLOT_B] = IMAGE_EMPTY;
    state->bootCount = 0;
    state->installAttempts = 0;
    state->pendingVersion = 0;
}

bool BootState_Load(BootState *out)
{
    BootState record;
    bool found = false;
    uint32_t offset = 0;

    /* Scan the whole log in address order. Records are appended in
     * time order, so the LAST valid one we see, scanning low to high,
     * is definitionally the most recent - no sequence-number
     * comparison needed for correctness (seq is kept only for
     * human-readable debug logging). */
    while (offset + sizeof(BootState) <= BOOT_STATE_REGION_SIZE)
    {
        Flash_ReadBuffer(BOOT_STATE_ADDR + offset, (uint8_t *)&record, sizeof(BootState));

        if (record.magic == BOOT_STATE_MAGIC && ComputeCRC(&record) == record.crc)
        {
            *out = record;
            found = true;
        }

        offset += BOOT_STATE_RECORD_SIZE;
    }

    return found;
}

static bool IsErased(const uint8_t *bytes, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++)
    {
        if (bytes[i] != 0xFF)
        {
            return false;
        }
    }
    return true;
}

bool BootState_Save(BootState *state)
{
    state->magic = BOOT_STATE_MAGIC;
    state->seq += 1;

    BootState probe;
    uint32_t offset = 0;

    while (offset + sizeof(BootState) <= BOOT_STATE_REGION_SIZE)
    {
        Flash_ReadBuffer(BOOT_STATE_ADDR + offset, (uint8_t *)&probe, sizeof(BootState));

        if (IsErased((uint8_t *)&probe, sizeof(BootState)))
        {
            state->crc = ComputeCRC(state);
            return Flash_WriteBuffer(BOOT_STATE_ADDR + offset,
                                     (uint8_t *)state, sizeof(BootState)) == HAL_OK;
        }

        offset += BOOT_STATE_RECORD_SIZE;
    }

    /* Log is full (thousands of boots) - reclaim the sector and start
     * a fresh log with this record as the first entry. */
    printf("Boot state log full - reclaiming sector\r\n");

    if (Flash_EraseSector(BOOT_STATE_SECTOR) != HAL_OK)
    {
        return false;
    }

    state->crc = ComputeCRC(state);
    return Flash_WriteBuffer(BOOT_STATE_ADDR, (uint8_t *)state, sizeof(BootState)) == HAL_OK;
}
