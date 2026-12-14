/*
 * SevenSegment.h
 *
 *  Created on: 10-Jul-2019
 *      Author: Tethrio Technologies
 */

#ifndef SEVENSEGMENT_H_
#define SEVENSEGMENT_H_

#include "stm32f3xx_hal.h"

#define ENCODER_TIMER htim2
#define TRIG_1_TIMER htim1
#define TRIG_2_TIMER htim16

/*************Flash Memory Locations***************/
#define MODE_SEL_LOC			0x801FC00

#define SET_CNT_1_LOC			0x801FC04
#define TRG_CNT_1_LOC			0x801FC08
#define MSG_WDT_1_LOC			0x801FC0C

#define CH1_BLK_CNT_1_LOC		0x801FC10
#define CH1_UNB_CNT_1_LOC		0x801FC14
#define CH1_BLK_CNT_2_LOC		0x801FC18
#define CH1_UNB_CNT_2_LOC		0x801FC1C
#define CH1_BLK_CNT_3_LOC		0x801FC20
#define CH1_UNB_CNT_3_LOC		0x801FC24
#define CH1_BLK_CNT_4_LOC		0x801FC28
#define CH1_UNB_CNT_4_LOC		0x801FC2C
#define CH1_BLK_CNT_5_LOC		0x801FC30
#define CH1_UNB_CNT_5_LOC		0x801FC34

#define	SET_CNT_2_LOC	    	0x801FC38
#define TRG_CNT_2_LOC			0x801FC3C
#define MSG_WDT_2_LOC			0x801FC40

#define CH2_BLK_CNT_1_LOC		0x801FC44
#define CH2_UNB_CNT_1_LOC		0x801FC48
#define CH2_BLK_CNT_2_LOC		0x801FC4C
#define CH2_UNB_CNT_2_LOC		0x801FC50
#define CH2_BLK_CNT_3_LOC		0x801FC54
#define CH2_UNB_CNT_3_LOC		0x801FC58
#define CH2_BLK_CNT_4_LOC		0x801FC5C
#define CH2_UNB_CNT_4_LOC		0x801FC60
#define CH2_BLK_CNT_5_LOC		0x801FC64
#define CH2_UNB_CNT_5_LOC		0x801FC68


#define ENC_PPR_LOC				0x801FC6C
#define WHL_DIA_LOC				0x801FC70
#define CNT_UNT_LOC				0x801FC74

/*************************************************/

#define ch_M 		10
#define ch_O		0
#define ch_D 		11
#define ch_E 		12
#define ch_C 		13
#define ch_N 		14
#define ch_T 		15
#define ch_R 		16
#define ch_S		5
#define ch_P 		17
#define ch__ 		18
#define ch_I 		19
#define ch_BL	 	20
#define ch_DP		21
#define ch_W		22
#define ch_B		23
#define ch_L		24
#define	ch_U		25
#define	ch_A		26

#define UNIT_MM		1
#define UNIT_MTR	2
#define UNIT_IN		3
#define UNIT_PULSE	4

void writeDisplayUP(uint8_t dg5,uint8_t dg4,uint8_t dg3,uint8_t dg2,uint8_t dg1,uint8_t dg0);
void writeDisplayDW(uint8_t ch3,uint8_t ch2,uint8_t ch1,uint8_t ch0);
void setting_menu();
void setDataDW(uint8_t D_3,uint8_t D_2,uint8_t D_1,uint8_t D_0);
void setDataUP(uint8_t U_5,uint8_t U_4,uint8_t U_3,uint8_t U_2,uint8_t U_1,uint8_t U_0);
uint32_t digitToNum(uint8_t dTN_5,uint8_t dTN_4,uint8_t dTN_3,uint8_t dTN_2,uint8_t dTN_1,uint8_t dTN_0);
void numToDigit(uint32_t num);
void setParameter();
void saveParameters();
void dataValidation();

uint32_t pulseToUnit(uint32_t pulse, uint8_t unit);
uint32_t unitToPulse(uint32_t pulse,uint8_t);

extern uint32_t Flash_Read(uint32_t flashAdd);
extern void Flash_Write();
extern void FLASH_PageErase(uint32_t PageAddress);
extern void readParameters();
void segmentSelect(uint8_t segNo);
#endif /* SEVENSEGMENT_H_ */
