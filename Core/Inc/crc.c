///*
// * crc.c
// *
// *  Created on: 29 Jun 2026
// *      Author: bala.v
// */
//
//
//#include "crc.h"
//#include "metadata.h"
//#include "config.h"
//#include "stm32f4xx_hal.h"
//
//extern CRC_HandleTypeDef hcrc;
//extern FirmwareMetadata fwMeta;
////extern const FirmwareMetadata *meta ;
////extern const FirmwareMetadata *Metadata_Get(void);
//
////const FirmwareMetadata *meta;
//
//
//uint32_t data[2] = {0x12345678, 0x9ABCDEF0};
//
//uint32_t CRC_Calculate(uint32_t address, uint32_t size)
//{
////	printf("Size = %lu bytes\r\n", fwMeta.firmwareSize);
////	printf("Words = %lu\r\n", fwMeta.firmwareSize / 4);
//
////	uint8_t *p = (uint8_t *)APP_START_ADDR;
////	for(int i=0;i<fwMeta.firmwareSize;i++)
////	{
////	    printf("%02X ", p[i]);
////	}
//
//	const FirmwareMetadata *meta = Metadata_Get();
//    uint32_t crc;
//
////    crc = HAL_CRC_Calculate(&hcrc, (uint32_t *)address, size / 4);
//
//    crc = HAL_CRC_Calculate(&hcrc, (uint32_t *)address, meta->firmwareSize );
//
//
////     crc = HAL_CRC_Calculate(&hcrc,
////                                     data,
////                                     2);
//    return crc;
//}
//
//bool CRC_Verify(void)
//{
//
//	const FirmwareMetadata *meta = Metadata_Get();
//    uint32_t crc;
//
//    crc = CRC_Calculate(APP_START_ADDR, meta->firmwareSize);
//
////    printf("Stored CRC : 0x%08lX\r\n",
////            fwMeta.crc32);
//
//    printf("Calc CRC   : 0x%08lX\r\n",
//            crc);
//
//    if(crc == meta->crc32)
//    {
//        printf("CRC PASS\r\n");
//
//        return true;
//    }
//
//    printf("CRC FAIL\r\n");
//
//    return false;
//}
