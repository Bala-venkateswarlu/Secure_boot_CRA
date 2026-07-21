///*
// * ecdsa.c
// *
// *  Created on: 1 Jul 2026
// *      Author: bala.v
// */
//
//
//#include "config.h"
//#include "metadata.h"
//
//#include "ecdsa.h"
//#include "public_key.h"
//
//#include "mbedtls/ecdsa.h"
//#include "mbedtls/ecp.h"
//#include "mbedtls/bignum.h"
//#include "mbedtls/sha256.h"
//
//
//bool Crypto_VerifyECDSA(
//        const uint8_t hash[32],
//        const uint8_t signature[64])
//{
//    int ret;
//
//    mbedtls_ecp_group grp;
//
//    mbedtls_ecp_point Q;
//
//    mbedtls_mpi r;
//    mbedtls_mpi s;
//
//    mbedtls_ecp_group_init(&grp);
//
//    mbedtls_ecp_point_init(&Q);
//
//    mbedtls_mpi_init(&r);
//    mbedtls_mpi_init(&s);
//
//    /* Load Curve */
//
//    ret = mbedtls_ecp_group_load( &grp, MBEDTLS_ECP_DP_SECP256R1);
//
//    if(ret != 0)
//        goto exit;
//
//    /* Public Key X */
//
//    ret = mbedtls_mpi_read_binary(&Q.X, PublicKeyX, 32);
//
//    if(ret != 0)
//        goto exit;
//
//    /* Public Key Y */
//
//    ret = mbedtls_mpi_read_binary(&Q.Y, PublicKeyY, 32);
//
//    if(ret != 0)
//        goto exit;
//
//    /* Z = 1 */
//
//    ret = mbedtls_mpi_lset(&Q.Z, 1);
//
//    if(ret != 0)
//        goto exit;
//
//    /* Signature r */
//
//    ret = mbedtls_mpi_read_binary( &r, signature, 32);
//
//    if(ret != 0)
//        goto exit;
//
//    /* Signature s */
//
//    ret = mbedtls_mpi_read_binary(&s, signature + 32, 32);
//
//    if(ret != 0)
//        goto exit;
//
//    /* Verify */
//
//    ret = mbedtls_ecdsa_verify(&grp, hash, 32, &Q, &r, &s);
//    printf("ret = %d\r\n", ret);
//
//exit:
//
//    mbedtls_ecp_group_free(&grp);
//
//    mbedtls_ecp_point_free(&Q);
//
//    mbedtls_mpi_free(&r);
//
//    mbedtls_mpi_free(&s);
//
//    return (ret == 0);
//}
//
//
//bool ECDSA_Verify(void)
//{
//
//	const FirmwareMetadata *meta = Metadata_Get();
//
//    uint8_t calculatedHash[32];
//
//    /* Calculate SHA256 of firmware */
//    mbedtls_sha256((uint8_t *)APP_START_ADDR,
//                  meta->firmwareSize,
//                  calculatedHash, 0);
//
//    /* Verify Signature */
//    if(!Crypto_VerifyECDSA(calculatedHash,
//                           meta->signature))
//    {
//        return false;
//    }
//    printf("ECDSA pass\r\n");
//    return true;
//}




/*
 * ecdsa.c
 *
 *  Created on: 1 Jul 2026
 *      Author: bala.v
 */


#include "config.h"
#include "metadata.h"

#include "ecdsa.h"
#include "public_key.h"

#include "mbedtls/ecdsa.h"
#include "mbedtls/ecp.h"
#include "mbedtls/bignum.h"
#include "mbedtls/sha256.h"


bool Crypto_VerifyECDSA(
        const uint8_t hash[32],
        const uint8_t signature[64])
{
    int ret;

    mbedtls_ecp_group grp;

    mbedtls_ecp_point Q;

    mbedtls_mpi r;
    mbedtls_mpi s;

    mbedtls_ecp_group_init(&grp);

    mbedtls_ecp_point_init(&Q);

    mbedtls_mpi_init(&r);
    mbedtls_mpi_init(&s);

    /* Load Curve */

    ret = mbedtls_ecp_group_load( &grp, MBEDTLS_ECP_DP_SECP256R1);

    if(ret != 0)
        goto exit;

    /* Public Key X */

    ret = mbedtls_mpi_read_binary(&Q.X, PublicKeyX, 32);

    if(ret != 0)
        goto exit;

    /* Public Key Y */

    ret = mbedtls_mpi_read_binary(&Q.Y, PublicKeyY, 32);

    if(ret != 0)
        goto exit;

    /* Z = 1 */

    ret = mbedtls_mpi_lset(&Q.Z, 1);

    if(ret != 0)
        goto exit;

    /* Signature r */

    ret = mbedtls_mpi_read_binary( &r, signature, 32);

    if(ret != 0)
        goto exit;

    /* Signature s */

    ret = mbedtls_mpi_read_binary(&s, signature + 32, 32);

    if(ret != 0)
        goto exit;

    /* Verify */

    ret = mbedtls_ecdsa_verify(&grp, hash, 32, &Q, &r, &s);
    printf("ret = %d\r\n", ret);

exit:

    mbedtls_ecp_group_free(&grp);

    mbedtls_ecp_point_free(&Q);

    mbedtls_mpi_free(&r);

    mbedtls_mpi_free(&s);

    return (ret == 0);
}


bool ECDSA_VerifyAt(uint32_t baseAddr, const FirmwareMetadata *meta)
{
    uint8_t calculatedHash[32];

    /* Calculate SHA256 of firmware at the given address */
    mbedtls_sha256((uint8_t *)baseAddr,
                  meta->firmwareSize,
                  calculatedHash, 0);

    /* Verify Signature */
    if(!Crypto_VerifyECDSA(calculatedHash,
                           meta->signature))
    {
        return false;
    }
    printf("ECDSA pass\r\n");
    return true;
}

//bool ECDSA_Verify(void)
//{
//    const FirmwareMetadata *meta = Metadata_Get();
//    return ECDSA_VerifyAt(APP_START_ADDR, meta);
//}
