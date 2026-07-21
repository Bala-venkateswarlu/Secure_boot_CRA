/*
 * flash.c
 *
 *  Created on: 29 Jun 2026
 *      Author: bala.v
 */


#include "flash.h"
#include "stm32f4xx_hal.h"
#include "main.h"
#include "stm32f4xx_hal_def.h"

HAL_StatusTypeDef Flash_WriteWord(
        uint32_t address,
        uint32_t data)
{
    HAL_FLASH_Unlock();

    HAL_StatusTypeDef status;

    status =
        HAL_FLASH_Program(
            FLASH_TYPEPROGRAM_WORD,
            address,
            data);

    HAL_FLASH_Lock();

    return status;
}

//Buffer write
HAL_StatusTypeDef Flash_WriteBuffer(
        uint32_t address,
        uint8_t *buffer,
        uint32_t length)
{
    HAL_FLASH_Unlock();

    for(uint32_t i=0;i<length;i+=4)
    {
        uint32_t word=
            *(uint32_t *)(buffer+i);

        if(HAL_FLASH_Program(
            FLASH_TYPEPROGRAM_WORD,
            address+i,
            word)!=HAL_OK)
        {
            HAL_FLASH_Lock();

            return HAL_ERROR;
        }
    }

    HAL_FLASH_Lock();

    return HAL_OK;
}

void Flash_ReadBuffer(
        uint32_t address,
        uint8_t *buffer,
        uint32_t length)
{
    memcpy(buffer,
          (uint8_t*)address,
          length);
}

HAL_StatusTypeDef Flash_EraseSector(uint32_t sector)
{
    FLASH_EraseInitTypeDef erase;

    uint32_t error;

    erase.TypeErase =
        FLASH_TYPEERASE_SECTORS;

    erase.VoltageRange =
        FLASH_VOLTAGE_RANGE_3;

    erase.Sector = sector;

    erase.NbSectors = 1;

    HAL_FLASH_Unlock();

    HAL_StatusTypeDef status =
        HAL_FLASHEx_Erase(
            &erase,
            &error);

    HAL_FLASH_Lock();

    return status;
}

