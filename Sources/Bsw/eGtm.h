/*********************************************************************************************************************\
 * eGtm.h
 *
 * Created on: 28.12.2025
 * Author: Dinu Boran
/ *********************************************************************************************************************/

#ifndef EGTM_H_
#define EGTM_H_

/*********************************************************************************************************************/
/*-----------------------------------------------------Includes------------------------------------------------------*/
/*********************************************************************************************************************/
#include "Ifx_Types.h"
#include "IfxEgtm_PinMap.h"


/*********************************************************************************************************************/
/*------------------------------------------------------Macros-------------------------------------------------------*/
/*********************************************************************************************************************/
#define DAB_PWM_TB          (tsEGtmTimerConfig){IfxEgtm_Cluster_0, IfxEgtm_Atom_Ch_0, {IfxEgtm_ATOM0_0_TOUT8_P02_8_OUT, IfxPort_PadDriver_cmosAutomotiveSpeed1}}

#define DAB_PWM_PRIMHS1     (tsEGtmTimerConfig){IfxEgtm_Cluster_0, IfxEgtm_Atom_Ch_1, {IfxEgtm_ATOM0_1_TOUT1_P02_1_OUT, IfxPort_PadDriver_cmosAutomotiveSpeed1}}
#define DAB_PWM_PRIMLS1     (tsEGtmTimerConfig){IfxEgtm_Cluster_0, IfxEgtm_Atom_Ch_1, {IfxEgtm_ATOM0_1N_TOUT3_P02_3_OUT, IfxPort_PadDriver_cmosAutomotiveSpeed1}}
#define DAB_PWM_PRIMHS2     (tsEGtmTimerConfig){IfxEgtm_Cluster_0, IfxEgtm_Atom_Ch_2, {IfxEgtm_ATOM0_2_TOUT4_P02_4_OUT, IfxPort_PadDriver_cmosAutomotiveSpeed1}}
#define DAB_PWM_PRIMLS2     (tsEGtmTimerConfig){IfxEgtm_Cluster_0, IfxEgtm_Atom_Ch_2, {IfxEgtm_ATOM0_2N_TOUT5_P02_5_OUT, IfxPort_PadDriver_cmosAutomotiveSpeed1}}

#define DAB_PWM_SECHS1     (tsEGtmTimerConfig){IfxEgtm_Cluster_0, IfxEgtm_Atom_Ch_3, {IfxEgtm_ATOM0_3_TOUT60_P20_1_OUT, IfxPort_PadDriver_cmosAutomotiveSpeed1}}
#define DAB_PWM_SECLS1     (tsEGtmTimerConfig){IfxEgtm_Cluster_0, IfxEgtm_Atom_Ch_3, {IfxEgtm_ATOM0_3N_TOUT7_P02_7_OUT, IfxPort_PadDriver_cmosAutomotiveSpeed1}}
#define DAB_PWM_SECHS2     (tsEGtmTimerConfig){IfxEgtm_Cluster_0, IfxEgtm_Atom_Ch_4, {IfxEgtm_ATOM0_4_TOUT136_P22_10_OUT, IfxPort_PadDriver_cmosAutomotiveSpeed1}}
#define DAB_PWM_SECLS2     (tsEGtmTimerConfig){IfxEgtm_Cluster_0, IfxEgtm_Atom_Ch_4, {IfxEgtm_ATOM0_4N_TOUT41_P23_0_OUT, IfxPort_PadDriver_cmosAutomotiveSpeed1}}

#define DAB_ADC_U_TRIG      (tsEGtmTimerConfig){IfxEgtm_Cluster_0, IfxEgtm_Atom_Ch_5, {IfxEgtm_ATOM0_5_TOUT266_P10_10_OUT, IfxPort_PadDriver_cmosAutomotiveSpeed1}}
#define DAB_ADC_IIN_TRIG    (tsEGtmTimerConfig){IfxEgtm_Cluster_0, IfxEgtm_Atom_Ch_6, {IfxEgtm_ATOM0_6_TOUT124_P11_8_OUT, IfxPort_PadDriver_cmosAutomotiveSpeed1}}
#define DAB_ADC_IOUT_TRIG   (tsEGtmTimerConfig){IfxEgtm_Cluster_0, IfxEgtm_Atom_Ch_7, {IfxEgtm_ATOM0_7_TOUT25_P33_3_OUT, IfxPort_PadDriver_cmosAutomotiveSpeed1}}

#define EGTM_CLK_FREQ       400000000.0f                                    /* CMU clock frequency, in Hertz, Max 400 MHz   */


#define DAB_PWM_FREQ           100000.f
#define DAB_INIT_PWM_PERIOD        (uint32) (EGTM_CLK_FREQ/DAB_PWM_FREQ)        /* HVHV PWM period for ATOM, in ticks            */
#define DAB_FAST_TASK_PERIOD       (uint32) (EGTM_CLK_FREQ/DAB_FAST_TASK_FREQ)
#define DAB_SLOW_TASK_PERIOD       (uint32) (EGTM_CLK_FREQ/DAB_SLOW_TASK_FREQ)


#define DAB_DEADTIME_OP                100.e-9f      /* Deadtime for actively controlled side set to 100ns       */
#define DAB_DEADTIME_SYNC_RECT         300.e-9f      /* Deadtime for synchronous rectification side set to 300ns */

#define DAB_DEADTIME_OP_TICKS          (uint32) (DAB_DEADTIME_OP * EGTM_CLK_FREQ)
#define DAB_DEADTIME_SYNC_RECT_TICKS   (uint32) (DAB_DEADTIME_SYNC_RECT * EGTM_CLK_FREQ)

#define DAB_ADC_MARGIN     (uint32) (EGTM_CLK_FREQ * 50e-9f)
#define DAB_DSADC_MARGIN   (uint32) (EGTM_CLK_FREQ * 1e-6f)
#define DAB_PWMOUT_TIME    (uint32) (EGTM_CLK_FREQ * 2e-6f)


#define HOLD_ERROR_TICKS    (uint32)/*EGTM_CLK_FREQ*HOLD_ERROR_SECONDS*/1

#define SR_UNCHANGED         0xFFFFFFFFu
/*********************************************************************************************************************/
/*-------------------------------------------------Global variables--------------------------------------------------*/
/*********************************************************************************************************************/

/*********************************************************************************************************************/
/*-------------------------------------------------Data Structures---------------------------------------------------*/
/*********************************************************************************************************************/
 typedef struct{
         IfxEgtm_Atom_ToutMap ToutMap_ds;
         IfxPort_PadDriver PadDriver_de;
}tsEGtmTimerPinConfig;
typedef struct{
         IfxEgtm_Cluster cluster_de;
         IfxEgtm_Atom_Ch channel_de;
         tsEGtmTimerPinConfig timerPinConfig_ds;
}tsEGtmTimerConfig;

typedef struct{
        IfxEgtm_Tom_ToutMap ToutMap_ds;
        IfxPort_PadDriver PadDriver_de;
}tsEGtmTomTimerPinConfig;
typedef struct{
         IfxEgtm_Cluster cluster_de;
         IfxEgtm_Tom_Ch channel_de;
         tsEGtmTomTimerPinConfig timerPinConfig_ds;
}tsEGtmTomTimerConfig;

/*********************************************************************************************************************/
/*--------------------------------------------Private Variables/Constants--------------------------------------------*/
/*********************************************************************************************************************/

/*********************************************************************************************************************/
/*------------------------------------------------Function Prototypes------------------------------------------------*/
/*********************************************************************************************************************/
void eGtmInit(void);
//void configEgtmHvHvMode(tsHvHvPwmMode pwmMode, tsHvHvSides hvHvSide);
void eGtmResetDtmLatches(void);
void eGtmEnablePwmSyncHvHv(void);
void eGtmEnablePwmImmediateBridges(uint32 bitmaskActivation);
void eGtmDisablePwmHvHv(void);
//void enablePwmSyncHvHvSide(tsHvHvSides hvHvSide);
//void enablePwmImmediateHvHvSide(tsHvHvSides hvHvSide);
//void disablePwmHvHvSide(tsHvHvSides hvHvSide);
void eGtmConfigureSinglePhaseShift(boolean singlePhaseShift);
uint32 eGtmGetHwErrorDab(void);
void eGtmActivateEGtmClock(void);

IFX_INLINE void eGtmConfigDeadtime(int hvHvSide, uint32 deadtime){
    uint32 deadtime_ldu32 = deadtime;
    if(deadtime < DAB_DEADTIME_OP_TICKS){
        deadtime_ldu32 = DAB_DEADTIME_OP_TICKS;
    }

    if(hvHvSide == /*E_PRIM*/1){
        MODULE_EGTM.CLS[IfxEgtm_Cluster_0].CDTM.DTM[IfxEgtm_Dtm_5].CH_DTV_SR[IfxEgtm_Dtm_Ch_0].B.RELFALL_SR = deadtime_ldu32;
        MODULE_EGTM.CLS[IfxEgtm_Cluster_0].CDTM.DTM[IfxEgtm_Dtm_5].CH_DTV_SR[IfxEgtm_Dtm_Ch_0].B.RELRISE_SR = deadtime_ldu32;
        MODULE_EGTM.CLS[IfxEgtm_Cluster_0].CDTM.DTM[IfxEgtm_Dtm_5].CH_DTV_SR[IfxEgtm_Dtm_Ch_1].B.RELFALL_SR = deadtime_ldu32;
        MODULE_EGTM.CLS[IfxEgtm_Cluster_0].CDTM.DTM[IfxEgtm_Dtm_5].CH_DTV_SR[IfxEgtm_Dtm_Ch_1].B.RELRISE_SR = deadtime_ldu32;
    }
    else if( hvHvSide == /*E_SEC*/8){
        MODULE_EGTM.CLS[IfxEgtm_Cluster_1].CDTM.DTM[IfxEgtm_Dtm_4].CH_DTV_SR[IfxEgtm_Dtm_Ch_0].B.RELFALL_SR = deadtime_ldu32;
        MODULE_EGTM.CLS[IfxEgtm_Cluster_1].CDTM.DTM[IfxEgtm_Dtm_4].CH_DTV_SR[IfxEgtm_Dtm_Ch_0].B.RELRISE_SR = deadtime_ldu32;
        MODULE_EGTM.CLS[IfxEgtm_Cluster_1].CDTM.DTM[IfxEgtm_Dtm_4].CH_DTV_SR[IfxEgtm_Dtm_Ch_1].B.RELFALL_SR = deadtime_ldu32;
        MODULE_EGTM.CLS[IfxEgtm_Cluster_1].CDTM.DTM[IfxEgtm_Dtm_4].CH_DTV_SR[IfxEgtm_Dtm_Ch_1].B.RELRISE_SR = deadtime_ldu32;
    }
}


IFX_INLINE void eGtmSetShadowRegisters(tsEGtmTimerConfig timerConfig, uint32 SR0, uint32 SR1){
    if(SR0 != SR_UNCHANGED){
        MODULE_EGTM.CLS[timerConfig.cluster_de].ATOM.CH[timerConfig.channel_de].SR0.U = SR0;
    }
    if(SR1 != SR_UNCHANGED){
        MODULE_EGTM.CLS[timerConfig.cluster_de].ATOM.CH[timerConfig.channel_de].SR1.U = SR1;
    }
}

IFX_INLINE void eGtmUpdateDeadtime(tsEGtmTimerConfig timerConfig, uint32 ticksDeadtime){

    uint32 ticksDeadtime_ldu32 = (ticksDeadtime < DAB_DEADTIME_OP_TICKS) ? DAB_DEADTIME_OP_TICKS : ticksDeadtime;
    uint32 noDtm_ldu32 = (timerConfig.channel_de > 3u) ? 5u : 4u;
    uint32 noDtmChannel_ldu32 = (timerConfig.channel_de > 3u) ? (timerConfig.channel_de - 4u) : timerConfig.channel_de;

    Ifx_EGTM_CLS_CDTM_DTM_CH_DTV_SR dtvSrReg_lds;
    dtvSrReg_lds.B.RELFALL_SR = ticksDeadtime_ldu32;
    dtvSrReg_lds.B.RELRISE_SR = ticksDeadtime_ldu32;
    dtvSrReg_lds.B.RELFALL_UPD_EN = 1u;
    dtvSrReg_lds.B.RELRISE_UPD_EN = 1u;
    /* Update on rising edge */
    dtvSrReg_lds.B.RELFALL_UPD_FE0RE1 = 1u;
    dtvSrReg_lds.B.RELRISE_UPD_FE0RE1 = 1u;

    MODULE_EGTM.CLS[timerConfig.cluster_de].CDTM.DTM[noDtm_ldu32].CH_DTV_SR[noDtmChannel_ldu32].U = dtvSrReg_lds.U;
}

IFX_INLINE float32 eGtmGetPhaseSyncRect(void){
    uint32 dutycycleTicks_ldu32 = MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_2].GPR0.B.GPR0;
    uint32 periodTicks_ldu32 = MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_2].GPR1.B.GPR1;
    if(periodTicks_ldu32 == 0u){
        periodTicks_ldu32 = 1u;
    }
    return ((float32)dutycycleTicks_ldu32)/((float32)periodTicks_ldu32);
}


#endif /* EGTM_H_ */
