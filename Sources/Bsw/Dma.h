/*********************************************************************************************************************\
 * Dma.h
 *
 * Created on: 28.12.2025
 * Author: Dinu Boran
/ *********************************************************************************************************************/

#ifndef DMA_H_
#define DMA_H_

/*********************************************************************************************************************/
/*-----------------------------------------------------Includes------------------------------------------------------*/
/*********************************************************************************************************************/

#include "Ifx_Types.h"
#include "IfxDma_Dma.h"
#include "IfxGtm_reg.h"

/*********************************************************************************************************************/
/*----------------------------------------------------- Types ------------------------------------------------------*/
/*********************************************************************************************************************/
typedef struct {
//IfxDma_Dma * dma;
IfxDma_ChannelId noDmaChannel;
uint32 srcAddr;
uint32 destAddr;
uint16 isrPrio;
IfxSrc_Tos serviceProvider;
IfxDma_ChannelRequestSource daisyChain;
boolean enableHwReq;
IfxDma_ChannelMoveSize moveSize;
} DmaChannelCfgStruct;

typedef struct {
        DmaChannelCfgStruct *channelPtr;
        uint8 noChannels;
} DmaCfgStruct;

/*********************************************************************************************************************/
/*------------------------------------------------------Macros-------------------------------------------------------*/
/*********************************************************************************************************************/

#define N_TRANSFER 1                /* No of transactions */


/* DMA0 channels */
#define DMA0_DSADC_BASE_ADDRESS     50u
#define NO_DMA0_DSADC_PFC_I_L1      DMA0_DSADC_BASE_ADDRESS
#define NO_DMA0_DSADC_PFC_I_L2      DMA0_DSADC_BASE_ADDRESS - 1u
#define NO_DMA0_DSADC_PFC_I_L3      DMA0_DSADC_BASE_ADDRESS - 2u
#define NO_DMA0_DSADC_PFC_V_L1      DMA0_DSADC_BASE_ADDRESS - 3u
#define NO_DMA0_DSADC_PFC_V_L2      DMA0_DSADC_BASE_ADDRESS - 4u
#define NO_DMA0_DSADC_PFC_V_L3      DMA0_DSADC_BASE_ADDRESS - 5u
#define NO_DMA0_DSADC_PFC_V_DCP     DMA0_DSADC_BASE_ADDRESS - 6u
#define NO_DMA0_DSADC_PFC_V_DCM     DMA0_DSADC_BASE_ADDRESS - 7u
#define NO_DMA0_DSADC_HVHV_V_DCP    DMA0_DSADC_BASE_ADDRESS - 8u
#define NO_DMA0_DSADC_HVHV_V_DCM    DMA0_DSADC_BASE_ADDRESS - 9u


#define DMA0_EXMOD_BASE_ADDRESS     120u
#define NO_DMA0_HVHV_I_OUT          DMA0_EXMOD_BASE_ADDRESS - 11u
#define NO_DMA0_HVHV_V_SEC          DMA0_EXMOD_BASE_ADDRESS - 12u


#define DMA0_TMADC_BASE_ADDRESS     90u
#define NO_DMA0_PFC_I_L1            DMA0_TMADC_BASE_ADDRESS
#define NO_DMA0_PFC_I_L2            DMA0_TMADC_BASE_ADDRESS - 1u
#define NO_DMA0_PFC_I_L3            DMA0_TMADC_BASE_ADDRESS - 2u
#define NO_DMA0_PFC_V_L1            DMA0_TMADC_BASE_ADDRESS - 3u
#define NO_DMA0_PFC_V_L2            DMA0_TMADC_BASE_ADDRESS - 4u
#define NO_DMA0_PFC_V_L3            DMA0_TMADC_BASE_ADDRESS - 5u

#define NO_DMA0_PFC_V_DCP           DMA0_TMADC_BASE_ADDRESS - 7u
#define NO_DMA0_PFC_V_DCM           DMA0_TMADC_BASE_ADDRESS - 8u
#define NO_DMA0_HVHV_V_DCP          DMA0_TMADC_BASE_ADDRESS - 9u
#define NO_DMA0_HVHV_V_DCM          DMA0_TMADC_BASE_ADDRESS - 10u



/* Source addresses for DMA */
#define SRC_ADDR_PFC_I_L1           &ADC_TMADC0_AW1_RES8
#define SRC_ADDR_PFC_I_L2           &ADC_TMADC0_AW1_RES9
#define SRC_ADDR_PFC_I_L3           &ADC_TMADC0_AW1_RES10
#define SRC_ADDR_PFC_V_L1           &ADC_TMADC0_AW1_RES3
#define SRC_ADDR_PFC_V_L2           &ADC_TMADC0_AW1_RES4
#define SRC_ADDR_PFC_V_L3           &ADC_TMADC0_AW1_RES5
#define SRC_ADDR_PFC_V_DCP          &ADC_TMADC1_AW1_RES2
#define SRC_ADDR_PFC_V_DCM          &ADC_TMADC1_AW1_RES7
#define SRC_ADDR_HVHV_V_DCP         &ADC_TMADC1_AW1_RES2
#define SRC_ADDR_HVHV_V_DCM         &ADC_TMADC1_AW1_RES7
#define SRC_ADDR_HVHV_I_OUT         &ADC_TMADC1_AW1_RES3
#define SRC_ADDR_HVLV_I_IN          &ADC_TMADC1_AW1_RES6
#define SRC_ADDR_PFC_I_L1_INTIVAL   &ADC_DSADC_IN0_INTIVAL
#define SRC_ADDR_PFC_I_L2_INTIVAL   &ADC_DSADC_IN1_INTIVAL
#define SRC_ADDR_PFC_I_L3_INTIVAL   &ADC_DSADC_IN2_INTIVAL
#define SRC_ADDR_PFC_V_L1_INTIVAL   &ADC_DSADC_IN3_INTIVAL
#define SRC_ADDR_PFC_V_L2_INTIVAL   &ADC_DSADC_IN4_INTIVAL
#define SRC_ADDR_PFC_V_L3_INTIVAL   &ADC_DSADC_IN5_INTIVAL
#define SRC_ADDR_V_DCP_INTIVAL      &ADC_DSADC_IN6_INTIVAL
#define SRC_ADDR_V_DCM_INTIVAL      &ADC_DSADC_IN9_INTIVAL

#define SRC_ADDR_HVHV_V_SEC_INTIVAL &ADC_DSADC_IN10_INTIVAL
#define SRC_ADDR_HVHV_I_OUT_INTIVAL &ADC_DSADC_IN7_INTIVAL
#define SRC_ADDR_HVHV_V_SEC_RESM    &ADC_DSADC_IN10_RESM
#define SRC_ADDR_HVHV_I_OUT_RESM    &ADC_DSADC_IN7_RESM
#define SRC_ADDR_HVHV_V_SEC_EXRESM  &ADC_DSADC_EX0_RESM
#define SRC_ADDR_HVHV_I_OUT_EXRESM  &ADC_DSADC_EX1_RESM

/*********************************************************************************************************************/
/*------------------------------------------------Function Prototypes------------------------------------------------*/
/*********************************************************************************************************************/
extern DmaCfgStruct dmaCfg;
extern void DmaInit(DmaCfgStruct *cfgPtr);

#endif /* DMA_H_ */
