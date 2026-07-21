///*
// * aes.h
// *
// *  Created on: 6 Jul 2026
// *      Author: bala.v
// */
//
//#ifndef INC_AES_H_
//#define INC_AES_H_
//
//#include <stdint.h>
//
//#define AES_KEY_SIZE   32
//#define AES_IV_SIZE    16
//
//int AES_Encrypt(const uint8_t *input,
//                uint32_t length,
//                uint8_t *output);
//
//int AES_Decrypt(const uint8_t *input,
//                uint32_t length,
//                uint8_t *output);
//
//
//#endif /* INC_AES_H_ */






/*
 * aes.h
 *
 *  Created on: 6 Jul 2026
 *      Author: bala.v
 */

#ifndef INC_AES_H_
#define INC_AES_H_

#include <stdint.h>
#include <stddef.h>
#include "mbedtls/aes.h"

#define AES_KEY_SIZE   32
#define AES_IV_SIZE    16

/* Streaming AES-256-CTR context. Use this for anything larger than a
 * single buffer (e.g. decrypting firmware chunk-by-chunk from flash) -
 * the counter/keystream state MUST persist across chunks of the same
 * stream, or you silently reuse keystream between chunks. */
typedef struct
{
    mbedtls_aes_context ctx;
    uint8_t nonce_counter[16];
    uint8_t stream_block[16];
    size_t  nc_off;
} AES_CTR_Ctx;

/* iv must be the 16-byte IV for THIS firmware image (from its metadata),
 * never a fixed constant reused across images. */
void AES_CTR_Init(AES_CTR_Ctx *ctx, const uint8_t *iv);

/* Encrypts and decrypts are identical in CTR mode. Call repeatedly with
 * consecutive chunks of the same stream; do not re-Init between chunks. */
int AES_CTR_Update(AES_CTR_Ctx *ctx,
                    const uint8_t *input,
                    uint32_t length,
                    uint8_t *output);

void AES_CTR_Free(AES_CTR_Ctx *ctx);

/* One-shot helpers for when the whole buffer is available at once
 * (e.g. host-side test, small buffers). Not used by the chunked
 * bootloader flash-to-flash path - see AES_CTR_* above for that. */
int AES_Encrypt(const uint8_t *input, uint32_t length, uint8_t *output, const uint8_t *iv);
int AES_Decrypt(const uint8_t *input, uint32_t length, uint8_t *output, const uint8_t *iv);

#endif /* INC_AES_H_ */
