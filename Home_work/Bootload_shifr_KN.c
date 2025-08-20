/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>
#include <stdio.h>
#include "TI_aes_128.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define ACK                 0x79
#define NACK                0x1F
#define CMD_ERASE           0x43
#define CMD_GETID           0x44  //0x02
#define CMD_WRITE           0x2b
#define APP_START_ADDRESS   0x08004000 /* In STM32F401RE this corresponds with the start
                                        address of Sector 1 */
#define SRAM_SIZE           256*1024     // STM32F401RE has 96 KB of RAM
#define SRAM_END            (SRAM_BASE + SRAM_SIZE)
#define ENABLE_BOOTLOADER_PROTECTION 0
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
 CRC_HandleTypeDef hcrc;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
/* The AES_KEY cannot be defined const, because the aes_enc_dec() function
 temporarily modifies its content */
uint8_t AES_KEY[] = { 0x4D, 0x61, 0x73, 0x74, 0x65, 0x72, 0x69, 0x6E, 0x67,
                      0x20, 0x20, 0x53, 0x54, 0x4D, 0x33, 0x32 };

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_CRC_Init(void);
/* USER CODE BEGIN PFP */
void CHECK_AND_SET_FLASH_PROTECTION(void);
void cmdErase(uint8_t *pucData);
void cmdGetID(uint8_t *pucData);
void cmdWrite(uint8_t *pucData);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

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
  MX_USART1_UART_Init();
  MX_CRC_Init();
  /* USER CODE BEGIN 2 */

  uint8_t Data[] = {0,1,2,3,4,5,6,7,8,10,11,12,13,14,15};
  aes_enc_dec((uint8_t*) Data, AES_KEY, 1);
  aes_enc_dec((uint8_t*) Data, AES_KEY, 0);

  uint32_t ulTicks = 0;
  uint8_t ucUartBuffer[20];

  #if ENABLE_BOOTLOADER_PROTECTION
    /* Ensures that the first sector of flash is write-protected preventing that the
     bootloader is overwritten */
    CHECK_AND_SET_FLASH_PROTECTION();
  #endif

    /* If USER_BUTTON is pressed */
  if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_9) == GPIO_PIN_RESET)
  {
     ulTicks = HAL_GetTick();
     while (1)
     {
        /* Every 500ms the LD2 LED blinks, so that we can see the bootloader running. */
    	 if (HAL_GetTick() - ulTicks > 500)
    	 {
    		 HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_8);
    		 ulTicks = HAL_GetTick();
    	 }

        /* We check for new commands arriving on the UART2 */
         HAL_UART_Receive(&huart1, ucUartBuffer, 20, 10);
         switch (ucUartBuffer[0])
         {
         	 case CMD_GETID:
         		 cmdGetID(ucUartBuffer);
         		 break;
         	 case CMD_ERASE:
         		 cmdErase(ucUartBuffer);
         		 break;
         	 case CMD_WRITE:
         		 cmdWrite(ucUartBuffer);
         		 break;
         };
     }
  }
  else
  {
      /* USER_BUTTON is not pressed. We first check if the first 4 bytes starting from
       APP_START_ADDRESS contain the MSP (end of SRAM). If not, the LD2 LED blinks quickly. */
	  if (*((uint32_t*) APP_START_ADDRESS) != SRAM_END)
	  {
		  while (1)
		  {
			  HAL_Delay(30);
			  HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_8);
		  }
      }
	  else
	  {
        /* A valid program seems to exist in the second sector: we so prepare the MCU
         to start the main firmware */
        HAL_GPIO_DeInit(GPIOB, GPIO_PIN_All); //Puts GPIOs in default state
        HAL_UART_DeInit(&huart1);
        SysTick->CTRL = 0x0; //Disables SysTick timer and its related interrupt
        HAL_DeInit();

        RCC->CIR = 0x00000000; //Disable all interrupts related to clock
        __set_MSP(*((volatile uint32_t*) APP_START_ADDRESS)); //Set the MSP

        __DMB(); //ARM says to use a DMB instruction before relocating VTOR */
        SCB->VTOR = APP_START_ADDRESS; //We relocate vector table to the sector 1
        __DSB(); //ARM says to use a DSB instruction just after relocating VTOR */

        /* We are now ready to jump to the main firmware */
        uint32_t JumpAddress = *((volatile uint32_t*) (APP_START_ADDRESS + 4));
        void (*reset_handler)(void) = (void*)JumpAddress;
        reset_handler(); //We start the execution from he Reset_Handler of the main firmware

        for (;;)
          ; //Never coming here
      }
    }

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {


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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 80;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV4;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief CRC Initialization Function
  * @param None
  * @retval None
  */
static void MX_CRC_Init(void)
{

  /* USER CODE BEGIN CRC_Init 0 */

  /* USER CODE END CRC_Init 0 */

  /* USER CODE BEGIN CRC_Init 1 */

  /* USER CODE END CRC_Init 1 */
  hcrc.Instance = CRC;
  if (HAL_CRC_Init(&hcrc) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CRC_Init 2 */

  /* USER CODE END CRC_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_SET);

  /*Configure GPIO pin : PB8 */
  GPIO_InitStruct.Pin = GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : PB9 */
  GPIO_InitStruct.Pin = GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */

void cmdErase(uint8_t *pucData) {
  FLASH_EraseInitTypeDef eraseInfo;
  uint32_t ulBadBlocks = 0, ulCrc = 0;
  uint32_t pulCmd[] = { pucData[0], pucData[1] };

  memcpy(&ulCrc, pucData + 2, sizeof(uint32_t));

  /* Checks if provided CRC is correct */
  if (ulCrc == HAL_CRC_Calculate(&hcrc, pulCmd, 2) &&
      (pucData[1] > 0 && (pucData[1] < FLASH_SECTOR_TOTAL - 1 || pucData[1] == 0xFF))) {
    /* If data[1] contains 0xFF, it deletes all sectors; otherwise
     * the number of sectors specified. */
    eraseInfo.Banks = FLASH_BANK_1;
    eraseInfo.Sector = FLASH_SECTOR_1;
    eraseInfo.NbSectors = pucData[1] == 0xFF ? FLASH_SECTOR_TOTAL - 1 : pucData[1];
    eraseInfo.TypeErase = FLASH_TYPEERASE_SECTORS;
    eraseInfo.VoltageRange = FLASH_VOLTAGE_RANGE_3;

    HAL_FLASH_Unlock(); //Unlocks the flash memory
    HAL_FLASHEx_Erase(&eraseInfo, &ulBadBlocks); //Deletes given sectors */
    HAL_FLASH_Lock(); //Locks again the flash memory

    /* Sends an ACK */
    pucData[0] = ACK;
    HAL_UART_Transmit(&huart1, (uint8_t *) pucData, 1, HAL_MAX_DELAY);
  } else {
    /* The CRC is wrong: sends a NACK */
    pucData[0] = NACK;
    HAL_UART_Transmit(&huart1, pucData, 1, HAL_MAX_DELAY);
  }
}


void cmdGetID(uint8_t *pucData) {
  uint16_t usDevID;
  uint32_t ulCrc = 0;
  uint32_t ulCmd = pucData[0];

  memcpy(&ulCrc, pucData + 1, sizeof(uint32_t));

  /* Checks if provided CRC is correct */
  if (ulCrc == HAL_CRC_Calculate(&hcrc, &ulCmd, 1)) {
    usDevID = (uint16_t) (DBGMCU->IDCODE & 0xFFF); //Retrieves MCU ID from DEBUG interface

    /* Sends an ACK */
    pucData[0] = ACK;
    HAL_UART_Transmit(&huart1, pucData, 1, HAL_MAX_DELAY);

    /* Sends the MCU ID */
    HAL_UART_Transmit(&huart1, (uint8_t *) &usDevID, 2, HAL_MAX_DELAY);
  } else {
    /* The CRC is wrong: sends a NACK */
    pucData[0] = NACK;
    HAL_UART_Transmit(&huart1, pucData, 1, HAL_MAX_DELAY);
  }
}

/* Performs a write of 16 bytes starting from the specified address.
 *
 * A write command has the following structure:
 *
 * ----------------------------------------
 * | CMD_ID | starting address  |  CRC32  |
 * | 1 byte |     4 byte        | 4 bytes |
 * |--------|-------------------|---------|
 * |  0x2b  |    0x08004000     |   CRC   |
 * ----------------------------------------
 *
 * The second message has the following structure
 *
 * ------------------------------
 * |    data bytes    |  CRC32  |
 * |      16 bytes    | 4 bytes |
 * |------------------|---------|
 * | BBBBBBBBBBBBBBBB |   CRC   |
 * ------------------------------
 */
void cmdWrite(uint8_t *pucData) {
  uint32_t ulSaddr = 0, ulCrc = 0;

  memcpy(&ulSaddr, pucData + 1, sizeof(uint32_t));
  memcpy(&ulCrc, pucData + 5, sizeof(uint32_t));

  uint32_t pulData[5];
  for(int i = 0; i < 5; i++)
    pulData[i] = pucData[i];

  /* Checks if provided CRC is correct */
  if (ulCrc == HAL_CRC_Calculate(&hcrc, pulData, 5) && ulSaddr >= APP_START_ADDRESS) {
    /* Sends an ACK */
    pucData[0] = ACK;
    HAL_UART_Transmit(&huart1, (uint8_t *) pucData, 1, HAL_MAX_DELAY);

    /* Now retrieves given amount of bytes plus the CRC32 */
    if (HAL_UART_Receive(&huart1, pucData, 16 + 4, 200) == HAL_TIMEOUT)
      return;

    memcpy(&ulCrc, pucData + 16, sizeof(uint32_t));

    /* Checks if provided CRC is correct */
    if (ulCrc == HAL_CRC_Calculate(&hcrc, (uint32_t*) pucData, 4)) {
      HAL_FLASH_Unlock(); //Unlocks the flash memory

      /* Decode the sent bytes using AES-128 ECB */
      aes_enc_dec((uint8_t*) pucData, AES_KEY, 1);
      for (uint8_t i = 0; i < 16; i++) {
        /* Store each byte in flash memory starting from the specified address */
        HAL_FLASH_Program(FLASH_TYPEPROGRAM_BYTE, ulSaddr, pucData[i]);
        ulSaddr += 1;
      }
      HAL_FLASH_Lock(); //Locks again the flash memory

      /* Sends an ACK */
      pucData[0] = ACK;
      HAL_UART_Transmit(&huart1, (uint8_t *) pucData, 1, HAL_MAX_DELAY);
    } else {
      goto sendnack;
    }
  } else {
    goto sendnack;
  }

sendnack:
  pucData[0] = NACK;
  HAL_UART_Transmit(&huart1, (uint8_t *) pucData, 1, HAL_MAX_DELAY);
}

void CHECK_AND_SET_FLASH_PROTECTION(void) {
  FLASH_OBProgramInitTypeDef obConfig;

  /* Retrieves current OB */
  HAL_FLASHEx_OBGetConfig(&obConfig);

  /* If the first sector is not protected */
  if ((obConfig.WRPSector & OB_WRP_SECTOR_0) == OB_WRP_SECTOR_0) {
    HAL_FLASH_Unlock(); //Unlocks flash
    HAL_FLASH_OB_Unlock(); //Unlocks OB
    obConfig.OptionType = OPTIONBYTE_WRP;
    obConfig.WRPState = OB_WRPSTATE_ENABLE; //Enables changing of WRP settings
    obConfig.WRPSector = OB_WRP_SECTOR_0; //Enables WP on first sector
    HAL_FLASHEx_OBProgram(&obConfig); //Programs the OB
    HAL_FLASH_OB_Launch(); //Ensures that the new configuration is saved in flash
    HAL_FLASH_OB_Lock(); //Locks OB
    HAL_FLASH_Lock(); //Locks flash
  }
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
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
