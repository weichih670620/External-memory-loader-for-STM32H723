/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    octospi.h
  * @brief   This file contains all the function prototypes for
  *          the octospi.c file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __OCTOSPI_H__
#define __OCTOSPI_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern OSPI_HandleTypeDef hospi1;

/* USER CODE BEGIN Private defines */
/* W25Q64JV 規格 */
#define OSPI_FLASH_SIZE_BITS      26          /* 2^26 = 64MB? NO - W25Q64JV = 8MB = 2^23, addr bits = 23 */
                                              /* 但 HAL_OSPI_Init 要求 FlashSize = log2(size_bytes) - 1
                                               *  8MB = 2^23 → 23 - 1 = 22 */
#define OSPI_FLASH_HAL_SIZE       22
#define OSPI_FLASH_SECTOR_SIZE    4096/2        /* 4KB sector erase */
#define OSPI_FLASH_BLOCK_SIZE     65536       /* 64KB block erase */
#define OSPI_FLASH_PAGE_SIZE      256         /* 256B page program */
#define OSPI_FLASH_TOTAL_SIZE     (8 * 1024 * 1024)

/* 邏輯區段 (按 spec docs) — offset 在 W25Q64 內部位址 */
#define OSPI_OFFSET_APP1          0x000000    /* 2MB */
#define OSPI_OFFSET_DATA_BACKUP   0x200000    /* 128KB */
#define OSPI_OFFSET_OTA_CACHE     0x220000    /* 2MB */
#define OSPI_OFFSET_USER_ASSETS   0x420000    /* ~3.8MB */

#define OSPI_SIZE_APP1            (2 * 1024 * 1024)
#define OSPI_SIZE_DATA_BACKUP     (128 * 1024)
#define OSPI_SIZE_OTA_CACHE       (2 * 1024 * 1024)

/* Memory-mapped base address (bootloader 跳 APP1 用) */
#define OSPI_MEMORY_MAPPED_BASE   0x90000000UL

/*W25Q64JV commands */
#define CHIP_ERASE_CMD 0xC7
#define READ_STATUS_REG_CMD 0x05
#define WRITE_ENABLE_CMD 0x06
#define VOLATILE_SR_WRITE_ENABLE             0x50
#define READ_STATUS_REG2_CMD 0x35
#define WRITE_STATUS_REG2_CMD 0x31
#define READ_STATUS_REG3_CMD 0x15
#define WRITE_STATUS_REG3_CMD                0x11
#define SECTOR_ERASE_CMD 0x20
#define BLOCK_ERASE_CMD 0xD8
#define QUAD_IN_FAST_PROG_CMD 0x32
#define FAST_PROG_CMD 0x02
#define QUAD_OUT_FAST_READ_CMD 0x6B
#define DUMMY_CLOCK_CYCLES_READ_QUAD 8
#define QUAD_IN_OUT_FAST_READ_CMD 0xEB
#define RESET_ENABLE_CMD 0x66
#define RESET_EXECUTE_CMD 0x99

#define CMD_WRITE_ENABLE           0x06
#define CMD_READ_STATUS_REG1       0x05
#define CMD_PAGE_PROGRAM           0x02
#define CMD_QUAD_PAGE_PROGRAM      0x32
#define CMD_QUAD_OUTPUT_FAST_READ  0x6B
#define CMD_SECTOR_ERASE_4KB       0x20
#define CMD_BLOCK_ERASE_64KB       0xD8
#define CMD_JEDEC_ID               0x9F
#define CMD_READ_STATUS_REG2       0x35
#define CMD_WRITE_STATUS_REG2      0x31
#define CMD_RESET_ENABLE           0x66
#define CMD_RESET_DEVICE           0x99

#define W25Q64JV_JEDEC_ID          0xEF4017

#define SR1_BUSY                   0x01
#define SR1_WEL                    0x02
#define SR2_QE                     0x02

#define OSPI_TIMEOUT_DEFAULT       1000

/*W25Q64 memory parameters*/
#define MEMORY_FLASH_SIZE				0x800000 /* 64Mbit =>8Mbyte */
#define MEMORY_BLOCK_SIZE				0x10000   /*  blocks of 64KBytes */
#define MEMORY_SECTOR_SIZE				0x1000    /* 4kBytes */
#define MEMORY_PAGE_SIZE				0x100     /* 256 bytes */

#define SECTORS_COUNT  2048 //100


/* USER CODE END Private defines */

void MX_OCTOSPI1_Init(void);

/* USER CODE BEGIN Prototypes */
/* ===== API ===== */

/* 初始化 QSPI + 偵測 chip (JEDEC ID = 0xEF4017 for W25Q64JV).
 * 回傳 0 成功，<0 失敗。 */
int OSPI_Init(void);

/* 讀 N bytes from QSPI offset 到 RAM buffer.
 * Indirect mode；不需 memory-mapped 啟用。 */
int OSPI_Read(uint32_t offset, uint8_t *buf, uint32_t len);

/* 寫 page (最多 256B，跨 page boundary 不允許).
 * Caller 要先確保該 sector 已 erase。 */
int OSPI_WritePage(uint32_t offset, const uint8_t *buf, uint32_t len);

/* 連續寫 (內部處理 page boundary). Buffer 在 RAM. */
int OSPI_Write(uint32_t offset, const uint8_t *buf, uint32_t len);

/* Erase 4KB sector. offset 必須 4KB-aligned. */
int OSPI_EraseSector(uint32_t offset);

/* Erase 64KB block. offset 必須 64KB-aligned. */
int OSPI_EraseBlock(uint32_t offset);

/* 進 memory-mapped mode (給 bootloader 跳 APP1 / XIP 用).
 * 進入後 OSPI_Read/Write/Erase 都會 fail — 要先 OSPI_ExitMemoryMapped() */
int OSPI_EnterMemoryMapped(void);

/* 退出 memory-mapped 回到 indirect mode (寫 / erase 前需要) */
int OSPI_ExitMemoryMapped(void);

/* Debug: dump driver internal state + OCTOSPI registers via UART */
void OSPI_DumpState(void);

int OSPI_ReadJEDC(void);

int OSPI_EraseChip(void);

int ospi_cmd_only(uint8_t cmd) ;



/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __OCTOSPI_H__ */

