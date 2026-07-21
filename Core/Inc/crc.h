/*
 * crc.h
 *
 *  Created on: 29 Jun 2026
 *      Author: bala.v
 */

#ifndef INC_CRC_H_
#define INC_CRC_H_

#include <stdint.h>
#include <stdbool.h>

void CRC_Init(void);

uint32_t CRC_Calculate(uint32_t address,
                       uint32_t size);

bool CRC_Verify(void);

#endif /* INC_CRC_H_ */
