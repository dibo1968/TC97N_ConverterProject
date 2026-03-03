/*********************************************************************************************************************\
 * Fcc.c
 *
2025
*      Author: Dinu Boran
/ *********************************************************************************************************************/


/*********************************************************************************************************************/
/*-----------------------------------------------------Includes------------------------------------------------------*/
/*********************************************************************************************************************/
#include <Fcc.h>
#include "IfxAdc_Tmadc.h"
#include "IfxAdc_Fcc.h"
/*********************************************************************************************************************/
/*------------------------------------------------------Macros-------------------------------------------------------*/
/*********************************************************************************************************************/

/*********************************************************************************************************************/
/*-------------------------------------------------Global variables--------------------------------------------------*/
/*********************************************************************************************************************/
IfxAdc_Fcc_Config FccConfig_gds;
IfxAdc_Fcc FccChannel0_gps;
/*********************************************************************************************************************/
/*--------------------------------------------Private Variables/Constants--------------------------------------------*/
/*********************************************************************************************************************/

/*********************************************************************************************************************/
/*------------------------------------------------Function Prototypes------------------------------------------------*/
/*********************************************************************************************************************/
void FccChannelInit(IfxAdc_FccModule channelFcc, uint16 threshold, boolean lowerBoundary, IfxAdc_Fcc_In * pinFcc, uint32 hysteresis, uint32 deglitchCycles);
void FccAllThresholdsUpdate(void);
/*********************************************************************************************************************/
/*---------------------------------------------Function Implementations----------------------------------------------*/
/*********************************************************************************************************************/
void FccInit(void){



    //FccChannelInit(HVHV_I_AC_PRIM_ZCD.chNo, HVHV_IAC_ZCD_TSHD, IfxAdc_FccBoundaryFlag_setonCrossingUpperThresh, &HVHV_I_AC_PRIM_ZCD.pin, HVHV_IAC_ZCD_HYST, 0u);
    //FccChannelInit(HVHV_I_AC_SEC_ZCD.chNo, HVHV_IAC_ZCD_TSHD, IfxAdc_FccBoundaryFlag_setonCrossingUpperThresh, &HVHV_I_AC_SEC_ZCD.pin, HVHV_IAC_ZCD_HYST, 0u);
    //FccChannelInit(HVHV_I_AC_PRIM_OC.chNo, HVHV_IAC_OC, IfxAdc_FccBoundaryFlag_setonCrossingUpperThresh, &HVHV_I_AC_PRIM_OC.pin, 0u, 0u);
    //FccChannelInit(HVHV_I_AC_SEC_OC.chNo, HVHV_IAC_OC, IfxAdc_FccBoundaryFlag_setonCrossingUpperThresh, &HVHV_I_AC_SEC_OC.pin, 0u, 0u);

    //FccChannelInit(PFC_I_AC_U_POS.chNo, PFC_IL_OCPOS, IfxAdc_FccBoundaryFlag_setonCrossingUpperThresh, &PFC_I_AC_U_POS.pin, 0u, PFC_DEGLITCHCYCLES);
    //FccChannelInit(PFC_I_AC_U_NEG.chNo, PFC_IL_OCNEG, IfxAdc_FccBoundaryFlag_setonBelowLowerThresh, &PFC_I_AC_U_NEG.pin, 0u, PFC_DEGLITCHCYCLES);
    //FccChannelInit(PFC_I_AC_V_POS.chNo, PFC_IL_OCPOS, IfxAdc_FccBoundaryFlag_setonCrossingUpperThresh, &PFC_I_AC_V_POS.pin, 0u, PFC_DEGLITCHCYCLES);
    //FccChannelInit(PFC_I_AC_V_NEG.chNo, PFC_IL_OCNEG, IfxAdc_FccBoundaryFlag_setonBelowLowerThresh, &PFC_I_AC_V_NEG.pin, 0u, PFC_DEGLITCHCYCLES);
    //FccChannelInit(PFC_I_AC_W_POS.chNo, PFC_IL_OCPOS, IfxAdc_FccBoundaryFlag_setonCrossingUpperThresh, &PFC_I_AC_W_POS.pin, 0u, PFC_DEGLITCHCYCLES);
    //FccChannelInit(PFC_I_AC_W_NEG.chNo, PFC_IL_OCNEG, IfxAdc_FccBoundaryFlag_setonBelowLowerThresh, &PFC_I_AC_W_NEG.pin, 0u, PFC_DEGLITCHCYCLES);


    ADC_ETBFSEL0.B.OUT2SEL = 16u; /* Select FCC0 on boundary flag2 connection to Cluster 0 eGTM */
    ADC_ETBFSEL0.B.OUT1SEL = 18u; /* Select FCC2 on boundary flag1 connection to Cluster 0 eGTM */
    ADC_ETBFSEL0.B.OUT0SEL = 19u; /* Select FCC3 on boundary flag0 connection to Cluster 0 eGTM */


    ADC_ETBFSEL1.B.OUT0SEL = 17u; /* Select FCC1 on boundary flag0 connection to Cluster 1 eGTM */
    ADC_ETBFSEL1.B.OUT3SEL = 19u; /* Select FCC3 on boundary flag3 connection to Cluster 1 eGTM */
    ADC_ETBFSEL1.B.OUT2SEL = 18u; /* Select FCC2 on boundary flag2 connection to Cluster 1 eGTM */


    IfxAdc_initBflPin(&IfxAdc_BFL2_P33_0_OUT, IfxPort_OutputMode_pushPull, IfxPort_PadDriver_cmosAutomotiveSpeed1);
    IfxAdc_initBflPin(&IfxAdc_BFL3_P33_2_OUT, IfxPort_OutputMode_pushPull, IfxPort_PadDriver_cmosAutomotiveSpeed1);


    ADC_GTBFSEL0.B.OUT0SEL = 21u; /* Select FCC5 on boundary flag0 connection to GTM0 */
    ADC_GTBFSEL0.B.OUT1SEL = 23u; /* Select FCC7 on boundary flag1 connection to GTM0 */
    ADC_GTBFSEL0.B.OUT2SEL = 22u; /* Select FCC6 on boundary flag2 connection to GTM0 */
    ADC_GTBFSEL0.B.OUT3SEL = 20u; /* Select FCC4 on boundary flag3 connection to GTM0 */


    ADC_GTBFSEL1.B.OUT1SEL = 24u; /* Select FCC8 on boundary flag1 connection to GTM1 */
    ADC_GTBFSEL1.B.OUT2SEL = 25u; /* Select FCC9 on boundary flag2 connection to GTM1 */



    FccAllThresholdsUpdate();

}

void FccChannelInit(IfxAdc_FccModule channelFcc, uint16 threshold, boolean lowerBoundary, IfxAdc_Fcc_In * pinFcc, uint32 hysteresis, uint32 deglitchCycles){
    IfxAdc_enableFccModule(channelFcc);


    Ifx_ADC_FCC_MODCFG modCfg;
    modCfg.B.TV = threshold;/* Set threshold of FCC  in range 0-1023                                        */

    if(hysteresis > 0){
        modCfg.B.MODE = 2u;

        MODULE_ADC.FCC[channelFcc].HYSTCFG.B.DELM = hysteresis;
        MODULE_ADC.FCC[channelFcc].HYSTCFG.B.DELP = hysteresis;
    }

    modCfg.B.SWTR = 1;                   /* Write new threshold                                                     */
    modCfg.B.GFD = deglitchCycles;       /* Deactivate Glitch filter for fast shutoff or Synchronous rectification  */


    MODULE_ADC.FCC[channelFcc].BFLCFG.B.BFM = 1u;               /* Enable boundary flag                             */
    MODULE_ADC.FCC[channelFcc].BFLCFG.B.BFA = lowerBoundary;    /* 0: Upper limit exceeded 1: lower limit exceeded  */
    MODULE_ADC.FCC[channelFcc].BFLCFG.B.BFS = 0;                /* Select HW boundary flag                          */

    MODULE_ADC.FCC[channelFcc].GATRCFG.B.BFLPOL = IfxAdc_FccGatePolarity_high;  /* Set polarity of BFL to high      */

    MODULE_ADC.FCC[channelFcc].MODCFG.U = modCfg.U;

    MODULE_ADC.FCC[channelFcc].MODEN.B.RUN = 1u;                /* Start FCC channel                                */

    MODULE_ADC.FCC[channelFcc].MODCFG.B.SWTR = 1u;

    IfxAdc_initFccPin(pinFcc, IfxPort_InputMode_noPullDevice, IfxPort_PadDriver_cmosAutomotiveSpeed1);
}

void FccThresholdsUpdate(IfxAdc_FccModule channelFcc, uint32 thresholdVal, uint32 hysteresisVal){

    Ifx_ADC_FCC_MODCFG modCfg;
    modCfg.B.TV = thresholdVal;         /* Set threshold of FCC  in range 0-1023    */

    MODULE_ADC.FCC[channelFcc].HYSTCFG.B.DELM = hysteresisVal;
    MODULE_ADC.FCC[channelFcc].HYSTCFG.B.DELP = hysteresisVal;

    modCfg.B.SWTR = 1;      /* Write new threshold */

    MODULE_ADC.FCC[channelFcc].MODCFG.U = modCfg.U;
}

void FccAllThresholdsUpdate(void){
    for(uint8 i = 0; i < IfxAdc_FccModule_count; i++){
            MODULE_ADC.FCC[i].MODCFG.B.SWTR = 1u;
    }

}
