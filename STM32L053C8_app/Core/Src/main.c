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
#include "usbd_cdc_if.h"
#include "modbus.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include <stdio.h>
#include <math.h>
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
I2C_HandleTypeDef hi2c1;

TIM_HandleTypeDef htim2;

/* USER CODE BEGIN PV */

__attribute__((used, section(".app_signature")))
        const __IO uint32_t flash_app_code =
    (uint32_t) 0xAA5500FF;

uint32_t u32_mtmp = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config (void);
static void MX_GPIO_Init (void);
static void MX_I2C1_Init (void);
static void MX_TIM2_Init (void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
#define PI 3.14159265f

void Draw_Analog_Clock (uint8_t saat, uint8_t dakika, uint8_t saniye)
{
  // Analog kadran merkezi (Sol yarıda: X=32, Y=32, Yarıçap=30)
  const uint8_t cx = 32;
  const uint8_t cy = 32;
  const uint8_t r = 30;
  char dijital_str[10];

  ssd1306_Fill (Black);

  // 1. Dış çember ve merkez noktası
  ssd1306_DrawCircle (cx, cy, r, White);
  ssd1306_DrawCircle (cx, cy, 1, White);

  // 2. Kadran üzerindeki 12 adet saat çizgisi
  for (int i = 0; i < 12; i++)
  {
    float aci = i * 30.0f * (PI / 180.0f);
    uint8_t x1 = cx + (uint8_t) ((r - 3) * sinf (aci));
    uint8_t y1 = cy - (uint8_t) ((r - 3) * cosf (aci));
    uint8_t x2 = cx + (uint8_t) (r * sinf (aci));
    uint8_t y2 = cy - (uint8_t) (r * cosf (aci));
    ssd1306_Line (x1, y1, x2, y2, White);
  }

  // 3. Saniye kolu (Uzunluk: 25 piksel)
  float san_aci = saniye * 6.0f * (PI / 180.0f);
  ssd1306_Line (cx, cy, cx + (int8_t) (25.0f * sinf (san_aci)),
                cy - (int8_t) (25.0f * cosf (san_aci)), White);

  // 4. Yelkovan (Uzunluk: 21 piksel)
  float dak_aci = (dakika + saniye / 60.0f) * 6.0f * (PI / 180.0f);
  ssd1306_Line (cx, cy, cx + (int8_t) (21.0f * sinf (dak_aci)),
                cy - (int8_t) (21.0f * cosf (dak_aci)), White);

  // 5. Akrep (Uzunluk: 14 piksel)
  float saat_aci = ((saat % 12) + dakika / 60.0f) * 30.0f * (PI / 180.0f);
  ssd1306_Line (cx, cy, cx + (int8_t) (14.0f * sinf (saat_aci)),
                cy - (int8_t) (14.0f * cosf (saat_aci)), White);

  // 6. Sağ tarafa dijital gösterge (SS:DD ve :SN)
  sprintf (dijital_str, "%02d:%02d", saat, dakika);
  ssd1306_SetCursor (70, 18);
  ssd1306_WriteString (dijital_str, Font_11x18, White);

  sprintf (dijital_str, ":%02d", saniye);
  ssd1306_SetCursor (82, 40);
  ssd1306_WriteString (dijital_str, Font_7x10, White);

  // Tamponu ekrana aktar
  ssd1306_UpdateScreen ();
}
/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main (void)
{

  /* USER CODE BEGIN 1 */
  uint8_t saat = 0;
  uint8_t dakika = 0;
  uint8_t saniye = 0;
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init ();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config ();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init ();
  MX_USB_DEVICE_Init ();
  MX_I2C1_Init ();
  MX_TIM2_Init ();
  /* USER CODE BEGIN 2 */
  if (flash_app_code != 0xAA5500FF)
  {
    u32_mtmp = 500;
  }
  HAL_Delay (100);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  ssd1306_Init ();
  ssd1306_Fill (Black);
  ssd1306_SetCursor (10, 20);
  ssd1306_WriteString ("STM32L053", Font_11x18, White);
  ssd1306_SetCursor (10, 45);
  ssd1306_WriteString ("OLED Test", Font_7x10, White);

  ssd1306_UpdateScreen ();
  HAL_Delay (1500);

  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    Draw_Analog_Clock (saat, dakika, saniye);
    saniye += 10;
    if (saniye >= 60)
    {
      saniye = 0;
      dakika++;
      if (dakika >= 60)
      {
        dakika = 0;
        saat++;
        if (saat >= 24)
        {
          saat = 0;
        }
      }
    }
    HAL_GPIO_TogglePin (Red_LED_GPIO_Port, Red_LED_Pin);
    HAL_Delay (10);
    HAL_GPIO_TogglePin (Green_LED_GPIO_Port, Green_LED_Pin);
    HAL_GPIO_TogglePin (Red_LED_GPIO_Port, Red_LED_Pin);
    HAL_Delay (10);
    HAL_GPIO_TogglePin (Green_LED_GPIO_Port, Green_LED_Pin);
    HAL_GPIO_TogglePin (Red_LED_GPIO_Port, Red_LED_Pin);
    HAL_Delay (10);
    HAL_GPIO_TogglePin (Green_LED_GPIO_Port, Green_LED_Pin);
    HAL_GPIO_TogglePin (Red_LED_GPIO_Port, Red_LED_Pin);
  }
  /* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config (void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = { 0 };
  RCC_ClkInitTypeDef RCC_ClkInitStruct = { 0 };
  RCC_PeriphCLKInitTypeDef PeriphClkInit = { 0 };

  /** Configure the main internal regulator output voltage
   */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
   * in the RCC_OscInitTypeDef structure.
   */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI
      | RCC_OSCILLATORTYPE_HSI48;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLLMUL_6;
  RCC_OscInitStruct.PLL.PLLDIV = RCC_PLLDIV_3;
  if (HAL_RCC_OscConfig (&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler ();
  }

  /** Initializes the CPU, AHB and APB buses clocks
   */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
      | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig (&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler ();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_I2C1 | RCC_PERIPHCLK_USB;
  PeriphClkInit.I2c1ClockSelection = RCC_I2C1CLKSOURCE_PCLK1;
  PeriphClkInit.UsbClockSelection = RCC_USBCLKSOURCE_HSI48;
  if (HAL_RCCEx_PeriphCLKConfig (&PeriphClkInit) != HAL_OK)
  {
    Error_Handler ();
  }
}

/**
 * @brief I2C1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_I2C1_Init (void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.Timing = 0x00B07CB4;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init (&hi2c1) != HAL_OK)
  {
    Error_Handler ();
  }

  /** Configure Analogue filter
   */
  if (HAL_I2CEx_ConfigAnalogFilter (&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler ();
  }

  /** Configure Digital filter
   */
  if (HAL_I2CEx_ConfigDigitalFilter (&hi2c1, 0) != HAL_OK)
  {
    Error_Handler ();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
 * @brief TIM2 Initialization Function
 * @param None
 * @retval None
 */
static void MX_TIM2_Init (void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = { 0 };
  TIM_MasterConfigTypeDef sMasterConfig = { 0 };

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 31;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 999;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init (&htim2) != HAL_OK)
  {
    Error_Handler ();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource (&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler ();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization (&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler ();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
 * @brief GPIO Initialization Function
 * @param None
 * @retval None
 */
static void MX_GPIO_Init (void)
{
  GPIO_InitTypeDef GPIO_InitStruct = { 0 };
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin (Red_LED_GPIO_Port, Red_LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin (Green_LED_GPIO_Port, Green_LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_User_Button_Pin */
  GPIO_InitStruct.Pin = B1_User_Button_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init (B1_User_Button_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : Red_LED_Pin */
  GPIO_InitStruct.Pin = Red_LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init (Red_LED_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : Green_LED_Pin */
  GPIO_InitStruct.Pin = Green_LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init (Green_LED_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler (void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq ();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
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
