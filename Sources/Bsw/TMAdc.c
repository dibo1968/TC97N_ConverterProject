/*********************************************************************************************************************\
 * TMAdc.c
 *
 * Created on: 28.12.2025
 * Author: Dinu Boran
/ *********************************************************************************************************************/


/*********************************************************************************************************************/
/*-----------------------------------------------------Includes------------------------------------------------------*/
/*********************************************************************************************************************/
#include "IfxAdc_Tmadc.h"
#include "TMAdc.h"
#include "Dma.h"
#include "IfxPmsPm.h"
#include "IfxVtmon_reg.h"
#include "Dsadc.h"
#include "Fcc.h"
/*********************************************************************************************************************/
/*------------------------------------------------------Macros-------------------------------------------------------*/
/*********************************************************************************************************************/
#define NUM_OF_ADC_TRIG_CHANNELS (1)                                   /* Number of ADC trigger signals              */
#define NUM_OF_ADC_CHANNELS      (5)                                   /* Number of ADC channels                     */
#define IFX_INTPRIO_TMADC_SR0  (25)
/*********************************************************************************************************************/
/*-------------------------------------------------Global variables--------------------------------------------------*/
/*********************************************************************************************************************/


typedef struct
{

    float32              dutyCycles[NUM_OF_ADC_TRIG_CHANNELS]; /* Duty Cycle values to hold                          */
    float32              phases[NUM_OF_ADC_TRIG_CHANNELS];     /* PhaseShift values to hold                          */

} EgtmAtomTrigToAdc;

IfxAdc_Tmadc g_tmadc;                                        /* TMADC module handle                                  */
IfxAdc_Tmadc_Ch g_tmadcChannel[NUM_OF_ADC_CHANNELS];         /* TMADC channel handle                                 */
//volatile uint16  g_result[NUM_OF_ADC_CHANNELS];              /* Variable to store the result of the measurement      */

//char debug_state = 0;

static const IfxAdc_Tmadc_InterruptConfig tmadcIntConfigMod0_gds[6] = {
        {
                .node = IfxAdc_TmadcServReq_0,
                .typeOfService = IfxSrc_Tos_dma0,
                .eventOp = IfxAdc_TmadcEventOp_andLogic,
                .eventSel = IfxAdc_TmadcEventSel_result,
                .vmId = IfxSrc_VmId_0,
                .priority = NO_DMA0_PFC_I_L1
        },
        {
                .node = IfxAdc_TmadcServReq_1,
                .typeOfService = IfxSrc_Tos_cpu1,
                .eventOp = IfxAdc_TmadcEventOp_orLogicWithoutWfc,
                .eventSel = IfxAdc_TmadcEventSel_boundary,
                .vmId = IfxSrc_VmId_0,
                .priority = 0
        },
        {
                .node = IfxAdc_TmadcServReq_2,
                .typeOfService = IfxSrc_Tos_dma0,
                .eventOp = IfxAdc_TmadcEventOp_andLogic,
                .eventSel = IfxAdc_TmadcEventSel_result,
                .vmId = IfxSrc_VmId_0,
                .priority = NO_DMA0_PFC_V_L1
        },
};
static const IfxAdc_Tmadc_InterruptConfig tmadcIntConfigMod1_gds[6] = {
        {
                .node = IfxAdc_TmadcServReq_0,
                .typeOfService = IfxSrc_Tos_dma0,
                .eventOp = IfxAdc_TmadcEventOp_orLogicWithoutWfc,
                .eventSel = IfxAdc_TmadcEventSel_result,
                .vmId = IfxSrc_VmId_0,
                .priority = NO_DMA0_PFC_V_DCP
        },
        {
                .node = IfxAdc_TmadcServReq_1,
                .typeOfService = IfxSrc_Tos_cpu0,
                .eventOp = IfxAdc_TmadcEventOp_orLogicWithoutWfc,
                .eventSel = IfxAdc_TmadcEventSel_boundary,
                .vmId = IfxSrc_VmId_0,
                .priority = 0
        },
        {
                .node = IfxAdc_TmadcServReq_2,
                .typeOfService = IfxSrc_Tos_dma0,
                .eventOp = IfxAdc_TmadcEventOp_andLogic,
                .eventSel = IfxAdc_TmadcEventSel_result,
                .vmId = IfxSrc_VmId_0,
                .priority = 0
        },
};

/*********************************************************************************************************************/
/*--------------------------------------------Private Variables/Constants--------------------------------------------*/
/*********************************************************************************************************************/

/*********************************************************************************************************************/
/*------------------------------------------------Function Prototypes------------------------------------------------*/
/*********************************************************************************************************************/
void TmAdcModuleInit(IfxAdc_TmadcModule module, const IfxAdc_Tmadc_InterruptConfig * intConfig, uint8 noServNodes);
void TmAdcChannelTriggeredInit(IfxAdc_TmadcModule module, IfxAdc_TmadcChannel channel, IfxAdc_TmadcSarCore sarCore, IfxAdc_TmadcTriggerMuxSel trigger,
        IfxAdc_TmadcTriggerMode edge, IfxAdc_TmadcCh_In * adcPin, IfxAdc_TmadcBoundaryReg boundRegSel, IfxAdc_TmadcServReq bndryNode,
        IfxAdc_TmadcServReq resultNode);
void TmAdcChannelContinuousInit(IfxAdc_TmadcModule module, IfxAdc_TmadcChannel channel, IfxAdc_TmadcSarCore sarCore,
        IfxAdc_TmadcCh_In * adcPin, IfxAdc_TmadcBoundaryReg boundRegSel, IfxAdc_TmadcServReq bndryNode,
        IfxAdc_TmadcServReq resultNode);

IfxAdc_Tmadc_moduleState TmAdcModuleRun(IfxAdc_TmadcModule module);

static void initInternalTemperatures(void);
/*********************************************************************************************************************/
/*---------------------------------------------Function Implementations----------------------------------------------*/
/*********************************************************************************************************************/
/* Function to initialize and run the TMADC */
void TmAdcInit(void)
{
    /* Enable ADC module */
    IfxAdc_enableModule(&MODULE_ADC);

    DsAdcInit();
    //FccInit();
    //initInternalTemperatures();

    /* Initialize the TMADC module */
    TmAdcModuleInit(IfxAdc_TmadcModule_0, tmadcIntConfigMod0_gds, 3u);
    TmAdcModuleInit(IfxAdc_TmadcModule_1, tmadcIntConfigMod1_gds, 3u);
    TmAdcModuleInit(IfxAdc_TmadcModule_3, NULL, 0);

    /* Initialize the channel */
    TmAdcChannelTriggeredInit(IfxAdc_TmadcModule_0, IfxAdc_TmadcChannel_0, IfxAdc_TmadcSarCore_0, IfxAdc_TmadcTriggerMuxSel_36, IfxAdc_TmadcTriggerMode_risingEdge, CHANNEL_PFC_I_L1, IfxAdc_TmadcBoundaryReg_0, IfxAdc_TmadcServReq_1, IfxAdc_TmadcServReq_0);
    TmAdcChannelTriggeredInit(IfxAdc_TmadcModule_0, IfxAdc_TmadcChannel_1, IfxAdc_TmadcSarCore_0, IfxAdc_TmadcTriggerMuxSel_37, IfxAdc_TmadcTriggerMode_risingEdge, CHANNEL_PFC_I_L2, IfxAdc_TmadcBoundaryReg_0, IfxAdc_TmadcServReq_1, IfxAdc_TmadcServReq_0);
#if 0
    TmAdcChannelTriggeredInit(IfxAdc_TmadcModule_0, IfxAdc_TmadcChannel_10, IfxAdc_TmadcSarCore_0, IfxAdc_TmadcTriggerMuxSel_41, IfxAdc_TmadcTriggerMode_risingEdge, CHANNEL_PFC_I_L3, IfxAdc_TmadcBoundaryReg_0, IfxAdc_TmadcServReq_1, IfxAdc_TmadcServReq_0);
    TmAdcChannelTriggeredInit(IfxAdc_TmadcModule_0, IfxAdc_TmadcChannel_0, IfxAdc_TmadcSarCore_1, IfxAdc_TmadcTriggerMuxSel_41, IfxAdc_TmadcTriggerMode_risingEdge, CHANNEL_PFC_V_L1, IfxAdc_TmadcBoundaryReg_1, IfxAdc_TmadcServReq_1, IfxAdc_TmadcServReq_2);
    TmAdcChannelTriggeredInit(IfxAdc_TmadcModule_0, IfxAdc_TmadcChannel_1, IfxAdc_TmadcSarCore_1, IfxAdc_TmadcTriggerMuxSel_41, IfxAdc_TmadcTriggerMode_risingEdge, CHANNEL_PFC_V_L2, IfxAdc_TmadcBoundaryReg_1, IfxAdc_TmadcServReq_1, IfxAdc_TmadcServReq_2);
    TmAdcChannelTriggeredInit(IfxAdc_TmadcModule_0, IfxAdc_TmadcChannel_2, IfxAdc_TmadcSarCore_1, IfxAdc_TmadcTriggerMuxSel_41, IfxAdc_TmadcTriggerMode_risingEdge, CHANNEL_PFC_V_L3, IfxAdc_TmadcBoundaryReg_1, IfxAdc_TmadcServReq_1, IfxAdc_TmadcServReq_2);

    TmAdcChannelTriggeredInit(IfxAdc_TmadcModule_1, IfxAdc_TmadcChannel_2, IfxAdc_TmadcSarCore_0, IfxAdc_TmadcTriggerMuxSel_0, IfxAdc_TmadcTriggerMode_risingEdge, CHANNEL_DCLINK_V_DCP, IfxAdc_TmadcBoundaryReg_1, IfxAdc_TmadcServReq_1, IfxAdc_TmadcServReq_0);
    TmAdcChannelTriggeredInit(IfxAdc_TmadcModule_1, IfxAdc_TmadcChannel_7, IfxAdc_TmadcSarCore_0, IfxAdc_TmadcTriggerMuxSel_0, IfxAdc_TmadcTriggerMode_risingEdge, CHANNEL_DCLINK_V_DCM, IfxAdc_TmadcBoundaryReg_1, IfxAdc_TmadcServReq_1, IfxAdc_TmadcServReq_0);
    TmAdcChannelTriggeredInit(IfxAdc_TmadcModule_1, IfxAdc_TmadcChannel_6, IfxAdc_TmadcSarCore_1, IfxAdc_TmadcTriggerMuxSel_36, IfxAdc_TmadcTriggerMode_risingEdge, CHANNEL_HVLV_I_IN, IfxAdc_TmadcBoundaryReg_1, IfxAdc_TmadcServReq_none, IfxAdc_TmadcServReq_2);

    TmAdcChannelContinuousInit(IfxAdc_TmadcModule_3, IfxAdc_TmadcChannel_0, IfxAdc_TmadcSarCore_0, CHANNEL_SM_T_RELAY, IfxAdc_TmadcBoundaryReg_0, IfxAdc_TmadcServReq_none, IfxAdc_TmadcServReq_none);
    TmAdcChannelContinuousInit(IfxAdc_TmadcModule_3, IfxAdc_TmadcChannel_1, IfxAdc_TmadcSarCore_0, CHANNEL_PFC_T_CHOKE, IfxAdc_TmadcBoundaryReg_0, IfxAdc_TmadcServReq_none, IfxAdc_TmadcServReq_none);
    TmAdcChannelContinuousInit(IfxAdc_TmadcModule_3, IfxAdc_TmadcChannel_2, IfxAdc_TmadcSarCore_0, CHANNEL_PFC_T_DCLINK, IfxAdc_TmadcBoundaryReg_0, IfxAdc_TmadcServReq_none, IfxAdc_TmadcServReq_none);
    TmAdcChannelContinuousInit(IfxAdc_TmadcModule_3, IfxAdc_TmadcChannel_3, IfxAdc_TmadcSarCore_0, CHANNEL_HVHV_T_PRIMRESTANK, IfxAdc_TmadcBoundaryReg_0, IfxAdc_TmadcServReq_none, IfxAdc_TmadcServReq_none);
    TmAdcChannelContinuousInit(IfxAdc_TmadcModule_3, IfxAdc_TmadcChannel_4, IfxAdc_TmadcSarCore_0, CHANNEL_HVHV_T_SECRESTANK, IfxAdc_TmadcBoundaryReg_0, IfxAdc_TmadcServReq_none, IfxAdc_TmadcServReq_none);
    TmAdcChannelContinuousInit(IfxAdc_TmadcModule_3, IfxAdc_TmadcChannel_5, IfxAdc_TmadcSarCore_0, CHANNEL_12V_DIV, IfxAdc_TmadcBoundaryReg_0, IfxAdc_TmadcServReq_none, IfxAdc_TmadcServReq_none);
    TmAdcChannelContinuousInit(IfxAdc_TmadcModule_3, IfxAdc_TmadcChannel_6, IfxAdc_TmadcSarCore_0, CHANNEL_5V_DIV, IfxAdc_TmadcBoundaryReg_0, IfxAdc_TmadcServReq_none, IfxAdc_TmadcServReq_none);
    TmAdcChannelContinuousInit(IfxAdc_TmadcModule_3, IfxAdc_TmadcChannel_7, IfxAdc_TmadcSarCore_0, CHANNEL_CB_T, IfxAdc_TmadcBoundaryReg_0, IfxAdc_TmadcServReq_none, IfxAdc_TmadcServReq_none);
#endif
    /* Run the TMADC module */
    TmAdcModuleRun(IfxAdc_TmadcModule_0);
    TmAdcModuleRun(IfxAdc_TmadcModule_1);
    TmAdcModuleRun(IfxAdc_TmadcModule_3);
}

static void initInternalTemperatures(void)
{
    // init PMS reading
    IfxPmsPm_dtsEnable(&MODULE_PMS, IfxPmsPm_Dts_enable);
    IfxPmsPm_dtsStartAdcConversion(&MODULE_PMS, IfxPmsPm_DtsAdcConversion_start);

    // init other sensors

    MODULE_VTMON.CLC.B.DISR = 0u; // enable module

    for(int i = 0u ; i < 20 ; i++)
    {
        MODULE_VTMON.DTS[i].CON.B.EN = 1u;
        while(MODULE_VTMON.DTS[i].STAT.B.DTSREADY != 1u)
        {
            MODULE_VTMON.DTS[i].CON.B.START = 1u; // START can be written only after some random time after writing EN
        }
    }

}

/* Function to initialize the TMADC module */
void TmAdcModuleInit(IfxAdc_TmadcModule module, const IfxAdc_Tmadc_InterruptConfig * intConfig, uint8 noServNodes)
{
    IfxAdc_enableTmadcModule(module);

    Ifx_ADC_TMADC_SR_CFG srCfg;
    Ifx_ADC_TMADC_MODCFG modCfg;

    modCfg.U         = MODULE_ADC.TMADC[module].MODCFG.U;
    modCfg.B.BND0UPD = 0u;
    modCfg.B.BND1UPD = 0u;
    modCfg.B.OSSEL = IfxAdc_TmadcOutputSupervisorMux_noConnection;  /* Output supervisor signal selection */
    MODULE_ADC.TMADC[module].MODCFG.U = modCfg.U;

    /* Configure Service request nodes and interrupt configuration*/
    if (intConfig != NULL_PTR)
    {
        for (uint8 i = 0u; i < (noServNodes); i++)
        {

            /* Service request configuration */
            srCfg.U                                          = MODULE_ADC.TMADC[module].SR[i].CFG.U;
            srCfg.B.EVOP                                     = intConfig[i].eventOp;
            srCfg.B.EVSEL                                    = intConfig[i].eventSel;
            MODULE_ADC.TMADC[module].SR[i].CFG.U = srCfg.U;
            /* Interrupt configuration */
            if ((intConfig[i].priority > 0u) || (intConfig[i].typeOfService == IfxSrc_Tos_dma0) || (intConfig[i].typeOfService == IfxSrc_Tos_dma1))
            {
                volatile Ifx_SRC_SRCR * src     = IfxAdc_getTmadcSrcPointer(module, intConfig[i].node);
                IfxSrc_init(src, intConfig[i].typeOfService, intConfig[i].priority, intConfig[i].vmId);
                IfxSrc_enable(src);
            }
        }
    }

    MODULE_ADC.TMADC[module].BND[0].SEL.B.UB = 3000u;
    MODULE_ADC.TMADC[module].BND[0].SEL.B.LB = 1000u;
    MODULE_ADC.TMADC[module].BFL[0].CFG.B.BFM = TRUE;
    MODULE_ADC.TMADC[module].BFL[0].CFG.B.RESEL = 0u;


}

/* Initialization of triggered ADC channel */
void TmAdcChannelTriggeredInit(IfxAdc_TmadcModule module, IfxAdc_TmadcChannel channel, IfxAdc_TmadcSarCore sarCore, IfxAdc_TmadcTriggerMuxSel trigger, IfxAdc_TmadcTriggerMode edge, IfxAdc_TmadcCh_In * adcPin, IfxAdc_TmadcBoundaryReg boundRegSel, IfxAdc_TmadcServReq bndryNode, IfxAdc_TmadcServReq resultNode)
{

    MODULE_ADC.TMADC[module].CH[channel].STC.B.ST = IfxAdc_getTmadcSamplingTimeValue(SAMPLING_TIME_NS);     /* define sampling time         */
    MODULE_ADC.TMADC[module].CH[channel].STC.B.TRD = 0u;                                                    /* No trigger delay             */
    MODULE_ADC.TMADC[module].CMATCFG.B.CHCSEL |= (sarCore << channel);                                      /* Select SAR Core              */

    MODULE_ADC.TMADC[module].CH[channel].CFG.B.HWTR0MS = trigger;                                           /* Select trigger 0             */
    MODULE_ADC.TMADC[module].CH[channel].CFG.B.HWTR0M = edge;                                               /* Select trigger edege         */
    MODULE_ADC.TMADC[module].CH[channel].CFG.B.RSEL = channel;                                              /* Select result register       */

    MODULE_ADC.TMADC[module].RSLT[channel].CFG.B.WFR = 0u;                                                  /* Deactivate wait for read     */
    MODULE_ADC.TMADC[module].RSLT[channel].CFG.B.BNDSEL = IfxAdc_TmadcBoundaryCmpMode_bothBound;            /* Compare to both boundaries   */
    MODULE_ADC.TMADC[module].RSLT[channel].CFG.B.BNDSELR = boundRegSel;                                     /* Choose boundary register     */
    MODULE_ADC.TMADC[module].RSLT[channel].CFG.B.BNDMODE = TRUE;                                            /* Boundary flag config         */


    /* Pin configurations */
    if (adcPin != NULL_PTR)
    {
        IfxAdc_initTmadcPin(adcPin, IfxPort_InputMode_noPullDevice, IfxPort_PadDriver_cmosAutomotiveSpeed1);
    }

    if(bndryNode != IfxAdc_TmadcServReq_none){
        MODULE_ADC.TMADC[module].SR[bndryNode].CFG.U |= (1u << channel);
    }
    if(resultNode != IfxAdc_TmadcServReq_none){
        MODULE_ADC.TMADC[module].SR[resultNode].CFG.U |= (1u << channel);
    }

    MODULE_ADC.TMADC[module].CH[channel].CFG.B.EN = 1;                                                      /* Enable input connection      */
}

/* Initialization of continuous ADC channel */
void TmAdcChannelContinuousInit(IfxAdc_TmadcModule module, IfxAdc_TmadcChannel channel, IfxAdc_TmadcSarCore sarCore, IfxAdc_TmadcCh_In * adcPin, IfxAdc_TmadcBoundaryReg boundRegSel, IfxAdc_TmadcServReq bndryNode, IfxAdc_TmadcServReq resultNode)
{
    MODULE_ADC.TMADC[module].CH[channel].STC.B.ST = IfxAdc_getTmadcSamplingTimeValue(SAMPLING_TIME_NS);     /* define sampling time         */
    MODULE_ADC.TMADC[module].CH[channel].STC.B.TRD = 0u;                                                    /* No trigger delay             */
    MODULE_ADC.TMADC[module].CMATCFG.B.CHCSEL |= (sarCore << channel);                                      /* Select SAR Core              */

    MODULE_ADC.TMADC[module].CH[channel].CFG.B.RSEL = channel;                                              /* Select result register       */
    MODULE_ADC.TMADC[module].CH[channel].CFG.B.ATREN = 1u;                                                  /* Activate continuous sampling */

    MODULE_ADC.TMADC[module].RSLT[channel].CFG.B.WFR = 0u;                                                  /* Deactivate wait for read     */
    MODULE_ADC.TMADC[module].RSLT[channel].CFG.B.BNDSEL = IfxAdc_TmadcBoundaryCmpMode_bothBound;            /* Compare to both boundaries   */
    MODULE_ADC.TMADC[module].RSLT[channel].CFG.B.BNDSELR = boundRegSel;                                     /* Choose boundary register     */
    MODULE_ADC.TMADC[module].RSLT[channel].CFG.B.BNDMODE = TRUE;                                            /* Boundary flag config         */


    /* Pin configurations */
    if (adcPin != NULL_PTR)
    {
        IfxAdc_initTmadcPin(adcPin, IfxPort_InputMode_noPullDevice, IfxPort_PadDriver_cmosAutomotiveSpeed1);
    }

    if(bndryNode != IfxAdc_TmadcServReq_none){
        MODULE_ADC.TMADC[module].SR[bndryNode].CFG.U |= (1u << channel);
    }
    if(resultNode != IfxAdc_TmadcServReq_none){
        MODULE_ADC.TMADC[module].SR[resultNode].CFG.U |= (1u << channel);
    }

    MODULE_ADC.TMADC[module].CH[channel].CFG.B.EN = 1;                                                      /* Enable input connection      */
}


IfxAdc_Tmadc_moduleState TmAdcModuleRun(IfxAdc_TmadcModule module){

       uint32               waitTicks_ldu32;
       uint8                calStatus_ldu8;
       uint8                modStatus_ldu8;
       uint64               stmCountBegin_ldu64;
       uint64               currentCount_ldu64;

       MODULE_ADC.TMADC[module].MODCFG.B.SUCAL = TRUE;
       MODULE_ADC.TMADC[module].MODCFG.B.RUN = TRUE;


       waitTicks_ldu32     = IfxStm_getTicksFromMicroseconds(TMADC_MAX_TIMEOUT_US);
       stmCountBegin_ldu64 = IfxStm_get(&MODULE_CPU0);
       currentCount_ldu64  = stmCountBegin_ldu64;

       /* wait in this while loop until Calibration is complete */
       do
       {
           calStatus_ldu8 = MODULE_ADC.TMADC[module].MODSTAT.B.CALPH;
           modStatus_ldu8 = MODULE_ADC.TMADC[module].MODSTAT.B.PONPH;

           if (((currentCount_ldu64 - stmCountBegin_ldu64) > waitTicks_ldu32) && ((calStatus_ldu8 != IFXADC_TMADC_CALIBRATION_COMPLETE) \
                                                                || (modStatus_ldu8 != IFXADC_TMADC_POWERONPHASE_COMPLETE)))
           {
               /* Timeout happened and calibration is not completed yet */
               return IfxAdc_Tmadc_moduleState_calibrationError;
           }

           /* Get current STM tick */
           currentCount_ldu64 = IfxStm_get(&MODULE_CPU0);
       } while (((calStatus_ldu8 != IFXADC_TMADC_CALIBRATION_COMPLETE) || (modStatus_ldu8 != IFXADC_TMADC_POWERONPHASE_COMPLETE)) );

       return IfxAdc_Tmadc_moduleState_run;
}

/* TMADC */

/* Function to initialize and run the TMADC */
void initTMADCS2(void)
{
    /* Initialize the TMADC module */
    initTMADCModule();
    /* Initialize the channel */
    initTMADCChannels();
    /* Run the TMADC module */
    IfxAdc_Tmadc_runModule(&g_tmadc);
    DsAdcInit();
}

/* Function to initialize the TMADC module */
void initTMADCModule(void)
{
    IfxAdc_Tmadc_Config tmadcConfig;                           /* TMADC configuration structure                      */
    IfxAdc_Tmadc_InterruptConfig tmadcIntConfig;               /* TMADC interrupt configuration                      */
    IfxAdc_Tmadc_ServRequestConfig tmadcServRequestConfig;     /* TMADC interrupt service request configuration      */

    /* Enable ADC module */
    IfxAdc_enableModule(&MODULE_ADC);

    /* Initialize module to default */
    IfxAdc_Tmadc_initModuleConfig(&tmadcConfig, &MODULE_ADC);

    /* Change TMADC configuration */
    tmadcConfig.id                = IfxAdc_TmadcModule_0;               /* Module ID                                 */
    tmadcConfig.calEnable         = FALSE;                              /* Calibration enabled                       */

    /* Set TMADC Interrupt configuration */
    tmadcIntConfig.node          = IfxAdc_TmadcServReq_0;               /* Select service request node               */
    tmadcIntConfig.eventOp       = IfxAdc_TmadcEventOp_andLogic;        /* Select service request event operation    */
    tmadcIntConfig.eventSel      = IfxAdc_TmadcEventSel_result;         /* Select TMADC event                        */
    tmadcIntConfig.typeOfService = IfxSrc_Tos_cpu0;                     /* Set interrupt provider                    */
    /* Set identifier of Virtual machine interrupt service provider         */
    tmadcIntConfig.vmId          = IfxSrc_VmId_0;
    tmadcIntConfig.priority      = IFX_INTPRIO_TMADC_SR0;               /* Set Channel event priority                */

    tmadcServRequestConfig.intConfig[0] = &tmadcIntConfig;     /* Register correct interrupt configuration           */
    tmadcServRequestConfig.numServReqNodes = 1;                /* Configure number of interrupt service requests     */

    tmadcConfig.srvReqCfg = &tmadcServRequestConfig;           /* Assign the correct service request configuration   */

    /* Initialize TMADC module with updated configuration */
    IfxAdc_Tmadc_initModule(&g_tmadc, &tmadcConfig);

    /*Initialize TMADC service request configuration register 0 */
    {
        Ifx_ADC_TMADC_SR_CFG srCfg;
        srCfg.U = ADC_TMADC0_SR0_CFG.U;
        srCfg.B.EVEN = 0x001F;             /* Service request generation on occurrence of all event (channels 0 - 4) */
        ADC_TMADC0_SR0_CFG.U = srCfg.U;
    }
}

/* Function to initialize the TMADC channel */
void initTMADCChannels(void)
{
    IfxAdc_Tmadc_ChConfig tmadcChannelConfig[NUM_OF_ADC_CHANNELS];  /* TMADC channel configuration structure         */
    IfxAdc_Tmadc_ChannelServReqConfig tmacChannelServRequest[NUM_OF_ADC_CHANNELS]; /* TMADC channel service request  */

    /*****************************************************************************************************************/
    /* TMADC Module 0, Channel 0                                                                                     */
    /*****************************************************************************************************************/

    /* Initialize the configuration with default values */
    IfxAdc_Tmadc_initChannelConfig(&tmadcChannelConfig[0], &MODULE_ADC);
    /* Change TMADC channel configuration */

    /* Select the channel ID and the respective result register */
    tmadcChannelConfig[0].id             = IfxAdc_TmadcChannel_0;          /* Channel ID                             */
    tmadcChannelConfig[0].moduleId       = IfxAdc_TmadcModule_0;           /* Select TMADC module                    */
    tmadcChannelConfig[0].samplingTimeNS = 100;                            /* Set sampling time period               */
    tmadcChannelConfig[0].mode           = IfxAdc_TmadcOpMode_oneShot;     /* Select operating mode - one shot       */
    tmadcChannelConfig[0].core           = IfxAdc_TmadcSarCore_0;          /* Select TMADC SAR core                  */

    tmadcChannelConfig[0].resultCfg.resultReg   = IfxAdc_TmadcResultReg_0; /* Configure result register              */
    tmadcChannelConfig[0].resultCfg.waitForRead = TRUE;                    /* Enable wait-for-read mode              */

    IfxAdc_Tmadc_ChannelTriggerConfig trigger = {{IfxAdc_TmadcTriggerMuxSel_36, IfxAdc_TmadcTriggerMode_fallingEdge},
            {IfxAdc_TmadcTriggerMuxSel_0, IfxAdc_TmadcTriggerMode_disable}, 0};
    tmadcChannelConfig[0].trigger = &trigger;

    /* Set channel service request */
    tmacChannelServRequest[0].errorNode     = IfxAdc_TmadcServReq_none;    /* Configure Service request error node   */
    tmacChannelServRequest[0].boundaryNode  = IfxAdc_TmadcServReq_none;    /* Configure Service request boundary node*/
    tmacChannelServRequest[0].resultNode    = IfxAdc_TmadcServReq_0;       /* Configure Service request result node  */

    /* Assign configured channel service request to configuration */
    tmadcChannelConfig[0].channelSrvReq = &tmacChannelServRequest[0];

    /* Initialize the channel */
    IfxAdc_Tmadc_initChannel(&g_tmadcChannel[0], &tmadcChannelConfig[0]);

    /*****************************************************************************************************************/
    /* TMADC Module 0, Channel 1                                                                                     */
    /*****************************************************************************************************************/

    /* Initialize the configuration with default values */
    IfxAdc_Tmadc_initChannelConfig(&tmadcChannelConfig[1], &MODULE_ADC);
    /* Change TMADC channel configuration */

    /* Select the channel ID and the respective result register */
    tmadcChannelConfig[1].id             = IfxAdc_TmadcChannel_1;          /* Channel ID                             */
    tmadcChannelConfig[1].moduleId       = IfxAdc_TmadcModule_0;           /* Select TMADC module                    */
    tmadcChannelConfig[1].samplingTimeNS = 100;                            /* Set sampling time period               */
    tmadcChannelConfig[1].mode           = IfxAdc_TmadcOpMode_oneShot;     /* Select operating mode - one shot       */
    tmadcChannelConfig[1].core           = IfxAdc_TmadcSarCore_0;          /* Select TMADC SAR core                  */

    tmadcChannelConfig[1].resultCfg.resultReg   = IfxAdc_TmadcResultReg_1; /* Configure result register              */
    tmadcChannelConfig[1].resultCfg.waitForRead = TRUE;                    /* Enable wait-for-read mode              */

    tmadcChannelConfig[1].trigger = &trigger;

    /* Set channel service request */
    tmacChannelServRequest[1].errorNode     = IfxAdc_TmadcServReq_none;    /* Configure Service request error node   */
    tmacChannelServRequest[1].boundaryNode  = IfxAdc_TmadcServReq_none;    /* Configure Service request boundary node*/
    tmacChannelServRequest[1].resultNode    = IfxAdc_TmadcServReq_0;       /* Configure Service request result node  */

    /* Assign configured channel service request to configuration */
    tmadcChannelConfig[1].channelSrvReq = &tmacChannelServRequest[0];

    /* Initialize the channel */
    IfxAdc_Tmadc_initChannel(&g_tmadcChannel[1], &tmadcChannelConfig[1]);

    /*****************************************************************************************************************/
    /* TMADC Module 0, Channel 2                                                                                     */
    /*****************************************************************************************************************/

    /* Initialize the configuration with default values */
    IfxAdc_Tmadc_initChannelConfig(&tmadcChannelConfig[2], &MODULE_ADC);
    /* Change TMADC channel configuration */

    /* Select the channel ID and the respective result register */
    tmadcChannelConfig[2].id             = IfxAdc_TmadcChannel_2;          /* Channel ID                             */
    tmadcChannelConfig[2].moduleId       = IfxAdc_TmadcModule_0;           /* Select TMADC module                    */
    tmadcChannelConfig[2].samplingTimeNS = 100;                            /* Set sampling time period               */
    tmadcChannelConfig[2].mode           = IfxAdc_TmadcOpMode_oneShot;     /* Select operating mode - one shot       */
    tmadcChannelConfig[2].core           = IfxAdc_TmadcSarCore_0;          /* Select TMADC SAR core                  */

    tmadcChannelConfig[2].resultCfg.resultReg   = IfxAdc_TmadcResultReg_2; /* Configure result register              */
    tmadcChannelConfig[2].resultCfg.waitForRead = TRUE;                    /* Enable wait-for-read mode              */

    tmadcChannelConfig[2].trigger = &trigger;

    /* Set channel service request */
    tmacChannelServRequest[2].errorNode     = IfxAdc_TmadcServReq_none;    /* Configure Service request error node   */
    tmacChannelServRequest[2].boundaryNode  = IfxAdc_TmadcServReq_none;    /* Configure Service request boundary node*/
    tmacChannelServRequest[2].resultNode    = IfxAdc_TmadcServReq_0;       /* Configure Service request result node  */

    /* Assign configured channel service request to configuration */
    tmadcChannelConfig[2].channelSrvReq = &tmacChannelServRequest[2];

    /* Initialize the channel */
    IfxAdc_Tmadc_initChannel(&g_tmadcChannel[2], &tmadcChannelConfig[2]);

    /*****************************************************************************************************************/
    /* TMADC Module 0, Channel 3                                                                                     */
    /*****************************************************************************************************************/

    /* Initialize the configuration with default values */
    IfxAdc_Tmadc_initChannelConfig(&tmadcChannelConfig[3], &MODULE_ADC);
    /* Change TMADC channel configuration */

    /* Select the channel ID and the respective result register */
    tmadcChannelConfig[3].id             = IfxAdc_TmadcChannel_3;          /* Channel ID                             */
    tmadcChannelConfig[3].moduleId       = IfxAdc_TmadcModule_0;           /* Select TMADC module                    */
    tmadcChannelConfig[3].samplingTimeNS = 100;                            /* Set sampling time period               */
    tmadcChannelConfig[3].mode           = IfxAdc_TmadcOpMode_oneShot;     /* Select operating mode - one shot       */
    tmadcChannelConfig[3].core           = IfxAdc_TmadcSarCore_0;          /* Select TMADC SAR core                  */

    tmadcChannelConfig[3].resultCfg.resultReg   = IfxAdc_TmadcResultReg_3; /* Configure result register              */
    tmadcChannelConfig[3].resultCfg.waitForRead = TRUE;                    /* Enable wait-for-read mode              */

    tmadcChannelConfig[3].trigger = &trigger;

    /* Set channel service request */
    tmacChannelServRequest[3].errorNode     = IfxAdc_TmadcServReq_none;    /* Configure Service request error node   */
    tmacChannelServRequest[3].boundaryNode  = IfxAdc_TmadcServReq_none;    /* Configure Service request boundary node*/
    tmacChannelServRequest[3].resultNode    = IfxAdc_TmadcServReq_0;       /* Configure Service request result node  */

    /* Assign configured channel service request to configuration */
    tmadcChannelConfig[3].channelSrvReq = &tmacChannelServRequest[3];

    /* Initialize the channel */
    IfxAdc_Tmadc_initChannel(&g_tmadcChannel[3], &tmadcChannelConfig[3]);

    /*****************************************************************************************************************/
    /* TMADC Module 0, Channel 4                                                                                     */
    /*****************************************************************************************************************/

    /* Initialize the configuration with default values */
    IfxAdc_Tmadc_initChannelConfig(&tmadcChannelConfig[4], &MODULE_ADC);
    /* Change TMADC channel configuration */

    /* Select the channel ID and the respective result register */
    tmadcChannelConfig[4].id             = IfxAdc_TmadcChannel_4;          /* Channel ID                             */
    tmadcChannelConfig[4].moduleId       = IfxAdc_TmadcModule_0;           /* Select TMADC module                    */
    tmadcChannelConfig[4].samplingTimeNS = 100;                            /* Set sampling time period               */
    tmadcChannelConfig[4].mode           = IfxAdc_TmadcOpMode_oneShot;     /* Select operating mode - one shot       */
    tmadcChannelConfig[4].core           = IfxAdc_TmadcSarCore_0;          /* Select TMADC SAR core                  */

    tmadcChannelConfig[4].resultCfg.resultReg   = IfxAdc_TmadcResultReg_4; /* Configure result register              */
    tmadcChannelConfig[4].resultCfg.waitForRead = TRUE;                    /* Enable wait-for-read mode              */

    tmadcChannelConfig[4].trigger = &trigger;

    /* Set channel service request */
    tmacChannelServRequest[4].errorNode     = IfxAdc_TmadcServReq_none;    /* Configure Service request error node   */
    tmacChannelServRequest[4].boundaryNode  = IfxAdc_TmadcServReq_none;    /* Configure Service request boundary node*/
    tmacChannelServRequest[4].resultNode    = IfxAdc_TmadcServReq_0;       /* Configure Service request result node  */

    /* Assign configured channel service request to configuration */
    tmadcChannelConfig[4].channelSrvReq = &tmacChannelServRequest[4];

    /* Initialize the channel */
    IfxAdc_Tmadc_initChannel(&g_tmadcChannel[4], &tmadcChannelConfig[4]);
}
