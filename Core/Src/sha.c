///*
// * sha.c
// *
// *  Created on: 30 Jun 2026
// *      Author: bala.v
// */
//
//
//#include "sha.h"
//#include "metadata.h"
//#include "config.h"
//
//#include "mbedtls/sha256.h"
//
////extern FirmwareMetadata fwMeta;
//
//bool SHA_Verify(void)
//{
//
//	const FirmwareMetadata *meta = Metadata_Get();
//    uint8_t hash[32];
//
////    mbedtls_sha256((const unsigned char *)APP_START_ADDR, fwMeta.firmwareSize, hash, 0);
//
//    mbedtls_sha256((const unsigned char *)APP_START_ADDR, meta->firmwareSize, hash, 0);
//
//
//    printf("Generated SHA: ");
//    for (int i = 0; i < 32; i++)
//    {
//        printf("%02x", hash[i]);
//    }
//    printf("\r\n");
//
//
////    if(memcmp(hash, fwMeta.sha256, 32) == 0)
//	if(memcmp(hash, meta->sha256, 32) == 0)
//
//    {
//    	printf("SHA Passed\r\n");
//        return true;
//    }
//
//    return false;
//}



/*
 * sha.c
 *
 *  Created on: 30 Jun 2026
 *      Author: bala.v
 */

#include "sha.h"
#include "metadata.h"
#include "config.h"

#include "mbedtls/sha256.h"

bool SHA_VerifyAt(uint32_t baseAddr, const FirmwareMetadata *meta)
{
    uint8_t hash[32];

    mbedtls_sha256((const unsigned char *)baseAddr, meta->firmwareSize, hash, 0);

    printf("Generated SHA: ");
    for (int i = 0; i < 32; i++)
    {
        printf("%02x", hash[i]);
    }
    printf("\r\n");

    if (memcmp(hash, meta->sha256, 32) == 0)
    {
        printf("SHA Passed\r\n");
        return true;
    }

    return false;
}

//bool SHA_Verify(void)
//{
//    const FirmwareMetadata *meta = Metadata_Get();
//    return SHA_VerifyAt(APP_START_ADDR, meta);
//}
