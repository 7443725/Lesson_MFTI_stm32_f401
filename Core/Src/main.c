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
#include "usb_device.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>
#include <stdio.h>
#include "usbd_cdc_if.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define BOOT 0x7f
#define ADDR_FLASH 0x08000000
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
 UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
 __IO uint8_t fl_boot = 0;
 __IO uint8_t fl_uart_cplt = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */
void get_id(void);
void get_vers(void);
void get(void);
uint8_t erase_memory(void);
void write_prog(void);
void go_prog(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uint8_t Blink_prog[123] = {
		0x78, 0x00, 0x50, 0x00, 0x20, 0x11, 0x00, 0x00, 0x08, 0xF8, 0xB5, 0x00, 0xBF, 0xF8, 0xB5, 0x00,
		0xBF, 0x80, 0xB5, 0x00, 0xAF ,0x0B ,0x4B, 0x1B, 0x68, 0x0A ,0x4A ,0x43, 0xF0, 0x11, 0x03, 0x13,
		0x60, 0x09, 0x4B, 0x0A, 0x4A, 0x1A, 0x60, 0x0A, 0x4B, 0x4F, 0xF4, 0x00, 0x52, 0x1A, 0x60, 0x09,
		0x48, 0x00, 0xF0, 0x12, 0xF8, 0x06, 0x4B, 0x00, 0x22, 0x1A, 0x60, 0x06, 0x48, 0x00, 0xF0, 0x0C,
		0xF8, 0xF1, 0xE7, 0x00, 0xBF, 0x18, 0x10, 0x02, 0x40, 0x04, 0x10, 0x01, 0x40, 0x44, 0x44, 0x24,
		0x44, 0x0C, 0x10, 0x01, 0x40, 0x20, 0xA1, 0x07, 0x00, 0x80, 0xB4, 0x83, 0xB0, 0x00, 0xAF, 0x78,
		0x60, 0x00, 0xBF, 0x7B, 0x68, 0x5A, 0x1E, 0x7A, 0x60, 0x00, 0x2B, 0xFA, 0xD1, 0x00, 0xBF, 0x00,
		0xBF, 0x0C, 0x37, 0xBD, 0x46, 0x80, 0xBC, 0x70, 0x47
};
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
  MX_USB_DEVICE_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  if(fl_boot)
	  {
		  CDC_Transmit_FS((uint8_t*)"BOOT \r\n", strlen((char*)"BOOT \r\n"));
		  uint8_t ask [4]= {0x7f,0,0,0};
		  fl_boot = 0;
		  HAL_UART_Transmit(&huart1, ask, 1, 100);
		  ask[0] = 0;
		  for(uint16_t i = 0; i < 500; i++)
		  {
			  HAL_UART_Receive(&huart1, ask, 1,1);
			  if(ask[0] == 0x79)
			  {
				  get_id();
				  get_vers();
				  get();
				  if(erase_memory())
					  CDC_Transmit_FS((uint8_t*)"ERRASE OK \r\n", strlen((char*)"ERRASE OK \r\n"));
				  else
					  CDC_Transmit_FS((uint8_t*)"ERRASE FALSE \r\n", strlen((char*)"ERRASE FALSE \r\n"));
				  write_prog();
				  go_prog();
				  break;

			  }
			  else if(i == 499)
				  CDC_Transmit_FS((uint8_t*)"ERR \r\n", strlen((char*)"ERR\r\n"));
		  }
	  }

	  CDC_Transmit_FS((uint8_t*)"BOOT NOT \r\n", strlen((char*)"BOOT NOT \r\n"));
	  HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_8);
	  HAL_Delay(500);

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
  RCC_OscInitStruct.PLL.PLLN = 96;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV6;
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
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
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
  huart1.Init.BaudRate = 57600;
  huart1.Init.WordLength = UART_WORDLENGTH_9B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_EVEN;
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
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 2, 0);
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

}

/* USER CODE BEGIN 4 */

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == GPIO_PIN_9)
		fl_boot = 1;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART1)
		fl_uart_cplt = 1;
}

void get_id()
{
	uint8_t cmd_array[2] = {0x02, 0xFD}; // код Get ID
	uint8_t id[5] = {0,};
	HAL_UART_Transmit(&huart1, (uint8_t*)cmd_array, 2, 1000);
	for(uint16_t i = 0; i < 50; i++)
    {
		HAL_UART_Receive(&huart1, id, 5,10);
		if(id[0] == 0x79)
		{
			if(id[4] == 0x79)
			{
				uint16_t stm_id = 0;
				stm_id = id[2];
				stm_id = (stm_id << 8) | id[3];
				char str[16] = {0,};
				snprintf(str, 16, "ID_chip: 0x%X\r\n", stm_id);
				CDC_Transmit_FS((uint8_t*)str, strlen(str));
				break;
			}
			else
			{
				CDC_Transmit_FS((uint8_t*)"Not ID - ERROR\r\n", strlen("Not ID - ERROR\r\n"));
				break;
			}
		}
		else if(i == 49 || id[0] == 0x1F)
		{
			CDC_Transmit_FS((uint8_t*)"Cmd Get ID - ERROR\r\n", strlen("Cmd Get ID - ERROR\r\n"));
			break;
		}
	}
}

void get_vers()
{
	uint8_t cmd_array[2] = {0x01, 0xFE}; // код Get GV
	uint8_t id[5] = {0,};
	HAL_UART_Transmit(&huart1, (uint8_t*)cmd_array, 2, 1000);
	HAL_UART_Receive_IT(&huart1, id, 5);
	uint32_t time_out = 0;
	time_out = HAL_GetTick();
	while(HAL_GetTick() - time_out < 500)
		if(fl_uart_cplt)
			break;
	fl_uart_cplt = 0;
	if(id[0] == 0x79)
	{
		if(id[4] == 0x79)
		{
			char str[100] = {0,};
			snprintf(str, 100, "version: 0x%X\r\n time1: 0x%X\r\n time2: 0x%X\r\n", id[1],id[2],id[3]);
			CDC_Transmit_FS((uint8_t*)str, strlen(str));
		}
		else
		CDC_Transmit_FS((uint8_t*)"Not GV - ERROR\r\n", strlen("Not GV - ERROR\r\n"));
	}
	else
		CDC_Transmit_FS((uint8_t*)"Cmd Get GV - ERROR\r\n", strlen("Cmd Get GV - ERROR\r\n"));
}

void get()
{
	uint8_t cmd_array[2] = {0x00, 0xFF}; // код Get
	uint8_t id[15] = {0,};
	HAL_UART_Transmit(&huart1, (uint8_t*)cmd_array, 2, 1000);
	HAL_UART_Receive_IT(&huart1, id, 15);
	uint32_t time_out = 0;
	time_out = HAL_GetTick();
	while(HAL_GetTick() - time_out < 500)
		if(fl_uart_cplt)
			break;
	fl_uart_cplt = 0;
	if(id[0] == 0x79)
	{
		if(id[14] == 0x79)
		{
			char str[150] = {0,};
			snprintf(str, 150, "version: 0x%X CMD:\r\n GET: 0x%X\r\n GV: 0x%X\r\n GID: 0x%X\r\n RM: 0x%X\r\n GO: 0x%X\r\n WM: 0x%X\r\n ERASE: 0x%X\r\n WP: 0x%X\r\n WUP: 0x%X\r\n RP: 0x%X\r\n RUP: 0x%X\r\n"
					, id[2],id[3],id[4],id[5],id[6],id[7],id[8],id[9],id[10],id[11],id[12],id[13]);
			CDC_Transmit_FS((uint8_t*)str, strlen(str));
		}
		else
		CDC_Transmit_FS((uint8_t*)"Not Get - ERROR\r\n", strlen("Not Get - ERROR\r\n"));
	}
	else
		CDC_Transmit_FS((uint8_t*)"Cmd Get - ERROR\r\n", strlen("Cmd Get - ERROR\r\n"));
}

uint8_t erase_memory()
{
  uint8_t cmd_array[2] = {0x43, 0xBC}; // команда на стирание
  uint8_t id[2] = {0,};
  HAL_UART_Transmit(&huart1, (uint8_t*)cmd_array, 2, 1000);
  HAL_UART_Receive_IT(&huart1, id, 1);
  uint32_t time_out = 0;
  time_out = HAL_GetTick();
  while(HAL_GetTick() - time_out < 500)
  	if(fl_uart_cplt)
  		break;
  fl_uart_cplt = 0;
  if(id[0] == 0x79)
  {
	memset(id,0,2);
    cmd_array[0] = 0xFF; // код стирания (полное)
    cmd_array[1] = 0x00; // код стирания (полное)
    HAL_UART_Transmit(&huart1, (uint8_t*)cmd_array, 2, 1000);
    HAL_UART_Receive_IT(&huart1, id, 1);
    time_out = HAL_GetTick();
    while(HAL_GetTick() - time_out < 500)
    	if(fl_uart_cplt)
    		break;
    fl_uart_cplt = 0;
    if(id[0] == 0x79)
      return 1;
    else CDC_Transmit_FS((uint8_t*)"Cmd cod Erase Memory - ERROR\r\n", strlen("Cmd cod Erase Memory - ERROR\r\n"));
  }
  else CDC_Transmit_FS((uint8_t*)"Cmd start Erase Memory - ERROR\r\n", strlen("Cmd start Erase Memory - ERROR\r\n"));

  return 0;
}

void write_prog()
{
  uint8_t cmd_array[5] = {0x31, 0xCE}; // код запуска программы
  uint8_t id[2] = {0,};
  HAL_UART_Transmit(&huart1, (uint8_t*)cmd_array, 2, 1000);
  HAL_UART_Receive_IT(&huart1, id, 1);
  uint32_t time_out = 0;
  time_out = HAL_GetTick();
  while(HAL_GetTick() - time_out < 500)
    if(fl_uart_cplt)
    	break;
  fl_uart_cplt = 0;
  if(id[0] == 0x79)
  {
	memset(id,0,2);
	memset(cmd_array,0,5);
    CDC_Transmit_FS((uint8_t*)"Cmd write programm - OK\r\n", strlen("Cmd write programm - OK\r\n"));

	cmd_array[0] = ADDR_FLASH >> 24;
	cmd_array[1] = (ADDR_FLASH >> 16) & 0xFF;
	cmd_array[2] = (ADDR_FLASH >> 8) & 0xFF;
	cmd_array[3] = ADDR_FLASH & 0xFF;
	cmd_array[4] = cmd_array[0] ^ cmd_array[1] ^ cmd_array[2] ^ cmd_array[3];
	HAL_UART_Transmit(&huart1, (uint8_t*)cmd_array, 5, 1000);
	HAL_UART_Receive_IT(&huart1, id, 1);
	time_out = 0;
	time_out = HAL_GetTick();
	while(HAL_GetTick() - time_out < 500)
	  if(fl_uart_cplt)
		  break;
	fl_uart_cplt = 0;
	if(id[0] == 0x79)
	{
      CDC_Transmit_FS((uint8_t*)"Start write - OK\r\n", strlen("Start write - OK\r\n"));
      memset(id,0,2);
      Blink_prog[122] = Blink_prog[0];
      for(uint8_t i = 1; i < 122; i++)
      {
    	  Blink_prog[122] ^= Blink_prog[i];
      }
      HAL_UART_Transmit(&huart1, (uint8_t*)Blink_prog, sizeof(Blink_prog), 3000);
      HAL_UART_Receive_IT(&huart1, id, 1);
      time_out = 0;
      time_out = HAL_GetTick();
      while(HAL_GetTick() - time_out < 3000)
      	 if(fl_uart_cplt)
      		 break;
      fl_uart_cplt = 0;
      if(id[0] == 0x79)
      {
    	  CDC_Transmit_FS((uint8_t*)"Write - OK\r\n", strlen("Write - OK\r\n"));
      }
    }
    else CDC_Transmit_FS((uint8_t*)"Address write programm - ERROR\r\n", strlen("Address write programm - ERROR\r\n"));

  }
  else CDC_Transmit_FS((uint8_t*)"Cmd write programm - ERROR\r\n", strlen("Cmd start write - ERROR\r\n"));
}

void go_prog()
{
  uint8_t cmd_array[5] = {0x21, 0xDE}; // код запуска программы
  uint8_t id[2] = {0,};
  HAL_UART_Transmit(&huart1, (uint8_t*)cmd_array, 2, 1000);
  HAL_UART_Receive_IT(&huart1, id, 1);
  uint32_t time_out = 0;
  time_out = HAL_GetTick();
  while(HAL_GetTick() - time_out < 500)
    if(fl_uart_cplt)
    	break;
  fl_uart_cplt = 0;
  if(id[0] == 0x79)
  {
	memset(id,0,2);
	memset(cmd_array,0,5);
    CDC_Transmit_FS((uint8_t*)"Cmd start programm - OK\r\n", strlen("Cmd start programm - OK\r\n"));

	cmd_array[0] = ADDR_FLASH >> 24;
	cmd_array[1] = (ADDR_FLASH >> 16) & 0xFF;
	cmd_array[2] = (ADDR_FLASH >> 8) & 0xFF;
	cmd_array[3] = ADDR_FLASH & 0xFF;
	cmd_array[4] = cmd_array[0] ^ cmd_array[1] ^ cmd_array[2] ^ cmd_array[3];
	HAL_UART_Transmit(&huart1, (uint8_t*)cmd_array, 5, 1000);
	HAL_UART_Receive_IT(&huart1, id, 1);
	time_out = 0;
	time_out = HAL_GetTick();
	while(HAL_GetTick() - time_out < 500)
	  if(fl_uart_cplt)
		  break;
	fl_uart_cplt = 0;
	if(id[0] == 0x79)
	{
      CDC_Transmit_FS((uint8_t*)"Start programm - OK\r\n", strlen("Start programm - OK\r\n"));
    }
    else CDC_Transmit_FS((uint8_t*)"Address start programm - ERROR\r\n", strlen("Address start programm - ERROR\r\n"));

  }
  else CDC_Transmit_FS((uint8_t*)"Cmd start programm - ERROR\r\n", strlen("Cmd start programm - ERROR\r\n"));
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
