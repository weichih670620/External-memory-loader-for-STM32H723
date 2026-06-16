/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    octospi.c
  * @brief   This file provides code for the configuration
  *          of the OCTOSPI instances.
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
/* Includes ------------------------------------------------------------------*/
#include "octospi.h"

/* USER CODE BEGIN 0 */
#define ERASE_TEST  1


#if ERASE_TEST==1

#define LOADER_OK   0x0
#define LOADER_FAIL 0x1


#endif

/* USER CODE END 0 */

OSPI_HandleTypeDef hospi1;

/* OCTOSPI1 init function */
void MX_OCTOSPI1_Init(void)
{

  /* USER CODE BEGIN OCTOSPI1_Init 0 */

  /* USER CODE END OCTOSPI1_Init 0 */

  OSPIM_CfgTypeDef sOspiManagerCfg = {0};

  /* USER CODE BEGIN OCTOSPI1_Init 1 */

  /* USER CODE END OCTOSPI1_Init 1 */
  hospi1.Instance = OCTOSPI1;
  hospi1.Init.FifoThreshold = 4;
  hospi1.Init.DualQuad = HAL_OSPI_DUALQUAD_DISABLE;
  hospi1.Init.MemoryType = HAL_OSPI_MEMTYPE_MICRON;
  hospi1.Init.DeviceSize = 23;//22;
  hospi1.Init.ChipSelectHighTime = 3;
  hospi1.Init.FreeRunningClock = HAL_OSPI_FREERUNCLK_DISABLE;
  hospi1.Init.ClockMode = HAL_OSPI_CLOCK_MODE_0;
  hospi1.Init.WrapSize = HAL_OSPI_WRAP_NOT_SUPPORTED;
  hospi1.Init.ClockPrescaler = 4;
  hospi1.Init.SampleShifting = HAL_OSPI_SAMPLE_SHIFTING_NONE;
  hospi1.Init.DelayHoldQuarterCycle = HAL_OSPI_DHQC_DISABLE;
  hospi1.Init.ChipSelectBoundary = 0;
  hospi1.Init.DelayBlockBypass = HAL_OSPI_DELAY_BLOCK_BYPASSED;
  hospi1.Init.MaxTran = 0;
  hospi1.Init.Refresh = 0;
  if (HAL_OSPI_Init(&hospi1) != HAL_OK)
  {
    Error_Handler();
  }
  sOspiManagerCfg.ClkPort = 1;
  sOspiManagerCfg.NCSPort = 1;
  sOspiManagerCfg.IOLowPort = HAL_OSPIM_IOPORT_1_LOW;
  if (HAL_OSPIM_Config(&hospi1, &sOspiManagerCfg, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN OCTOSPI1_Init 2 */

  /* USER CODE END OCTOSPI1_Init 2 */

}

void HAL_OSPI_MspInit(OSPI_HandleTypeDef* ospiHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};
  if(ospiHandle->Instance==OCTOSPI1)
  {
  /* USER CODE BEGIN OCTOSPI1_MspInit 0 */

  /* USER CODE END OCTOSPI1_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_OSPI;
    PeriphClkInitStruct.OspiClockSelection = RCC_OSPICLKSOURCE_D1HCLK;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
      Error_Handler();
    }

    /* OCTOSPI1 clock enable */
    __HAL_RCC_OCTOSPIM_CLK_ENABLE();
    __HAL_RCC_OSPI1_CLK_ENABLE();

    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOE_CLK_ENABLE();
    /**OCTOSPI1 GPIO Configuration
    PC3_C     ------> OCTOSPIM_P1_IO0
    PA1     ------> OCTOSPIM_P1_IO3
    PA3     ------> OCTOSPIM_P1_IO2
    PB0     ------> OCTOSPIM_P1_IO1
    PB2     ------> OCTOSPIM_P1_CLK
    PE11     ------> OCTOSPIM_P1_NCS
    */
    GPIO_InitStruct.Pin = GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_OCTOSPIM_P1;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_OCTOSPIM_P1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF6_OCTOSPIM_P1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF4_OCTOSPIM_P1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_OCTOSPIM_P1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_11;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF11_OCTOSPIM_P1;
    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /* USER CODE BEGIN OCTOSPI1_MspInit 1 */

  /* USER CODE END OCTOSPI1_MspInit 1 */
  }
}

void HAL_OSPI_MspDeInit(OSPI_HandleTypeDef* ospiHandle)
{

  if(ospiHandle->Instance==OCTOSPI1)
  {
  /* USER CODE BEGIN OCTOSPI1_MspDeInit 0 */

  /* USER CODE END OCTOSPI1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_OCTOSPIM_CLK_DISABLE();
    __HAL_RCC_OSPI1_CLK_DISABLE();

    /**OCTOSPI1 GPIO Configuration
    PC3_C     ------> OCTOSPIM_P1_IO0
    PA1     ------> OCTOSPIM_P1_IO3
    PA3     ------> OCTOSPIM_P1_IO2
    PB0     ------> OCTOSPIM_P1_IO1
    PB2     ------> OCTOSPIM_P1_CLK
    PE11     ------> OCTOSPIM_P1_NCS
    */
    HAL_GPIO_DeInit(GPIOC, GPIO_PIN_3);

    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_1|GPIO_PIN_3);

    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_0|GPIO_PIN_2);

    HAL_GPIO_DeInit(GPIOE, GPIO_PIN_11);

  /* USER CODE BEGIN OCTOSPI1_MspDeInit 1 */

  /* USER CODE END OCTOSPI1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

int ospi_cmd_only(uint8_t cmd) {
    OSPI_RegularCmdTypeDef c = {0};
    c.OperationType        = HAL_OSPI_OPTYPE_COMMON_CFG;
    c.FlashId              = HAL_OSPI_FLASH_ID_1;
    c.InstructionMode      = HAL_OSPI_INSTRUCTION_1_LINE;
    c.InstructionSize      = HAL_OSPI_INSTRUCTION_8_BITS;
    c.InstructionDtrMode   = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
    c.Instruction          = cmd;
    c.AddressMode          = HAL_OSPI_ADDRESS_NONE;
    c.AlternateBytesMode   = HAL_OSPI_ALTERNATE_BYTES_NONE;
    c.DataMode             = HAL_OSPI_DATA_NONE;
    c.DummyCycles          = 0;
    c.DQSMode              = HAL_OSPI_DQS_DISABLE;
    c.SIOOMode             = HAL_OSPI_SIOO_INST_EVERY_CMD;
    if (HAL_OSPI_Command(&hospi1, &c, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -1;
    return 0;
}

static int ospi_read_reg(uint8_t cmd, uint8_t *val) {
    OSPI_RegularCmdTypeDef c = {0};
    c.OperationType        = HAL_OSPI_OPTYPE_COMMON_CFG;
    c.FlashId              = HAL_OSPI_FLASH_ID_1;
    c.InstructionMode      = HAL_OSPI_INSTRUCTION_1_LINE;
    c.InstructionSize      = HAL_OSPI_INSTRUCTION_8_BITS;
    c.InstructionDtrMode   = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
    c.Instruction          = cmd;
    c.AddressMode          = HAL_OSPI_ADDRESS_NONE;
    c.AlternateBytesMode   = HAL_OSPI_ALTERNATE_BYTES_NONE;
    c.DataMode             = HAL_OSPI_DATA_1_LINE;
    c.DataDtrMode          = HAL_OSPI_DATA_DTR_DISABLE;
    c.NbData               = 1;
    c.DummyCycles          = 0;
    c.DQSMode              = HAL_OSPI_DQS_DISABLE;
    c.SIOOMode             = HAL_OSPI_SIOO_INST_EVERY_CMD;
    if (HAL_OSPI_Command(&hospi1, &c, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -1;
    if (HAL_OSPI_Receive(&hospi1, val, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -1;
    return 0;
}

static int ospi_write_reg(uint8_t cmd, uint8_t val) {
    if (ospi_cmd_only(CMD_WRITE_ENABLE) != 0) return -1;
    OSPI_RegularCmdTypeDef c = {0};
    c.OperationType        = HAL_OSPI_OPTYPE_COMMON_CFG;
    c.FlashId              = HAL_OSPI_FLASH_ID_1;
    c.InstructionMode      = HAL_OSPI_INSTRUCTION_1_LINE;
    c.InstructionSize      = HAL_OSPI_INSTRUCTION_8_BITS;
    c.InstructionDtrMode   = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
    c.Instruction          = cmd;
    c.AddressMode          = HAL_OSPI_ADDRESS_NONE;
    c.AlternateBytesMode   = HAL_OSPI_ALTERNATE_BYTES_NONE;
    c.DataMode             = HAL_OSPI_DATA_1_LINE;
    c.DataDtrMode          = HAL_OSPI_DATA_DTR_DISABLE;
    c.NbData               = 1;
    c.DummyCycles          = 0;
    c.DQSMode              = HAL_OSPI_DQS_DISABLE;
    c.SIOOMode             = HAL_OSPI_SIOO_INST_EVERY_CMD;
    if (HAL_OSPI_Command(&hospi1, &c, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -1;
    if (HAL_OSPI_Transmit(&hospi1, &val, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -1;
    return 0;
}

#if 1//test
static int ospi_wait_busy(uint32_t timeout_ms)
{
    OSPI_RegularCmdTypeDef c = {0};
    uint8_t sr1;
    uint32_t tickstart;

    c.OperationType      = HAL_OSPI_OPTYPE_COMMON_CFG;
    c.FlashId            = HAL_OSPI_FLASH_ID_1;
    c.InstructionMode    = HAL_OSPI_INSTRUCTION_1_LINE;
    c.InstructionSize    = HAL_OSPI_INSTRUCTION_8_BITS;
    c.InstructionDtrMode = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
    c.Instruction        = CMD_READ_STATUS_REG1;
    c.AddressMode        = HAL_OSPI_ADDRESS_NONE;
    c.AlternateBytesMode = HAL_OSPI_ALTERNATE_BYTES_NONE;
    c.DataMode           = HAL_OSPI_DATA_1_LINE;
    c.DataDtrMode        = HAL_OSPI_DATA_DTR_DISABLE;
    c.NbData             = 1;
    c.DummyCycles        = 0;
    c.DQSMode            = HAL_OSPI_DQS_DISABLE;
    c.SIOOMode           = HAL_OSPI_SIOO_INST_EVERY_CMD;

    tickstart = HAL_GetTick();

    while ((HAL_GetTick() - tickstart) < timeout_ms)
    {
        if (HAL_OSPI_Command(&hospi1, &c, OSPI_TIMEOUT_DEFAULT) != HAL_OK)
        {
            return -1;
        }

        if (HAL_OSPI_Receive(&hospi1, &sr1, OSPI_TIMEOUT_DEFAULT) != HAL_OK)
        {
            return -1;
        }

        /* Busy Bit = 0 */
        if ((sr1 & SR1_BUSY) == 0)
        {
            return 0;
        }

        HAL_Delay(2);
    }

    return -1;  /* Timeout */
}
static int ospi_write_enable(void)
{
    uint8_t sr1;
    uint32_t tickstart;

    if (ospi_cmd_only(CMD_WRITE_ENABLE) != 0)
        return -1;

    OSPI_RegularCmdTypeDef c = {0};

    c.OperationType      = HAL_OSPI_OPTYPE_COMMON_CFG;
    c.FlashId            = HAL_OSPI_FLASH_ID_1;
    c.InstructionMode    = HAL_OSPI_INSTRUCTION_1_LINE;
    c.InstructionSize    = HAL_OSPI_INSTRUCTION_8_BITS;
    c.InstructionDtrMode = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
    c.Instruction        = CMD_READ_STATUS_REG1;
    c.AddressMode        = HAL_OSPI_ADDRESS_NONE;
    c.AlternateBytesMode = HAL_OSPI_ALTERNATE_BYTES_NONE;
    c.DataMode           = HAL_OSPI_DATA_1_LINE;
    c.DataDtrMode        = HAL_OSPI_DATA_DTR_DISABLE;
    c.NbData             = 1;
    c.DummyCycles        = 0;
    c.DQSMode            = HAL_OSPI_DQS_DISABLE;
    c.SIOOMode           = HAL_OSPI_SIOO_INST_EVERY_CMD;

    tickstart = HAL_GetTick();

    while ((HAL_GetTick() - tickstart) < 1000)
    {
        if (HAL_OSPI_Command(&hospi1, &c, OSPI_TIMEOUT_DEFAULT) != HAL_OK)
            return -1;

        if (HAL_OSPI_Receive(&hospi1, &sr1, OSPI_TIMEOUT_DEFAULT) != HAL_OK)
            return -1;

        /* WEL(Bit1) = 1 */
        if (sr1 & SR1_WEL)
            return 0;

        HAL_Delay(2);
    }
    return -1; /* Timeout */
}

#else
static int ospi_wait_busy(uint32_t timeout_ms) {
    OSPI_RegularCmdTypeDef c = {0};
    OSPI_AutoPollingTypeDef p = {0};
    c.OperationType        = HAL_OSPI_OPTYPE_COMMON_CFG;
    c.FlashId              = HAL_OSPI_FLASH_ID_1;
    c.InstructionMode      = HAL_OSPI_INSTRUCTION_1_LINE;
    c.InstructionSize      = HAL_OSPI_INSTRUCTION_8_BITS;
    c.InstructionDtrMode   = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
    c.Instruction          = CMD_READ_STATUS_REG1;
    c.AddressMode          = HAL_OSPI_ADDRESS_NONE;
    c.AlternateBytesMode   = HAL_OSPI_ALTERNATE_BYTES_NONE;
    c.DataMode             = HAL_OSPI_DATA_1_LINE;
    c.DataDtrMode          = HAL_OSPI_DATA_DTR_DISABLE;
    c.DummyCycles          = 0;
    c.DQSMode              = HAL_OSPI_DQS_DISABLE;
    c.SIOOMode             = HAL_OSPI_SIOO_INST_EVERY_CMD;
    if (HAL_OSPI_Command(&hospi1, &c, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -1;
    p.Match           = 0;
    p.Mask            = SR1_BUSY;
    p.MatchMode       = HAL_OSPI_MATCH_MODE_AND;
    p.Interval        = 0x10;
    p.AutomaticStop   = HAL_OSPI_AUTOMATIC_STOP_ENABLE;
    if (HAL_OSPI_AutoPolling(&hospi1, &p, timeout_ms) != HAL_OK) return -1;
    return 0;
}
static int ospi_write_enable(void) {
    if (ospi_cmd_only(CMD_WRITE_ENABLE) != 0) return -1;
    OSPI_RegularCmdTypeDef c = {0};
    OSPI_AutoPollingTypeDef p = {0};
    c.OperationType        = HAL_OSPI_OPTYPE_COMMON_CFG;
    c.FlashId              = HAL_OSPI_FLASH_ID_1;
    c.InstructionMode      = HAL_OSPI_INSTRUCTION_1_LINE;
    c.InstructionSize      = HAL_OSPI_INSTRUCTION_8_BITS;
    c.InstructionDtrMode   = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
    c.Instruction          = CMD_READ_STATUS_REG1;
    c.AddressMode          = HAL_OSPI_ADDRESS_NONE;
    c.AlternateBytesMode   = HAL_OSPI_ALTERNATE_BYTES_NONE;
    c.DataMode             = HAL_OSPI_DATA_1_LINE;
    c.DataDtrMode          = HAL_OSPI_DATA_DTR_DISABLE;
    c.DummyCycles          = 0;
    c.DQSMode              = HAL_OSPI_DQS_DISABLE;
    c.SIOOMode             = HAL_OSPI_SIOO_INST_EVERY_CMD;
    if (HAL_OSPI_Command(&hospi1, &c, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -1;
    p.Match           = SR1_WEL;
    p.Mask            = SR1_WEL;
    p.MatchMode       = HAL_OSPI_MATCH_MODE_AND;
    p.Interval        = 0x10;
    p.AutomaticStop   = HAL_OSPI_AUTOMATIC_STOP_ENABLE;
    if (HAL_OSPI_AutoPolling(&hospi1, &p, 100) != HAL_OK) return -1;
    return 0;
}


#endif


/* 設定 SR2 QE bit (NVM, 寫過就保留). 目前 driver 用 1-line read/write 不需要 QE,
 * 但 bootloader memory-mapped XIP 模式之後可能要用 4-line, 先保留這 helper. */
static int ospi_enable_quad(void) {
    uint8_t sr2 = 0;
    if (ospi_read_reg(CMD_READ_STATUS_REG2, &sr2) != 0) return -1;
    if (sr2 & SR2_QE) return 0;
    return ospi_write_reg(CMD_WRITE_STATUS_REG2, sr2 | SR2_QE);
}

int OSPI_Read(uint32_t offset, uint8_t *buf, uint32_t len) {
    //if (!s_inited) return -1;
    //if (s_mem_mapped) return -2;
    if (offset + len > OSPI_FLASH_TOTAL_SIZE) return -3;

    OSPI_RegularCmdTypeDef c = {0};
    c.OperationType        = HAL_OSPI_OPTYPE_COMMON_CFG;
    c.FlashId              = HAL_OSPI_FLASH_ID_1;
    c.InstructionMode      = HAL_OSPI_INSTRUCTION_1_LINE;
    c.InstructionSize      = HAL_OSPI_INSTRUCTION_8_BITS;
    c.InstructionDtrMode   = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
    /* 用 1-line read (0x03) 暫時排除 Quad read 訊號 timing 問題 (PA3/PA1 訊號 skew).
     * 之後若要 throughput 可換 0x6B (QUAD_OUTPUT_FAST_READ) + 8 dummy. */
    c.Instruction          = 0x03;       /* Read Data — 1-line, no dummy, max ~50MHz */
    c.AddressMode          = HAL_OSPI_ADDRESS_1_LINE;
    c.AddressSize          = HAL_OSPI_ADDRESS_24_BITS;
    c.AddressDtrMode       = HAL_OSPI_ADDRESS_DTR_DISABLE;
    c.Address              = offset;
    c.AlternateBytesMode   = HAL_OSPI_ALTERNATE_BYTES_NONE;
    c.DataMode             = HAL_OSPI_DATA_1_LINE;
    c.DataDtrMode          = HAL_OSPI_DATA_DTR_DISABLE;
    c.NbData               = len;
    c.DummyCycles          = 0;
    c.DQSMode              = HAL_OSPI_DQS_DISABLE;
    c.SIOOMode             = HAL_OSPI_SIOO_INST_EVERY_CMD;
    if (HAL_OSPI_Command(&hospi1, &c, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -4;
    if (HAL_OSPI_Receive(&hospi1, buf, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -5;
    return 0;
}

int OSPI_WritePage(uint32_t offset, const uint8_t *buf, uint32_t len) {
    //if (!s_inited) return -1;
    //if (s_mem_mapped) return -2;
    if (len == 0 || len > OSPI_FLASH_PAGE_SIZE) return -3;
    if (offset + len > OSPI_FLASH_TOTAL_SIZE) return -3;
    if ((offset & (OSPI_FLASH_PAGE_SIZE - 1)) + len > OSPI_FLASH_PAGE_SIZE) return -4;

    if (ospi_write_enable() != 0) return -5;

    OSPI_RegularCmdTypeDef c = {0};
    c.OperationType        = HAL_OSPI_OPTYPE_COMMON_CFG;
    c.FlashId              = HAL_OSPI_FLASH_ID_1;
    c.InstructionMode      = HAL_OSPI_INSTRUCTION_1_LINE;
    c.InstructionSize      = HAL_OSPI_INSTRUCTION_8_BITS;
    c.InstructionDtrMode   = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
    c.Instruction          = CMD_PAGE_PROGRAM;  /* 0x02: 1-line page program (穩定，不靠 Quad write) */
    c.AddressMode          = HAL_OSPI_ADDRESS_1_LINE;
    c.AddressSize          = HAL_OSPI_ADDRESS_24_BITS;
    c.AddressDtrMode       = HAL_OSPI_ADDRESS_DTR_DISABLE;
    c.Address              = offset;
    c.AlternateBytesMode   = HAL_OSPI_ALTERNATE_BYTES_NONE;
    c.DataMode             = HAL_OSPI_DATA_1_LINE;
    c.DataDtrMode          = HAL_OSPI_DATA_DTR_DISABLE;
    c.NbData               = len;
    c.DummyCycles          = 0;
    c.DQSMode              = HAL_OSPI_DQS_DISABLE;
    c.SIOOMode             = HAL_OSPI_SIOO_INST_EVERY_CMD;
    if (HAL_OSPI_Command(&hospi1, &c, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -6;
    if (HAL_OSPI_Transmit(&hospi1, (uint8_t *)buf, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -7;
    if (ospi_wait_busy(100) != 0) return -8;
    return 0;
}

int OSPI_Write(uint32_t offset, const uint8_t *buf, uint32_t len) {
    while (len > 0) {
        uint32_t page_off = offset & (OSPI_FLASH_PAGE_SIZE - 1);
        uint32_t chunk = OSPI_FLASH_PAGE_SIZE - page_off;
        if (chunk > len) chunk = len;
        int r = OSPI_WritePage(offset, buf, chunk);
        if (r != 0) return r;
        offset += chunk;
        buf += chunk;
        len -= chunk;
    }
    return 0;
}

int OSPI_EraseSector(uint32_t offset) {
    //if (!s_inited) return -1;
    //if (s_mem_mapped) return -2;
    if (offset & (OSPI_FLASH_SECTOR_SIZE - 1)) return -3;
    if (offset >= OSPI_FLASH_TOTAL_SIZE) return -3;

    if (ospi_write_enable() != 0) return -4;
    OSPI_RegularCmdTypeDef c = {0};
    c.OperationType        = HAL_OSPI_OPTYPE_COMMON_CFG;
    c.FlashId              = HAL_OSPI_FLASH_ID_1;
    c.InstructionMode      = HAL_OSPI_INSTRUCTION_1_LINE;
    c.InstructionSize      = HAL_OSPI_INSTRUCTION_8_BITS;
    c.InstructionDtrMode   = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
    c.Instruction          = CMD_SECTOR_ERASE_4KB;
    c.AddressMode          = HAL_OSPI_ADDRESS_1_LINE;
    c.AddressSize          = HAL_OSPI_ADDRESS_24_BITS;
    c.AddressDtrMode       = HAL_OSPI_ADDRESS_DTR_DISABLE;
    c.Address              = offset;
    c.AlternateBytesMode   = HAL_OSPI_ALTERNATE_BYTES_NONE;
    c.DataMode             = HAL_OSPI_DATA_NONE;
    c.DummyCycles          = 0;
    c.DQSMode              = HAL_OSPI_DQS_DISABLE;
    c.SIOOMode             = HAL_OSPI_SIOO_INST_EVERY_CMD;
    if (HAL_OSPI_Command(&hospi1, &c, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -5;
    if (ospi_wait_busy(500) != 0) return -6;
    return 0;
}

int OSPI_EraseBlock(uint32_t offset) {
    //if (!s_inited) return -1;
    //if (s_mem_mapped) return -2;
    if (offset & (OSPI_FLASH_BLOCK_SIZE - 1)) return -3;
    if (offset >= OSPI_FLASH_TOTAL_SIZE) return -3;

    if (ospi_write_enable() != 0) return -4;
    OSPI_RegularCmdTypeDef c = {0};
    c.OperationType        = HAL_OSPI_OPTYPE_COMMON_CFG;
    c.FlashId              = HAL_OSPI_FLASH_ID_1;
    c.InstructionMode      = HAL_OSPI_INSTRUCTION_1_LINE;
    c.InstructionSize      = HAL_OSPI_INSTRUCTION_8_BITS;
    c.InstructionDtrMode   = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
    c.Instruction          = CMD_BLOCK_ERASE_64KB;
    c.AddressMode          = HAL_OSPI_ADDRESS_1_LINE;
    c.AddressSize          = HAL_OSPI_ADDRESS_24_BITS;
    c.AddressDtrMode       = HAL_OSPI_ADDRESS_DTR_DISABLE;
    c.Address              = offset;
    c.AlternateBytesMode   = HAL_OSPI_ALTERNATE_BYTES_NONE;
    c.DataMode             = HAL_OSPI_DATA_NONE;
    c.DummyCycles          = 0;
    c.DQSMode              = HAL_OSPI_DQS_DISABLE;
    c.SIOOMode             = HAL_OSPI_SIOO_INST_EVERY_CMD;
    if (HAL_OSPI_Command(&hospi1, &c, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -5;
    if (ospi_wait_busy(2000) != 0) return -6;
    return 0;
}

/**
 * 底層驅動：W25Q64 全晶片擦除
 * 返回值: 0 成功, 負數為失敗代碼
 */
int OSPI_EraseChip(void) {
	#define WAIT_UNTIL_ERASE_DONE_MAX_TIME  100000

    // 檢查寫入使能 (Write Enable) 是否成功
    if (ospi_write_enable() != 0) return -4;

    OSPI_RegularCmdTypeDef c = {0};
    c.OperationType      = HAL_OSPI_OPTYPE_COMMON_CFG;
    c.FlashId            = HAL_OSPI_FLASH_ID_1;
    c.InstructionMode    = HAL_OSPI_INSTRUCTION_1_LINE;
    c.InstructionSize    = HAL_OSPI_INSTRUCTION_8_BITS;
    c.InstructionDtrMode = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
    
    // W25Q64 的 Chip Erase 指令通常為 0xC7 (或 0x60 亦可)
    c.Instruction        = CHIP_ERASE_CMD;//0xC7; 
    
    // 全晶片擦除不需要帶入地址與資料
    c.AddressMode        = HAL_OSPI_ADDRESS_NONE;
    c.AlternateBytesMode = HAL_OSPI_ALTERNATE_BYTES_NONE;
    c.DataMode           = HAL_OSPI_DATA_NONE;
    c.DummyCycles        = 0;
    c.DQSMode            = HAL_OSPI_DQS_DISABLE;
    c.SIOOMode           = HAL_OSPI_SIOO_INST_EVERY_CMD;

    // 送出命令
    if (HAL_OSPI_Command(&hospi1, &c, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -5;

    // 重要：W25Q64 晶片全擦除耗時極長（典型值約 20 秒，最大可能到 100 秒）
    // 這裡傳入最大延遲時間防止超時失敗
    if (ospi_wait_busy(WAIT_UNTIL_ERASE_DONE_MAX_TIME) != 0) return -6;

    return 0;
}


int OSPI_EnterMemoryMapped(void) {
    //if (!s_inited) return -1;
    //if (s_mem_mapped) return 0;

    /* STM32H7 OCTOSPI memory-mapped 要求 hospi.State == CMD_CFG, 必須先配 WRITE_CFG
     * 再配 READ_CFG (HAL state machine: READ_CFG 在 WRITE_CMD_CFG 後才轉成 CMD_CFG).
     * 即使 XIP 唯讀也要配個 write cfg (用 page program 0x02). */
    OSPI_RegularCmdTypeDef c = {0};
    OSPI_MemoryMappedTypeDef mm = {0};

    /* WRITE cfg (dummy — XIP 不會真寫, 只為了讓 state 進 CMD_CFG) */
    c.OperationType        = HAL_OSPI_OPTYPE_WRITE_CFG;
    c.FlashId              = HAL_OSPI_FLASH_ID_1;
    c.InstructionMode      = HAL_OSPI_INSTRUCTION_1_LINE;
    c.InstructionSize      = HAL_OSPI_INSTRUCTION_8_BITS;
    c.InstructionDtrMode   = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
    c.Instruction          = CMD_PAGE_PROGRAM;   /* 0x02 */
    c.AddressMode          = HAL_OSPI_ADDRESS_1_LINE;
    c.AddressSize          = HAL_OSPI_ADDRESS_24_BITS;
    c.AddressDtrMode       = HAL_OSPI_ADDRESS_DTR_DISABLE;
    c.AlternateBytesMode   = HAL_OSPI_ALTERNATE_BYTES_NONE;
    c.DataMode             = HAL_OSPI_DATA_1_LINE;
    c.DataDtrMode          = HAL_OSPI_DATA_DTR_DISABLE;
    c.DummyCycles          = 0;
    c.DQSMode              = HAL_OSPI_DQS_DISABLE;
    c.SIOOMode             = HAL_OSPI_SIOO_INST_EVERY_CMD;
    if (HAL_OSPI_Command(&hospi1, &c, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -2;

    /* READ cfg — 1-line read (0x03), 跟 indirect read 一致, 穩定 (Quad 有 IO skew) */
    c.OperationType        = HAL_OSPI_OPTYPE_READ_CFG;
    c.Instruction          = 0x03;       /* Read Data, 1-line, no dummy */
    c.DummyCycles          = 0;
    if (HAL_OSPI_Command(&hospi1, &c, OSPI_TIMEOUT_DEFAULT) != HAL_OK) return -4;

    mm.TimeOutActivation = HAL_OSPI_TIMEOUT_COUNTER_DISABLE;
    if (HAL_OSPI_MemoryMapped(&hospi1, &mm) != HAL_OK) return -3;
    //s_mem_mapped = 1;
    return 0;
}

int OSPI_ExitMemoryMapped(void) {
    //if (!s_mem_mapped) return 0;
    HAL_OSPI_Abort(&hospi1);
    //s_mem_mapped = 0;
    return 0;
}

int OSPI_ReadJEDC(void)
{

	uint8_t id[3] = {0};
	HAL_StatusTypeDef st;
	
	OSPI_RegularCmdTypeDef c = {0};

	
	
	c.OperationType 	 = HAL_OSPI_OPTYPE_COMMON_CFG;
	c.FlashId			 = HAL_OSPI_FLASH_ID_1;
	c.InstructionMode	 = HAL_OSPI_INSTRUCTION_1_LINE;
	c.InstructionSize	 = HAL_OSPI_INSTRUCTION_8_BITS;
	c.InstructionDtrMode = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
	
	c.Instruction		 = CMD_JEDEC_ID;
	
	c.AddressMode		 = HAL_OSPI_ADDRESS_NONE;
	c.AlternateBytesMode = HAL_OSPI_ALTERNATE_BYTES_NONE;
	
	c.DataMode			 = HAL_OSPI_DATA_1_LINE;
	c.DataDtrMode		 = HAL_OSPI_DATA_DTR_DISABLE;
	
	c.NbData			 = 3;
	
	c.DummyCycles		 = 0;
	c.DQSMode			 = HAL_OSPI_DQS_DISABLE;
	c.SIOOMode			 = HAL_OSPI_SIOO_INST_EVERY_CMD;
	
	st = HAL_OSPI_Command(&hospi1,&c,1000);

	if(st != HAL_OK)
	{
		volatile uint32_t err = hospi1.ErrorCode;
		return -1;
	}
	
	st = HAL_OSPI_Receive(&hospi1,id,1000);
	
	if(st != HAL_OK)
	{
		volatile uint32_t err = hospi1.ErrorCode;
		return -2;
	}
	
	volatile uint32_t jedec =
		((uint32_t)id[0] << 16) |
		((uint32_t)id[1] << 8 ) |
		id[2];

	// 預期：JEDEC_ID[0] 應為 0xEF (Winbond)
    if (jedec != W25Q64JV_JEDEC_ID)
    {
		return -3;
    }	
	
	return 0;




}

#if ERASE_TEST==1

int SectorErase(uint32_t EraseStartAddress, uint32_t EraseEndAddress);
int MassErase(void);

/**
 * @brief   Sector erase.
 * @param   EraseStartAddress :  erase start address
 * @param   EraseEndAddress   :  erase end address
 * @retval  LOADER_OK = 1       : Operation succeeded
 * @retval  LOADER_FAIL = 0 : Operation failed
 */
int SectorErase(uint32_t EraseStartAddress, uint32_t EraseEndAddress) {
    uint32_t current_addr;
    
    // 遮罩掉 STM32 外部記憶體映射的高位元（例如 0x90000000），只保留 Flash 內部實際偏移量
    EraseStartAddress &= 0x0FFFFFFF;
    EraseEndAddress   &= 0x0FFFFFFF;

    // 確保地址對齊 4KB Sector 邊界（安全機制）
    EraseStartAddress &= ~(OSPI_FLASH_SECTOR_SIZE - 1);

    // 1. 退出記憶體映射模式（必須在暫存器配置模式下才能下擦除指令）
    if (OSPI_ExitMemoryMapped() != HAL_OK) {
		__set_PRIMASK(1); //disable interrupts
        return LOADER_FAIL;
    }

    // 不可以關閉中斷，會導致HAL底層時間計算失效
    __set_PRIMASK(0); // enable interrupts (如果你的流程需要)
    //__set_PRIMASK(1); // disable interrupts 

    current_addr = EraseStartAddress;

    // 2. 核心擦除迴圈
    while (current_addr < EraseEndAddress) {
        
        // 檢查條件：
        // a. 當前地址是否對齊 64KB Block 邊界？
        // b. 剩餘要擦除的範圍是否大於或等於 64KB？
        if (((current_addr & (OSPI_FLASH_BLOCK_SIZE - 1)) == 0) && 
            ((EraseEndAddress - current_addr) >= OSPI_FLASH_BLOCK_SIZE)) {
            
            // 使用 64KB Block Erase 大範圍擦除
            if (OSPI_EraseBlock(current_addr) != 0) {
                __set_PRIMASK(0); // 發生錯誤，恢復中斷
                return LOADER_FAIL;
            }
            current_addr += OSPI_FLASH_BLOCK_SIZE;
        } 
        else {
            // 使用 4KB Sector Erase 補齊邊緣
            if (OSPI_EraseSector(current_addr) != 0) {
                __set_PRIMASK(0); // 發生錯誤，恢復中斷
                return LOADER_FAIL;
            }
            current_addr += OSPI_FLASH_SECTOR_SIZE;
        }
    }

    // 3. 擦除完成，恢復中斷
    __set_PRIMASK(0); 
    return LOADER_OK;
}

/**
 * Description :
 * Mass erase of external flash area
 * Inputs    : none
 * outputs   : none
 * Note: W25Q64 全晶片擦除大約需要 20 ~ 100 秒，超時時間必須拉長。
 */
int MassErase(void) {

    // 1. 退出記憶體映射模式
    if (OSPI_ExitMemoryMapped() != HAL_OK) {
        return LOADER_FAIL;
    }

    // 不可以關閉中斷，會導致HAL底層時間計算失效
    //__set_PRIMASK(1); // disable interrupts 

    // 2. 執行全晶片擦除
    if (OSPI_EraseChip() != 0) {
        __set_PRIMASK(0); // 失敗時恢復中斷
        return LOADER_FAIL;
    }

    // 3. 擦除成功，恢復中斷
    __set_PRIMASK(0); // enable interrupts
    return LOADER_OK;
}



#endif


/* USER CODE END 1 */
