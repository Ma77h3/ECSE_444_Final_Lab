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
#define ARM_MATH_CM4
#include "arm_math.h"
#include "vl53l0x_tof.h"
#include "vl53l0x_api.h"
 #include <stdbool.h>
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
DAC_HandleTypeDef hdac1;

I2C_HandleTypeDef hi2c2;

OSPI_HandleTypeDef hospi1;

TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim4;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
VL53L0X_Dev_t dev;
VL53L0X_Version_t version;
VL53L0X_RangingMeasurementData_t RangingData;
VL53L0X_DeviceInfo_t deviceInfo;
VL53L0X_Error status = VL53L0X_ERROR_NONE;
extern TIM_HandleTypeDef htim3; // or your timer handle
uint8_t timer_started = 0;

int count = 0;
int16_t mDataXYZ[3] = {0,0,0};
int16_t aDataXYZ[3] = {0,0,0};
char buffer[200];

//Nat's vars
#define RX_BUFFER_SIZE 128
uint8_t RxSingleChar;      // Buffer for one incoming byte
uint8_t RxBuffer[RX_BUFFER_SIZE];
volatile uint16_t RxIndex = 0;   // Index to track the current position in RxBuffer

char output [RX_BUFFER_SIZE];

const char *notes[] = {"C", "D", "E", "F", "G", "A", "B"};
const int NUM_NOTES = sizeof(notes) / sizeof(notes[0]);

int currentNoteIndex = 0;
volatile uint8_t lineReceived = 0;

//Nat's Characters
const char *figure1[] = {
    "  (•_•)  ",
    " <)  ) ╯  ",
    "  /  \\   "
};

// Character 2
const char *figure2[] = {
    "  (•_•)  ",
    " /(  (>  ",
    "  /  \\   "
};

// Character 3
const char *figure3[] = {
    "  (•_•)   ",
    " <|  |>   ",
    "  /  \\   "
};

// Character 4
const char *figure4[] = {
    "  (-_-)  ",
    " /|  |\\  ",
    "  /  \\   "
};



//Matt's vars
typedef enum {
  STATE_GEN_NEW_NOTE,
  STATE_GUESS_NOTE,
  STATE_RECIEVED
} SystemState;

//define inital state
SystemState state = STATE_GEN_NEW_NOTE;





//Jeremy's variables

#define N_SAMPLES 1024
#define SAMPLE_RATE 48000.0f
#define NUM_FREQS 25

float sin_wave_table[N_SAMPLES];     // output
int period_index = 0;

// Complex buffer for RFFT
float fft_buffer[2 * N_SAMPLES];         // CMSIS expects real input buffer

// Current sample index for iterating through the sine wave table
float sample_idx = 0.0f;
float sin_counter = 0.0f;

// Output DAC amplitude scaling (12-bit)
#define DAC_SCALE 1024.0f

int32_t delay = 10000;
GPIO_PinState lastState = GPIO_PIN_SET;



float freq_table[] = {
    523.25f,   // C5
    587.33f,   // D5
    659.25f,   // E5
    698.46f,   // F5
    783.99f,   // G5
    880.00f,   // A5
    987.77f,   // B5
};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM2_Init(void);
static void MX_I2C2_Init(void);
static void MX_OCTOSPI1_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM4_Init(void);
static void MX_DAC1_Init(void);
/* USER CODE BEGIN PFP */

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
  MX_TIM2_Init();
  MX_I2C2_Init();
  MX_OCTOSPI1_Init();
  MX_USART1_UART_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_DAC1_Init();
  /* USER CODE BEGIN 2 */
  VL53L0X_Init();
  sprintf(output, "Welcome to the music note guesser game. Listen to the sound and pick the notes that matches it:\r\n");
  uint16_t len=strlen(output);
  HAL_UART_Transmit(&huart1, (uint8_t*)output,len, 100);
  HAL_StatusTypeDef statusUART = HAL_UART_Receive_IT(&huart1, &RxSingleChar, 1);
 // int32_t statusH = BSP_HSENSOR_Init();
  //int32_t statusM = BSP_MAGNETO_Init();
  //int32_t statusA = BSP_ACCELERO_Init();
  //int32_t statusP = BSP_PSENSOR_Init();

  // Configure device handle
  /* dev.I2cHandle = &hi2c2;
   dev.I2cDevAddr = 0x52; // default VL53L0X address
   dev.Present = 1;
   VL53L0X_DataInit(&dev);
  SetupSingleShot(dev);
  */




  //BSP_QSPI_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

	if (state == STATE_GEN_NEW_NOTE){
		currentNoteIndex = rand() % NUM_NOTES;

		snprintf(output, RX_BUFFER_SIZE, "New Note Generated, Hover over TOF Sensor to hear note: \r\n", (char*)RxBuffer);
		HAL_UART_Transmit(&huart1, (uint8_t*)output, strlen(output), HAL_MAX_DELAY);

		//generate new note
		generate_sinwave_ifft();

		//Move to guessing state
		state = STATE_GUESS_NOTE;

	}

	else if (state == STATE_GUESS_NOTE){

		VL53L0X_RangingMeasurementData_t RangingData;
		VL53L0X_Error status;
		HAL_Delay(10);
		status = VL53L0X_PerformSingleRangingMeasurement(&dev, &RangingData);
			      	    //osDelay(250);
		if (status == VL53L0X_ERROR_NONE){
			int distance = RangingData.RangeMilliMeter;
			//sprintf(buffer, "ToF Distance = %d mm\r\n", distance);
			if (distance < 100 && !timer_started) {

				//Play note

				timer_started = 1;
				__HAL_TIM_SET_COUNTER(&htim3, 0);  // reset counter
			      	   	            //osDelay(500);
				HAL_TIM_Base_Start_IT(&htim3);     // start timer interrupt
				HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
				HAL_TIM_Base_Start_IT(&htim4);     // start timer interrupt


			}
			else if (distance > 100 && timer_started) {

			  HAL_TIM_Base_Stop_IT(&htim3);
			  HAL_TIM_Base_Stop_IT(&htim4);
			  HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
			  timer_started = 0;

			      	   // }
			      	   // }

			      	    //else
			      	        //sprintf(buffer, "ToF Error: %d\r\n", status);
			}

		}

	}

	else if (state == STATE_RECIEVED){
		// Print the full message safely
		snprintf(output, RX_BUFFER_SIZE, "\r\nMessage received: %s\r\n", (char*)RxBuffer);
		HAL_UART_Transmit(&huart1, (uint8_t*)output, strlen(output), HAL_MAX_DELAY);

		// Find index (case-insensitive)
		int idx = find_note_index((char*)RxBuffer);

		if (idx == currentNoteIndex)
		{

			for(int i=0;i<4;i++) {
				ClearScreen();
				printFigure(figure1, 3);
				ClearScreen();
				printFigure(figure2, 3);
				// Correct
				snprintf(output, RX_BUFFER_SIZE, "Correct guess! '%s' was the target.\r\n", (char*)RxBuffer);
				HAL_UART_Transmit(&huart1, (uint8_t*)output, strlen(output), HAL_MAX_DELAY);
			}

			state = STATE_GEN_NEW_NOTE;


		}
		else if (idx >= 0)
		{
			for(int i=0;i<4;i++) {
				ClearScreen();
				printFigure(figure3, 3);
				ClearScreen();
				printFigure(figure4, 3);
				// Correct
				//  note, but not the target
				snprintf(output, RX_BUFFER_SIZE, "Incorrect note: '%s' is a note but not the target.\r\n", (char*)RxBuffer);
				HAL_UART_Transmit(&huart1, (uint8_t*)output, strlen(output), HAL_MAX_DELAY);
			}
			snprintf(output, RX_BUFFER_SIZE, "Try again: \r\n", (char*)RxBuffer);
			HAL_UART_Transmit(&huart1, (uint8_t*)output, strlen(output), HAL_MAX_DELAY);
			state = STATE_GUESS_NOTE;




		}
		else
		{
			// Not a note
			snprintf(output, RX_BUFFER_SIZE, "Not a note!\r\n");
			HAL_UART_Transmit(&huart1, (uint8_t*)output, strlen(output), HAL_MAX_DELAY);
			state = STATE_GUESS_NOTE;
		}


	}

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
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.MSICalibrationValue = 0;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_MSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 60;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief DAC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_DAC1_Init(void)
{

  /* USER CODE BEGIN DAC1_Init 0 */

  /* USER CODE END DAC1_Init 0 */

  DAC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN DAC1_Init 1 */

  /* USER CODE END DAC1_Init 1 */

  /** DAC Initialization
  */
  hdac1.Instance = DAC1;
  if (HAL_DAC_Init(&hdac1) != HAL_OK)
  {
    Error_Handler();
  }

  /** DAC channel OUT1 config
  */
  sConfig.DAC_SampleAndHold = DAC_SAMPLEANDHOLD_DISABLE;
  sConfig.DAC_Trigger = DAC_TRIGGER_NONE;
  sConfig.DAC_HighFrequency = DAC_HIGH_FREQUENCY_INTERFACE_MODE_ABOVE_80MHZ;
  sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
  sConfig.DAC_ConnectOnChipPeripheral = DAC_CHIPCONNECT_DISABLE;
  sConfig.DAC_UserTrimming = DAC_TRIMMING_FACTORY;
  if (HAL_DAC_ConfigChannel(&hdac1, &sConfig, DAC_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DAC1_Init 2 */

  /* USER CODE END DAC1_Init 2 */

}

/**
  * @brief I2C2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C2_Init(void)
{

  /* USER CODE BEGIN I2C2_Init 0 */

  /* USER CODE END I2C2_Init 0 */

  /* USER CODE BEGIN I2C2_Init 1 */

  /* USER CODE END I2C2_Init 1 */
  hi2c2.Instance = I2C2;
  hi2c2.Init.Timing = 0x30A175AB;
  hi2c2.Init.OwnAddress1 = 0;
  hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c2.Init.OwnAddress2 = 0;
  hi2c2.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c2) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c2, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c2, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C2_Init 2 */

  /* USER CODE END I2C2_Init 2 */

}

/**
  * @brief OCTOSPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_OCTOSPI1_Init(void)
{

  /* USER CODE BEGIN OCTOSPI1_Init 0 */

  /* USER CODE END OCTOSPI1_Init 0 */

  OSPIM_CfgTypeDef OSPIM_Cfg_Struct = {0};

  /* USER CODE BEGIN OCTOSPI1_Init 1 */

  /* USER CODE END OCTOSPI1_Init 1 */
  /* OCTOSPI1 parameter configuration*/
  hospi1.Instance = OCTOSPI1;
  hospi1.Init.FifoThreshold = 1;
  hospi1.Init.DualQuad = HAL_OSPI_DUALQUAD_DISABLE;
  hospi1.Init.MemoryType = HAL_OSPI_MEMTYPE_MICRON;
  hospi1.Init.DeviceSize = 32;
  hospi1.Init.ChipSelectHighTime = 1;
  hospi1.Init.FreeRunningClock = HAL_OSPI_FREERUNCLK_DISABLE;
  hospi1.Init.ClockMode = HAL_OSPI_CLOCK_MODE_0;
  hospi1.Init.ClockPrescaler = 1;
  hospi1.Init.SampleShifting = HAL_OSPI_SAMPLE_SHIFTING_NONE;
  hospi1.Init.DelayHoldQuarterCycle = HAL_OSPI_DHQC_DISABLE;
  hospi1.Init.ChipSelectBoundary = 0;
  hospi1.Init.DelayBlockBypass = HAL_OSPI_DELAY_BLOCK_BYPASSED;
  if (HAL_OSPI_Init(&hospi1) != HAL_OK)
  {
    Error_Handler();
  }
  OSPIM_Cfg_Struct.ClkPort = 1;
  OSPIM_Cfg_Struct.NCSPort = 1;
  OSPIM_Cfg_Struct.IOLowPort = HAL_OSPIM_IOPORT_1_LOW;
  if (HAL_OSPIM_Config(&hospi1, &OSPIM_Cfg_Struct, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN OCTOSPI1_Init 2 */

  /* USER CODE END OCTOSPI1_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 0;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 12000000;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */
  HAL_TIM_Base_Start_IT(&htim2);
  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 8399;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 9999;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */
  HAL_NVIC_SetPriority(EXTI2_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(TIM3_IRQn);
  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief TIM4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM4_Init(void)
{

  /* USER CODE BEGIN TIM4_Init 0 */

  /* USER CODE END TIM4_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM4_Init 1 */

  /* USER CODE END TIM4_Init 1 */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 2500;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 0;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim4, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM4_Init 2 */

  /* USER CODE END TIM4_Init 2 */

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
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart1) != HAL_OK)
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
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : PUSH_BUTTON_Pin */
  GPIO_InitStruct.Pin = PUSH_BUTTON_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(PUSH_BUTTON_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LED_Pin */
  GPIO_InitStruct.Pin = LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  HAL_NVIC_SetPriority(EXTI2_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(EXTI2_IRQn);
  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{

	if (huart->Instance == USART1)
    {
		HAL_UART_Transmit(&huart1, &RxSingleChar, 1, 10); // echo
		HAL_UART_Receive_IT(&huart1, &RxSingleChar, 1);  // re-enable

		if (RxSingleChar != '\r' && RxSingleChar != '\n')
		{
			if (RxIndex < RX_BUFFER_SIZE - 1)
			{
				RxBuffer[RxIndex++] = RxSingleChar;
			}
		}

		else
		{
			// Enter pressed: terminate string
			RxBuffer[RxIndex] = '\0';
			state = STATE_RECIEVED;
			lineReceived = 1; // Set flag, main loop will handle printing
			RxIndex = 0;      // Reset index for next line
		}
	}
}

void signals()
{
    // Output current sample from precomputed sine wave table
    sin_counter = (uint32_t)((sin_wave_table[(int)sample_idx] + 1.0f) * DAC_SCALE);

    // Increment index, wrap around at table size
    sample_idx += 1.0f;
    if (sample_idx >= N_SAMPLES)
        sample_idx = 0.0f;

    HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, sin_counter);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
    static uint32_t lastInterruptTime = 0;   // keeps track of last press time
    uint32_t currentTime = HAL_GetTick();    // returns milliseconds since boot

    if (GPIO_Pin == PUSH_BUTTON_Pin)
    {
        if ((currentTime - lastInterruptTime) > 200)   // 200 ms debounce
        {
            count = (count + 1) % 4;                   // your button action
            lastInterruptTime = currentTime;           // update debounce timer
        }
    }
}

void generate_sinwave_ifft(void) {
    float freq = freq_table[currentNoteIndex];

    // Clear buffer
    memset(fft_buffer, 0, sizeof(fft_buffer));

    // Find corresponding bin
    int bin = (int)(freq * N_SAMPLES / SAMPLE_RATE);

    if (bin < N_SAMPLES / 2 && bin > 0) {
        // For real FFT, the format is special:
        // fft_buffer[0] = DC component (real)
        // fft_buffer[1] = Nyquist component (real)
        // fft_buffer[2*k] = real part of bin k
        // fft_buffer[2*k+1] = imaginary part of bin k

        // Set the complex coefficient for this frequency
        // For a sine wave, we need imaginary components
        fft_buffer[2 * bin] = 0.0f;         // Real part = 0
        fft_buffer[2 * bin + 1] = -N_SAMPLES/2.0f; // Imaginary part (negative for sine)
    }

    static arm_rfft_fast_instance_f32 S;
    static bool initialized = false;
    if (!initialized) {
        arm_rfft_fast_init_f32(&S, N_SAMPLES);
        initialized = true;
    }

    arm_rfft_fast_f32(&S, fft_buffer, sin_wave_table, 1);

    // No additional scaling needed for real FFT
    sample_idx = 0.0f;
}




int find_note_index(const char *s)
{
    if (!s) return -1;

    // calculate length and create a lowercase temporary copy
    char tmp[RX_BUFFER_SIZE];
    size_t len = strlen(s);
    if (len >= sizeof(tmp)) return -1; // too long, treat as not found

    for (size_t i = 0; i <= len; ++i) // include null terminator
        tmp[i] = (char) tolower((unsigned char)s[i]);

    for (int i = 0; i < NUM_NOTES; ++i)
    {
        if (strcmp(tmp, notes[i]) == 0)
            return i;
    }
    return -1;
}

void printFigure(const char *figure[], int lines) {
    for (int i = 0; i < lines; i++) {
        char buffer[64];
        snprintf(buffer, sizeof(buffer), "%s\r\n", figure[i]);
        HAL_UART_Transmit(&huart1, (uint8_t *)buffer, strlen(buffer), HAL_MAX_DELAY);
    }
    HAL_UART_Transmit(&huart1, (uint8_t *)"\r\n", 2, HAL_MAX_DELAY);
}

void ClearScreen(void) {
	 HAL_Delay(1000);
	 snprintf(output, RX_BUFFER_SIZE, "\x1B[2J\x1B[H");
     HAL_UART_Transmit(&huart1, (uint8_t*)output, strlen(output), HAL_MAX_DELAY);

}

//void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)


void VL53L0X_Init(void)
{
    dev.I2cHandle = &hi2c2;
    dev.I2cDevAddr = 0x52;   // (0x29 << 1)
    dev.Present = 1;

    // 1️⃣ Device initialization
    status = VL53L0X_DataInit(&dev);
    if (status != VL53L0X_ERROR_NONE) {
        printf("VL53L0X_DataInit failed! (%d)\r\n", status);
        return;
    }

    // 2️⃣ Reference calibration + SPAD management
    uint8_t VhvSettings, PhaseCal;
    uint32_t refSpadCount;
    uint8_t isApertureSpads;

    status = VL53L0X_StaticInit(&dev);
    status = VL53L0X_PerformRefCalibration(&dev, &VhvSettings, &PhaseCal);
    status = VL53L0X_PerformRefSpadManagement(&dev, &refSpadCount, &isApertureSpads);

    // 3️⃣ Configure single-shot mode
    SetupSingleShot(dev);

    printf("VL53L0X ready.\r\n");
}

//void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	//int count = 0;

	/*if (htim->Instance == TIM2){
		int32_t statusH = BSP_HSENSOR_Init();
		int32_t statusM = BSP_MAGNETO_Init();
		int32_t statusA = BSP_ACCELERO_Init();
		int32_t statusP = BSP_PSENSOR_Init();
		int16_t mDataXYZ[3] = {0,0,0};
		int16_t aDataXYZ[3] = {0,0,0};

		char buffer[100];
		int humidity =  (int) BSP_HSENSOR_ReadID();
		int pressure = (int) BSP_PSENSOR_ReadPressure();

		if (count == 0){

			sprintf(buffer, "Humidity = %d\r\n", humidity);

		}

		else if (count == 1){
			BSP_MAGNETO_GetXYZ(mDataXYZ);
			sprintf(buffer, "Magneto Data = %d, %d, %d\r\n", mDataXYZ[0], mDataXYZ[1], mDataXYZ[2]);
		}

		else if (count == 2){
			BSP_ACCELERO_AccGetXYZ(aDataXYZ);
			sprintf(buffer, "Accelero Data = %d, %d, %d\r\n", aDataXYZ[0], aDataXYZ[1], aDataXYZ[2]);
		}

		else{

			sprintf(buffer, "Pressure = %d\r\n", pressure);
		}


		int16_t len = strlen(buffer);
		int32_t status = HAL_UART_Transmit(&huart1, (uint8_t *)buffer, len, 100);
	}*/



//}
/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM6 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM6)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */
  else if (htim->Instance == TIM3)
  {
	  //This timer is the timer to be used for the rest of the pproject.
	  // Timer interrupt code here
	  signals();
	  //HAL_TIM_Base_Stop_IT(&htim3); // Stop timer interrupts
	  timer_started = 0; // Reset flag for next time
  }
  else if (htim->Instance == TIM4)
    {
  	  //This timer is the timer to be used for the rest of the pproject.
  	  // Timer interrupt code here

 	  //HAL_TIM_Base_Stop_IT(&htim3); // Stop timer interrupts

    }
  /* USER CODE END Callback 1 */
}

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
