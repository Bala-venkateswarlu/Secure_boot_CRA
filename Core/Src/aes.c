///*
// * aes.c
// *
// *  Created on: 6 Jul 2026
// *      Author: bala.v
// */
//
//
//#include "aes.h"
//
//#include "mbedtls/aes.h"
//#include <string.h>
//
//static const uint8_t AES_KEY[32] =
//{
//    0x60,0x3D,0xEB,0x10,
//    0x15,0xCA,0x71,0xBE,
//    0x2B,0x73,0xAE,0xF0,
//    0x85,0x7D,0x77,0x81,
//    0x1F,0x35,0x2C,0x07,
//    0x3B,0x61,0x08,0xD7,
//    0x2D,0x98,0x10,0xA3,
//    0x09,0x14,0xDF,0xF4
//};
//
//static const uint8_t AES_IV[16] =
//{
//    0x00,0x01,0x02,0x03,
//    0x04,0x05,0x06,0x07,
//    0x08,0x09,0x0A,0x0B,
//    0x0C,0x0D,0x0E,0x0F
//};
//
//
//int AES_Encrypt(const uint8_t *input,
//                uint32_t length,
//                uint8_t *output)
//{
//    mbedtls_aes_context aes;
//
//    uint8_t nonce_counter[16];
//    uint8_t stream_block[16];
//
//    size_t nc_off = 0;
//
//    memcpy(nonce_counter, AES_IV, 16);
//
//    mbedtls_aes_init(&aes);
//
//    mbedtls_aes_setkey_enc(&aes,
//                           AES_KEY,
//                           256);
//
//    int ret =
//        mbedtls_aes_crypt_ctr(
//            &aes,
//            length,
//            &nc_off,
//            nonce_counter,
//            stream_block,
//            input,
//            output);
//
//    mbedtls_aes_free(&aes);
//
//    return ret;
//}
//
//
//int AES_Decrypt(const uint8_t *input,
//                uint32_t length,
//                uint8_t *output)
//{
//    mbedtls_aes_context aes;
//
//    uint8_t nonce_counter[16];
//    uint8_t stream_block[16];
//
//    size_t nc_off = 0;
//
//    memcpy(nonce_counter, AES_IV, 16);
//
//    mbedtls_aes_init(&aes);
//
//    mbedtls_aes_setkey_enc(&aes,
//                           AES_KEY,
//                           256);
//
//    int ret =
//        mbedtls_aes_crypt_ctr(
//            &aes,
//            length,
//            &nc_off,
//            nonce_counter,
//            stream_block,
//            input,
//            output);
//
//    mbedtls_aes_free(&aes);
//
//    return ret;
//}
//






/*
 * aes.c
 *
 *  Created on: 6 Jul 2026
 *      Author: bala.v
 */

#include "aes.h"
#include <string.h>

/* NOTE: AES key stays fixed/shared for now (matches the host-side
 * pythonTools/aes.py). The IV, however, is per-image and comes from
 * firmware metadata - it must NEVER be hardcoded/reused across images,
 * or CTR mode's security guarantee breaks (two ciphertexts under the
 * same key+counter leak the XOR of their plaintexts). */
static const uint8_t AES_KEY[32] =
{
    0x60,0x3D,0xEB,0x10,
    0x15,0xCA,0x71,0xBE,
    0x2B,0x73,0xAE,0xF0,
    0x85,0x7D,0x77,0x81,
    0x1F,0x35,0x2C,0x07,
    0x3B,0x61,0x08,0xD7,
    0x2D,0x98,0x10,0xA3,
    0x09,0x14,0xDF,0xF4
};

void AES_CTR_Init(AES_CTR_Ctx *ctx, const uint8_t *iv)
{
    memcpy(ctx->nonce_counter, iv, 16);
    ctx->nc_off = 0;

    mbedtls_aes_init(&ctx->ctx);

    /* CTR mode always uses the encryption key schedule, for both
     * encrypt and decrypt directions - this part was already correct. */
    mbedtls_aes_setkey_enc(&ctx->ctx, AES_KEY, 256);
}

int AES_CTR_Update(AES_CTR_Ctx *ctx,
                    const uint8_t *input,
                    uint32_t length,
                    uint8_t *output)
{
    return mbedtls_aes_crypt_ctr(
        &ctx->ctx,
        length,
        &ctx->nc_off,
        ctx->nonce_counter,
        ctx->stream_block,
        input,
        output);
}

void AES_CTR_Free(AES_CTR_Ctx *ctx)
{
    mbedtls_aes_free(&ctx->ctx);
}

int AES_Encrypt(const uint8_t *input, uint32_t length, uint8_t *output, const uint8_t *iv)
{
    AES_CTR_Ctx ctx;
    AES_CTR_Init(&ctx, iv);
    int ret = AES_CTR_Update(&ctx, input, length, output);
    AES_CTR_Free(&ctx);
    return ret;
}

int AES_Decrypt(const uint8_t *input, uint32_t length, uint8_t *output, const uint8_t *iv)
{
    /* Identical to AES_Encrypt in CTR mode - kept as a separate name
     * purely for call-site readability. */
    return AES_Encrypt(input, length, output, iv);
}
