/*
 * metadata.c
 *
 *  Created on: 29 Jun 2026
 *      Author: bala.v
 */


#include "metadata.h"
#include "config.h"
#include <stdio.h>
#include "stdbool.h"


//FirmwareMetadata fwMeta;

uint8_t testHash[32] =
{
    0xE7,0x0C,0xEB,0xAD,
    0xCC,0x19,0x80,0x28,
    0x19,0x4D,0xF1,0x69,
    0xAD,0x99,0x98,0x15,
    0x43,0x11,0x25,0x0D,
    0xC5,0x3F,0x64,0x36,
    0xE5,0x1D,0x88,0xEA,
    0x1E,0xE6,0x66,0xB7
};

const FirmwareMetadata *meta = NULL;

const FirmwareMetadata *Metadata_Get(void)
{
    /* Legacy single-slot accessor, kept only so old call sites still
     * compile. The dual-slot design reads metadata via
     * Slot_GetMetadataAddr(slot) instead - see boot_state.h. */
    return (const FirmwareMetadata *)SLOT_A_METADATA_ADDR;
}

bool Metadata_IsValid(void)
{
     FirmwareMetadata *meta = Metadata_Get();

    if(meta->magic != FW_MAGIC)
    {
        return false;
    }

    if(meta->firmwareSize == 0)
    {
        return false;
    }

    if(meta->firmwareSize > SLOT_METADATA_OFFSET)
    {
        return false;
    }

    return true;
}


void Metadata_Print(void)
{
    const FirmwareMetadata *meta = Metadata_Get();

    printf("Size of FirmwareMetadata = %u\r\n",
           (unsigned int)sizeof(FirmwareMetadata));


    printf("\n-----------------------------\r\n");

    printf("Magic        : %08lX\r\n", meta->magic);

    printf("Version      : %lu\r\n", meta->version);

    printf("FirmwareSize : %lu\r\n", meta->firmwareSize);

    printf("CRC32        : %08lX\r\n", meta->crc32);

    printf("IV           : ");

    for(int i=0;i<16;i++)
    {
        printf("%02X", meta->aes_iv[i]);
    }

    printf("\r\n");

    printf("SHA256 : ");

    for(int i=0;i<32;i++)
    {
        printf("%02X", meta->sha256[i]);
    }

    printf("\r\n");

    printf("Signature : ");

    for(int i=0;i<64;i++)
    {
        printf("%02X", meta->signature[i]);
    }

    printf("\r\n");

    printf("-----------------------------\r\n");
}












//
//FirmwareMetadata *fwMeta =
//        (FirmwareMetadata *)METADATA_ADDR;


//bool Metadata_IsValid(void)
//{
//	printf("Enter metadata valid\r\n");
//	 printf("%0x8l",fwMeta->magic);
//    if(fwMeta->magic != FW_MAGIC)
//    {
//    	return false;
//    }
//
//
//    printf("%0x8l",fwMeta->magic);
//    if(fwMeta->firmwareSize == 0)
//        return false;
//
//    if(fwMeta->firmwareSize > APP_SIZE)
//        return false;
//
//    printf("%0x8l",fwMeta->magic);
//    return true;
//}



//FirmwareMetadata fwMeta;
//
//void Metadata_Read(void)
//{
////    FirmwareMetadata *ptr =
////        (FirmwareMetadata *)METADATA_ADDR;
////
////    fwMeta = *ptr;
//
////	FirmwareMetadata *fwMeta =
////	        (FirmwareMetadata *)METADATA_ADDR;
//
//
//    	fwMeta .magic = FW_MAGIC;
//
//		fwMeta.version = 1;
//
//		fwMeta .firmwareSize = 16116;
//
//		fwMeta .crc32 = 0x702290B6;
//
//		memcpy(fwMeta.sha256, testHash, 32);
//
//}
//
//void Metadata_Print(void)
//{
//    printf("\r\n");
//    printf("========== Firmware ==========\r\n");
//
//    printf("Magic : 0x%08lX\r\n",fwMeta.magic);
//
//    printf("Version : %lu\r\n",
//           fwMeta.version);
//
//    printf("Size : %lu Bytes\r\n",
//           fwMeta.firmwareSize);
//
//    printf("CRC : 0x%08lX\r\n",
//           fwMeta.crc32);
//
//    printf("==============================\r\n");
//}
