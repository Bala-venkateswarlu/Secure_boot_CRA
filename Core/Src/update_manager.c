///*
// * update_manager.c
// *
// *  Created on: 9 Jul 2026
// *      Author: bala.v
// */
//
//#include "update_manager.h"
//#include "config.h"
//#include "flash.h"
//#include "aes.h"
//#include "sha.h"
//#include "ecdsa.h"
//#include "metadata.h"
//
//#include "mbedtls/sha256.h"
//
//#include <string.h>
//#include <stdio.h>
//
//#define CHUNK_SIZE   512
//
//static uint8_t chunkIn[CHUNK_SIZE];
//static uint8_t chunkOut[CHUNK_SIZE];
//
//static bool StagedMetadata_IsValid(const FirmwareMetadata *meta)
//{
//    if (meta->magic != FW_MAGIC)          return false;
//    if (meta->firmwareSize == 0)          return false;
//    if (meta->firmwareSize > SLOT_METADATA_OFFSET) return false;
//    return true;
//}
//
///* Pass 1 (verify-only): decrypts srcAddr chunk by chunk, feeding each
// * chunk into a running SHA256 and then discarding it - nothing is
// * written to flash here. Only reached this far means "genuine and
// * intact"; still says nothing about WHERE it should be installed
// * (that's the caller's job, via anti-rollback + slot selection). */
//static bool VerifyEncryptedImage(uint32_t srcAddr, const FirmwareMetadata *meta)
//{
//    AES_CTR_Ctx aes;
//    AES_CTR_Init(&aes, meta->aes_iv);
//
//    mbedtls_sha256_context sha;
//    mbedtls_sha256_init(&sha);
//    mbedtls_sha256_starts_ret(&sha, 0);
//
//    uint32_t remaining = meta->firmwareSize;
//    uint32_t addr = srcAddr;
//
//    while (remaining > 0)
//    {
//        uint32_t n = (remaining < CHUNK_SIZE) ? remaining : CHUNK_SIZE;
//
//        Flash_ReadBuffer(addr, chunkIn, n);
//
//        if (AES_CTR_Update(&aes, chunkIn, n, chunkOut) != 0)
//        {
//            AES_CTR_Free(&aes);
//            mbedtls_sha256_free(&sha);
//            return false;
//        }
//
//        mbedtls_sha256_update_ret(&sha, chunkOut, n);
//
//        addr += n;
//        remaining -= n;
//    }
//
//    AES_CTR_Free(&aes);
//
//    uint8_t hash[32];
//    mbedtls_sha256_finish_ret(&sha, hash);
//    mbedtls_sha256_free(&sha);
//
//    if (memcmp(hash, meta->sha256, 32) != 0)
//    {
//        printf("Update rejected: SHA mismatch\r\n");
//        return false;
//    }
//
//    if (!Crypto_VerifyECDSA(hash, meta->signature))
//    {
//        printf("Update rejected: ECDSA signature invalid\r\n");
//        return false;
//    }
//
//    return true;
//}
//
///* Pass 2 (write): re-decrypts the same ciphertext (fresh counter, same
// * IV) and writes each chunk into dstAddr. Only ever called after
// * VerifyEncryptedImage() has already returned true. */
//static bool InstallEncryptedImage(uint32_t srcAddr, uint32_t dstAddr, const FirmwareMetadata *meta)
//{
//    AES_CTR_Ctx aes;
//    AES_CTR_Init(&aes, meta->aes_iv);
//
//    uint32_t remaining = meta->firmwareSize;
//    uint32_t s = srcAddr;
//    uint32_t d = dstAddr;
//
//    while (remaining > 0)
//    {
//        uint32_t n = (remaining < CHUNK_SIZE) ? remaining : CHUNK_SIZE;
//
//        Flash_ReadBuffer(s, chunkIn, n);
//
//        if (AES_CTR_Update(&aes, chunkIn, n, chunkOut) != 0)
//        {
//            AES_CTR_Free(&aes);
//            return false;
//        }
//
//        uint32_t nPadded = (n + 3U) & ~3U;
//
//        if (Flash_WriteBuffer(d, chunkOut, nPadded) != HAL_OK)
//        {
//            AES_CTR_Free(&aes);
//            return false;
//        }
//
//        s += n;
//        d += n;
//        remaining -= n;
//    }
//
//    AES_CTR_Free(&aes);
//    return true;
//}
//
//static bool EraseSlot(uint8_t slot)
//{
//    static const uint32_t sectorsA[] = { FLASH_SECTOR_5, FLASH_SECTOR_6, FLASH_SECTOR_7 };
//    static const uint32_t sectorsB[] = { FLASH_SECTOR_17, FLASH_SECTOR_18, FLASH_SECTOR_19 };
//    const uint32_t *sectors = (slot == SLOT_A) ? sectorsA : sectorsB;
//
//    for (int i = 0; i < 3; i++)
//    {
//        if (Flash_EraseSector(sectors[i]) != HAL_OK)
//        {
//            return false;
//        }
//    }
//    return true;
//}
//
//bool UpdateManager_CheckAndInstall(BootState *state)
//{
//    const FirmwareMetadata *stagedMeta = (const FirmwareMetadata *)STAGING_METADATA_ADDR;
//
//    if (!StagedMetadata_IsValid(stagedMeta))
//    {
//        return false; /* nothing new staged - the normal steady state */
//    }
//
//    uint8_t activeSlot = state->activeSlot;
//    uint8_t targetSlot  = (activeSlot == SLOT_A) ? SLOT_B : SLOT_A;
//
//    const FirmwareMetadata *activeMeta =
//        (const FirmwareMetadata *)Slot_GetMetadataAddr(activeSlot);
//
//    /* Don't trust activeMeta->version just because the state log says
//     * CONFIRMED. The state record and the metadata trailer are two
//     * separate pieces of flash, written at different times - if
//     * they've ever drifted out of sync (stale state left over from
//     * before this metadata trailer existed, a slot flashed directly
//     * without going through the install pipeline, flash corruption),
//     * activeMeta could be blank/erased flash. Reading version out of
//     * that gives 0xFFFFFFFF, which would permanently block every
//     * future update - a self-inflicted denial of service, not a
//     * security feature. */
//    bool activeMetaIsGenuine =
//        (state->imageState[activeSlot] == IMAGE_CONFIRMED) &&
//        (activeMeta->magic == FW_MAGIC);
//
//    if (state->imageState[activeSlot] == IMAGE_CONFIRMED && !activeMetaIsGenuine)
//    {
//        printf("WARNING: slot %c is marked CONFIRMED but its metadata trailer "
//               "is invalid (magic=0x%08lX). Boot state and flash contents have "
//               "drifted out of sync - treating as untrustworthy rather than "
//               "blocking updates on it. Recommend erasing the boot-state sector.\r\n",
//               activeSlot == SLOT_A ? 'A' : 'B', (unsigned long)activeMeta->magic);
//    }
//
//    /* --- Anti-rollback version check --- */
//    if (activeMetaIsGenuine && stagedMeta->version <= activeMeta->version)
//    {
//        printf("Update rejected: staged version %lu <= running version %lu "
//               "(rollback attack blocked)\r\n",
//               (unsigned long)stagedMeta->version,
//               (unsigned long)activeMeta->version);
//        return false;
//    }
//
//    printf("New firmware staged: version %lu (running: %lu) - verifying...\r\n",
//           (unsigned long)stagedMeta->version,
//           (unsigned long)activeMeta->version);
//
//    if (!VerifyEncryptedImage(STAGING_START_ADDR, stagedMeta))
//    {
//        return false;
//    }
//
//    printf("Update verified (SHA + ECDSA pass). Installing into slot %c...\r\n",
//           targetSlot == SLOT_A ? 'A' : 'B');
//
//    state->imageState[targetSlot] = IMAGE_DOWNLOADING;
//    BootState_Save(state);
//
//    if (!EraseSlot(targetSlot))
//    {
//        printf("Failed to erase target slot\r\n");
//        return false;
//    }
//
//    if (!InstallEncryptedImage(STAGING_START_ADDR, Slot_GetStartAddr(targetSlot), stagedMeta))
//    {
//        printf("Install write failed\r\n");
//        state->imageState[targetSlot] = IMAGE_INVALID;
//        BootState_Save(state);
//        return false;
//    }
//
//    if (!SHA_VerifyAt(Slot_GetStartAddr(targetSlot), stagedMeta))
//    {
//        printf("Read-back verification failed after install\r\n");
//        state->imageState[targetSlot] = IMAGE_INVALID;
//        BootState_Save(state);
//        return false;
//    }
//
//    if (Flash_WriteBuffer(Slot_GetMetadataAddr(targetSlot), (uint8_t *)stagedMeta,
//                          sizeof(FirmwareMetadata)) != HAL_OK)
//    {
//        printf("Failed to write slot metadata\r\n");
//        return false;
//    }
//
//    /* Commit: hand off to the state machine. The slot we just wrote
//     * becomes active and PENDING - the next boot phase (in boot.c)
//     * will attempt it. The OTHER slot (still CONFIRMED, untouched by
//     * anything above) remains the rollback target if this one fails. */
//    state->activeSlot = targetSlot;
//    state->imageState[targetSlot] = IMAGE_PENDING;
//    state->bootCount = 0;
//    BootState_Save(state);
//
//    /* Consume staging: without this, the same image sitting in staging
//     * gets treated as "a new update" again on every subsequent boot
//     * for as long as the newly-installed slot hasn't been CONFIRMED
//     * yet (the anti-rollback gate only applies to CONFIRMED slots) -
//     * silently reinstalling and re-testing the same image, ping-ponging
//     * between slots every reset instead of settling. Zeroing just the
//     * magic field is enough to make StagedMetadata_IsValid() reject it
//     * from here on, and needs no erase first (0x00000000 only clears
//     * bits, which flash can always do without erasing). */
//    uint32_t zero = 0;
//    if (Flash_WriteBuffer(STAGING_METADATA_ADDR, (uint8_t *)&zero, sizeof(zero)) != HAL_OK)
//    {
//        printf("Warning: failed to invalidate staging after install\r\n");
//    }
//
//    printf("Update installed into slot %c, marked PENDING for next boot\r\n",
//           targetSlot == SLOT_A ? 'A' : 'B');
//
//    return true;
//}














/*
 * update_manager.c
 *
 *  Created on: 9 Jul 2026
 *      Author: bala.v
 */
//
//#include "update_manager.h"
//#include "config.h"
//#include "flash.h"
//#include "aes.h"
//#include "sha.h"
//#include "ecdsa.h"
//#include "metadata.h"
//#include "watchdog.h"
//
//#include "mbedtls/sha256.h"
//
//#include <string.h>
//#include <stdio.h>
//
//#define CHUNK_SIZE   512
//
//static uint8_t chunkIn[CHUNK_SIZE];
//static uint8_t chunkOut[CHUNK_SIZE];
//
//static bool StagedMetadata_IsValid(const FirmwareMetadata *meta)
//{
//    if (meta->magic != FW_MAGIC)          return false;
//    if (meta->firmwareSize == 0)          return false;
//    if (meta->firmwareSize > SLOT_METADATA_OFFSET) return false;
//    return true;
//}
//
///* Pass 1 (verify-only): decrypts srcAddr chunk by chunk, feeding each
// * chunk into a running SHA256 and then discarding it - nothing is
// * written to flash here. Only reached this far means "genuine and
// * intact"; still says nothing about WHERE it should be installed
// * (that's the caller's job, via anti-rollback + slot selection). */
//static bool VerifyEncryptedImage(uint32_t srcAddr, const FirmwareMetadata *meta)
//{
//    AES_CTR_Ctx aes;
//    AES_CTR_Init(&aes, meta->aes_iv);
//
//    mbedtls_sha256_context sha;
//    mbedtls_sha256_init(&sha);
//    mbedtls_sha256_starts_ret(&sha, 0);
//
//    uint32_t remaining = meta->firmwareSize;
//    uint32_t addr = srcAddr;
//
//    while (remaining > 0)
//    {
//        uint32_t n = (remaining < CHUNK_SIZE) ? remaining : CHUNK_SIZE;
//
//        Flash_ReadBuffer(addr, chunkIn, n);
//
//        if (AES_CTR_Update(&aes, chunkIn, n, chunkOut) != 0)
//        {
//            AES_CTR_Free(&aes);
//            mbedtls_sha256_free(&sha);
//            return false;
//        }
//
//        mbedtls_sha256_update_ret(&sha, chunkOut, n);
//
//        Watchdog_Refresh();
//
//        addr += n;
//        remaining -= n;
//    }
//
//    AES_CTR_Free(&aes);
//
//    uint8_t hash[32];
//    mbedtls_sha256_finish_ret(&sha, hash);
//    mbedtls_sha256_free(&sha);
//
//    if (memcmp(hash, meta->sha256, 32) != 0)
//    {
//        printf("Update rejected: SHA mismatch\r\n");
//        return false;
//    }
//
//    if (!Crypto_VerifyECDSA(hash, meta->signature))
//    {
//        printf("Update rejected: ECDSA signature invalid\r\n");
//        return false;
//    }
//
//    return true;
//}
//
///* Pass 2 (write): re-decrypts the same ciphertext (fresh counter, same
// * IV) and writes each chunk into dstAddr. Only ever called after
// * VerifyEncryptedImage() has already returned true. */
//static bool InstallEncryptedImage(uint32_t srcAddr, uint32_t dstAddr, const FirmwareMetadata *meta)
//{
//    AES_CTR_Ctx aes;
//    AES_CTR_Init(&aes, meta->aes_iv);
//
//    uint32_t remaining = meta->firmwareSize;
//    uint32_t s = srcAddr;
//    uint32_t d = dstAddr;
//
//    while (remaining > 0)
//    {
//        uint32_t n = (remaining < CHUNK_SIZE) ? remaining : CHUNK_SIZE;
//
//        Flash_ReadBuffer(s, chunkIn, n);
//
//        if (AES_CTR_Update(&aes, chunkIn, n, chunkOut) != 0)
//        {
//            AES_CTR_Free(&aes);
//            return false;
//        }
//
//        uint32_t nPadded = (n + 3U) & ~3U;
//
//        if (Flash_WriteBuffer(d, chunkOut, nPadded) != HAL_OK)
//        {
//            AES_CTR_Free(&aes);
//            return false;
//        }
//
//        s += n;
//        d += n;
//        remaining -= n;
//
//        Watchdog_Refresh();
//    }
//
//    AES_CTR_Free(&aes);
//    return true;
//}
//
//static bool EraseSlot(uint8_t slot)
//{
//    static const uint32_t sectorsA[] = { FLASH_SECTOR_5, FLASH_SECTOR_6, FLASH_SECTOR_7 };
//    static const uint32_t sectorsB[] = { FLASH_SECTOR_17, FLASH_SECTOR_18, FLASH_SECTOR_19 };
//    const uint32_t *sectors = (slot == SLOT_A) ? sectorsA : sectorsB;
//
//    for (int i = 0; i < 3; i++)
//    {
//        if (Flash_EraseSector(sectors[i]) != HAL_OK)
//        {
//            return false;
//        }
//    }
//    return true;
//}
//
//bool UpdateManager_CheckAndInstall(BootState *state)
//{
//    const FirmwareMetadata *stagedMeta = (const FirmwareMetadata *)STAGING_METADATA_ADDR;
//
//    if (!StagedMetadata_IsValid(stagedMeta))
//    {
//        return false; /* nothing new staged - the normal steady state */
//    }
//
//    uint8_t activeSlot = state->activeSlot;
//    uint8_t targetSlot  = (activeSlot == SLOT_A) ? SLOT_B : SLOT_A;
//
//    const FirmwareMetadata *activeMeta =
//        (const FirmwareMetadata *)Slot_GetMetadataAddr(activeSlot);
//
//    /* Don't trust activeMeta->version just because the state log says
//     * CONFIRMED. The state record and the metadata trailer are two
//     * separate pieces of flash, written at different times - if
//     * they've ever drifted out of sync (stale state left over from
//     * before this metadata trailer existed, a slot flashed directly
//     * without going through the install pipeline, flash corruption),
//     * activeMeta could be blank/erased flash. Reading version out of
//     * that gives 0xFFFFFFFF, which would permanently block every
//     * future update - a self-inflicted denial of service, not a
//     * security feature. */
//    bool activeMetaIsGenuine =
//        (state->imageState[activeSlot] == IMAGE_CONFIRMED) &&
//        (activeMeta->magic == FW_MAGIC);
//
//    if (state->imageState[activeSlot] == IMAGE_CONFIRMED && !activeMetaIsGenuine)
//    {
//        printf("WARNING: slot %c is marked CONFIRMED but its metadata trailer "
//               "is invalid (magic=0x%08lX). Boot state and flash contents have "
//               "drifted out of sync - treating as untrustworthy rather than "
//               "blocking updates on it. Recommend erasing the boot-state sector.\r\n",
//               activeSlot == SLOT_A ? 'A' : 'B', (unsigned long)activeMeta->magic);
//    }
//
//    /* --- Anti-rollback version check --- */
//    if (activeMetaIsGenuine && stagedMeta->version <= activeMeta->version)
//    {
//        printf("Update rejected: staged version %lu <= running version %lu "
//               "(rollback attack blocked)\r\n",
//               (unsigned long)stagedMeta->version,
//               (unsigned long)activeMeta->version);
//        return false;
//    }
//
//    printf("New firmware staged: version %lu (running: %lu) - verifying...\r\n",
//           (unsigned long)stagedMeta->version,
//           (unsigned long)activeMeta->version);
//
//    /* Arm the watchdog only now - a genuine install is actually about
//     * to happen. If anything below hangs (not just loses power - a
//     * stuck peripheral wait, a bug), the chip resets on its own after
//     * WATCHDOG_TIMEOUT_MS instead of freezing forever, and the
//     * bootloader gets another chance to run its normal decision logic. */
//    Watchdog_Init();
//
//    if (!VerifyEncryptedImage(STAGING_START_ADDR, stagedMeta))
//    {
//        return false;
//    }
//    Watchdog_Refresh();
//
//    printf("Update verified (SHA + ECDSA pass). Installing into slot %c...\r\n",
//           targetSlot == SLOT_A ? 'A' : 'B');
//
//    state->imageState[targetSlot] = IMAGE_DOWNLOADING;
//    BootState_Save(state);
//
//    if (!EraseSlot(targetSlot))
//    {
//        printf("Failed to erase target slot\r\n");
//        return false;
//    }
//    Watchdog_Refresh();
//
//    if (!InstallEncryptedImage(STAGING_START_ADDR, Slot_GetStartAddr(targetSlot), stagedMeta))
//    {
//        printf("Install write failed\r\n");
//        state->imageState[targetSlot] = IMAGE_INVALID;
//        BootState_Save(state);
//        return false;
//    }
//    Watchdog_Refresh();
//
//    if (!SHA_VerifyAt(Slot_GetStartAddr(targetSlot), stagedMeta))
//    {
//        printf("Read-back verification failed after install\r\n");
//        state->imageState[targetSlot] = IMAGE_INVALID;
//        BootState_Save(state);
//        return false;
//    }
//    Watchdog_Refresh();
//
//    if (Flash_WriteBuffer(Slot_GetMetadataAddr(targetSlot), (uint8_t *)stagedMeta,
//                          sizeof(FirmwareMetadata)) != HAL_OK)
//    {
//        printf("Failed to write slot metadata\r\n");
//        return false;
//    }
//
//    /* Commit: hand off to the state machine. The slot we just wrote
//     * becomes active and PENDING - the next boot phase (in boot.c)
//     * will attempt it. The OTHER slot (still CONFIRMED, untouched by
//     * anything above) remains the rollback target if this one fails. */
//    state->activeSlot = targetSlot;
//    state->imageState[targetSlot] = IMAGE_PENDING;
//    state->bootCount = 0;
//    BootState_Save(state);
//
//    /* Consume staging: without this, the same image sitting in staging
//     * gets treated as "a new update" again on every subsequent boot
//     * for as long as the newly-installed slot hasn't been CONFIRMED
//     * yet (the anti-rollback gate only applies to CONFIRMED slots) -
//     * silently reinstalling and re-testing the same image, ping-ponging
//     * between slots every reset instead of settling. Zeroing just the
//     * magic field is enough to make StagedMetadata_IsValid() reject it
//     * from here on, and needs no erase first (0x00000000 only clears
//     * bits, which flash can always do without erasing). */
//    uint32_t zero = 0;
//    if (Flash_WriteBuffer(STAGING_METADATA_ADDR, (uint8_t *)&zero, sizeof(zero)) != HAL_OK)
//    {
//        printf("Warning: failed to invalidate staging after install\r\n");
//    }
//
//    printf("Update installed into slot %c, marked PENDING for next boot\r\n",
//           targetSlot == SLOT_A ? 'A' : 'B');
//
//    return true;
//}
//





















/*
 * update_manager.c
 *
 *  Created on: 9 Jul 2026
 *      Author: bala.v
 */

//#include "update_manager.h"
//#include "config.h"
//#include "flash.h"
//#include "aes.h"
//#include "sha.h"
//#include "ecdsa.h"
//#include "metadata.h"
//#include "watchdog.h"
//
//#include "mbedtls/sha256.h"
//
//#include <string.h>
//#include <stdio.h>
//
//#define CHUNK_SIZE   512
//
//static uint8_t chunkIn[CHUNK_SIZE];
//static uint8_t chunkOut[CHUNK_SIZE];
//
//static bool StagedMetadata_IsValid(const FirmwareMetadata *meta)
//{
//    if (meta->magic != FW_MAGIC)          return false;
//    if (meta->firmwareSize == 0)          return false;
//    if (meta->firmwareSize > SLOT_METADATA_OFFSET) return false;
//    return true;
//}
//
///* Pass 1 (verify-only): decrypts srcAddr chunk by chunk, feeding each
// * chunk into a running SHA256 and then discarding it - nothing is
// * written to flash here. Only reached this far means "genuine and
// * intact"; still says nothing about WHERE it should be installed
// * (that's the caller's job, via anti-rollback + slot selection). */
//static bool VerifyEncryptedImage(uint32_t srcAddr, const FirmwareMetadata *meta)
//{
//    AES_CTR_Ctx aes;
//    AES_CTR_Init(&aes, meta->aes_iv);
//
//    mbedtls_sha256_context sha;
//    mbedtls_sha256_init(&sha);
//    mbedtls_sha256_starts_ret(&sha, 0);
//
//    uint32_t remaining = meta->firmwareSize;
//    uint32_t addr = srcAddr;
//
//    while (remaining > 0)
//    {
//        uint32_t n = (remaining < CHUNK_SIZE) ? remaining : CHUNK_SIZE;
//
//        Flash_ReadBuffer(addr, chunkIn, n);
//
//        if (AES_CTR_Update(&aes, chunkIn, n, chunkOut) != 0)
//        {
//            AES_CTR_Free(&aes);
//            mbedtls_sha256_free(&sha);
//            return false;
//        }
//
//        mbedtls_sha256_update_ret(&sha, chunkOut, n);
//
//        Watchdog_Refresh();
//
//        addr += n;
//        remaining -= n;
//    }
//
//    AES_CTR_Free(&aes);
//
//    uint8_t hash[32];
//    mbedtls_sha256_finish_ret(&sha, hash);
//    mbedtls_sha256_free(&sha);
//
//    if (memcmp(hash, meta->sha256, 32) != 0)
//    {
//        printf("Update rejected: SHA mismatch\r\n");
//        return false;
//    }
//
//    if (!Crypto_VerifyECDSA(hash, meta->signature))
//    {
//        printf("Update rejected: ECDSA signature invalid\r\n");
//        return false;
//    }
//
//    return true;
//}
//
///* Pass 2 (write): re-decrypts the same ciphertext (fresh counter, same
// * IV) and writes each chunk into dstAddr. Only ever called after
// * VerifyEncryptedImage() has already returned true. */
//static bool InstallEncryptedImage(uint32_t srcAddr, uint32_t dstAddr, const FirmwareMetadata *meta)
//{
//    AES_CTR_Ctx aes;
//    AES_CTR_Init(&aes, meta->aes_iv);
//
//    uint32_t remaining = meta->firmwareSize;
//    uint32_t s = srcAddr;
//    uint32_t d = dstAddr;
//
//    while (remaining > 0)
//    {
//        uint32_t n = (remaining < CHUNK_SIZE) ? remaining : CHUNK_SIZE;
//
//        Flash_ReadBuffer(s, chunkIn, n);
//
//        if (AES_CTR_Update(&aes, chunkIn, n, chunkOut) != 0)
//        {
//            AES_CTR_Free(&aes);
//            return false;
//        }
//
//        uint32_t nPadded = (n + 3U) & ~3U;
//
//        if (Flash_WriteBuffer(d, chunkOut, nPadded) != HAL_OK)
//        {
//            AES_CTR_Free(&aes);
//            return false;
//        }
//
//        s += n;
//        d += n;
//        remaining -= n;
//
//        Watchdog_Refresh();
//    }
//
//    AES_CTR_Free(&aes);
//    return true;
//}
//
//static bool EraseSlot(uint8_t slot)
//{
//    static const uint32_t sectorsA[] = { FLASH_SECTOR_5, FLASH_SECTOR_6, FLASH_SECTOR_7 };
//    static const uint32_t sectorsB[] = { FLASH_SECTOR_17, FLASH_SECTOR_18, FLASH_SECTOR_19 };
//    const uint32_t *sectors = (slot == SLOT_A) ? sectorsA : sectorsB;
//
//    for (int i = 0; i < 3; i++)
//    {
//        if (Flash_EraseSector(sectors[i]) != HAL_OK)
//        {
//            return false;
//        }
//    }
//    return true;
//}
//
//bool UpdateManager_CheckAndInstall(BootState *state)
//{
//    const FirmwareMetadata *stagedMeta = (const FirmwareMetadata *)STAGING_METADATA_ADDR;
//
//    if (!StagedMetadata_IsValid(stagedMeta))
//    {
//        return false; /* nothing new staged - the normal steady state */
//    }
//
//    uint8_t activeSlot = state->activeSlot;
//    uint8_t targetSlot  = (activeSlot == SLOT_A) ? SLOT_B : SLOT_A;
//
//    const FirmwareMetadata *activeMeta =
//        (const FirmwareMetadata *)Slot_GetMetadataAddr(activeSlot);
//
//    /* Don't trust activeMeta->version just because the state log says
//     * CONFIRMED. The state record and the metadata trailer are two
//     * separate pieces of flash, written at different times - if
//     * they've ever drifted out of sync (stale state left over from
//     * before this metadata trailer existed, a slot flashed directly
//     * without going through the install pipeline, flash corruption),
//     * activeMeta could be blank/erased flash. Reading version out of
//     * that gives 0xFFFFFFFF, which would permanently block every
//     * future update - a self-inflicted denial of service, not a
//     * security feature. */
//    bool activeMetaIsGenuine =
//        (state->imageState[activeSlot] == IMAGE_CONFIRMED) &&
//        (activeMeta->magic == FW_MAGIC);
//
//    if (state->imageState[activeSlot] == IMAGE_CONFIRMED && !activeMetaIsGenuine)
//    {
//        printf("WARNING: slot %c is marked CONFIRMED but its metadata trailer "
//               "is invalid (magic=0x%08lX). Boot state and flash contents have "
//               "drifted out of sync - treating as untrustworthy rather than "
//               "blocking updates on it. Recommend erasing the boot-state sector.\r\n",
//               activeSlot == SLOT_A ? 'A' : 'B', (unsigned long)activeMeta->magic);
//    }
//
//    /* --- Anti-rollback version check --- */
//    if (activeMetaIsGenuine && stagedMeta->version <= activeMeta->version)
//    {
//        printf("Update rejected: staged version %lu <= running version %lu "
//               "(rollback attack blocked)\r\n",
//               (unsigned long)stagedMeta->version,
//               (unsigned long)activeMeta->version);
//        return false;
//    }
//
//    /* --- Bounded install retries --- */
//    if (stagedMeta->version != state->pendingVersion)
//    {
//        /* A genuinely new version showed up in staging - start counting
//         * fresh for it. Don't inherit a retry count that belongs to a
//         * different (older, already-abandoned) staged image. */
//        state->pendingVersion = stagedMeta->version;
//        state->installAttempts = 0;
//    }
//
//    state->installAttempts++;
//
//    /* Persist the incremented count BEFORE attempting anything risky.
//     * If THIS very attempt is interrupted, the count still needs to
//     * have gone up when we come back - otherwise every interruption
//     * would silently reset the counter and this limit would never
//     * actually trigger. */
//    BootState_Save(state);
//
//    if (state->installAttempts > MAX_INSTALL_ATTEMPTS)
//    {
//        printf("Giving up on staged version %lu after %u failed/interrupted "
//               "install attempts - falling back to the current CONFIRMED "
//               "image instead of retrying again\r\n",
//               (unsigned long)stagedMeta->version, state->installAttempts - 1);
//
//        uint32_t zero = 0;
//        Flash_WriteBuffer(STAGING_METADATA_ADDR, (uint8_t *)&zero, sizeof(zero));
//
//        state->pendingVersion = 0;
//        state->installAttempts = 0;
//        BootState_Save(state);
//        return false;
//    }
//
//    printf("New firmware staged: version %lu (running: %lu) - verifying "
//           "(install attempt %u of %u)...\r\n",
//           (unsigned long)stagedMeta->version,
//           (unsigned long)activeMeta->version,
//           state->installAttempts, MAX_INSTALL_ATTEMPTS);
//
//    /* Arm the watchdog only now - a genuine install is actually about
//     * to happen. If anything below hangs (not just loses power - a
//     * stuck peripheral wait, a bug), the chip resets on its own after
//     * WATCHDOG_TIMEOUT_MS instead of freezing forever, and the
//     * bootloader gets another chance to run its normal decision logic. */
//    Watchdog_Init();
//
//    if (!VerifyEncryptedImage(STAGING_START_ADDR, stagedMeta))
//    {
//        return false;
//    }
//    Watchdog_Refresh();
//
//    printf("Update verified (SHA + ECDSA pass). Installing into slot %c...\r\n",
//           targetSlot == SLOT_A ? 'A' : 'B');
//
//    state->imageState[targetSlot] = IMAGE_DOWNLOADING;
//    BootState_Save(state);
//
//    if (!EraseSlot(targetSlot))
//    {
//        printf("Failed to erase target slot\r\n");
//        return false;
//    }
//    Watchdog_Refresh();
//
//    if (!InstallEncryptedImage(STAGING_START_ADDR, Slot_GetStartAddr(targetSlot), stagedMeta))
//    {
//        printf("Install write failed\r\n");
//        state->imageState[targetSlot] = IMAGE_INVALID;
//        BootState_Save(state);
//        return false;
//    }
//    Watchdog_Refresh();
//
//    if (!SHA_VerifyAt(Slot_GetStartAddr(targetSlot), stagedMeta))
//    {
//        printf("Read-back verification failed after install\r\n");
//        state->imageState[targetSlot] = IMAGE_INVALID;
//        BootState_Save(state);
//        return false;
//    }
//    Watchdog_Refresh();
//
//    if (Flash_WriteBuffer(Slot_GetMetadataAddr(targetSlot), (uint8_t *)stagedMeta,
//                          sizeof(FirmwareMetadata)) != HAL_OK)
//    {
//        printf("Failed to write slot metadata\r\n");
//        return false;
//    }
//
//    /* Commit: hand off to the state machine. The slot we just wrote
//     * becomes active and PENDING - the next boot phase (in boot.c)
//     * will attempt it. The OTHER slot (still CONFIRMED, untouched by
//     * anything above) remains the rollback target if this one fails. */
//    state->activeSlot = targetSlot;
//    state->imageState[targetSlot] = IMAGE_PENDING;
//    state->bootCount = 0;
//    state->pendingVersion = 0;
//    state->installAttempts = 0;
//    BootState_Save(state);
//
//    /* Consume staging: without this, the same image sitting in staging
//     * gets treated as "a new update" again on every subsequent boot
//     * for as long as the newly-installed slot hasn't been CONFIRMED
//     * yet (the anti-rollback gate only applies to CONFIRMED slots) -
//     * silently reinstalling and re-testing the same image, ping-ponging
//     * between slots every reset instead of settling. Zeroing just the
//     * magic field is enough to make StagedMetadata_IsValid() reject it
//     * from here on, and needs no erase first (0x00000000 only clears
//     * bits, which flash can always do without erasing). */
//    uint32_t zero = 0;
//    if (Flash_WriteBuffer(STAGING_METADATA_ADDR, (uint8_t *)&zero, sizeof(zero)) != HAL_OK)
//    {
//        printf("Warning: failed to invalidate staging after install\r\n");
//    }
//
//    printf("Update installed into slot %c, marked PENDING for next boot\r\n",
//           targetSlot == SLOT_A ? 'A' : 'B');
//
//    return true;
//}




























/*
 * update_manager.c
 *
 *  Created on: 9 Jul 2026
 *      Author: bala.v
 */

#include "update_manager.h"
#include "config.h"
#include "flash.h"
#include "aes.h"
#include "sha.h"
#include "ecdsa.h"
#include "metadata.h"
#include "watchdog.h"

#include "mbedtls/sha256.h"

#include <string.h>
#include <stdio.h>

#define CHUNK_SIZE   512

static uint8_t chunkIn[CHUNK_SIZE];
static uint8_t chunkOut[CHUNK_SIZE];

static bool StagedMetadata_IsValid(const FirmwareMetadata *meta)
{
    if (meta->magic != FW_MAGIC)          return false;
    if (meta->firmwareSize == 0)          return false;
    if (meta->firmwareSize > SLOT_METADATA_OFFSET) return false;
    return true;
}

/* Pass 1 (verify-only): decrypts srcAddr chunk by chunk, feeding each
 * chunk into a running SHA256 and then discarding it - nothing is
 * written to flash here. Only reached this far means "genuine and
 * intact"; still says nothing about WHERE it should be installed
 * (that's the caller's job, via anti-rollback + slot selection). */
static bool VerifyEncryptedImage(uint32_t srcAddr, const FirmwareMetadata *meta)
{
    AES_CTR_Ctx aes;
    AES_CTR_Init(&aes, meta->aes_iv);

    mbedtls_sha256_context sha;
    mbedtls_sha256_init(&sha);
    mbedtls_sha256_starts_ret(&sha, 0);

    uint32_t remaining = meta->firmwareSize;
    uint32_t addr = srcAddr;

    while (remaining > 0)
    {
        uint32_t n = (remaining < CHUNK_SIZE) ? remaining : CHUNK_SIZE;

        Flash_ReadBuffer(addr, chunkIn, n);

        if (AES_CTR_Update(&aes, chunkIn, n, chunkOut) != 0)
        {
            AES_CTR_Free(&aes);
            mbedtls_sha256_free(&sha);
            return false;
        }

        mbedtls_sha256_update_ret(&sha, chunkOut, n);

        Watchdog_Refresh();

        addr += n;
        remaining -= n;
    }

    AES_CTR_Free(&aes);

    uint8_t hash[32];
    mbedtls_sha256_finish_ret(&sha, hash);
    mbedtls_sha256_free(&sha);

    if (memcmp(hash, meta->sha256, 32) != 0)
    {
        printf("Update rejected: SHA mismatch\r\n");
        return false;
    }

    if (!Crypto_VerifyECDSA(hash, meta->signature))
    {
        printf("Update rejected: ECDSA signature invalid\r\n");
        return false;
    }

    return true;
}

/* Pass 2 (write): re-decrypts the same ciphertext (fresh counter, same
 * IV) and writes each chunk into dstAddr. Only ever called after
 * VerifyEncryptedImage() has already returned true. */
static bool InstallEncryptedImage(uint32_t srcAddr, uint32_t dstAddr, const FirmwareMetadata *meta)
{
    AES_CTR_Ctx aes;
    AES_CTR_Init(&aes, meta->aes_iv);

    uint32_t remaining = meta->firmwareSize;
    uint32_t s = srcAddr;
    uint32_t d = dstAddr;

    while (remaining > 0)
    {
        uint32_t n = (remaining < CHUNK_SIZE) ? remaining : CHUNK_SIZE;

        Flash_ReadBuffer(s, chunkIn, n);

        if (AES_CTR_Update(&aes, chunkIn, n, chunkOut) != 0)
        {
            AES_CTR_Free(&aes);
            return false;
        }

        uint32_t nPadded = (n + 3U) & ~3U;

        if (Flash_WriteBuffer(d, chunkOut, nPadded) != HAL_OK)
        {
            AES_CTR_Free(&aes);
            return false;
        }

        s += n;
        d += n;
        remaining -= n;

        Watchdog_Refresh();
    }

    AES_CTR_Free(&aes);
    return true;
}

static bool EraseSlot(uint8_t slot)
{
    static const uint32_t sectorsA[] = { FLASH_SECTOR_5, FLASH_SECTOR_6, FLASH_SECTOR_7 };
    static const uint32_t sectorsB[] = { FLASH_SECTOR_17, FLASH_SECTOR_18, FLASH_SECTOR_19 };
    const uint32_t *sectors = (slot == SLOT_A) ? sectorsA : sectorsB;

    for (int i = 0; i < 3; i++)
    {
        if (Flash_EraseSector(sectors[i]) != HAL_OK)
        {
            return false;
        }
    }
    return true;
}

/* Leaves staging fully erased (all 0xFF) rather than just zeroing the
 * magic field. Flash can only ever clear bits on a write, never set
 * them back to 1 - once magic has been zeroed, writing the REAL magic
 * number there again needs several bits to go 0->1, which cannot
 * succeed without an erase first. Depending on exactly how the next
 * flash write is performed, that could silently fail to take, leaving
 * staging permanently unable to accept a new update. Erasing sector 22
 * (which holds the metadata trailer) FIRST means metadata is guaranteed
 * invalid almost immediately, even if this gets interrupted partway -
 * sectors 20/21 (the ciphertext body) are erased after, since their
 * state doesn't affect StagedMetadata_IsValid()'s decision at all. */
static bool EraseStaging(void)
{
    if (Flash_EraseSector(FLASH_SECTOR_22) != HAL_OK)
    {
        return false;
    }
    if (Flash_EraseSector(FLASH_SECTOR_20) != HAL_OK)
    {
        return false;
    }
    if (Flash_EraseSector(FLASH_SECTOR_21) != HAL_OK)
    {
        return false;
    }
    return true;
}

bool UpdateManager_CheckAndInstall(BootState *state)
{
    const FirmwareMetadata *stagedMeta = (const FirmwareMetadata *)STAGING_METADATA_ADDR;

    if (!StagedMetadata_IsValid(stagedMeta))
    {
        return false; /* nothing new staged - the normal steady state */
    }

    uint8_t activeSlot = state->activeSlot;
    uint8_t targetSlot  = (activeSlot == SLOT_A) ? SLOT_B : SLOT_A;

    const FirmwareMetadata *activeMeta =
        (const FirmwareMetadata *)Slot_GetMetadataAddr(activeSlot);

    /* Don't trust activeMeta->version just because the state log says
     * CONFIRMED. The state record and the metadata trailer are two
     * separate pieces of flash, written at different times - if
     * they've ever drifted out of sync (stale state left over from
     * before this metadata trailer existed, a slot flashed directly
     * without going through the install pipeline, flash corruption),
     * activeMeta could be blank/erased flash. Reading version out of
     * that gives 0xFFFFFFFF, which would permanently block every
     * future update - a self-inflicted denial of service, not a
     * security feature. */
    bool activeMetaIsGenuine =
        (state->imageState[activeSlot] == IMAGE_CONFIRMED) &&
        (activeMeta->magic == FW_MAGIC);

    if (state->imageState[activeSlot] == IMAGE_CONFIRMED && !activeMetaIsGenuine)
    {
        printf("WARNING: slot %c is marked CONFIRMED but its metadata trailer "
               "is invalid (magic=0x%08lX). Boot state and flash contents have "
               "drifted out of sync - treating as untrustworthy rather than "
               "blocking updates on it. Recommend erasing the boot-state sector.\r\n",
               activeSlot == SLOT_A ? 'A' : 'B', (unsigned long)activeMeta->magic);
    }

    /* --- Anti-rollback version check --- */
    if (activeMetaIsGenuine && stagedMeta->version <= activeMeta->version)
    {
        printf("Update rejected: staged version %lu <= running version %lu "
               "(rollback attack blocked)\r\n",
               (unsigned long)stagedMeta->version,
               (unsigned long)activeMeta->version);
        return false;
    }

    /* --- Bounded install retries --- */
    if (stagedMeta->version != state->pendingVersion)
    {
        /* A genuinely new version showed up in staging - start counting
         * fresh for it. Don't inherit a retry count that belongs to a
         * different (older, already-abandoned) staged image. */
        state->pendingVersion = stagedMeta->version;
        state->installAttempts = 0;
    }

    state->installAttempts++;

    /* Persist the incremented count BEFORE attempting anything risky.
     * If THIS very attempt is interrupted, the count still needs to
     * have gone up when we come back - otherwise every interruption
     * would silently reset the counter and this limit would never
     * actually trigger. */
    BootState_Save(state);

    if (state->installAttempts > MAX_INSTALL_ATTEMPTS)
    {
        printf("Giving up on staged version %lu after %u failed/interrupted "
               "install attempts - falling back to the current CONFIRMED "
               "image instead of retrying again\r\n",
               (unsigned long)stagedMeta->version, state->installAttempts - 1);

        if (!EraseStaging())
        {
            printf("Warning: failed to erase staging after giving up\r\n");
        }

        state->pendingVersion = 0;
        state->installAttempts = 0;
        BootState_Save(state);
        return false;
    }

    printf("New firmware staged: version %lu (running: %lu) - verifying "
           "(install attempt %u of %u)...\r\n",
           (unsigned long)stagedMeta->version,
           (unsigned long)activeMeta->version,
           state->installAttempts, MAX_INSTALL_ATTEMPTS);

    /* Arm the watchdog only now - a genuine install is actually about
     * to happen. If anything below hangs (not just loses power - a
     * stuck peripheral wait, a bug), the chip resets on its own after
     * WATCHDOG_TIMEOUT_MS instead of freezing forever, and the
     * bootloader gets another chance to run its normal decision logic. */
    Watchdog_Init();

    if (!VerifyEncryptedImage(STAGING_START_ADDR, stagedMeta))
    {
        return false;
    }
    Watchdog_Refresh();

    printf("Update verified (SHA + ECDSA pass). Installing into slot %c...\r\n",
           targetSlot == SLOT_A ? 'A' : 'B');

    state->imageState[targetSlot] = IMAGE_DOWNLOADING;
    BootState_Save(state);

    if (!EraseSlot(targetSlot))
    {
        printf("Failed to erase target slot\r\n");
        return false;
    }
    Watchdog_Refresh();

    if (!InstallEncryptedImage(STAGING_START_ADDR, Slot_GetStartAddr(targetSlot), stagedMeta))
    {
        printf("Install write failed\r\n");
        state->imageState[targetSlot] = IMAGE_INVALID;
        BootState_Save(state);
        return false;
    }
    Watchdog_Refresh();

    if (!SHA_VerifyAt(Slot_GetStartAddr(targetSlot), stagedMeta))
    {
        printf("Read-back verification failed after install\r\n");
        state->imageState[targetSlot] = IMAGE_INVALID;
        BootState_Save(state);
        return false;
    }
    Watchdog_Refresh();

    if (Flash_WriteBuffer(Slot_GetMetadataAddr(targetSlot), (uint8_t *)stagedMeta,
                          sizeof(FirmwareMetadata)) != HAL_OK)
    {
        printf("Failed to write slot metadata\r\n");
        return false;
    }

    /* Commit: hand off to the state machine. The slot we just wrote
     * becomes active and PENDING - the next boot phase (in boot.c)
     * will attempt it. The OTHER slot (still CONFIRMED, untouched by
     * anything above) remains the rollback target if this one fails. */
    state->activeSlot = targetSlot;
    state->imageState[targetSlot] = IMAGE_PENDING;
    state->bootCount = 0;
    state->pendingVersion = 0;
    state->installAttempts = 0;
    BootState_Save(state);

    /* Consume staging: without this, the same image sitting in staging
     * gets treated as "a new update" again on every subsequent boot
     * for as long as the newly-installed slot hasn't been CONFIRMED
     * yet (the anti-rollback gate only applies to CONFIRMED slots) -
     * silently reinstalling and re-testing the same image, ping-ponging
     * between slots every reset instead of settling.
     *
     * This MUST be a real erase, not just zeroing the magic field:
     * flash can only clear bits on a write, never set them back to 1.
     * Once magic held 0x00000000, writing a REAL magic number here
     * again would need bits to go 0->1, which cannot succeed without
     * an erase first - depending on exactly how the next update gets
     * flashed, that could silently fail to take, permanently leaving
     * staging unable to accept any future update. */
    if (!EraseStaging())
    {
        printf("Warning: failed to erase staging after install\r\n");
    }

    printf("Update installed into slot %c, marked PENDING for next boot\r\n",
           targetSlot == SLOT_A ? 'A' : 'B');

    return true;
}


