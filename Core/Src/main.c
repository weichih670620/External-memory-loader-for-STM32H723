/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "memorymap.h"
#include "octospi.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdbool.h>
#include "stm32h7xx_hal_def.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

COM_InitTypeDef BspCOMInit;

/* USER CODE BEGIN PV */
bool bstart_test=false;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MPU_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void BSP_PB_Callback(Button_TypeDef Button)
{
	if(bstart_test) bstart_test=false;
	else            bstart_test=true;

}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MPU Configuration--------------------------------------------------------*/
  MPU_Config();

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_OCTOSPI1_Init();
  /* USER CODE BEGIN 2 */
  #define EXT_MEM_ADDR 0x90000000
  extern int SectorErase(uint32_t EraseStartAddress, uint32_t EraseEndAddress);
  extern int MassErase(void);
  uint8_t buffer_test[OSPI_FLASH_PAGE_SIZE];
  uint32_t var = 0;


  for (var = 0; var < OSPI_FLASH_PAGE_SIZE; var++) 
  {
	  buffer_test[var] = (var & 0xff);
  }
    ospi_cmd_only(CMD_RESET_ENABLE);
    ospi_cmd_only(CMD_RESET_DEVICE);
    HAL_Delay(1);
  	/*if (OSPI_EraseChip() != HAL_OK) 
  	{
		while (1)
			  ;  //breakpoint - error detected
  	}*/
  	/*if(MassErase()!= HAL_OK)
	  	while (1);*/

	if (SectorErase(EXT_MEM_ADDR,  
	              (EXT_MEM_ADDR+(SECTORS_COUNT* MEMORY_SECTOR_SIZE))-1)!= HAL_OK) 
	  {
		if (SectorErase(EXT_MEM_ADDR,  
	              (EXT_MEM_ADDR+(SECTORS_COUNT* MEMORY_SECTOR_SIZE))-1)!= HAL_OK) 
		  	while (1)
			  ;  //breakpoint - error detected

	  }
	
	for (var = 0; var < SECTORS_COUNT; var++) 
	{
  
	  /*if (OSPI_EraseSector(var * MEMORY_SECTOR_SIZE) != HAL_OK) 
	  {
  		  if (OSPI_EraseSector(var * MEMORY_SECTOR_SIZE) != HAL_OK)	
		  	while (1)
			  ;  //breakpoint - error detected
	  }*/
	  /*if (SectorErase(EXT_MEM_ADDR+(var * MEMORY_SECTOR_SIZE),  
	              (EXT_MEM_ADDR+((var+1) * MEMORY_SECTOR_SIZE))-1)!= HAL_OK) 
	  {
		if (SectorErase(EXT_MEM_ADDR+(var * MEMORY_SECTOR_SIZE),  
	              (EXT_MEM_ADDR+((var+1) * MEMORY_SECTOR_SIZE))-1)!= HAL_OK) 
		  	while (1)
			  ;  //breakpoint - error detected

	  }*/
	  
  
	  if (OSPI_WritePage(var * MEMORY_SECTOR_SIZE,buffer_test, sizeof(buffer_test)) != HAL_OK) 
	  {
  
		  while (1)
			  ;  //breakpoint - error detected
	  }
  
	}
  
	if (OSPI_EnterMemoryMapped() != HAL_OK) 
	{
  
	  while (1)
		  ; //breakpoint - error detected
	}
    /*NOTE: MPU須開放0x90000000 的記憶體區域存取否則會觸發MemManage_Handler()*/
	for (var = 0; var < SECTORS_COUNT; var++) 
	{
	  if (memcmp(buffer_test,
				 (const uint8_t*) (0x90000000 + var * MEMORY_SECTOR_SIZE),
				 OSPI_FLASH_PAGE_SIZE) != 0)  
	  {
		  while (1)
			  ;  //breakpoint - error detected - otherwise QSPI works properly
	  }
	} 
  /* USER CODE END 2 */
#if 0
  /* Initialize leds */
  BSP_LED_Init(LED_GREEN);
  BSP_LED_Init(LED_YELLOW);
  BSP_LED_Init(LED_RED);

  /* Initialize USER push-button, will be used to trigger an interrupt each time it's pressed.*/
  BSP_PB_Init(BUTTON_USER, BUTTON_MODE_EXTI);

  /* Initialize COM1 port (115200, 8 bits (7-bit data + 1 stop bit), no parity */
  BspCOMInit.BaudRate   = 115200;
  BspCOMInit.WordLength = COM_WORDLENGTH_8B;
  BspCOMInit.StopBits   = COM_STOPBITS_1;
  BspCOMInit.Parity     = COM_PARITY_NONE;
  BspCOMInit.HwFlowCtl  = COM_HWCONTROL_NONE;
  if (BSP_COM_Init(COM1, &BspCOMInit) != BSP_ERROR_NONE)
  {
    Error_Handler();
  }

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  BSP_LED_On(LED_RED);
  BSP_LED_Off(LED_GREEN);
  BSP_LED_Off(LED_YELLOW);
#endif  
  while (1)
  {
#if 0  
	uint8_t JEDEC_ID[3];
	uint8_t status_reg2;
	HAL_StatusTypeDef result=HAL_ERROR;

	if(bstart_test)
	{

		// 1. 讀取 JEDEC ID
		OSPI_RegularCmdTypeDef sCommand = {0};
		sCommand.OperationType      = HAL_OSPI_OPTYPE_COMMON_CFG;
		sCommand.InstructionMode    = HAL_OSPI_INSTRUCTION_1_LINE;
		sCommand.Instruction        = 0x9F; // Read JEDEC ID
		sCommand.DataMode           = HAL_OSPI_DATA_1_LINE;
		sCommand.NbData             = 3;

		if (HAL_OSPI_Command(&hospi1, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) == HAL_OK) 
		{
    		result=HAL_OSPI_Receive(&hospi1, JEDEC_ID, HAL_OSPI_TIMEOUT_DEFAULT_VALUE);
    		// 預期：JEDEC_ID[0] 應為 0xEF (Winbond)
    		if(result == HAL_OK  && JEDEC_ID[0] == 0xEF)
    		{
				BSP_LED_Off(LED_RED);
  				BSP_LED_On(LED_GREEN);
    		}
		}

		HAL_Delay(3000);
		// 2. 開啟 QE 位元 (W25Q64JV 必做)
		// 先寫入使能 0x06
		sCommand.Instruction = 0x06;
		sCommand.DataMode = HAL_OSPI_DATA_NONE;
		result |= HAL_OSPI_Command(&hospi1, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE);

		// 寫入 Status Register 2 (0x31) 開啟 QE (Bit 1 = 1)
		status_reg2 = 0x02; 
		sCommand.Instruction = 0x31;
		sCommand.DataMode = HAL_OSPI_DATA_1_LINE;
		sCommand.NbData = 1;
		result |= HAL_OSPI_Command(&hospi1, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE);
		result |= HAL_OSPI_Transmit(&hospi1, &status_reg2, HAL_OSPI_TIMEOUT_DEFAULT_VALUE);
		if(result == HAL_OK)
    	{
			BSP_LED_Off(LED_RED);
  			BSP_LED_On(LED_YELLOW);
    	}

		HAL_Delay(3000);
	}
	else
	{
		BSP_LED_On(LED_RED);
  		BSP_LED_Off(LED_GREEN);
  		BSP_LED_Off(LED_YELLOW);
		HAL_Delay(100);

	}
#endif	
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = 64;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 12;
  RCC_OscInitStruct.PLL.PLLP = 1;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_3;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

 /* MPU Configuration */
void MPU_Config(void)
{
  MPU_Region_InitTypeDef MPU_InitStruct = {0};

  /* Disables the MPU */
  HAL_MPU_Disable();

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Enable = MPU_REGION_ENABLE;
  MPU_InitStruct.Number = MPU_REGION_NUMBER0;
  MPU_InitStruct.BaseAddress = 0x90000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_8MB;//NOTE:依據NORFLASH SIZE設定
  MPU_InitStruct.SubRegionDisable = 0;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
  MPU_InitStruct.AccessPermission = MPU_REGION_PRIV_RO;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
  MPU_InitStruct.IsShareable = MPU_ACCESS_NOT_SHAREABLE;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);
  /* Enables the MPU */
  HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);

}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  //__disable_irq();
  /*while (1)
  {
  }*/
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
