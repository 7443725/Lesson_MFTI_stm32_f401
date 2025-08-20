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
 UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
__IO uint8_t fl_butt = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */
void SleepMode(void);
void StopMode(void);
void StandbyMode(void);
void MX_GPIO_Deinit(void);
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
  /* USER CODE BEGIN 2 */
  if(__HAL_RCC_GET_FLAG(RCC_FLAG_LSIRDY))
  	  HAL_UART_Transmit(&huart1, (uint8_t*)"Internal Low Speed oscillator Ready \r\n", strlen((char*)"Internal Low Speed oscillator Ready \r\n"), 300);
  if(__HAL_RCC_GET_FLAG(RCC_FLAG_PINRST))
	  HAL_UART_Transmit(&huart1, (uint8_t*)"PIN reset flag \r\n", strlen((char*)"PIN reset flag \r\n"), 300);
  if(__HAL_RCC_GET_FLAG(RCC_FLAG_PORRST))
  	  HAL_UART_Transmit(&huart1, (uint8_t*)"POR/PDR reset flag \r\n", strlen((char*)"POR/PDR reset flag \r\n"), 300);
  if(__HAL_RCC_GET_FLAG(RCC_FLAG_SFTRST))
  	  HAL_UART_Transmit(&huart1, (uint8_t*)"Software Reset flag \r\n", strlen((char*)"Software Reset flag \r\n"), 300);
  if(__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST))
  	  HAL_UART_Transmit(&huart1, (uint8_t*)"Independent Watchdog reset flag \r\n", strlen((char*)"Independent Watchdog reset flag \r\n"), 300);
  if(__HAL_RCC_GET_FLAG(RCC_FLAG_WWDGRST))
  	  HAL_UART_Transmit(&huart1, (uint8_t*)"Window watchdog reset flag \r\n", strlen((char*)"Window watchdog reset flag \r\n"), 300);
  if(__HAL_RCC_GET_FLAG(RCC_FLAG_LPWRRST))
  	  HAL_UART_Transmit(&huart1, (uint8_t*)"Low-Power reset flag \r\n", strlen((char*)"Low-Power reset flag \r\n"), 300);
  __HAL_RCC_CLEAR_RESET_FLAGS();


  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  if(__HAL_PWR_GET_FLAG(PWR_FLAG_SB))
	  {
		  HAL_UART_Transmit(&huart1, (uint8_t*)"RESET after STANDBY mode\r\n", strlen((char*)"RESET after STANDBY mode\r\n"), HAL_MAX_DELAY);
	      __HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU|PWR_FLAG_SB);
	  }

	  HAL_UART_Transmit(&huart1, (uint8_t*)"MCU in run mode\r\n", strlen((char*)"MCU in run mode\r\n"), HAL_MAX_DELAY);
	  while(fl_butt == 0)
	  {
	      HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);
	      HAL_Delay(50);
	  }
	  fl_butt = 0;

	  HAL_Delay(200);
	  HAL_UART_Transmit(&huart1, (uint8_t*)"Entering in SLEEP mode\r\n", strlen((char*)"Entering in SLEEP mode\r\n"), HAL_MAX_DELAY);
	  SleepMode();
	  HAL_UART_Transmit(&huart1, (uint8_t*)"Exiting from SLEEP mode\r\n", strlen((char*)"Exiting from SLEEP mode\r\n"), HAL_MAX_DELAY);

	  while(fl_butt == 0)
	  {
		  HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);
	  	  HAL_Delay(200);
	  }
	  fl_butt = 0;

	  HAL_UART_Transmit(&huart1, (uint8_t*)"Entering in STOP mode\r\n", strlen((char*)"Entering in STOP mode\r\n"), HAL_MAX_DELAY);

	  StopMode();

	  HAL_UART_Transmit(&huart1, (uint8_t*)"Exiting from STOP mode\r\n", strlen((char*)"Exiting from STOP mode\r\n"), HAL_MAX_DELAY);

	  while(fl_butt == 0)
	  {
		  HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);
	  	  HAL_Delay(500);
	  }
	  fl_butt = 0;

	  HAL_UART_Transmit(&huart1, (uint8_t*)"Entering in STANDBY mode\r\n", strlen((char*)"Entering in STANDBY mode\r\n"), HAL_MAX_DELAY);

	  StandbyMode();

	  while(1);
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
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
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
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);

  /*Configure GPIO pin : PB0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : PA11 PA12 */
  GPIO_InitStruct.Pin = GPIO_PIN_11|GPIO_PIN_12;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

}

/* USER CODE BEGIN 4 */

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == GPIO_PIN_11)
	{
		while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_11) == GPIO_PIN_SET);
		fl_butt = 1;
	}
	if(GPIO_Pin == GPIO_PIN_12)
	{
		while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_12) == GPIO_PIN_SET);
	}
}

void SleepMode(void)
{
  MX_GPIO_Deinit();
  HAL_UART_DeInit(&huart1);
  HAL_SuspendTick();
  __HAL_RCC_PWR_CLK_ENABLE();
  HAL_PWR_EnterSLEEPMode(0, PWR_SLEEPENTRY_WFI);
  HAL_ResumeTick();
  MX_GPIO_Init();
  MX_USART1_UART_Init();
}

void StopMode(void)
{
  MX_GPIO_Deinit();
  HAL_UART_DeInit(&huart1);
  HAL_SuspendTick();
  __HAL_RCC_PWR_CLK_ENABLE();
  HAL_PWR_EnterSTOPMode(PWR_LOWPOWERREGULATOR_ON, PWR_SLEEPENTRY_WFI);
  HAL_ResumeTick();
  MX_GPIO_Init();
  MX_USART1_UART_Init();
}

void StandbyMode(void)
{
  MX_GPIO_Deinit();
  __HAL_RCC_PWR_CLK_ENABLE();
  HAL_PWR_DisableWakeUpPin(PWR_WAKEUP_PIN1);
  __HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU);
  HAL_PWR_EnableWakeUpPin(PWR_WAKEUP_PIN1);
  HAL_PWR_EnterSTANDBYMode();
}

void MX_GPIO_Deinit(void)
{
  GPIO_InitTypeDef GPIO_InitStruct;
  __HAL_RCC_GPIOB_CLK_ENABLE();
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Pin = GPIO_PIN_All;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
  /* Disable GPIOs clock */
  __HAL_RCC_GPIOB_CLK_DISABLE();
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
