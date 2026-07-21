/*
 * metadata.h
 *
 *  Created on: 29 Jun 2026
 *      Author: bala.v
 */

#ifndef INC_METADATA_H_
#define INC_METADATA_H_

#include <stdint.h>
#include "stdbool.h"

#define FW_MAGIC 0x5AA55AA5

typedef struct
{
    uint32_t magic;

    uint32_t version;

    uint32_t firmwareSize;

    uint32_t crc32;

    uint8_t sha256[32];

    uint8_t signature[64];

    uint8_t aes_iv[16];

//    uint32_t reserved[16];

}FirmwareMetadata;


//FirmwareMetadata fwMeta;

extern const FirmwareMetadata *meta;

const FirmwareMetadata *Metadata_Get(void);
bool Metadata_IsValid(void);
void Metadata_Print(void);

void Metadata_Read(void);



#endif /* INC_METADATA_H_ */
