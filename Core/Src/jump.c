/*
 * jump.c
 *
 *  Created on: 29 Jun 2026
 *      Author: bala.v
 */

#include "main.h"

typedef void (*pFunction)(void);

void JumpToApplication(uint32_t address)
{

	printf("Application  jump is called \r\n");
    uint32_t appStack;
    uint32_t appResetHandler;
    pFunction appEntry;

    /* Read application stack pointer */
//    appStack = *(volatile uint32_t*)APP_START_ADDR;
    appStack = *(volatile uint32_t*)address;

    /* Read reset handler address */
//    appResetHandler = *(volatile uint32_t*)(APP_START_ADDR + 4);
    appResetHandler = *(volatile uint32_t*)(address + 4);

    appEntry = (pFunction)appResetHandler;

    /* Disable interrupts */
    __disable_irq();

    /* Stop SysTick */
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;

    /* Set main stack pointer */
    __set_MSP(appStack);

    /* Jump to application reset handler */
    appEntry();
}
