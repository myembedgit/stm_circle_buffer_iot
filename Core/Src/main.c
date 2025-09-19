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
#include <string.h>
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#define RX_BUFFER_SIZE 200
#define SIZE 100
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

uint8_t tx_data[] = "Embedded World\r\n";

uint8_t rx_buffer[RX_BUFFER_SIZE]; /* main receive buffer */

uint8_t rx_byte;  //single byte store

uint16_t rx_index = 0; /* Current Index */


typedef struct my_cir_buff_tag
{
    uint8_t buff[SIZE];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
}circular_buff;

circular_buff my_buff;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void cir_buff_init(circular_buff *cb)
{
    cb->head  = 0;
    cb->tail  = 0;
    cb->count = 0;
}

bool is_buff_full(circular_buff * cb)
{
    return cb->count == SIZE;
}

bool is_buff_empty(circular_buff * cb)
{
    return cb->count == 0;
}

void buff_enqueue(circular_buff * cb, uint8_t data)
{
    if(is_buff_full(cb))
    {
        printf("Buffer is full, better luck next time\n");
        return ;
    }

    cb->buff[cb->head] = data;
    cb->head = (cb->head + 1) % SIZE; // Avoid buffer over flow
    cb->count ++;
}

uint8_t buff_dequeue(circular_buff * cb)
{
    if(is_buff_empty(cb))
    {
        printf("Bufer is empty now, pls try again....\n");
        return 1;
    }

    uint8_t data;
    data = cb->buff[cb->tail];
    cb->tail = (cb->tail + 1) % SIZE;
    cb->count --;
    return data;
}

void process_data(char  rx_data[])
{
	uint8_t local_buff[SIZE];

	strcpy(local_buff,rx_data);

	printf("%s\n",rx_data);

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
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  cir_buff_init(&my_buff);

  HAL_UART_Transmit(&huart2, tx_data, strlen((char*)tx_data), HAL_MAX_DELAY);

  HAL_UART_Receive_IT(&huart2, &rx_byte, 1);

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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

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
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

#if 0
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        if(rx_byte != '\n')
        {
        	if(is_buff_full(&my_buff) != 1)
        	{
        		buff_enqueue(&my_buff, rx_byte);
        	}
        }
        else /* End of line detected */
        {
        	buff_enqueue(&my_buff,'\r');
        	buff_enqueue(&my_buff,'\n');
        	buff_enqueue(&my_buff,'\0');
        	/* Send back the received string */
        	HAL_UART_Transmit(huart,my_buff.buff,/*strlen((char *)my_buff.buff) - 1*/ my_buff.count, HAL_MAX_DELAY);
        	process_data(my_buff.buff);

        	cir_buff_init(&my_buff);
        }
    	/* Re-enable the interrupt for next byte */
    	HAL_UART_Receive_IT(huart, &rx_byte, 1);
    }
}

#endif

#if 0
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        if (rx_byte != '\n')
        {
            if (!is_buff_full(&my_buff))
            {
                buff_enqueue(&my_buff, rx_byte);
            }
        }
        else
        {
            // terminate string for processing
            buff_enqueue(&my_buff, '\0');

            // process safely in main loop
            printf("Received: %s\n", (char*)my_buff.buff);

            // reset buffer
            cir_buff_init(&my_buff);
        }

        // Re-enable for next byte
        HAL_UART_Receive_IT(huart, &rx_byte, 1);
    }
}

#endif

#if 1

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        if(rx_byte != '\n')
        {
            if(!is_buff_full(&my_buff))
            {
                buff_enqueue(&my_buff, rx_byte);
            }
        }
        else /* End of line detected */
        {
        	process_data((char*)my_buff.buff);
            buff_enqueue(&my_buff,'\r');
            buff_enqueue(&my_buff,'\n');
            buff_enqueue(&my_buff,'\0');

            /* Use count instead of strlen */
            HAL_UART_Transmit(huart, my_buff.buff, my_buff.count - 1, HAL_MAX_DELAY);
            cir_buff_init(&my_buff);
        }

        /* Re-enable the interrupt for next byte */
        HAL_UART_Receive_IT(huart, &rx_byte, 1);
    }
}

#endif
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
