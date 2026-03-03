/*********************************************************************************************************************\
 * DsAdc.h
 *
 * Created on: 28.12.2025
 * Author: Dinu Boran
/ *********************************************************************************************************************/


#ifndef DSADC_H_
#define DSADC_H_


/*********************************************************************************************************************/
/*-----------------------------------------------------Includes------------------------------------------------------*/
/*********************************************************************************************************************/
#include "Ifx_Types.h"
#include "IfxAdc_Dsadc.h"
//#include "Measurements.h"


/*********************************************************************************************************************/
/*------------------------------------------------------Macros-------------------------------------------------------*/
/*********************************************************************************************************************/


#define DSADC_MODULATOR_FREQ      40.0e6u                  /* Modulator frequency in Hz                                     */
#ifdef EVALBOARD
#define DSADC_CHANNEL_MASK        0x7FFu                   /* Configuration mask to enable channel 11 channels              */
#else
#define DSADC_CHANNEL_MASK        0x2FFu                   /* Configuration mask to enable channel 11 channels              */
#endif
#define EXMOD_CHANNEL_MASK        0x3u                     /* Configuration mask to enable channel 2 EXMOD channels         */
#define NO_DSADC_CH               0xEu                     /* Number of DSADC channels on TC499A                            */
#define DSADC_T_STARTUP           12                       /* Startup time of 12us from datasheet                           */

#define DSADC_PFC_I_L1             IfxAdc_DsadcChannel_0
#define DSADC_PFC_I_L2             IfxAdc_DsadcChannel_1
#define DSADC_PFC_I_L3             IfxAdc_DsadcChannel_2
#define DSADC_PFC_V_L1             IfxAdc_DsadcChannel_3
#define DSADC_PFC_V_L2             IfxAdc_DsadcChannel_4
#define DSADC_PFC_V_L3             IfxAdc_DsadcChannel_5
#define DSADC_V_DCP                IfxAdc_DsadcChannel_6
#define DSADC_V_DCM                IfxAdc_DsadcChannel_9
#define DSADC_HVHV_I_OUT           IfxAdc_DsadcChannel_7
#define DSADC_HVLV_I_IN            IfxAdc_DsadcChannel_8
#define DSADC_HVHV_V_SEC           IfxAdc_DsadcChannel_10

#define EXMOD_HVHV_V_SEC           IfxAdc_Exmod_0
#define EXMOD_HVHV_I_OUT           IfxAdc_Exmod_1


#define DSADC_PFC_I_L1_PIN         &IfxAdc_DSADCPA_AN2_IN
#define DSADC_PFC_I_L2_PIN         &IfxAdc_DSADCPA_P40_6_IN
#define DSADC_PFC_I_L3_PIN         &IfxAdc_DSADCPA_AN20_IN
#define DSADC_PFC_V_L1_PIN         &IfxAdc_DSADCPA_AN0_IN
#define DSADC_PFC_V_L2_PIN         &IfxAdc_DSADCPA_P00_8_IN
#define DSADC_PFC_V_L3_PIN         &IfxAdc_DSADCPB_P00_4_IN
#define DSADC_V_DCP_PIN            &IfxAdc_DSADCPA_AN52_IN
#define DSADC_V_DCM_PIN            &IfxAdc_DSADCPA_AN50_IN
#define DSADC_HVLV_I_IN_PIN        &IfxAdc_DSADCPA_P41_1_IN
#define DSADC_HVLV_I_OUT_PIN       &IfxAdc_DSADCPA_AN60_IN
#define DSADC_HVLV_V_SEC_PIN       &IfxAdc_DSADCPA_AN58_IN

#define DSADC_HVHV_V_SEC_CLK       &IfxAdc_CLKOUT0_P02_15_OUT
#define DSADC_HVHV_V_SEC_DIN       &IfxAdc_DATA0_P33_6_IN
#define DSADC_HVHV_I_OUT_CLK       &IfxAdc_CLKOUT1_P02_1_OUT
#define DSADC_HVHV_I_IN_CLK        &IfxAdc_CLKIN4_P02_1_IN
#define DSADC_HVHV_I_OUT_DIN       &IfxAdc_DATA1_P33_4_IN

#define DSADC_AUX_MAX              32767
#define DSADC_AUX_MIN              -32767

#define DSADC_OV_V_AC_UPPER        20400u //equals 350V  //15594 //equals 150V
#define DSADC_OV_V_AC_LOWER        1518u // equals -350V //7163u  //equals -150V
#define DSADC_OV_V_DC_UPPER        17548u //equals 430V  5856u  //equals 150V
#define DSADC_OV_V_DC_LOWER        -500u


#ifdef EVALBOARD
#define DSADC_OV_V_SEC             17961u
#else
#define DSADC_OV_V_SEC             25491u //equals 850V
#endif
/*********************************************************************************************************************/
/*--------------------------------------------------Data Structures--------------------------------------------------*/
/*********************************************************************************************************************/

typedef struct{
        uint32 IdcPhaseIIVAL_au32[6];
        uint8 IdcPhaseNVALCNT_au8[6];
} tsDsAdcResultData;

typedef struct{
        uint32 CicDecimation;
        IfxAdc_DsadcCicShift CicShift;
        uint32 GainFactor;
        IfxAdc_DsadcIntegratorShift IntegratorShift;
        uint32 IntegrationWindowSize;
        uint32 RawFullScale_du32;
        IfxAdc_DsadcModulatorFreq FModulator_de;
        IfxAdc_ExmodClockFreq ExModDivider_de;
}
tsConfigDsAdc;

/*********************************************************************************************************************/
/*------------------------------------------------Function Prototypes------------------------------------------------*/
/*********************************************************************************************************************/
void DsAdcInit(void);

#endif /* DSADC_H_ */
