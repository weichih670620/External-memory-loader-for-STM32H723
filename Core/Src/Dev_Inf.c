/**
  ******************************************************************************
  * @file    Dev_Inf.c
  * @author  MCD Application Team
  * @brief   This file defines the structure containing informations about the 
  *          external flash memory MT25TL01 used by STM32CubeProgramer in 
  *          programming/erasing the device.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2021 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */

#include "Dev_Inf.h"
#include "octospi.h"

/* This structure containes information used by ST-LINK Utility to program and erase the device */
#if defined (__ICCARM__)
__root struct StorageInfo const StorageInfo  =  {
#else
struct StorageInfo const StorageInfo  =  {
#endif
   "NUCLEO-H723ZG_W25Q64", 	 		                // Device Name + EVAL Board name
   NOR_FLASH,                   					// Device Type
   0x90000000,                						// Device Start Address
   MEMORY_FLASH_SIZE,                 						// Device Size in 128 MBytes
   MEMORY_PAGE_SIZE,                    						// Programming Page Size 256Bytes
   0xFF,                       						// Initial Content of Erased Memory
// Specify Size and Address of Sectors (view example below)
   (MEMORY_FLASH_SIZE/MEMORY_SECTOR_SIZE), (uint32_t)MEMORY_SECTOR_SIZE, // Sector Num ,Sector Size
   0x00000000, 0x00000000,
}; 

