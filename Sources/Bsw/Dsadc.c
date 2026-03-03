/*********************************************************************************************************************\
 * DsAdc.c
 *
 * Created on: 28.12.2025
 * Author: Dinu Boran
/ *********************************************************************************************************************/

/*********************************************************************************************************************/
/*-----------------------------------------------------Includes------------------------------------------------------*/
/*********************************************************************************************************************/

#include "Dsadc.h"
#include "IfxAdc_Dsadc.h"
#include "Dma.h"
#include "Bsp.h"

/*********************************************************************************************************************/
/*------------------------------------------------------Macros-------------------------------------------------------*/
/*********************************************************************************************************************/


/*********************************************************************************************************************/
/*-------------------------------------------------Global variables--------------------------------------------------*/
/*********************************************************************************************************************/
static const tsConfigDsAdc dsAdcConfigPfc_mdS = {
        .CicDecimation = 128,
        .CicShift = IfxAdc_DsadcCicShift_21to37,
        .GainFactor = 4687,
        .IntegratorShift = IfxAdc_DsadcIntegratorShift_bits4To20,
        .IntegrationWindowSize = 64,
        .RawFullScale_du32 = 0,
        .FModulator_de = IfxAdc_DsadcModulatorFreq_40MHz
};

static const tsConfigDsAdc dsAdcConfigHvHv_mdS = {
        .CicDecimation = 399,
        .CicShift = IfxAdc_DsadcCicShift_26to42,
        .GainFactor = 4952,
        .IntegratorShift = IfxAdc_DsadcIntegratorShift_bits4To20,
        .IntegrationWindowSize = 0,
        .RawFullScale_du32 = 0,
        .FModulator_de = IfxAdc_DsadcModulatorFreq_20MHz
};


/* ExMod configuration for 50 kHz Sampling */
static const tsConfigDsAdc dsAdcConfigExModHvHv_mdS = {
        .CicDecimation = 199, //399
        .CicShift = IfxAdc_DsadcCicShift_24to40,//IfxAdc_DsadcCicShift_27to43,
        .GainFactor = 7983,//6602,
        .IntegratorShift = 0u,
        .IntegrationWindowSize = 0u,
        .RawFullScale_du32 = 0,
        .ExModDivider_de = IfxAdc_ExmodClockFreq_fadcdiv16
};

/*********************************************************************************************************************/
/*------------------------------------------------Function Prototypes------------------------------------------------*/
/*********************************************************************************************************************/

void DsAdcModuleInit(void);
void DsAdcChannelInit(IfxAdc_DsadcChannel channelId, IfxAdc_TmadcTriggerMuxSel trigger, const tsConfigDsAdc dsAdcConfig, IfxAdc_Dsadcp_In * analogPin, uint32 lowerBoundary, uint32 upperBoundary, IfxSrc_Tos serviceProvider, uint32 priority, IfxAdc_DsadcInSel inputPin);
void DsAdcExModChannelInit(IfxAdc_Exmod channelId, const tsConfigDsAdc dsAdcConfig, IfxAdc_Clkout_Out * clkOut, IfxAdc_Data_In * dataIn, uint32 lowerBoundary, uint32 upperBoundary, IfxSrc_Tos serviceProvider, uint32 priority);
void DsAdcExModExtClkChannelInit(IfxAdc_Exmod channelId, const tsConfigDsAdc dsAdcConfig, IfxAdc_Clkin_In * clkIn, IfxAdc_Data_In * dataIn, uint32 lowerBoundary, uint32 upperBoundary, IfxSrc_Tos serviceProvider, uint32 priority);
void DsadcChannelsSync(void);
void DsadcChannelsEnable(void);

/*********************************************************************************************************************/
/*---------------------------------------------Function Implementations----------------------------------------------*/
/*********************************************************************************************************************/
void DsAdcInit(void){

    DsAdcModuleInit();
    DsAdcChannelInit(DSADC_PFC_I_L1, IfxAdc_TmadcTriggerMuxSel_1, dsAdcConfigPfc_mdS, DSADC_PFC_I_L1_PIN, DSADC_AUX_MIN, DSADC_AUX_MAX, 0u, 0u, IfxAdc_DsadcInSel_a);
    DsAdcChannelInit(DSADC_PFC_I_L2, IfxAdc_TmadcTriggerMuxSel_1, dsAdcConfigPfc_mdS, DSADC_PFC_I_L2_PIN, DSADC_AUX_MIN, DSADC_AUX_MAX, 0u, 0u, IfxAdc_DsadcInSel_a);
    DsAdcChannelInit(DSADC_PFC_I_L3, IfxAdc_TmadcTriggerMuxSel_1, dsAdcConfigPfc_mdS, DSADC_PFC_I_L3_PIN, DSADC_AUX_MIN, DSADC_AUX_MAX, 0u, 0u, IfxAdc_DsadcInSel_a);
    DsAdcChannelInit(DSADC_PFC_V_L1, IfxAdc_TmadcTriggerMuxSel_1, dsAdcConfigPfc_mdS, DSADC_PFC_V_L1_PIN, DSADC_OV_V_AC_LOWER, DSADC_OV_V_AC_UPPER, 0u, 0u, IfxAdc_DsadcInSel_a);
    DsAdcChannelInit(DSADC_PFC_V_L2, IfxAdc_TmadcTriggerMuxSel_1, dsAdcConfigPfc_mdS, DSADC_PFC_V_L2_PIN, DSADC_OV_V_AC_LOWER, DSADC_OV_V_AC_UPPER, 0u, 0u, IfxAdc_DsadcInSel_a);
    DsAdcChannelInit(DSADC_PFC_V_L3, IfxAdc_TmadcTriggerMuxSel_1, dsAdcConfigPfc_mdS, DSADC_PFC_V_L3_PIN, DSADC_OV_V_AC_LOWER, DSADC_OV_V_AC_UPPER, 0u, 0u, IfxAdc_DsadcInSel_b);
    DsAdcChannelInit(DSADC_V_DCP, IfxAdc_TmadcTriggerMuxSel_1, dsAdcConfigPfc_mdS, DSADC_V_DCP_PIN, DSADC_OV_V_DC_LOWER, DSADC_OV_V_DC_UPPER, 0u, 0u, IfxAdc_DsadcInSel_a);
    DsAdcChannelInit(DSADC_V_DCM, IfxAdc_TmadcTriggerMuxSel_1, dsAdcConfigPfc_mdS, DSADC_V_DCM_PIN, DSADC_OV_V_DC_LOWER, DSADC_OV_V_DC_UPPER, 0u, 0u, IfxAdc_DsadcInSel_a);

    DsAdcChannelInit(DSADC_HVLV_I_IN, IfxAdc_TmadcTriggerMuxSel_37, dsAdcConfigPfc_mdS, DSADC_HVLV_I_IN_PIN, DSADC_AUX_MIN, DSADC_AUX_MAX, 0u, 0u, IfxAdc_DsadcInSel_a);

    ADC_GTBFSEL1.B.OUT0SEL = 30u; /* Select DSADC4 on boundary flag0 connection to GTM1 */
    ADC_GTBFSEL1.B.OUT3SEL = 29u; /* Select DSADC3 on boundary flag3 connection to GTM1 */

    ADC_GTBFSEL2.B.OUT0SEL = 31u; /* Select DSADC5 on boundary flag0 connection to GTM2 */
    ADC_GTBFSEL2.B.OUT1SEL = 35u; /* Select DSADC9 on boundary flag1 connection to GTM2 */
    ADC_GTBFSEL2.B.OUT2SEL = 32u; /* Select DSADC6 on boundary flag2 connection to GTM2 */



#ifdef EVALBOARD
    DsAdcChannelInit(DSADC_HVHV_I_OUT, IfxAdc_TmadcTriggerMuxSel_37, dsAdcConfigHvHv_mdS, DSADC_HVLV_I_OUT_PIN, DSADC_AUX_MIN, DSADC_AUX_MAX , IfxSrc_Tos_dma0, NO_DMA0_HVHV_I_OUT, IfxAdc_DsadcInSel_a);
    DsAdcChannelInit(DSADC_HVHV_V_SEC, IfxAdc_TmadcTriggerMuxSel_37, dsAdcConfigHvHv_mdS, DSADC_HVLV_V_SEC_PIN, DSADC_AUX_MIN, DSADC_AUX_MAX/*DSADC_OV_V_SEC*/, 0u, 0u, IfxAdc_DsadcInSel_a);
    ADC_ETBFSEL0.B.OUT3SEL = 36u; /* Select DSADC10 on boundary flag3 connection to Cluster 0 eGTM */
    ADC_ETBFSEL1.B.OUT1SEL = 36u; /* Select DSADC10 on boundary flag1 connection to Cluster 1 eGTM */

#else
    DsAdcExModChannelInit(EXMOD_HVHV_V_SEC, dsAdcConfigExModHvHv_mdS, DSADC_HVHV_V_SEC_CLK, DSADC_HVHV_V_SEC_DIN, DSADC_AUX_MIN, DSADC_OV_V_SEC, 0u, 0u);
//    DsAdcExModChannelInit(EXMOD_HVHV_I_OUT, dsAdcConfigExModHvHv_mdS, DSADC_HVHV_I_OUT_CLK, DSADC_HVHV_I_OUT_DIN, DSADC_AUX_MIN, DSADC_AUX_MAX, IfxSrc_Tos_dma0, NO_DMA0_HVHV_I_OUT);
    DsAdcExModExtClkChannelInit(EXMOD_HVHV_I_OUT, dsAdcConfigExModHvHv_mdS, DSADC_HVHV_I_IN_CLK, DSADC_HVHV_I_OUT_DIN, DSADC_AUX_MIN, DSADC_AUX_MAX, IfxSrc_Tos_dma0, NO_DMA0_HVHV_I_OUT);
    ADC_ETBFSEL0.B.OUT3SEL = 40u; /* Select EXMOD0 on boundary flag3 connection to Cluster 0 eGTM */
    ADC_ETBFSEL1.B.OUT1SEL = 40u; /* Select EXMOD0 on boundary flag1 connection to Cluster 0 eGTM */
#endif
    DsadcChannelsEnable();
    DsadcChannelsSync();
}

void DsAdcModuleInit(void){
    IfxAdc_enableDsadcGlobal();
    MODULE_ADC.DSADC.GLOBCFG.B.DSADCSUP = IfxAdc_DsadcSupplyLevel_between3_7V_And_5_5V;
}

/* Initialize single DSADC channel */
void DsAdcChannelInit(IfxAdc_DsadcChannel channelId, IfxAdc_TmadcTriggerMuxSel trigger, const tsConfigDsAdc dsAdcConfig, IfxAdc_Dsadcp_In * analogPin, uint32 lowerBoundary, uint32 upperBoundary, IfxSrc_Tos serviceProvider, uint32 priority, IfxAdc_DsadcInSel inputPin){
    IfxAdc_enableDsadcClock(channelId);

    Ifx_ADC_DSADC_IN_CHCFG chcfg_lds;
    chcfg_lds.U = MODULE_ADC.DSADC.IN[channelId].CHCFG.U;
    chcfg_lds.B.AUTOCAL = FALSE;                                        /* Disable automatic calibration */
    chcfg_lds.B.INSEL = inputPin;                                             /* Select input line A          */
    chcfg_lds.B.INCFGP = 0u;                                            /* Input pin on positive line   */
    chcfg_lds.B.INCFGN = 3u;                                            /* Analog GND on negative line  */
    chcfg_lds.B.DIVM = dsAdcConfig.FModulator_de;
    chcfg_lds.B.RDM   = FALSE;                                          /* Read result signed (equals integrator input */
    chcfg_lds.B.TSM   = FALSE;                                          /* Disable timestamp            */
    chcfg_lds.B.DRM   = 0x1u;                                           /* Disable FIFO                 */
    chcfg_lds.B.SRLVL = 0u;                                             /* FIFO Level                   */
    MODULE_ADC.DSADC.IN[channelId].CHCFG.U = chcfg_lds.U;

    /* Auxiliary filter */
    MODULE_ADC.DSADC.IN[channelId].CICCFG.B.CFAEN = TRUE;
    MODULE_ADC.DSADC.IN[channelId].CICCFG.B.CFADF = IfxAdc_DsadcAuxCicDecFactor_32;

    /* Boundary checks and flag */
    MODULE_ADC.DSADC.IN[channelId].BOUNDSEL.B.BOUNDARYL = lowerBoundary;
    MODULE_ADC.DSADC.IN[channelId].BOUNDSEL.B.BOUNDARYU = upperBoundary;
    MODULE_ADC.DSADC.IN[channelId].BNDCFG.B.BNDMODE = 3u;


    /* Configuration of CIC filter */
    MODULE_ADC.DSADC.IN[channelId].CICCFG.B.CFMDF = dsAdcConfig.CicDecimation;
    MODULE_ADC.DSADC.IN[channelId].GAINCORR.B.CICSHIFT = dsAdcConfig.CicShift;
    MODULE_ADC.DSADC.IN[channelId].GAINCORR.B.GAINFACTOR = dsAdcConfig.GainFactor;


    /* Configuration of Integrator */
    if(dsAdcConfig.IntegrationWindowSize > 0){
        MODULE_ADC.DSADC.IN[channelId].INTTRCFG.B.INTTRM = (uint32)IfxAdc_DsadcTriggerMode_risingEdge;      /* Start integration window by rising edge and stop by falling edge */
        MODULE_ADC.DSADC.IN[channelId].INTTRCFG.B.INTTRDLY = 0u;
        MODULE_ADC.DSADC.IN[channelId].INTTRCFG.B.INTTRS = trigger;


        MODULE_ADC.DSADC.IN[channelId].INTCFG.B.FRC = 0u;                                       /* Reset main filter chain              */
        MODULE_ADC.DSADC.IN[channelId].INTCFG.B.INTEN = TRUE;                                   /* Enable integrator                    */
        MODULE_ADC.DSADC.IN[channelId].INTCFG.B.ISC = dsAdcConfig.IntegratorShift;              /* Remove first 4 bits                  */
        MODULE_ADC.DSADC.IN[channelId].INTCFG.B.NVALDIS = 0;                                    /* Don't discard values                 */
        MODULE_ADC.DSADC.IN[channelId].INTCFG.B.NVALINT = dsAdcConfig.IntegrationWindowSize;    /* Max integration window size          */
        MODULE_ADC.DSADC.IN[channelId].INTCFG.B.IWS = 1u;                                       /* Integration window stopped by trigger*/
    }

    MODULE_ADC.DSADC.IN[channelId].GAINCAL.B.CALFACTOR = 4096;                                  /* Calibration factor equals 1           */
    MODULE_ADC.DSADC.IN[channelId].GAINCAL.B.CALTARGET = dsAdcConfig.RawFullScale_du32;         /* Calibration target                    */
    MODULE_ADC.DSADC.IN[channelId].GAINCTR.B.CALCICS = IfxAdc_DsadcCicShift_21to37;             /* CIC shift during calibration          */
    MODULE_ADC.DSADC.IN[channelId].GAINCTR.B.CALGFAC = 4687u;                                   /* Gainfactor during calibration         */
    MODULE_ADC.DSADC.IN[channelId].GAINCTR.B.CICDEC = IfxAdc_DsadcCicDecimationRate_128;        /* CIC Decimation during calibration     */

    /* Configure service provider on main filter result event */
    if(priority > 0){
        volatile Ifx_SRC_SRCR                *src         = NULL_PTR;
        src = IfxAdc_getDsadcSrcPointer(channelId, 0);
        IfxSrc_init(src, serviceProvider, priority, IfxSrc_VmId_0);
        IfxSrc_enable(src);
        MODULE_ADC.DSADC.IN[channelId].SRCFG.U = 0x3u;
    }

    IfxAdc_initDsadcpPin(analogPin, IfxPort_InputMode_noPullDevice, IfxPort_PadDriver_cmosAutomotiveSpeed1);

}

void DsAdcExModChannelInit(IfxAdc_Exmod channelId, const tsConfigDsAdc dsAdcConfig, IfxAdc_Clkout_Out * clkOut, IfxAdc_Data_In * dataIn, uint32 lowerBoundary, uint32 upperBoundary, IfxSrc_Tos serviceProvider, uint32 priority){
    IfxAdc_enableExmodClock(channelId);

    Ifx_ADC_DSADC_EX_CHCFG chcfg_lds;
    chcfg_lds.U = MODULE_ADC.DSADC.EX[channelId].CHCFG.U;

    chcfg_lds.B.DSR = channelId;
    chcfg_lds.B.CSR = IfxAdc_ExmodClockSource_internal;
    chcfg_lds.B.DIVM  = dsAdcConfig.ExModDivider_de;
    chcfg_lds.B.DSS   = IfxAdc_ExmodDataStream_risingEdge;
    chcfg_lds.B.MANEN = FALSE;
    chcfg_lds.B.RDM   = TRUE;                                           /* Read result unsigned         */
    chcfg_lds.B.TSM   = FALSE;                                          /* Disable timestamp            */
    chcfg_lds.B.DRM   = 0x1u;                                           /* Disable FIFO                 */
    chcfg_lds.B.SRLVL = 0u;                                             /* FIFO Level                   */
    MODULE_ADC.DSADC.EX[channelId].CHCFG.U = chcfg_lds.U;

    /* Auxiliary filter */
    MODULE_ADC.DSADC.EX[channelId].CICCFG.B.CFAEN = TRUE;
    MODULE_ADC.DSADC.EX[channelId].CICCFG.B.CFADF = IfxAdc_DsadcAuxCicDecFactor_32;

    /* Boundary checks and flag */
    MODULE_ADC.DSADC.EX[channelId].BOUNDSEL.B.BOUNDARYL = lowerBoundary;
    MODULE_ADC.DSADC.EX[channelId].BOUNDSEL.B.BOUNDARYU = upperBoundary;
    MODULE_ADC.DSADC.EX[channelId].BNDCFG.B.BNDMODE = 3u;

    /* Configuration of CIC filter*/
    MODULE_ADC.DSADC.EX[channelId].CICCFG.B.CFMDF = dsAdcConfig.CicDecimation;
    MODULE_ADC.DSADC.EX[channelId].GAINCORR.B.CICSHIFT = dsAdcConfig.CicShift;
    MODULE_ADC.DSADC.EX[channelId].GAINCORR.B.GAINFACTOR = dsAdcConfig.GainFactor;


    IfxAdc_initExmodClockOutPin(clkOut, IfxPort_OutputMode_pushPull, IfxPort_PadDriver_cmosAutomotiveSpeed2);
    IfxAdc_initExmodDataPin(dataIn, IfxPort_InputMode_noPullDevice, IfxPort_PadDriver_cmosAutomotiveSpeed1);

    /* Configure service provider on main filter result event */
    if(priority > 0){
        volatile Ifx_SRC_SRCR                *src         = NULL_PTR;
        src = IfxAdc_getDsadcSrcPointer(channelId, 0);
        IfxSrc_init(src, serviceProvider, priority, IfxSrc_VmId_0);
        IfxSrc_enable(src);
        MODULE_ADC.DSADC.IN[channelId].SRCFG.U = 0x3u;
    }
}

void DsAdcExModExtClkChannelInit(IfxAdc_Exmod channelId, const tsConfigDsAdc dsAdcConfig, IfxAdc_Clkin_In * clkIn, IfxAdc_Data_In * dataIn, uint32 lowerBoundary, uint32 upperBoundary, IfxSrc_Tos serviceProvider, uint32 priority){
    IfxAdc_enableExmodClock(channelId);

    Ifx_ADC_DSADC_EX_CHCFG chcfg_lds;
    chcfg_lds.U = MODULE_ADC.DSADC.EX[channelId].CHCFG.U;

    chcfg_lds.B.DSR = channelId;
    chcfg_lds.B.CSR = IfxAdc_ExmodClockSource_inputE;
    chcfg_lds.B.DIVM  = dsAdcConfig.ExModDivider_de;
    chcfg_lds.B.DSS   = IfxAdc_ExmodDataStream_risingEdge;
    chcfg_lds.B.MANEN = FALSE;
    chcfg_lds.B.RDM   = TRUE;                                           /* Read result unsigned         */
    chcfg_lds.B.TSM   = FALSE;                                          /* Disable timestamp            */
    chcfg_lds.B.DRM   = 0x1u;                                           /* Disable FIFO                 */
    chcfg_lds.B.SRLVL = 0u;                                             /* FIFO Level                   */
    MODULE_ADC.DSADC.EX[channelId].CHCFG.U = chcfg_lds.U;

    /* Auxiliary filter */
    MODULE_ADC.DSADC.EX[channelId].CICCFG.B.CFAEN = TRUE;
    MODULE_ADC.DSADC.EX[channelId].CICCFG.B.CFADF = IfxAdc_DsadcAuxCicDecFactor_32;

    /* Boundary checks and flag */
    MODULE_ADC.DSADC.EX[channelId].BOUNDSEL.B.BOUNDARYL = lowerBoundary;
    MODULE_ADC.DSADC.EX[channelId].BOUNDSEL.B.BOUNDARYU = upperBoundary;
    MODULE_ADC.DSADC.EX[channelId].BNDCFG.B.BNDMODE = 3u;

    /* Configuration of CIC filter*/
    MODULE_ADC.DSADC.EX[channelId].CICCFG.B.CFMDF = dsAdcConfig.CicDecimation;
    MODULE_ADC.DSADC.EX[channelId].GAINCORR.B.CICSHIFT = dsAdcConfig.CicShift;
    MODULE_ADC.DSADC.EX[channelId].GAINCORR.B.GAINFACTOR = dsAdcConfig.GainFactor;


    IfxAdc_initExmodClockPin(clkIn, IfxPort_InputMode_noPullDevice, IfxPort_PadDriver_cmosAutomotiveSpeed1);
    IfxAdc_initExmodDataPin(dataIn, IfxPort_InputMode_noPullDevice, IfxPort_PadDriver_cmosAutomotiveSpeed1);

    /* Configure service provider on main filter result event */
    if(priority > 0){
        volatile Ifx_SRC_SRCR                *src         = NULL_PTR;
        src = IfxAdc_getDsadcSrcPointer(channelId, 0);
        IfxSrc_init(src, serviceProvider, priority, IfxSrc_VmId_0);
        IfxSrc_enable(src);
        MODULE_ADC.DSADC.IN[channelId].SRCFG.U = 0x3u;
    }
}

void DsadcChannelsSync(void){
#ifdef EVALBOARD
    /* Wait until calibration is finished */
    while(MODULE_ADC.DSADC.IN[DSADC_HVHV_V_SEC].CHST.B.CAL != IfxAdc_DsadcCalibrationState_calibrated);
    MODULE_ADC.DSADC.GLOBRCF.B.CHRUN = 0x37Fu;                            /* Deactivate Iout and VSec channels */
    MODULE_ADC.DSADC.IN[DSADC_HVHV_V_SEC].CHST.B.CFMDCNT = 0u;           /* Reset CIC decimation counters     */
    MODULE_ADC.DSADC.IN[DSADC_HVHV_I_OUT].CHST.B.CFMDCNT = 0u;
    MODULE_ADC.DSADC.GLOBRCF.B.CHRUN = 0x7FFu;                            /* Reactivate channels               */
#else
    MODULE_ADC.DSADC.GLOBRCF.B.CHRUNE = 0x0u;                            /* Deactivate Iout and VSec channels */
    MODULE_ADC.DSADC.EX[EXMOD_HVHV_V_SEC].CHST.B.CFMDCNT = 0u;           /* Reset CIC decimation counters     */
    MODULE_ADC.DSADC.EX[EXMOD_HVHV_I_OUT].CHST.B.CFMDCNT = 0u;
    MODULE_ADC.DSADC.GLOBRCF.B.CHRUNE = 0x3u;                            /* Deactivate Iout and VSec channels */
#endif
}

void DsadcChannelsEnable(void){
    MODULE_ADC.DSADC.GLOBRCM.B.CHRUNM = DSADC_CHANNEL_MASK;    /* Activate DSADC modulators                  */
    waitTime(IfxStm_getTicksFromMicroseconds(DSADC_T_STARTUP));/* Wait 12us, tSTART defined in data sheet    */
    MODULE_ADC.DSADC.GLOBRCF.B.CHRUN = DSADC_CHANNEL_MASK;     /* Activate DSADC filter chains               */
    MODULE_ADC.DSADC.GLOBRCF.B.CHRUNE = EXMOD_CHANNEL_MASK;    /* Activate EXMOD filter chains               */

    //TODO: Fix calibration for Controlboard
    /* Activate calibration on all analog channels */
#ifdef EVALBOARD
    for(uint32 i = 0; i < NO_DSADC_CH; i++){
        if((1<<i) & DSADC_CHANNEL_MASK){
            MODULE_ADC.DSADC.IN[i].CHCFG.B.CALIB = 1u;
        }
    }
#endif
}
