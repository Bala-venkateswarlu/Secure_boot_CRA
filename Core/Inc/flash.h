/*
 * flash.h
 *
 *  Created on: 29 Jun 2026
 *      Author: bala.v
 */

#ifndef INC_FLASH_H_
#define INC_FLASH_H_


#include <stdint.h>

#include "stm32f4xx_hal.h"
#include "main.h"

HAL_StatusTypeDef Flash_EraseSector(uint32_t sector);

HAL_StatusTypeDef Flash_WriteWord(
        uint32_t address,
        uint32_t data);

HAL_StatusTypeDef Flash_WriteBuffer(
        uint32_t address,
        uint8_t *buffer,
        uint32_t length);

void Flash_ReadBuffer(
        uint32_t address,
        uint8_t *buffer,
        uint32_t length);

#endif /* INC_FLASH_H_ */
