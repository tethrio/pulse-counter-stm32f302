/*
 * SevenSegment.c
 *
 *  Created on: 10-Jul-2019
 *      Author: Tethrio Technologies
 */

#include "SevenSegment.h"
#include <stdbool.h>
#include <math.h>
#include "stm32f3xx_hal_gpio.h"
#include "stm32f3xx_hal_tim.h"



#define SFT_SW_Pin GPIO_PIN_14
#define SFT_SW_GPIO_Port GPIOC
#define RET_SW_Pin GPIO_PIN_15
#define RET_SW_GPIO_Port GPIOC
#define ENT_SW_Pin GPIO_PIN_5
#define ENT_SW_GPIO_Port GPIOA
#define INC_SW_Pin GPIO_PIN_7
#define INC_SW_GPIO_Port GPIOA
#define SS_A2_Pin GPIO_PIN_0
#define SS_A2_GPIO_Port GPIOB
#define SS_A3_Pin GPIO_PIN_1
#define SS_A3_GPIO_Port GPIOB
#define SS_A0_Pin GPIO_PIN_10
#define SS_A0_GPIO_Port GPIOB
#define SS_A1_Pin GPIO_PIN_11
#define SS_A1_GPIO_Port GPIOB

extern uint16_t UP_SS[6];
extern uint16_t DW_SS[4];
extern uint16_t DDG[22];
extern uint16_t DG[6];

uint16_t debCnt=0;
uint8_t menuRaw, menuCol,menuShift=0;
bool isBlink=false,readPara=false,isDebounce = false,prevMode;
uint8_t blink=0,shiftMax=0;
uint8_t upDG[6] = {0,0,0,0,0,0};
uint8_t dwDG[4] = {0,0,0,0};
uint8_t maxDG[6] = {0,0,0,0,0,0};
uint8_t speedDP = 0;

extern uint32_t cycleTime_1,dutyTime_1,cycleTime_2,dutyTime_2,cycleTime_3,dutyTime_3;
extern uint32_t modeSelect;

extern uint32_t setCnt_1,trigCnt_1,msgWdt_1;

extern uint32_t Ch1BlkCnt_1,Ch1UnbCnt_1,
		 	 	 Ch1BlkCnt_2,Ch1UnbCnt_2,
				 Ch1BlkCnt_3,Ch1UnbCnt_3,
				 Ch1BlkCnt_4,Ch1UnbCnt_4,
				 Ch1BlkCnt_5,Ch1UnbCnt_5;

extern uint32_t Ch2BlkCnt_1,Ch2UnbCnt_1,
		 	 	 Ch2BlkCnt_2,Ch2UnbCnt_2,
				 Ch2BlkCnt_3,Ch2UnbCnt_3,
				 Ch2BlkCnt_4,Ch2UnbCnt_4,
				 Ch2BlkCnt_5,Ch2UnbCnt_5;

extern uint32_t setCnt_2,trigCnt_2,msgWdt_2;

extern uint32_t encPPR;
extern uint32_t wheelDia;
extern uint8_t countUnit;
extern double wheelCircum;

extern TIM_HandleTypeDef TRIG_1_TIMER;
extern TIM_HandleTypeDef ENCODER_TIMER;

extern TIM_HandleTypeDef TRIG_2_TIMER;
extern uint8_t updateDatabase;
extern uint8_t insideMenu;
extern uint8_t dpPos;

void setParameter()
{
	if(menuRaw == 0)
	{
		shiftMax=0;
		isBlink =false;
		menuShift=0;
		dpPos = 0;
		switch(menuCol)
		{
		case 0:
			setDataUP(ch_BL,ch_BL,ch_S,ch_P,ch__,1);
			setDataDW(ch_M,ch_E,ch_N,ch_U);
		break;

		case 1:
			setDataUP(ch_BL,ch_BL,ch_C,1,ch_B,ch_U);
			setDataDW(ch_M,ch_E,ch_N,ch_U);
		break;

		case 2:
			setDataUP(ch_BL,ch_BL,ch_S,ch_P,ch__,2);
			setDataDW(ch_M,ch_E,ch_N,ch_U);
		break;

		case 3:
			setDataUP(ch_BL,ch_BL,ch_C,2,ch_B,ch_U);
			setDataDW(ch_M,ch_E,ch_N,ch_U);
		break;

		case 4:
			setDataUP(ch_BL,ch_E,ch_N,ch_C,0,ch_D);
			setDataDW(ch_M,ch_E,ch_N,ch_U);
		break;

		case 5:
			setDataUP(ch_BL,ch_BL,ch_U,ch_N,ch_I,ch_T);
			setDataDW(ch_M,ch_E,ch_N,ch_U);
		break;
		}
	}
	else if(menuCol==0)
	{
		maxDG[5]=maxDG[4]=maxDG[3]=maxDG[2]=maxDG[1]=maxDG[0]=9;
		dpPos = 0;
		switch(menuRaw)
		{
			case 1:
				numToDigit(pulseToUnit(setCnt_1,countUnit));
				setDataUP(DG[5],DG[4],DG[3],DG[2],DG[1],DG[0]);
				setDataDW(ch_S,ch_C,ch__,1);
				shiftMax=5;
				isBlink =true;
				menuShift=0;
			break;

			case 2:
				numToDigit(trigCnt_1);
				setDataUP(ch_BL,ch_BL,ch_BL,DG[2],DG[1],DG[0]);
				setDataDW(ch_T,ch_T,ch__,1);
				shiftMax=2;
				isBlink =true;
				menuShift=0;
				dpPos = 2;
			break;

			case 3:
				numToDigit(pulseToUnit(msgWdt_1,countUnit));
				setDataUP(DG[5],DG[4],DG[3],DG[2],DG[1],DG[0]);
				setDataDW(ch_M,ch_W,ch__,1);
				shiftMax=5;
				isBlink =true;
				menuShift=0;
			break;
		}
	}
	else if(menuCol==1)
	{
		maxDG[5]=maxDG[4]=maxDG[3]=maxDG[2]=maxDG[1]=maxDG[0]=9;
		shiftMax=5;
		isBlink =true;
		menuShift=0;
		dpPos = 0;

		switch(menuRaw)
		{
			case 1:
				numToDigit(pulseToUnit(Ch1BlkCnt_1,countUnit));
				setDataDW(ch_B,ch_L,ch__,1);
			break;

			case 2:
				numToDigit(pulseToUnit(Ch1UnbCnt_1,countUnit));
				setDataDW(ch_U,ch_B,ch__,1);
			break;

			case 3:
				numToDigit(pulseToUnit(Ch1BlkCnt_2,countUnit));
				setDataDW(ch_B,ch_L,ch__,2);
			break;

			case 4:
				numToDigit(pulseToUnit(Ch1UnbCnt_2,countUnit));
				setDataDW(ch_U,ch_B,ch__,2);
			break;

			case 5:
				numToDigit(pulseToUnit(Ch1BlkCnt_3,countUnit));
				setDataDW(ch_B,ch_L,ch__,3);
			break;

			case 6:
				numToDigit(pulseToUnit(Ch1UnbCnt_3,countUnit));
				setDataDW(ch_U,ch_B,ch__,3);
			break;

			case 7:
				numToDigit(pulseToUnit(Ch1BlkCnt_4,countUnit));
				setDataDW(ch_B,ch_L,ch__,4);
			break;

			case 8:
				numToDigit(pulseToUnit(Ch1UnbCnt_4,countUnit));
				setDataDW(ch_U,ch_B,ch__,4);
			break;

			case 9:
				numToDigit(pulseToUnit(Ch1BlkCnt_5,countUnit));
				setDataDW(ch_B,ch_L,ch__,5);
			break;

			case 10:
				numToDigit(pulseToUnit(Ch1UnbCnt_5,countUnit));
				setDataDW(ch_U,ch_B,ch__,5);
			break;
		}
		setDataUP(DG[5],DG[4],DG[3],DG[2],DG[1],DG[0]);
	}
	else if(menuCol==2)
	{
		maxDG[5]=maxDG[4]=maxDG[3]=maxDG[2]=maxDG[1]=maxDG[0]=9;
		dpPos=0;
		switch(menuRaw)
		{
			case 1:
				numToDigit(pulseToUnit(setCnt_2,countUnit));
				setDataUP(DG[5],DG[4],DG[3],DG[2],DG[1],DG[0]);
				setDataDW(ch_S,ch_C,ch__,2);
				shiftMax=5;
				isBlink =true;
				menuShift=0;
			break;

			case 2:
				numToDigit(trigCnt_2);
				setDataUP(ch_BL,ch_BL,ch_BL,DG[2],DG[1],DG[0]);
				setDataDW(ch_T,ch_T,ch__,2);
				shiftMax=2;
				isBlink =true;
				menuShift=0;
				dpPos = 2;
			break;

			case 3:
				numToDigit(pulseToUnit(msgWdt_2,countUnit));
				setDataUP(DG[5],DG[4],DG[3],DG[2],DG[1],DG[0]);
				setDataDW(ch_M,ch_W,ch__,2);
				shiftMax=5;
				isBlink =true;
				menuShift=0;
			break;
		}
	}
	else if(menuCol==3)
	{
		maxDG[5]=maxDG[4]=maxDG[3]=maxDG[2]=maxDG[1]=maxDG[0]=9;
		shiftMax=5;
		isBlink =true;
		menuShift=0;
		dpPos = 0;
		switch(menuRaw)
		{
			case 1:
				numToDigit(pulseToUnit(Ch2BlkCnt_1,countUnit));
				setDataDW(ch_B,ch_L,ch__,1);
			break;

			case 2:
				numToDigit(pulseToUnit(Ch2UnbCnt_1,countUnit));
				setDataDW(ch_U,ch_B,ch__,1);
			break;

			case 3:
				numToDigit(pulseToUnit(Ch2BlkCnt_2,countUnit));
				setDataDW(ch_B,ch_L,ch__,2);
			break;

			case 4:
				numToDigit(pulseToUnit(Ch2UnbCnt_2,countUnit));
				setDataDW(ch_U,ch_B,ch__,2);
			break;

			case 5:
				numToDigit(pulseToUnit(Ch2BlkCnt_3,countUnit));
				setDataDW(ch_B,ch_L,ch__,3);
			break;

			case 6:
				numToDigit(pulseToUnit(Ch2UnbCnt_3,countUnit));
				setDataDW(ch_U,ch_B,ch__,3);
			break;

			case 7:
				numToDigit(pulseToUnit(Ch2BlkCnt_4,countUnit));
				setDataDW(ch_B,ch_L,ch__,4);
			break;

			case 8:
				numToDigit(pulseToUnit(Ch2UnbCnt_4,countUnit));
				setDataDW(ch_U,ch_B,ch__,4);
			break;

			case 9:
				numToDigit(pulseToUnit(Ch2BlkCnt_5,countUnit));
				setDataDW(ch_B,ch_L,ch__,5);
			break;

			case 10:
				numToDigit(pulseToUnit(Ch2UnbCnt_5,countUnit));
				setDataDW(ch_U,ch_B,ch__,5);
			break;
		}
		setDataUP(DG[5],DG[4],DG[3],DG[2],DG[1],DG[0]);
	}
	else if(menuCol==4)
	{
		maxDG[5]=maxDG[4]=maxDG[3]=maxDG[2]=maxDG[1]=maxDG[0]=9;
		dpPos = 0;
		isBlink =true;
		menuShift=0;
		dpPos = 0;
		switch(menuRaw)
		{
			case 1:
				numToDigit(encPPR);
				setDataUP(ch_BL,DG[4],DG[3],DG[2],DG[1],DG[0]);
				setDataDW(ch_BL,ch_P,ch_P,ch_R);
				shiftMax=4;
			break;

			case 2:
				numToDigit(wheelDia);
				setDataUP(ch_BL,ch_BL,DG[3],DG[2],DG[1],DG[0]);
				setDataDW(ch_BL,ch_D,ch_I,ch_A);
				shiftMax=3;
				dpPos = 1;
			break;
		}
	}
	else if(menuCol==5)
	{
		maxDG[5]=maxDG[4]=maxDG[3]=maxDG[2]=maxDG[1]=maxDG[0]=9;
		shiftMax=0;
		isBlink =false;
		menuShift=0;
		dpPos = 0;
		switch(menuRaw)
		{
			case 1:
				countUnit = UNIT_MM;
				setDataUP(ch_BL,ch_BL,ch_BL,ch_BL,ch_M,ch_M);
				setDataDW(ch_U,ch_N,ch_I,ch_T);
			break;

			case 2:
				countUnit = UNIT_MTR;
				setDataUP(ch_BL,ch_M,ch_E,ch_T,ch_E,ch_R);
				setDataDW(ch_U,ch_N,ch_I,ch_T);
			break;

			case 3:
				countUnit = UNIT_IN;
				setDataUP(ch_BL,ch_BL,ch_BL,ch_BL,ch_I,ch_N);
				setDataDW(ch_U,ch_N,ch_I,ch_T);
			break;

			case 4:
				countUnit = UNIT_PULSE;
				setDataUP(ch_BL,ch_P,ch_U,ch_L,ch_S,ch_E);
				setDataDW(ch_U,ch_N,ch_I,ch_T);
			break;
		}
	}
}

void setting_menu()
{
	readPara = true;
	isBlink =false;
	shiftMax = 0;
	menuRaw=0;
	menuCol=modeSelect;
	prevMode = modeSelect;
	blink=0;
	menuShift=0;
	//modeSelect =0;
	dpPos = 0;
	while(true)
	{
		if(readPara == true)
		{
			readPara = false;
			setParameter();
		}


		writeDisplayUP(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]);
		writeDisplayDW(dwDG[3],dwDG[2],dwDG[1],dwDG[0]);

		if(!HAL_GPIO_ReadPin(RET_SW_GPIO_Port,RET_SW_Pin) && !HAL_GPIO_ReadPin(SFT_SW_GPIO_Port,SFT_SW_Pin) && insideMenu == 0)
		{
			  debCnt++;
			  HAL_Delay(1);
			  if(debCnt >= 20)
			  {
				debCnt=0;
				isBlink =false;
				dpPos = 0;

				dataValidation();
				HAL_Delay(50);
				Flash_Write(MODE_SEL_LOC);
				updateDatabase = 1;
				insideMenu = 1;
				HAL_Delay(50);
				break;
			  }
		}
		else if(!HAL_GPIO_ReadPin(RET_SW_GPIO_Port,RET_SW_Pin) && insideMenu == 0)
		{
			  debCnt++;
			  HAL_Delay(1);
			  if(debCnt >= 10)
			  {
				  debCnt=0;
				  if(menuRaw == 0)
				  {
					  isBlink =false;
					  dpPos = 0;
					  HAL_Delay(50);
					  readParameters();
					  insideMenu = 1;
					  HAL_Delay(50);
					  break;
				  }
				  else
				  {
					  readPara = true;
					  menuRaw = 0;
				  }

			  }
		}
		else if(!HAL_GPIO_ReadPin(SFT_SW_GPIO_Port,SFT_SW_Pin))
		{
			  debCnt++;
			  HAL_Delay(1);
			  if(debCnt >= 10)
			  {
				  debCnt=0;
				  if(menuRaw != 0)
				  {
					  menuShift++;
					  if(menuShift>shiftMax)menuShift=0;
				  }

			  }
		}
		else if(!HAL_GPIO_ReadPin(INC_SW_GPIO_Port,INC_SW_Pin))
		{
			  debCnt++;
			  HAL_Delay(1);
			  if(debCnt >= 5)
			  {
				  debCnt=0;
				  blink=5;
				  if(menuRaw == 0)
				  {
					  menuCol++;
					  if(menuCol > 5)menuCol=0;
					  readPara = true;
				  }
				  else if(menuCol == 5)
				  {
					  menuRaw++;
					  if(menuRaw > UNIT_PULSE)menuRaw=UNIT_MM;
					  readPara = true;
				  }
				  else
				  {
					  blink=5;
					 if(menuShift == 0)
					 {
						 if(++upDG[0] > 9) upDG[0]=0;

					 }
					else if(menuShift == 1)
					{
						if(++upDG[1] > 9) upDG[1]=0;
					}
					else if(menuShift == 2)
					{
						if(++upDG[2] > 9) upDG[2]=0;
					}
					else if(menuShift == 3)
					{
						if(++upDG[3] > 9) upDG[3]=0;
					}
					else if(menuShift == 4)
					{
						if(++upDG[4] > 9) upDG[4]=0;
					}
					else if(menuShift == 5)
					{
						if(++upDG[5] > 9) upDG[5]=0;
					}


					 if(shiftMax == 5)
				     {
					   if (upDG[5] > maxDG[5])
						   upDG[5] = 0;
				       if (upDG[5] == maxDG[5] && upDG[4] > maxDG[4])
				         upDG[4] = 0;
				       if (upDG[5] == maxDG[5] && upDG[4] == maxDG[4] && upDG[3] > maxDG[3])
				         upDG[3] = 0;
				       if (upDG[5] == maxDG[5] && upDG[4] == maxDG[4] && upDG[3] == maxDG[3] && upDG[2] > maxDG[2])
				    	 upDG[2] = 0;
				       if (upDG[5] == maxDG[5] && upDG[4] == maxDG[4] && upDG[3] == maxDG[3] && upDG[2] == maxDG[2] && upDG[1] > maxDG[1])
				    	 upDG[1] = 0;
				       if (upDG[5] == maxDG[5] && upDG[4] == maxDG[4] && upDG[3] == maxDG[3] && upDG[2] == maxDG[2] && upDG[1] == maxDG[1] && upDG[0] > maxDG[0])
				    	 upDG[0] = 0;
				    }
					 if(shiftMax == 4)
				     {
			           if (upDG[4] > maxDG[4])
			        		 upDG[4] = 0;
				       if (upDG[4] == maxDG[4] && upDG[3] > maxDG[3])
				         upDG[3] = 0;
				       if (upDG[4] == maxDG[4] && upDG[3] == maxDG[3] && upDG[2] > maxDG[2])
				         upDG[2] = 0;
				       if (upDG[4] == maxDG[4] && upDG[3] == maxDG[3] && upDG[2] == maxDG[2] && upDG[1] > maxDG[1])
				    	 upDG[1] = 0;
				       if (upDG[4] == maxDG[4] && upDG[3] == maxDG[3] && upDG[2] == maxDG[2] && upDG[1] == maxDG[1] && upDG[0] > maxDG[0])
				    	 upDG[1] = 0;
				    }
					else if(shiftMax == 3)
			        {
						if (upDG[3] > maxDG[3])
			        		 upDG[3] = 0;
			           if (upDG[3] == maxDG[3] && upDG[2] > maxDG[2])
			             upDG[2] = 0;
			           if (upDG[3] == maxDG[3] && upDG[2] == maxDG[2] && upDG[1] > maxDG[1])
			             upDG[1] = 0;
			           if (upDG[3] == maxDG[3] && upDG[2] == maxDG[2] && upDG[1] == maxDG[1] && upDG[0] > maxDG[0])
			             upDG[0] = 0;
			         }
			         else if (shiftMax == 2)
			         {
			           if (upDG[2] > maxDG[2])
			        	upDG[2] = 0;
			           if (upDG[2] == maxDG[2] && upDG[1] > maxDG[1])
			             upDG[1] = 0;
			           if (upDG[2] == maxDG[2] && upDG[1] == maxDG[1] && upDG[0] > maxDG[0])
			             upDG[0] = 0;
			         }
			         else if (shiftMax == 1)
			         {
			        	 if (upDG[1] > maxDG[1])
			        		 upDG[1] = 0;
			           if (upDG[1] == maxDG[1] && upDG[0] > maxDG[0])
			             upDG[0] = 0;
			         }
			         else if(shiftMax == 0)
			         {
			        	 if (upDG[0] > maxDG[0])
			        		 upDG[0] = 0;
			         }

				  }
			  }
		}
		else if(!HAL_GPIO_ReadPin(ENT_SW_GPIO_Port,ENT_SW_Pin) && isDebounce == 0)
		{
			  debCnt++;
			  HAL_Delay(1);
			  if(debCnt >= 6)
			  {
				  debCnt=0;
				  isDebounce=1;
				  if(menuRaw == 0)
				  {
					  if(menuCol == 5) menuRaw = countUnit;
					  else
					  menuRaw++;
					  readPara = true;
				  }
				  else if(menuCol == 0)
				  {
					  saveParameters();
					  menuRaw++;
					  if(menuRaw > 3)menuRaw =1;
					  readPara = true;
				  }
				  else if(menuCol == 1)
				  {
					  saveParameters();
					  menuRaw++;
					  if(menuRaw > 10)menuRaw =1;
					  readPara = true;
				  }
				  else if(menuCol == 2)
				  {
					  saveParameters();
					  menuRaw++;
					  if(menuRaw > 3)menuRaw =1;
					  readPara = true;
				  }
				  else if(menuCol == 3)
				  {
					  saveParameters();
					  menuRaw++;
					  if(menuRaw > 10)menuRaw =1;
					  readPara = true;
				  }
				  else if(menuCol == 4)
				  {
					  saveParameters();
					  menuRaw++;
					  if(menuRaw > 2)menuRaw =1;
					  readPara = true;
				  }
				  else if(menuCol == 5)
				  {
					  saveParameters();
					  menuRaw=0;
//					  if(menuRaw > UNIT_PULSE)menuRaw=UNIT_MM;
					  readPara = true;
				  }
			  }
		}
		else
		{
			debCnt=0;
			isDebounce=0;
		}

		if(HAL_GPIO_ReadPin(RET_SW_GPIO_Port,RET_SW_Pin)) insideMenu = 0;

	}
}

uint32_t pulseToUnit(uint32_t pulse, uint8_t unit)
{
	uint32_t rtn=0;
	switch(unit)
	{
	case UNIT_MM:
		rtn =  round(pulse * wheelCircum);
		dpPos = 0;
		break;

	case UNIT_MTR:
		rtn =  round(pulse * wheelCircum*0.01);
		dpPos = 1;
		break;

	case UNIT_IN:
		rtn =  round(pulse * wheelCircum*0.393701);
		dpPos = 1;
		break;

	case UNIT_PULSE:
		rtn =  pulse;
		dpPos = 0;
		break;

	}
	return rtn;
}


uint32_t unitToPulse(uint32_t qty,uint8_t unit)
{
	uint32_t rtn=0;
	switch(unit)
	{
	case UNIT_MM:
		rtn =  round(qty / wheelCircum);
		break;

	case UNIT_MTR:
		rtn =  round(qty / (wheelCircum*0.01));
		break;

	case UNIT_IN:
		rtn =  round(qty / (wheelCircum*0.393701));
		break;

	case UNIT_PULSE:
		rtn =  qty;
		break;

	}
	return rtn;
}

void dataValidation()
{

	if(Ch1BlkCnt_1 > Ch1UnbCnt_1 || msgWdt_1 < (Ch1UnbCnt_1-Ch1BlkCnt_1))
	{
		 msgWdt_1=Flash_Read(MSG_WDT_1_LOC);
		 Ch1BlkCnt_1 =Flash_Read(CH1_BLK_CNT_1_LOC);
		 Ch1UnbCnt_1 =Flash_Read(CH1_UNB_CNT_1_LOC);
	}
	if(Ch1BlkCnt_2 > Ch1UnbCnt_2 || msgWdt_1 < (Ch1UnbCnt_2-Ch1BlkCnt_2))
	{
		 msgWdt_1=Flash_Read(MSG_WDT_1_LOC);
		 Ch1BlkCnt_2 =Flash_Read(CH1_BLK_CNT_2_LOC);
		 Ch1UnbCnt_2 =Flash_Read(CH1_UNB_CNT_2_LOC);
	}
	if(Ch1BlkCnt_3 > Ch1UnbCnt_3 || msgWdt_1 < (Ch1UnbCnt_3-Ch1BlkCnt_3))
	{
		 msgWdt_1=Flash_Read(MSG_WDT_1_LOC);
		 Ch1BlkCnt_3 =Flash_Read(CH1_BLK_CNT_3_LOC);
		 Ch1UnbCnt_3 =Flash_Read(CH1_UNB_CNT_3_LOC);
	}
	if(Ch1BlkCnt_4 > Ch1UnbCnt_4 || msgWdt_1 < (Ch1UnbCnt_4-Ch1BlkCnt_4))
	{
		 msgWdt_1=Flash_Read(MSG_WDT_1_LOC);
		 Ch1BlkCnt_4 =Flash_Read(CH1_BLK_CNT_4_LOC);
		 Ch1UnbCnt_4 =Flash_Read(CH1_UNB_CNT_4_LOC);
	}
	if(Ch1BlkCnt_5 > Ch1UnbCnt_5 || msgWdt_1 < (Ch1UnbCnt_5-Ch1BlkCnt_5))
	{
		 msgWdt_1=Flash_Read(MSG_WDT_1_LOC);
		 Ch1BlkCnt_5 =Flash_Read(CH1_BLK_CNT_5_LOC);
		 Ch1UnbCnt_5 =Flash_Read(CH1_UNB_CNT_5_LOC);
	}


	if(Ch2BlkCnt_1 > Ch2UnbCnt_1 || msgWdt_2 < (Ch2UnbCnt_1-Ch2BlkCnt_1))
	{
		 msgWdt_2=Flash_Read(MSG_WDT_1_LOC);
		 Ch2BlkCnt_1 =Flash_Read(CH2_BLK_CNT_1_LOC);
		 Ch2UnbCnt_1 =Flash_Read(CH2_UNB_CNT_1_LOC);
	}
	if(Ch2BlkCnt_2 > Ch2UnbCnt_2 || msgWdt_2 < (Ch2UnbCnt_2-Ch2BlkCnt_2))
	{
		 msgWdt_2=Flash_Read(MSG_WDT_1_LOC);
		 Ch2BlkCnt_2 =Flash_Read(CH2_BLK_CNT_2_LOC);
		 Ch2UnbCnt_2 =Flash_Read(CH2_UNB_CNT_2_LOC);
	}
	if(Ch2BlkCnt_3 > Ch2UnbCnt_3 || msgWdt_2 < (Ch2UnbCnt_3-Ch2BlkCnt_3))
	{
		 msgWdt_2=Flash_Read(MSG_WDT_1_LOC);
		 Ch2BlkCnt_3 =Flash_Read(CH2_BLK_CNT_3_LOC);
		 Ch2UnbCnt_3 =Flash_Read(CH2_UNB_CNT_3_LOC);
	}
	if(Ch2BlkCnt_4 > Ch2UnbCnt_4 || msgWdt_2 < (Ch2UnbCnt_4-Ch2BlkCnt_4))
	{
		 msgWdt_2=Flash_Read(MSG_WDT_1_LOC);
		 Ch2BlkCnt_4 =Flash_Read(CH2_BLK_CNT_4_LOC);
		 Ch2UnbCnt_4 =Flash_Read(CH2_UNB_CNT_4_LOC);
	}
	if(Ch2BlkCnt_5 > Ch2UnbCnt_5 || msgWdt_2 < (Ch2UnbCnt_5-Ch2BlkCnt_5))
	{
		 msgWdt_2=Flash_Read(MSG_WDT_1_LOC);
		 Ch2BlkCnt_5 =Flash_Read(CH2_BLK_CNT_5_LOC);
		 Ch2UnbCnt_5 =Flash_Read(CH2_UNB_CNT_5_LOC);
	}
}


void saveParameters()
{
	if(menuCol==0)
	{
		switch(menuRaw)
		{
			case 1:
				setCnt_1=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 2:
				trigCnt_1=digitToNum(0,0,0,upDG[2],upDG[1],upDG[0]);
			break;

			case 3:
				msgWdt_1=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

		}
	}
	else if(menuCol==1)
	{
		switch(menuRaw)
		{
			case 1:
				Ch1BlkCnt_1=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 2:
				Ch1UnbCnt_1=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 3:
				Ch1BlkCnt_2=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 4:
				Ch1UnbCnt_2=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 5:
				Ch1BlkCnt_3=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 6:
				Ch1UnbCnt_3=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 7:
				Ch1BlkCnt_4=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 8:
				Ch1UnbCnt_4=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 9:
				Ch1BlkCnt_5=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 10:
				Ch1UnbCnt_5=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;
		}
	}
	else if(menuCol==2)
	{
		switch(menuRaw)
		{
			case 1:
				setCnt_2=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 2:
				trigCnt_2=digitToNum(0,0,0,upDG[2],upDG[1],upDG[0]);
			break;

			case 3:
				msgWdt_2=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;
		}
	}
	else if(menuCol==3)
	{
		switch(menuRaw)
		{
			case 1:
				Ch2BlkCnt_1=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 2:
				Ch2UnbCnt_1=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 3:
				Ch2BlkCnt_2=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 4:
				Ch2UnbCnt_2=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 5:
				Ch2BlkCnt_3=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 6:
				Ch2UnbCnt_3=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 7:
				Ch2BlkCnt_4=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 8:
				Ch2UnbCnt_4=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 9:
				Ch2BlkCnt_5=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;

			case 10:
				Ch2UnbCnt_5=unitToPulse(digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]),countUnit);
			break;
		}
	}
	else if(menuCol==4)
	{
		switch(menuRaw)
		{
			case 1:
				encPPR=digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]);
			break;

			case 2:
				wheelDia=digitToNum(upDG[5],upDG[4],upDG[3],upDG[2],upDG[1],upDG[0]);
			break;
		}
	}
	else if(menuCol==5)
	{
		countUnit = menuRaw;
	}
}

void numToDigit(uint32_t num) //converts 1234 into 1,2,3,4
{
	for(uint8_t i=0; i<6; i++)
	{
		DG[i] = num%10;
		num = num/10;
	}
}

uint32_t digitToNum(uint8_t dTN_5,uint8_t dTN_4,uint8_t dTN_3,uint8_t dTN_2,uint8_t dTN_1,uint8_t dTN_0)
{
	uint32_t num;
	uint16_t num1;

	dTN_5 *= 10;
	dTN_5 += dTN_4;

	dTN_3 *= 10;
	dTN_3 += dTN_2;

	dTN_1 *= 10;
	dTN_1 += dTN_0;

	num1 = dTN_3;
	num1 *= 100;
	num1 += dTN_1;

	num = dTN_5;
	num*= 10000;
	num += num1;

	return num;

}

void setDataUP(uint8_t U_5,uint8_t U_4,uint8_t U_3,uint8_t U_2,uint8_t U_1,uint8_t U_0)
{
	upDG[0]=U_0;
	upDG[1]=U_1;
	upDG[2]=U_2;
	upDG[3]=U_3;
	upDG[4]=U_4;
	upDG[5]=U_5;
}

void setDataDW(uint8_t D_3,uint8_t D_2,uint8_t D_1,uint8_t D_0)
{
	dwDG[0]=D_0;
	dwDG[1]=D_1;
	dwDG[2]=D_2;
	dwDG[3]=D_3;
}

void writeDisplayUP(uint8_t dg5,uint8_t dg4,uint8_t dg3,uint8_t dg2,uint8_t dg1,uint8_t dg0)
{
	segmentSelect(UP_SS[5]);
	if (isBlink == true)
	{
	  if (menuShift == 5 && blink <5)	GPIOB->ODR &= DDG[ch_BL];
	  else	GPIOB->ODR &= DDG[dg5];
	}
	else	GPIOB->ODR &= DDG[dg5];
	HAL_Delay(1);
	GPIOB->ODR |=0xF3FC;


	segmentSelect(UP_SS[4]);
	if (isBlink == true)
	{
	  if (menuShift == 4 && blink <5) GPIOB->ODR &= DDG[ch_BL];
	  else GPIOB->ODR &= DDG[dg4];
	}
	else
		GPIOB->ODR &= DDG[dg4];
	HAL_Delay(1);
	GPIOB->ODR |=0xF3FC;


	segmentSelect(UP_SS[3]);
	if (isBlink == true)
	{
	  if (menuShift == 3 && blink <5)	GPIOB->ODR &= DDG[ch_BL];
	  else	GPIOB->ODR &= DDG[dg3];
	}
	else
		GPIOB->ODR &= DDG[dg3];
	HAL_Delay(1);
	GPIOB->ODR |=0xF3FC;


	segmentSelect(UP_SS[2]);
	if (isBlink == true)
	{
	  if (menuShift == 2 && blink <5)	GPIOB->ODR &= DDG[ch_BL];
	  else
	  {
		  if(dpPos == 2)	GPIOB->ODR &= (DDG[dg2] & DDG[ch_DP]) ;
		  else	GPIOB->ODR &= DDG[dg2];
	  }
	}
	else
	{
	  if(dpPos == 2)	GPIOB->ODR &= (DDG[dg2] & DDG[ch_DP]) ;
	  else	GPIOB->ODR &= DDG[dg2];
	}
	HAL_Delay(1);
	GPIOB->ODR |=0xF3FC;


	segmentSelect(UP_SS[1]);
	if (isBlink == true)
	{
	  if (menuShift == 1 && blink <5)	GPIOB->ODR &= DDG[ch_BL];
	  else
	  {
		  if(dpPos == 1)	GPIOB->ODR &= (DDG[dg1] & DDG[ch_DP]) ;
		  else	GPIOB->ODR &= DDG[dg1];
	  }
	}
	else
	{
		if(dpPos == 1)	GPIOB->ODR &= (DDG[dg1] & DDG[ch_DP]) ;
		else	GPIOB->ODR &= DDG[dg1];
	}
	HAL_Delay(1);
	GPIOB->ODR |=0xF3FC;


	segmentSelect(UP_SS[0]);
	if (isBlink == true)
	{
	  if (menuShift == 0 && blink <5)	GPIOB->ODR &= DDG[ch_BL];
	  else	GPIOB->ODR &= DDG[dg0];
	}
	else	GPIOB->ODR &= DDG[dg0];
	HAL_Delay(1);
	GPIOB->ODR |=0xF3FC;

	if(isBlink == true)
	{
		blink++;
		if(blink>9)blink = 0;
	}
}

void writeDisplayDW(uint8_t ch3,uint8_t ch2,uint8_t ch1,uint8_t ch0)
{

	segmentSelect(DW_SS[3]);
	GPIOB->ODR &= DDG[ch3];
	HAL_Delay(1);
	GPIOB->ODR |=0xF3FC;

	segmentSelect(DW_SS[2]);
	GPIOB->ODR &= DDG[ch2];
	HAL_Delay(1);
	GPIOB->ODR |=0xF3FC;

	segmentSelect(DW_SS[1]);
	if(speedDP == 1)	GPIOB->ODR &= (DDG[ch1] & DDG[ch_DP]) ;
	else	GPIOB->ODR &= DDG[ch1];
	HAL_Delay(1);
	GPIOB->ODR |=0xF3FC;

	segmentSelect(DW_SS[0]);
	GPIOB->ODR &= DDG[ch0];
	HAL_Delay(1);
	GPIOB->ODR |=0xF3FC;
}

void segmentSelect(uint8_t segNo)
{
	  bool SS_A0,SS_A1,SS_A2,SS_A3;

	  SS_A0 = (segNo >> 3) & 1;
	  SS_A1 = (segNo >> 2) & 1;
	  SS_A2 = (segNo >> 1) & 1;
	  SS_A3 = (segNo >> 0) & 1;

	  HAL_GPIO_WritePin(SS_A0_GPIO_Port, SS_A0_Pin, SS_A0);
	  HAL_GPIO_WritePin(SS_A1_GPIO_Port, SS_A1_Pin, SS_A1);
	  HAL_GPIO_WritePin(SS_A2_GPIO_Port, SS_A2_Pin, SS_A2);
	  HAL_GPIO_WritePin(SS_A3_GPIO_Port, SS_A3_Pin, SS_A3);
}
