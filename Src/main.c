/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "SevenSegment.h"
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
TIM_HandleTypeDef TRIG_1_TIMER;
TIM_HandleTypeDef ENCODER_TIMER;
TIM_HandleTypeDef TRIG_2_TIMER;
TIM_HandleTypeDef htim17;
TIM_OC_InitTypeDef sConfigOC = {0};
/* USER CODE BEGIN PV */
static FLASH_EraseInitTypeDef EraseInitStruct;
uint32_t Address = 0, PAGEError = 0;

uint16_t DG[6];


uint16_t DDG[27] ={0x7E0F,0x7EFF,0xBE8F,0x3EAF,0x3E7F,0x3F2F,0x3F0F,0x7EBF,0x3E0F,0x3E2F,0x3F9F,
					0x3ECF,0xBF0F,0xFF0F,0x3FDF,0xBF4F,0xBFDF,0xBE1F,0xFFEF,0x7FFF,0xFFFF,0xFFF7,
					0xBE6F,0x3F4F,0xFF4F,0x7FCF,0x3E1F};
uint16_t UP_SS[6] = {5,1,13,9,11,15},DW_SS[4] = {8,4,14,10};

uint32_t encCnt=0;
uint16_t deb_cnt =0;

uint32_t setCnt_1=1000,trigCnt_1=10,msgWdt_1=11000;
uint32_t Ch1BlkCnt_1=1500,Ch1UnbCnt_1=2000,
		 Ch1BlkCnt_2=3500,Ch1UnbCnt_2=4000,
		 Ch1BlkCnt_3=5500,Ch1UnbCnt_3=6000,
		 Ch1BlkCnt_4=7500,Ch1UnbCnt_4=8000,
		 Ch1BlkCnt_5=9500,Ch1UnbCnt_5=10000;

uint32_t setCnt_2=20000,trigCnt_2=10,msgWdt_2=5000;
uint32_t Ch2BlkCnt_1=1500,Ch2UnbCnt_1=2000,
		 Ch2BlkCnt_2=3500,Ch2UnbCnt_2=4000,
		 Ch2BlkCnt_3=5500,Ch2UnbCnt_3=6000,
		 Ch2BlkCnt_4=7500,Ch2UnbCnt_4=8000,
		 Ch2BlkCnt_5=9500,Ch2UnbCnt_5=10000;

uint32_t modeSelect=0;

uint32_t tmr_ch3_ary[11]={0,0,0,0,0,0,0,0,0,0,0};
uint32_t tmr_ch4_ary[11]={0,0,0,0,0,0,0,0,0,0,0};

uint8_t ch3_ptr,ch3_max;
uint8_t ch4_ptr,ch4_max;
uint32_t newSetCnt_1=0, newBlkCnt_1=0, newUnbCnt_1=0, preVal_1=0,diff_1=0,actMsgWdt_1=0,
		 newBlkCnt_2=0, newUnbCnt_2=0, preVal_2=0,newSetCnt_2=0,diff_2=0,actMsgWdt_2=0;

uint8_t countStartFlag=0;
uint8_t updateDatabase = 0;
uint8_t insideMenu = 0;


uint32_t prevMilli=0,prevCNT=0;
uint32_t encPPR=5000;
uint32_t wheelDia = 100;
uint8_t countUnit=UNIT_PULSE;
uint32_t lineSpeed=0;
uint8_t dpPos = 0;
double wheelCircum;

extern uint8_t speedDP;

uint32_t rollOver = 0;
uint32_t speedTimer=0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM16_Init(void);
static void MX_TIM17_Init(void);
/* USER CODE BEGIN PFP */
uint32_t Flash_Read(uint32_t flashAdd);
void Flash_Write();
void FLASH_PageErase(uint32_t PageAddress);
void sortValues();
void readParameters();
void resetCounter(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  UNUSED(GPIO_Pin);
  if(GPIO_Pin == CUTTER_Pin)
  {
	  if(modeSelect == 0 && !HAL_GPIO_ReadPin(CUTTER_GPIO_Port,CUTTER_Pin))
	  {
		  TIM2->CNT=0;
		  //resetCounter();
		  NVIC_SystemReset();
	  }
	  else
	  {
		  TIM1->CNT =0;
		  TIM16->CNT =0;
		  HAL_TIM_OC_Start(&TRIG_1_TIMER, TIM_CHANNEL_1);
		  HAL_TIM_OC_Start(&TRIG_2_TIMER, TIM_CHANNEL_1);
	  }
  }

}


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(htim);

  if(htim->Instance == TIM2 )
  {
	  if(updateDatabase == 1 && countStartFlag == 1)
	  {
		  updateDatabase=0;
		  NVIC_SystemReset();
	  }
	  rollOver = pulseToUnit(TIM2->ARR,countUnit)-prevCNT;
	  prevCNT = 0;
//	  speedTimer = 0;
  }

  if(htim->Instance == TIM17 )
  {
	  speedTimer++;
	  if(encCnt >= prevCNT)
	  {
		 lineSpeed = (encCnt - prevCNT) + rollOver;
		 prevCNT = encCnt;
		 rollOver = 0;
	  }
	  else if(encCnt < prevCNT)
	  {
		 lineSpeed = (prevCNT - encCnt);
		 prevCNT = encCnt;
	  }
//	  if(prevCNT == TIM2->CNT)
//	  {
//		lineSpeed = 0;
//		speedTimer = 0;
//		prevCNT = TIM2->CNT;
//	  }
//	  else
//	  {
//		  lineSpeed = (314 * TIM2->CNT)/(speedTimer*encPPR);
//		  prevCNT = TIM2->CNT;
//	  }
  }

  /* NOTE : This function Should not be modified, when the callback is needed,
            the __HAL_TIM_IC_CaptureCallback could be implemented in the user file
   */
}


void HAL_TIM_OC_DelayElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(htim);
  if(modeSelect == 0)
  {
	  if(htim->Instance == TIM2)
	  {
		  if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_3)
		  {
			  if(TIM2->CCR3 == newSetCnt_1)
			  {
				  HAL_TIM_OC_Start_IT(&TRIG_1_TIMER, TIM_CHANNEL_1);
				  preVal_1 = newSetCnt_1;

				  //tmr_ch3_ary[ch3_ptr] += actMsgWdt_1;
				  //newSetCnt_1=tmr_ch3_ary[ch3_ptr];

				  if(ch3_ptr < (ch3_max-1))
				  {
					if(preVal_1 == tmr_ch3_ary[ch3_ptr + 1])++ch3_ptr;
				  }
			 }

			 if(newBlkCnt_1 !=0 && TIM2->CCR3 == newBlkCnt_1)
			 {
				  HAL_GPIO_WritePin(BLOCK_1_GPIO_Port, BLOCK_1_Pin, GPIO_PIN_SET);
				  preVal_1 = newBlkCnt_1;
				  //tmr_ch3_ary[ch3_ptr] += actMsgWdt_1;

				  if(ch3_ptr+2 > (ch3_max-1))
				  {
					  newBlkCnt_1 = tmr_ch3_ary[1];
				  }
				  else newBlkCnt_1 = tmr_ch3_ary[ch3_ptr+2];



				  if(ch3_ptr < (ch3_max-1))
				  {
				  	if(preVal_1 == tmr_ch3_ary[ch3_ptr + 1])++ch3_ptr;
				  }
			 }
			 else if(newUnbCnt_1 != 0 && TIM2->CCR3 == newUnbCnt_1)
			 {
				  HAL_GPIO_WritePin(BLOCK_1_GPIO_Port, BLOCK_1_Pin, GPIO_PIN_RESET);
				  preVal_1 = newUnbCnt_1;
				  //tmr_ch3_ary[ch3_ptr] += actMsgWdt_1;

				  if(ch3_ptr+2 > (ch3_max-1))
				  {
					  newUnbCnt_1 = tmr_ch3_ary[2];
				  }
				  else newUnbCnt_1 = tmr_ch3_ary[ch3_ptr+2];


				  if(ch3_ptr < (ch3_max-1))
				  {
				  	if(preVal_1 == tmr_ch3_ary[ch3_ptr + 1])++ch3_ptr;
				  }
			  }

			 if(++ch3_ptr >(ch3_max-1))ch3_ptr=0;

			 sConfigOC.Pulse = tmr_ch3_ary[ch3_ptr];
			 HAL_TIM_OC_ConfigChannel(&ENCODER_TIMER, &sConfigOC, TIM_CHANNEL_3);

		  }

		  if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_4)
		  {
			  if(TIM2->CCR4 == newSetCnt_2)
			  {
			  	HAL_TIM_OC_Start_IT(&TRIG_2_TIMER, TIM_CHANNEL_1);
			  	preVal_2 = newSetCnt_2;

			  	//tmr_ch4_ary[ch4_ptr] += actMsgWdt_2;
			  	//newSetCnt_2=tmr_ch4_ary[ch4_ptr];

				 if(ch4_ptr < (ch4_max-1))
				 {
					 if(preVal_2 == tmr_ch4_ary[ch4_ptr + 1])++ch4_ptr;
				 }
			  }

			  if(newBlkCnt_2 != 0 && TIM2->CCR4 == newBlkCnt_2)
			  {
				HAL_GPIO_WritePin(BLOCK_2_GPIO_Port, BLOCK_2_Pin, GPIO_PIN_SET);
			    preVal_2 = newBlkCnt_2;
			    //tmr_ch4_ary[ch4_ptr] += actMsgWdt_2;

				if(ch4_ptr+2 > (ch4_max-1))
				{
				  newBlkCnt_2 = tmr_ch4_ary[1];
				}
				else newBlkCnt_2 = tmr_ch4_ary[ch4_ptr+2];



			    if(ch4_ptr < (ch4_max-1))
			    {
			  		if(preVal_2 == tmr_ch4_ary[ch4_ptr + 1])++ch4_ptr;
			    }
			  }
			  else if(newUnbCnt_2 !=0 && TIM2->CCR4 == newUnbCnt_2)
			  {
				 HAL_GPIO_WritePin(BLOCK_2_GPIO_Port, BLOCK_2_Pin, GPIO_PIN_RESET);
			  	 preVal_2 = newUnbCnt_2;
			  	 //tmr_ch4_ary[ch4_ptr] += actMsgWdt_2;

			  	 if(ch4_ptr+2 > (ch4_max-1))
				{
			  		newUnbCnt_2 = tmr_ch4_ary[2];
				}
				else newUnbCnt_2 = tmr_ch4_ary[ch4_ptr+2];


			  	 if(ch4_ptr < (ch4_max-1))
			  	{
			    	if(preVal_2 == tmr_ch4_ary[ch4_ptr + 1])++ch4_ptr;
			  	}
			  }

			  if(++ch4_ptr >(ch4_max-1))ch4_ptr=0;

			  sConfigOC.Pulse = tmr_ch4_ary[ch4_ptr];
			  HAL_TIM_OC_ConfigChannel(&ENCODER_TIMER, &sConfigOC, TIM_CHANNEL_4);
		  }
  	  }
	  if(htim->Instance == TIM1 && htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
	  {
		  HAL_TIM_OC_Stop_IT(&TRIG_1_TIMER, TIM_CHANNEL_1);
	  }
	  if(htim->Instance == TIM16 && htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
	  {
		  HAL_TIM_OC_Stop_IT(&TRIG_2_TIMER, TIM_CHANNEL_1);
	  }
  }
  /* NOTE : This function Should not be modified, when the callback is needed,
            the __HAL_TIM_OC_DelayElapsedCallback could be implemented in the user file
   */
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
  if(Flash_Read(MODE_SEL_LOC) == 0xFFFFFFFF)
	  Flash_Write(MODE_SEL_LOC);
  else
  {
	  readParameters();
  }
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_TIM16_Init();
  MX_TIM17_Init();
  /* USER CODE BEGIN 2 */
  sortValues();
  /* USER CODE END 2 */
  HAL_TIM_OC_Start_IT(&ENCODER_TIMER, TIM_CHANNEL_4);
  HAL_TIM_OC_Start_IT(&ENCODER_TIMER, TIM_CHANNEL_3);
  HAL_TIM_Base_Start_IT(&ENCODER_TIMER);
  HAL_TIM_Base_Start_IT(&htim17);
  speedTimer=0;
  countStartFlag = 1;

  wheelCircum = ((float)3.14 * wheelDia)/encPPR ;
  if(countUnit == UNIT_PULSE || countUnit == UNIT_MM) speedDP =0;
  else speedDP = 1;


  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
//	  encCnt = TIM2->CNT;
	  encCnt =pulseToUnit(TIM2->CNT,countUnit);

//	  if(((uint32_t)HAL_GetTick() - prevMilli) >= 1000)
//	  {
//		  if(encCnt >= prevCNT)
//		  {
//			 lineSpeed = (encCnt - prevCNT) + rollOver;
//			 prevCNT = encCnt;
//			 rollOver = 0;
//		  }
//		  else if(encCnt < prevCNT)
//		  {
//			 lineSpeed = (prevCNT - encCnt);
//			 prevCNT = encCnt;
//		  }
//		  prevMilli = HAL_GetTick();
//	  }

	  numToDigit(encCnt);
	  if(encCnt <= 9 && (countUnit == UNIT_MM || countUnit == UNIT_PULSE)) DG[1] = ch_BL;
	  if(encCnt <= 99) DG[2] = ch_BL;
	  if(encCnt <= 999) DG[3] = ch_BL;
	  if(encCnt <= 9999) DG[4] = ch_BL;
	  if(encCnt <= 99999) DG[5] = ch_BL;

	  writeDisplayUP(DG[5],DG[4],DG[3],DG[2],DG[1],DG[0]);

	  numToDigit(lineSpeed);
	  if(lineSpeed <= 9 && (countUnit == UNIT_MM || countUnit == UNIT_PULSE)) DG[1] = ch_BL;
	  if(lineSpeed <= 99) DG[2] = ch_BL;
	  if(lineSpeed <= 999) DG[3] = ch_BL;
	  writeDisplayDW(DG[3],DG[2],DG[1],DG[0]);

 	  if(!HAL_GPIO_ReadPin(RET_SW_GPIO_Port,RET_SW_Pin) && !HAL_GPIO_ReadPin(SFT_SW_GPIO_Port,SFT_SW_Pin) && insideMenu == 0)
 	  {
 		  deb_cnt++;
 		  HAL_Delay(1);
 		  if(deb_cnt >= 50)
 		  {
 			deb_cnt = 0;
 			insideMenu = 1;
 			speedDP =0;
 			setting_menu();
 			if(countUnit == UNIT_PULSE || countUnit == UNIT_MM) speedDP =0;
 			else speedDP = 1;
 		  }
 	  }
 	  else if(!HAL_GPIO_ReadPin(RET_SW_GPIO_Port,RET_SW_Pin) && insideMenu == 0)
 	  {
		  deb_cnt++;
		  HAL_Delay(1);
		  if(deb_cnt >= 70)
		  {
			deb_cnt = 0;
			insideMenu = 1;
			NVIC_SystemReset();
		  }
 	 }
 	 else
 	 {
 		deb_cnt = 0;
 	 }

 	 if(HAL_GPIO_ReadPin(RET_SW_GPIO_Port,RET_SW_Pin)) insideMenu = 0;
    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}


static void MX_TIM17_Init(void)
{

  /* USER CODE BEGIN TIM17_Init 0 */

  /* USER CODE END TIM17_Init 0 */

  /* USER CODE BEGIN TIM17_Init 1 */

  /* USER CODE END TIM17_Init 1 */
  htim17.Instance = TIM17;
  htim17.Init.Prescaler = 45000;
  htim17.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim17.Init.Period = 1600;
  htim17.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim17.Init.RepetitionCounter = 0;
  htim17.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim17) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM17_Init 2 */

  /* USER CODE END TIM17_Init 2 */

}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the CPU, AHB and APB busses clocks 
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB busses clocks 
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_TIM1;
  PeriphClkInit.Tim1ClockSelection = RCC_TIM1CLK_HCLK;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}


void resetCounter(void)
{
	TIM1->CNT =0;
	TIM16->CNT =0;
	TIM17->CNT =0;
	HAL_GPIO_WritePin(BLOCK_2_GPIO_Port, BLOCK_2_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(BLOCK_1_GPIO_Port, BLOCK_1_Pin, GPIO_PIN_RESET);
	HAL_TIM_OC_Stop_IT(&TRIG_1_TIMER, TIM_CHANNEL_1);
	HAL_TIM_OC_Stop_IT(&TRIG_2_TIMER, TIM_CHANNEL_1);

	HAL_TIM_Base_DeInit(&TRIG_1_TIMER);
	HAL_TIM_OC_DeInit(&TRIG_1_TIMER);
	HAL_TIM_OnePulse_DeInit(&TRIG_1_TIMER);
	HAL_TIM_Base_MspDeInit(&TRIG_1_TIMER);

	HAL_TIM_Base_DeInit(&TRIG_2_TIMER);
	HAL_TIM_OC_DeInit(&TRIG_2_TIMER);
	HAL_TIM_OnePulse_DeInit(&TRIG_2_TIMER);
	HAL_TIM_Base_MspDeInit(&TRIG_2_TIMER);


	readParameters();
	MX_TIM1_Init();
	MX_TIM16_Init();
	sortValues();


	countStartFlag = 1;
}

void readParameters()
{
	modeSelect =Flash_Read(MODE_SEL_LOC);

	setCnt_1=Flash_Read(SET_CNT_1_LOC); trigCnt_1=Flash_Read(TRG_CNT_1_LOC); msgWdt_1=Flash_Read(MSG_WDT_1_LOC);
	Ch1BlkCnt_1 =Flash_Read(CH1_BLK_CNT_1_LOC);    Ch1UnbCnt_1 =Flash_Read(CH1_BLK_CNT_1_LOC+4);
	Ch1BlkCnt_2 =Flash_Read(CH1_BLK_CNT_1_LOC+8);  Ch1UnbCnt_2 =Flash_Read(CH1_BLK_CNT_1_LOC+12);
	Ch1BlkCnt_3 =Flash_Read(CH1_BLK_CNT_1_LOC+16); Ch1UnbCnt_3 =Flash_Read(CH1_BLK_CNT_1_LOC+20);
	Ch1BlkCnt_4 =Flash_Read(CH1_BLK_CNT_1_LOC+24); Ch1UnbCnt_4 =Flash_Read(CH1_BLK_CNT_1_LOC+28);
	Ch1BlkCnt_5 =Flash_Read(CH1_BLK_CNT_1_LOC+32); Ch1UnbCnt_5 =Flash_Read(CH1_BLK_CNT_1_LOC+36);

	setCnt_2=Flash_Read(SET_CNT_2_LOC); trigCnt_2=Flash_Read(TRG_CNT_2_LOC);msgWdt_2=Flash_Read(MSG_WDT_2_LOC);
	Ch2BlkCnt_1 =Flash_Read(CH2_BLK_CNT_1_LOC);    Ch2UnbCnt_1 =Flash_Read(CH2_BLK_CNT_1_LOC+4);
	Ch2BlkCnt_2 =Flash_Read(CH2_BLK_CNT_1_LOC+8);  Ch2UnbCnt_2 =Flash_Read(CH2_BLK_CNT_1_LOC+12);
	Ch2BlkCnt_3 =Flash_Read(CH2_BLK_CNT_1_LOC+16); Ch2UnbCnt_3 =Flash_Read(CH2_BLK_CNT_1_LOC+20);
	Ch2BlkCnt_4 =Flash_Read(CH2_BLK_CNT_1_LOC+24); Ch2UnbCnt_4 =Flash_Read(CH2_BLK_CNT_1_LOC+28);
	Ch2BlkCnt_5 =Flash_Read(CH2_BLK_CNT_1_LOC+32); Ch2UnbCnt_5 =Flash_Read(CH2_BLK_CNT_1_LOC+36);

	encPPR=Flash_Read(ENC_PPR_LOC);
	wheelDia=Flash_Read(WHL_DIA_LOC);
	countUnit=Flash_Read(CNT_UNT_LOC);
}


void sortValues()
{
	 uint8_t i_t=0,j_t=0;
	 uint32_t temp_t=0;
	 uint8_t ch_ptr=0;
	 diff_1 =0;
	 ch3_max=0;
	 ch3_ptr=0;
	 ch_ptr=0;
	/****************Sorting of array Channel-3**************/
	 tmr_ch3_ary[ch_ptr++]=setCnt_1;

	 if(Ch1BlkCnt_1 != Ch1UnbCnt_1 && Ch1BlkCnt_1 != 0 &&  Ch1UnbCnt_1 != 0)
	 {
		tmr_ch3_ary[ch_ptr++]=Ch1BlkCnt_1+setCnt_1;
		tmr_ch3_ary[ch_ptr++]=Ch1UnbCnt_1+setCnt_1;
		diff_1 += (Ch1UnbCnt_1 - Ch1BlkCnt_1);
	 }
	 if(Ch1BlkCnt_2 != Ch1UnbCnt_2 && Ch1BlkCnt_2 != 0 &&  Ch1UnbCnt_2 != 0)
	 {
		tmr_ch3_ary[ch_ptr++]=Ch1BlkCnt_2+setCnt_1;
		tmr_ch3_ary[ch_ptr++]=Ch1UnbCnt_2+setCnt_1;
		diff_1 += (Ch1UnbCnt_2 - Ch1BlkCnt_2);
	 }
	 if(Ch1BlkCnt_3 != Ch1UnbCnt_3 && Ch1BlkCnt_3 != 0 &&  Ch1UnbCnt_3 != 0)
	 {
		tmr_ch3_ary[ch_ptr++]=Ch1BlkCnt_3+setCnt_1;
		tmr_ch3_ary[ch_ptr++]=Ch1UnbCnt_3+setCnt_1;
		diff_1 += (Ch1UnbCnt_3 - Ch1BlkCnt_3);
	 }
	 if(Ch1BlkCnt_4 != Ch1UnbCnt_4 && Ch1BlkCnt_4 != 0 &&  Ch1UnbCnt_4 != 0)
	 {
		tmr_ch3_ary[ch_ptr++]=Ch1BlkCnt_4+setCnt_1;
		tmr_ch3_ary[ch_ptr++]=Ch1UnbCnt_4+setCnt_1;
		diff_1 += (Ch1UnbCnt_4 - Ch1BlkCnt_4);
	 }
	 if(Ch1BlkCnt_5 != Ch1UnbCnt_5 && Ch1BlkCnt_5 != 0 &&  Ch1UnbCnt_5 != 0)
	 {
		tmr_ch3_ary[ch_ptr++]=Ch1BlkCnt_5+setCnt_1;
		tmr_ch3_ary[ch_ptr++]=Ch1UnbCnt_5+setCnt_1;
		diff_1 += (Ch1UnbCnt_5 - Ch1BlkCnt_5);
	 }

	 newSetCnt_1 = setCnt_1;
	 if(ch_ptr > 1)
	 {
		 newBlkCnt_1 = tmr_ch3_ary[1];
		 newUnbCnt_1 = tmr_ch3_ary[2];
	 }
	 else
	 {
		 newBlkCnt_1 = 0;
		 newUnbCnt_1 = 0;
	 }
	 ch3_max = ch_ptr;


	 for(i_t=0; i_t<ch3_max; i_t++)
	  {
	      for(j_t=i_t+1; j_t<ch3_max; j_t++)
	      {
	          if(tmr_ch3_ary[i_t] > tmr_ch3_ary[j_t])
	          {
	              temp_t     = tmr_ch3_ary[i_t];
	              tmr_ch3_ary[i_t] = tmr_ch3_ary[j_t];
	              tmr_ch3_ary[j_t] = temp_t;
	          }
	      }
	  }

	 sConfigOC.Pulse = tmr_ch3_ary[0];
	 HAL_TIM_OC_ConfigChannel(&ENCODER_TIMER, &sConfigOC, TIM_CHANNEL_3);

//	 TRIG_1_TIMER.Init.Period = trigCnt_1*200;
	 TRIG_1_TIMER.Init.Period = trigCnt_1*16;
	 HAL_TIM_Base_Init(&TRIG_1_TIMER);


	/****************Sorting of array Channel-4**************/
	  ch_ptr=0;
	  diff_2 =0;
	  ch4_max=0;
	  ch4_ptr=0;
	  i_t=0;
	  j_t=0;

	  tmr_ch4_ary[ch_ptr++]=setCnt_2;

	  if(Ch2BlkCnt_1 != Ch2UnbCnt_1 && Ch2BlkCnt_1 != 0 &&  Ch2UnbCnt_1 != 0)
	  {
		  tmr_ch4_ary[ch_ptr++]=Ch2BlkCnt_1+setCnt_2;
		  tmr_ch4_ary[ch_ptr++]=Ch2UnbCnt_1+setCnt_2;
		  diff_2 += (Ch2UnbCnt_1 - Ch2BlkCnt_1);
	  }
	  if(Ch2BlkCnt_2 != Ch2UnbCnt_2 && Ch2BlkCnt_2 != 0 &&  Ch2UnbCnt_2 != 0)
	  {
		  tmr_ch4_ary[ch_ptr++]=Ch2BlkCnt_2+setCnt_2;
		  tmr_ch4_ary[ch_ptr++]=Ch2UnbCnt_2+setCnt_2;
		  diff_2 += (Ch2UnbCnt_2 - Ch2BlkCnt_2);
	  }
	  if(Ch2BlkCnt_3 != Ch2UnbCnt_3 && Ch2BlkCnt_3 != 0 &&  Ch2UnbCnt_3 != 0)
	  {
		  tmr_ch4_ary[ch_ptr++]=Ch2BlkCnt_3+setCnt_2;
		  tmr_ch4_ary[ch_ptr++]=Ch2UnbCnt_3+setCnt_2;
		  diff_2 += (Ch2UnbCnt_3 - Ch2BlkCnt_3);
	  }
	  if(Ch2BlkCnt_4 != Ch2UnbCnt_4 && Ch2BlkCnt_4 != 0 &&  Ch2UnbCnt_4 != 0)
	  {
		  tmr_ch4_ary[ch_ptr++]=Ch2BlkCnt_4+setCnt_2;
		  tmr_ch4_ary[ch_ptr++]=Ch2UnbCnt_4+setCnt_2;
		  diff_2 += (Ch2UnbCnt_4 - Ch2BlkCnt_4);
	  }
	  if(Ch2BlkCnt_5 != Ch2UnbCnt_5 && Ch2BlkCnt_5 != 0 &&  Ch2UnbCnt_5 != 0)
	  {
		  tmr_ch4_ary[ch_ptr++]=Ch2BlkCnt_5+setCnt_2;
		  tmr_ch4_ary[ch_ptr++]=Ch2UnbCnt_5+setCnt_2;
		  diff_2 += (Ch2UnbCnt_5 - Ch2BlkCnt_5);
	  }

	  newSetCnt_2 = setCnt_2;
	  if(ch_ptr > 1)
	  {
		  newBlkCnt_2 = tmr_ch4_ary[1];
		  newUnbCnt_2 = tmr_ch4_ary[2];
	  }
	  else
	  {
		newBlkCnt_2 = 0;
		newUnbCnt_2 = 0;
	  }
	  ch4_max = ch_ptr;
	  actMsgWdt_1 = setCnt_1 +	diff_1 +diff_2+ msgWdt_1;
	  actMsgWdt_2 = setCnt_2 +	diff_1+ diff_2 + msgWdt_2;

	  for(i_t=0; i_t<ch4_max; i_t++)
	  {
		  for(j_t=i_t+1; j_t<ch4_max; j_t++)
		  {
			  if(tmr_ch4_ary[i_t] > tmr_ch4_ary[j_t])
			  {
				  temp_t     = tmr_ch4_ary[i_t];
		          tmr_ch4_ary[i_t] = tmr_ch4_ary[j_t];
		          tmr_ch4_ary[j_t] = temp_t;
			  }
		  }
	  }

	  sConfigOC.Pulse = tmr_ch4_ary[0];
	  HAL_TIM_OC_ConfigChannel(&ENCODER_TIMER, &sConfigOC, TIM_CHANNEL_4);

//	  TRIG_2_TIMER.Init.Period = trigCnt_2*200;
	  TRIG_2_TIMER.Init.Period = trigCnt_2*16;
	  HAL_TIM_Base_Init(&TRIG_2_TIMER);


	  if(actMsgWdt_1 >= actMsgWdt_2) ENCODER_TIMER.Init.Period = actMsgWdt_1;
	  else ENCODER_TIMER.Init.Period = actMsgWdt_2;

	  if (HAL_TIM_OC_Init(&ENCODER_TIMER) != HAL_OK)
	  {
	    Error_Handler();
	  }
}


void Flash_Write(uint32_t flashAdd)
{
	  HAL_FLASH_Unlock();

	  EraseInitStruct.TypeErase   = FLASH_TYPEERASE_PAGES;
	  EraseInitStruct.PageAddress = flashAdd;
	  EraseInitStruct.NbPages     = 1;

	  HAL_FLASHEx_Erase(&EraseInitStruct, &PAGEError);

	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC, 	modeSelect);

	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+4,  setCnt_1);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+8, trigCnt_1);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+12, msgWdt_1);

	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+16,  Ch1BlkCnt_1);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+20, Ch1UnbCnt_1);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+24,  Ch1BlkCnt_2);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+28, Ch1UnbCnt_2);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+32,  Ch1BlkCnt_3);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+36, Ch1UnbCnt_3);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+40,  Ch1BlkCnt_4);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+44, Ch1UnbCnt_4);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+48,  Ch1BlkCnt_5);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+52, Ch1UnbCnt_5);

	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+56,  setCnt_2);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+60, trigCnt_2);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+64, msgWdt_2);

	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+68,  Ch2BlkCnt_1);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+72, Ch2UnbCnt_1);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+76,  Ch2BlkCnt_2);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+80, Ch2UnbCnt_2);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+84,  Ch2BlkCnt_3);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+88, Ch2UnbCnt_3);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+92,  Ch2BlkCnt_4);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+96, Ch2UnbCnt_4);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+100,  Ch2BlkCnt_5);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+104, Ch2UnbCnt_5);

	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+108,  encPPR);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+112, wheelDia);
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, MODE_SEL_LOC+116, countUnit);

	  HAL_FLASH_Lock();
}


uint32_t Flash_Read(uint32_t flashAdd)
{
	uint32_t flashData;
	flashData = *(uint32_t*)flashAdd;
	return flashData;
}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0
  timer calculation:
  Timer clock = 72000000 Hz
  PreScaler = 45000
  tickfreq = Timer clock / PreScaler = 72000000 / 45000 = 1600 Hz
  tickTime = 1 / 1600 = 0.000625
  for 0.01 ms period multiplier will be 16 (0.1/0.0025 = 16)
  USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  TRIG_1_TIMER.Instance = TIM1;
  TRIG_1_TIMER.Init.Prescaler = 45000;
  TRIG_1_TIMER.Init.CounterMode = TIM_COUNTERMODE_UP;
  TRIG_1_TIMER.Init.Period = trigCnt_1*16;
  TRIG_1_TIMER.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  TRIG_1_TIMER.Init.RepetitionCounter = 0;
  TRIG_1_TIMER.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&TRIG_1_TIMER) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&TRIG_1_TIMER, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_OC_Init(&TRIG_1_TIMER) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&TRIG_1_TIMER, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TIMING;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_LOW;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_OC_ConfigChannel(&TRIG_1_TIMER, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.BreakFilter = 0;
  sBreakDeadTimeConfig.Break2State = TIM_BREAK2_DISABLE;
  sBreakDeadTimeConfig.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
  sBreakDeadTimeConfig.Break2Filter = 0;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&TRIG_1_TIMER, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */
  HAL_TIM_MspPostInit(&TRIG_1_TIMER);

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

  TIM_Encoder_InitTypeDef sConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  ENCODER_TIMER.Instance = TIM2;
  ENCODER_TIMER.Init.Prescaler = 1;
  ENCODER_TIMER.Init.CounterMode = TIM_COUNTERMODE_UP;
  ENCODER_TIMER.Init.Period = 999999;
  ENCODER_TIMER.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  ENCODER_TIMER.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_OC_Init(&ENCODER_TIMER) != HAL_OK)
  {
    Error_Handler();
  }
  sConfig.EncoderMode = TIM_ENCODERMODE_TI2;
  sConfig.IC1Polarity = TIM_ICPOLARITY_FALLING;
  sConfig.IC1Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC1Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC1Filter = 5;
  sConfig.IC2Polarity = TIM_ICPOLARITY_FALLING;
  sConfig.IC2Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC2Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC2Filter = 5;
  if (HAL_TIM_Encoder_Init(&ENCODER_TIMER, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&ENCODER_TIMER, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TIMING;
  sConfigOC.Pulse = setCnt_1;
  newSetCnt_1 = setCnt_1;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_OC_ConfigChannel(&ENCODER_TIMER, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.Pulse = setCnt_2;
  newSetCnt_2 = setCnt_2;
  if (HAL_TIM_OC_ConfigChannel(&ENCODER_TIMER, &sConfigOC, TIM_CHANNEL_4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief TIM16 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM16_Init(void)
{

  /* USER CODE BEGIN TIM16_Init 0 */

  /* USER CODE END TIM16_Init 0 */

  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM16_Init 1 */

  /* USER CODE END TIM16_Init 1 */
  TRIG_2_TIMER.Instance = TIM16;
  TRIG_2_TIMER.Init.Prescaler = 45000;
  TRIG_2_TIMER.Init.CounterMode = TIM_COUNTERMODE_UP;
  TRIG_2_TIMER.Init.Period = trigCnt_2*16;
  TRIG_2_TIMER.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  TRIG_2_TIMER.Init.RepetitionCounter = 0;
  TRIG_2_TIMER.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&TRIG_2_TIMER) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_OC_Init(&TRIG_2_TIMER) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TIMING;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_LOW;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_OC_ConfigChannel(&TRIG_2_TIMER, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.BreakFilter = 0;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&TRIG_2_TIMER, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM16_Init 2 */

  /* USER CODE END TIM16_Init 2 */
  HAL_TIM_MspPostInit(&TRIG_2_TIMER);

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
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, BLOCK_1_Pin|BLOCK_2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, SS_A2_Pin|SS_A3_Pin|SS_A0_Pin|SS_A1_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14|GPIO_PIN_15|GPIO_PIN_3|GPIO_PIN_4 
                          |GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7|GPIO_PIN_8, GPIO_PIN_RESET);

  /*Configure GPIO pins : SFT_SW_Pin RET_SW_Pin */
  GPIO_InitStruct.Pin = SFT_SW_Pin|RET_SW_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : BLOCK_1_Pin */
  GPIO_InitStruct.Pin = BLOCK_1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(BLOCK_1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : BLOCK_2_Pin */
  GPIO_InitStruct.Pin = BLOCK_2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(BLOCK_2_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : CUTTER_Pin */
  GPIO_InitStruct.Pin = CUTTER_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(CUTTER_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : ENT_SW_Pin INC_SW_Pin */
  GPIO_InitStruct.Pin = ENT_SW_Pin|INC_SW_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : SS_A2_Pin SS_A3_Pin SS_A0_Pin SS_A1_Pin */
  GPIO_InitStruct.Pin = SS_A2_Pin|SS_A3_Pin|SS_A0_Pin|SS_A1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : PB14 PB15 PB3 PB4 
                           PB5 PB6 PB7 PB8 */
  GPIO_InitStruct.Pin = GPIO_PIN_14|GPIO_PIN_15|GPIO_PIN_3|GPIO_PIN_4 
                          |GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7|GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI4_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI4_IRQn);

}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */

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
void assert_failed(char *file, uint32_t line)
{ 
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
