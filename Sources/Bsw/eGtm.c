/*********************************************************************************************************************\
 * eGtm.c
 *
 * Created on: 28.12.2025
 * Author: Dinu Boran
/ *********************************************************************************************************************/


/*********************************************************************************************************************/
/*-----------------------------------------------------Includes------------------------------------------------------*/
/*********************************************************************************************************************/
#include "eGtm.h"
#include "Ifx_Types.h"
#include "IfxEgtm_Atom_Pwm.h"
#include "IfxEgtm_PinMap.h"
#include <math.h>
#include "IfxEgtm_Trigger.h"
/*********************************************************************************************************************/
/*------------------------------------------------------Macros-------------------------------------------------------*/
/*********************************************************************************************************************/
#define UPD_ENABLE_OFFSET   16u

#define TIM_LUT_OR                  0xFA
#define TIM_LUT_FORWARD_PREV        0xF0
#define TIM_LUT_NOT_CURRENT         0x55
#define TIM_LUT_AND                 0xA0
#define TIM_LUT_NOT_CURR_OR_PREV    0xF5

#define TIMINSEL_ADC_FLAG           0xC

/*********************************************************************************************************************/
/*-------------------------------------------------Global variables--------------------------------------------------*/
/*********************************************************************************************************************/
static Ifx_EGTM_CLS_TIM_CH * timChPtrZcd_maP[2] = {&MODULE_EGTM.CLS[0].TIM.CH[4], &MODULE_EGTM.CLS[1].TIM.CH[0]};
/*********************************************************************************************************************/
/*--------------------------------------------Private Variables/Constants--------------------------------------------*/
/*********************************************************************************************************************/

/*********************************************************************************************************************/
/*------------------------------------------------Function Prototypes------------------------------------------------*/
/*********************************************************************************************************************/
void eGtmModuleInit(void);
void eGtmClockDeactivate(void);

void eGtmAtomChannelTimerInit(IfxEgtm_Cluster cluster, IfxEgtm_Atom_Ch atomChannel, uint16 interruptPriority, IfxSrc_Tos serviceProvider, uint32 period, uint32 counterSwitch, uint32 phaseShift, boolean syncPrevious, boolean triggerOut, tsEGtmTimerPinConfig * debugOutput, boolean CCU0_IRQ);
void eGtmAtomChannelSymPwmInit(IfxEgtm_Cluster cluster, IfxEgtm_Atom_Ch atomChannel, uint32 period, tsEGtmTimerPinConfig * HS, tsEGtmTimerPinConfig * LS);
void eGtmAtomChannelPwmInit(IfxEgtm_Cluster cluster, IfxEgtm_Atom_Ch atomChannel, uint32 period, tsEGtmTimerPinConfig * HS, tsEGtmTimerPinConfig * LS);
void eGtmTomChannelTimerInit(IfxEgtm_Cluster cluster, IfxEgtm_Tom_Ch tomChannel, uint16 interruptPriority, IfxSrc_Tos serviceProvider, uint32 period, uint32 counterSwitch, uint32 phaseShift, boolean syncPrevious, boolean triggerOut, tsEGtmTomTimerPinConfig * debugOutput, boolean CCU0_IRQ);
void eGtmAtomChannelAdcTriggerInit(IfxEgtm_Cluster cluster, IfxEgtm_Atom_Ch atomChannel, uint16 interruptPriority, IfxSrc_Tos serviceProvider, uint32 counterHigh, uint32 counterLow, tsEGtmTimerPinConfig * debugOutput, uint32 noAdcTrigger, boolean syncPrevious, boolean triggerOut);
void eGtmDtmInit(IfxEgtm_Cluster cluster, IfxEgtm_Dtm noDtm);
void eGtmTimChannelInit(IfxEgtm_Cluster cluster, IfxEgtm_Tim_Ch timChannel, uint32 logicalCombination, uint32 timInselCh, boolean holdSignal);
void eGtmAtomTrigInit(IfxEgtm_Cluster cluster);
void eGtmTomInit(IfxEgtm_Cluster cluster);
void eGtmSyncRectInit(void);
/*********************************************************************************************************************/
/*---------------------------------------------Function Implementations----------------------------------------------*/
/*********************************************************************************************************************/

void eGtmInit(void){
    eGtmModuleInit();
    eGtmClockDeactivate();

    /* At beginning CPU 0 runs HVHV control, by default CPU 0 has full access therefore no access rights change necessary */

    /* Timebase HVHV */
    eGtmAtomChannelTimerInit(DAB_PWM_TB.cluster_de, DAB_PWM_TB.channel_de, 0, IfxSrc_Tos_cpu0, DAB_INIT_PWM_PERIOD, 20u, 0u, FALSE, TRUE, &DAB_PWM_TB.timerPinConfig_ds, TRUE);
    /* Initialization of primary side ATOMs */
    eGtmAtomChannelPwmInit(DAB_PWM_PRIMHS1.cluster_de, DAB_PWM_PRIMHS1.channel_de, DAB_INIT_PWM_PERIOD, &DAB_PWM_PRIMHS1.timerPinConfig_ds, &DAB_PWM_PRIMLS1.timerPinConfig_ds);
    eGtmAtomChannelPwmInit(DAB_PWM_PRIMHS2.cluster_de, DAB_PWM_PRIMHS2.channel_de, DAB_INIT_PWM_PERIOD, &DAB_PWM_PRIMHS2.timerPinConfig_ds, &DAB_PWM_PRIMLS2.timerPinConfig_ds);

    eGtmAtomChannelPwmInit(DAB_PWM_SECHS1.cluster_de, DAB_PWM_SECHS1.channel_de, DAB_INIT_PWM_PERIOD, &DAB_PWM_SECHS1.timerPinConfig_ds, &DAB_PWM_SECLS1.timerPinConfig_ds);
    eGtmAtomChannelPwmInit(DAB_PWM_SECHS2.cluster_de, DAB_PWM_SECHS2.channel_de, DAB_INIT_PWM_PERIOD, &DAB_PWM_SECHS2.timerPinConfig_ds, &DAB_PWM_SECLS2.timerPinConfig_ds);

    eGtmAtomChannelAdcTriggerInit(IfxEgtm_Cluster_0, IfxEgtm_Atom_Ch_5, 0, IfxSrc_Tos_cpu0, DAB_INIT_PWM_PERIOD-20u, 0u, &DAB_ADC_U_TRIG.timerPinConfig_ds, 0, TRUE, FALSE);
    eGtmAtomChannelAdcTriggerInit(IfxEgtm_Cluster_0, IfxEgtm_Atom_Ch_6, 0, IfxSrc_Tos_cpu0, DAB_INIT_PWM_PERIOD-20u, 0u, &DAB_ADC_IIN_TRIG.timerPinConfig_ds, 1, TRUE, FALSE);
    eGtmAtomChannelAdcTriggerInit(IfxEgtm_Cluster_0, IfxEgtm_Atom_Ch_7, 0, IfxSrc_Tos_cpu0, DAB_INIT_PWM_PERIOD-20u, 0u, &DAB_ADC_IOUT_TRIG.timerPinConfig_ds, 2, TRUE, FALSE);

    eGtmSyncRectInit();


    /* Initialization of primary side DTMs */
    eGtmDtmInit(IfxEgtm_Cluster_0, IfxEgtm_Dtm_5);

    /* Initialization of secondary side DTMs */
    eGtmDtmInit(IfxEgtm_Cluster_0, IfxEgtm_Dtm_4);

    MODULE_EGTM.CLS[0].ATOM.AGC.INT_TRIG.B.INT_TRIG0 = 2u;
    MODULE_EGTM.CLS[1].ATOM.AGC.INT_TRIG.B.INT_TRIG0 = 2u;
    MODULE_EGTM.CLS[2].ATOM.AGC.INT_TRIG.B.INT_TRIG0 = 2u;
    MODULE_EGTM.CLS[0].TOM.TGC[0].INT_TRIG.B.INT_TRIG0 = 2u;
    MODULE_EGTM.CLS[0].TOM.TGC[1].INT_TRIG.B.INT_TRIG0 = 2u;

    eGtmAtomTrigInit(IfxEgtm_Cluster_0);
    eGtmAtomTrigInit(IfxEgtm_Cluster_1);
    eGtmAtomTrigInit(IfxEgtm_Cluster_2);
    eGtmTomInit(IfxEgtm_Cluster_0);

    //activateEGtmClock();

    eGtmResetDtmLatches();

    IfxEgtm_Trigger_trigToAdc(IfxEgtm_Cluster_0, IfxEgtm_TrigSource_atom,IfxEgtm_TrigChannel_5,IfxEgtm_Cfg_AdcTriggerSignal_0); /* TMADC Triggered by EGTM ATOM0 CH5 */
    IfxEgtm_Trigger_trigToAdc(IfxEgtm_Cluster_0, IfxEgtm_TrigSource_atom,IfxEgtm_TrigChannel_6,IfxEgtm_Cfg_AdcTriggerSignal_0); /* TMADC Triggered by EGTM ATOM0 CH5 */
    IfxEgtm_Trigger_trigToAdc(IfxEgtm_Cluster_0, IfxEgtm_TrigSource_atom,IfxEgtm_TrigChannel_7,IfxEgtm_Cfg_AdcTriggerSignal_0); /* TMADC Triggered by EGTM ATOM0 CH5 */
}

void eGtmModuleInit(void){
    /* Activate GTM module and clocks */
    MODULE_EGTM.CLC.B.DISR = 0x0;                            /* Enable clock for GTM module */
    MODULE_EGTM.CLS[0].ARCH.CTRL.B.RF_PROT = 0x0;            /* Disable write protection for GTM */
    MODULE_EGTM.CLS[0].CCM.PROT.B.CLS_PROT = 0x0;            /* Disable write protection for GTM-CLS0 */
    MODULE_EGTM.CLS[0].ARCH.CLK_CFG.B.CLS0_CLK_DIV = 0x1;    /* Enable CLS0 without divider (400MHz) */
    MODULE_EGTM.CLS[0].ARCH.CLK_CFG.B.CLS1_CLK_DIV = 0x1;    /* Enable CLS1 without divider (400MHz) */
    MODULE_EGTM.CLS[0].ARCH.CLK_CFG.B.CLS2_CLK_DIV = 0x1;    /* Enable CLS2 without divider (400MHz) */
    MODULE_EGTM.CLS[0].CMU.CLK_EN.B.EN_CLK0 = 0x2;           /* Enable CMU_CLK0*/
    MODULE_EGTM.CLS[0].CMU.CLK_EN.B.EN_FXCLK = 0x2;          /* Enable CMU_FXCLK*/
}

void eGtmClockDeactivate(void){
    MODULE_EGTM.CLS[0].CMU.CLK_EN.B.EN_CLK0 = 0x1;           /* Disable CMU_CLK0*/
    MODULE_EGTM.CLS[0].CMU.CLK_EN.B.EN_FXCLK = 0x1;          /* Disable CMU_FXCLK*/
}

void eGtmActivateEGtmClock(void){
    MODULE_EGTM.CLS[0].CMU.CLK_EN.B.EN_CLK0 = 0x2;           /* Enable CMU_CLK0*/
    MODULE_EGTM.CLS[0].CMU.CLK_EN.B.EN_FXCLK = 0x2;          /* Enable CMU_FXCLK*/
}

void eGtmAtomTrigInit(IfxEgtm_Cluster cluster){
    MODULE_EGTM.CLS[cluster].ATOM.AGC.GLB_CTRL.B.HOST_TRIG = 1;
}

void eGtmTomInit(IfxEgtm_Cluster cluster){
    MODULE_EGTM.CLS[cluster].TOM.TGC[0].GLB_CTRL.B.HOST_TRIG = 1;
    MODULE_EGTM.CLS[cluster].TOM.TGC[1].GLB_CTRL.B.HOST_TRIG = 1;
}

void eGtmAtomChannelTimerInit(IfxEgtm_Cluster cluster, IfxEgtm_Atom_Ch atomChannel, uint16 interruptPriority, IfxSrc_Tos serviceProvider, uint32 period, uint32 counterSwitch, uint32 phaseShift, boolean syncPrevious, boolean triggerOut, tsEGtmTimerPinConfig *debugOutput, boolean CCU0_IRQ){
    MODULE_EGTM.CLS[cluster].ATOM.AGC.GLB_CTRL.U |= 2u << (UPD_ENABLE_OFFSET+atomChannel*2);      /* Enable synchronous update                        */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.MODE = 2u;                               /* SOMP Mode                                        */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.SL = Ifx_ActiveState_high;               /* Signal Level active high                         */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL_SR.B.SL_SR = Ifx_ActiveState_high;               /* Signal Level active high                         */

    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CN0.U = phaseShift;                               /* Set CN0 to start with initial phase shift        */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CM0.U = period;                                   /* Set SR0 to period                                */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CM1.U = counterSwitch;                            /* Set SR1 to switch                                */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].SR0.U = period;                                   /* Set SR0 to period                                */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].SR1.U = counterSwitch;                            /* Set SR1 to switch                                */


    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.RST_CCU0 = syncPrevious;
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.TRIGOUT = triggerOut;


    if(interruptPriority > 0){
        MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].IRQ_MODE.B.IRQ_MODE = IfxEgtm_IrqMode_pulse;
        if(CCU0_IRQ){
            MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].IRQ_EN.B.CCU0TC_IRQ_EN = 1u;              /* Trigger interrupt on CMP0        */
        }
        else{
            MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].IRQ_EN.B.CCU1TC_IRQ_EN = 1u;              /* Trigger interrupt on CMP1        */
        }


        volatile Ifx_SRC_SRCR *src;
        src = IfxEgtm_Atom_Ch_getSrcPointer(&MODULE_EGTM, cluster, atomChannel);            /* Get pointer from service src     */
        IfxSrc_init(src, serviceProvider, interruptPriority, IfxSrc_VmId_0);                /* Init service provider            */
        IfxSrc_enable(src);                                                                 /* Enable service                   */
    }

    if(debugOutput != NULL){
        IfxEgtm_PinMap_setAtomTout(&debugOutput->ToutMap_ds, IfxPort_Mode_outputPushPullGeneral, debugOutput->PadDriver_de);
    }

    MODULE_EGTM.CLS[cluster].ATOM.AGC.ENDIS_CTRL.U |= 2u << (atomChannel*2u);                       /* Enable atom channel            */
    MODULE_EGTM.CLS[cluster].ATOM.AGC.OUTEN_CTRL.U |= 2u << (atomChannel*2u);                       /* Enable output of atom channel  */
}

void eGtmAtomChannelSymPwmInit(IfxEgtm_Cluster cluster, IfxEgtm_Atom_Ch atomChannel, uint32 period, tsEGtmTimerPinConfig * HS, tsEGtmTimerPinConfig * LS){
    MODULE_EGTM.CLS[cluster].ATOM.AGC.GLB_CTRL.U |= 2u << (UPD_ENABLE_OFFSET + atomChannel * 2u);      /* Enable synchronous update                        */

    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.MODE = 2u;                               /* SOMP Mode                                        */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.UDMODE = 1u;                             /* Activate Up down counter mode, single edge update*/
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.RST_CCU0 = 1u;                           /* Reset counter on trigger of preceeding channel   */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.SL = Ifx_ActiveState_high;               /* Signal Level active high                         */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL_SR.B.SL_SR = Ifx_ActiveState_high;         /* Signal Level active high                         */

    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CN0.U = 0u;                                     /* Set CN0 to start with initial phase shift        */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].SR0.U = (period >> 1u);                         /* Set SR0 to period/2                              */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].SR1.U = (period >> 1u)+2u;                      /* Set SR1 to 0% dutycycle                          */

    if(HS != NULL){
        IfxEgtm_PinMap_setAtomTout(&HS->ToutMap_ds, IfxPort_Mode_outputPushPullGeneral, HS->PadDriver_de);
    }
    if(LS != NULL){
        IfxEgtm_PinMap_setAtomTout(&LS->ToutMap_ds, IfxPort_Mode_outputPushPullGeneral, LS->PadDriver_de);
    }

    MODULE_EGTM.CLS[cluster].ATOM.AGC.ENDIS_CTRL.U |= 2u << (atomChannel*2u);                       /* Enable atom channel            */
    MODULE_EGTM.CLS[cluster].ATOM.AGC.OUTEN_CTRL.U |= 2u << (atomChannel*2u);                       /* Enable output of atom channel  */
}

void eGtmAtomChannelPwmInit(IfxEgtm_Cluster cluster, IfxEgtm_Atom_Ch atomChannel, uint32 period, tsEGtmTimerPinConfig * HS, tsEGtmTimerPinConfig * LS){
    MODULE_EGTM.CLS[cluster].ATOM.AGC.GLB_CTRL.U |= 2u << (UPD_ENABLE_OFFSET + atomChannel * 2u);      /* Enable synchronous update                        */

    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.MODE = 2u;                               /* SOMP Mode                                        */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.UDMODE = 0u;                             /* Activate Up down counter mode, single edge update*/
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.RST_CCU0 = 1u;                           /* Reset counter on trigger of preceeding channel   */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.SL = Ifx_ActiveState_high;               /* Signal Level active high                         */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL_SR.B.SL_SR = Ifx_ActiveState_high;         /* Signal Level active high                         */

    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CN0.U = 0u;                                     /* Set CN0 to start with initial phase shift        */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].SR0.U = (period >> 2u);                         /* Set SR0 to period/2                              */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].SR1.U = 3u*(period >> 2u);                      /* Set SR1 to 0% dutycycle                          */

    if(HS != NULL){
        IfxEgtm_PinMap_setAtomTout(&HS->ToutMap_ds, IfxPort_Mode_outputPushPullGeneral, HS->PadDriver_de);
    }

    if(LS != NULL){
        IfxEgtm_PinMap_setAtomTout(&LS->ToutMap_ds, IfxPort_Mode_outputPushPullGeneral, LS->PadDriver_de);
    }

    MODULE_EGTM.CLS[cluster].ATOM.AGC.ENDIS_CTRL.U |= 2u << (atomChannel*2u);                       /* Enable atom channel            */
    MODULE_EGTM.CLS[cluster].ATOM.AGC.OUTEN_CTRL.U |= 2u << (atomChannel*2u);                       /* Enable output of atom channel  */
}

void eGtmAtomChannelAdcTriggerInit(IfxEgtm_Cluster cluster, IfxEgtm_Atom_Ch atomChannel, uint16 interruptPriority, IfxSrc_Tos serviceProvider, uint32 counterHigh, uint32 counterLow, tsEGtmTimerPinConfig * debugOutput, uint32 noAdcTrigger,  boolean syncPrevious, boolean triggerOut){
    MODULE_EGTM.CLS[cluster].ATOM.AGC.GLB_CTRL.U |= 2u << (UPD_ENABLE_OFFSET+atomChannel*2);         /* Enable synchronous update                        */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.MODE = 2u;                                  /* SOMP Mode                                        */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.SL = Ifx_ActiveState_high;                  /* Signal Level active high                         */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL_SR.B.SL_SR = Ifx_ActiveState_high;            /* Signal Level active high                         */

    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].SR0.U = counterHigh;                               /* Set SR0 to period                                */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CM0.U = counterHigh;                               /* Set CM0 to period                                */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].SR1.U = counterLow;                                /* Set SR1 to counter switch                        */
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CM1.U = counterLow;                                /* Set CM1 to counter switch                        */

    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.RST_CCU0 = syncPrevious;
    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.TRIGOUT = triggerOut;
//    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.RST_CCU0 = 1u;
//    MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].CTRL.B.TRIGOUT = 0u;


    if(interruptPriority > 0){
        MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].IRQ_MODE.B.IRQ_MODE = IfxEgtm_IrqMode_pulse;
        MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].IRQ_EN.B.CCU0TC_IRQ_EN = 0u;              /* Trigger interrupt on CMP0        */
        MODULE_EGTM.CLS[cluster].ATOM.CH[atomChannel].IRQ_EN.B.CCU1TC_IRQ_EN = 1u;              /* Trigger interrupt on CMP1        */

        volatile Ifx_SRC_SRCR *src;
        src = IfxEgtm_Atom_Ch_getSrcPointer(&MODULE_EGTM, cluster, atomChannel);            /* Get pointer from service src     */
        IfxSrc_init(src, serviceProvider, interruptPriority, IfxSrc_VmId_0);                /* Init service provider            */
        IfxSrc_enable(src);                                                                 /* Enable service                   */
    }

    if(debugOutput != NULL){
        IfxEgtm_PinMap_setAtomTout(&debugOutput->ToutMap_ds, IfxPort_Mode_outputPushPullGeneral, debugOutput->PadDriver_de);
    }

    MODULE_EGTM.CLS[cluster].ATOM.AGC.ENDIS_CTRL.U |= 2u << (atomChannel*2u);                       /* Enable atom channel            */
    MODULE_EGTM.CLS[cluster].ATOM.AGC.OUTEN_CTRL.U |= 2u << (atomChannel*2u);                       /* Enable output of atom channel  */

    MODULE_EGTM.ADC.OUT[cluster].U |= (atomChannel+1) << (noAdcTrigger * 8u);
}

void eGtmTomChannelTimerInit(IfxEgtm_Cluster cluster, IfxEgtm_Tom_Ch tomChannel, uint16 interruptPriority, IfxSrc_Tos serviceProvider, uint32 period, uint32 counterSwitch, uint32 phaseShift, boolean syncPrevious, boolean triggerOut, tsEGtmTomTimerPinConfig *debugOutput, boolean CCU0_IRQ){

    uint32 glbCtrlIdx = (tomChannel >= 8) ? 1u : 0u;
    MODULE_EGTM.CLS[cluster].TOM.TGC[glbCtrlIdx].GLB_CTRL.U |= 2u << (UPD_ENABLE_OFFSET+(tomChannel - (8u * glbCtrlIdx)) *2);      /* Enable synchronous update                        */

    MODULE_EGTM.CLS[cluster].TOM.CH[tomChannel].CTRL.B.SL = Ifx_ActiveState_high;               /* Signal Level active high                         */
    MODULE_EGTM.CLS[cluster].TOM.CH[tomChannel].CTRL_SR.B.SL_SR = Ifx_ActiveState_high;               /* Signal Level active high                         */

    MODULE_EGTM.CLS[cluster].TOM.CH[tomChannel].CN0.U = phaseShift;                               /* Set CN0 to start with initial phase shift        */
    MODULE_EGTM.CLS[cluster].TOM.CH[tomChannel].CM0.U = period;                                   /* Set SR0 to period                                */
    MODULE_EGTM.CLS[cluster].TOM.CH[tomChannel].CM1.U = counterSwitch;                            /* Set SR1 to switch                                */
    MODULE_EGTM.CLS[cluster].TOM.CH[tomChannel].SR0.U = period;                                   /* Set SR0 to period                                */
    MODULE_EGTM.CLS[cluster].TOM.CH[tomChannel].SR1.U = counterSwitch;                            /* Set SR1 to switch                                */


    MODULE_EGTM.CLS[cluster].TOM.CH[tomChannel].CTRL.B.RST_CCU0 = syncPrevious;
    MODULE_EGTM.CLS[cluster].TOM.CH[tomChannel].CTRL.B.TRIGOUT = triggerOut;


    if(interruptPriority > 0){
        MODULE_EGTM.CLS[cluster].TOM.CH[tomChannel].IRQ_MODE.B.IRQ_MODE = IfxEgtm_IrqMode_pulse;
        if(CCU0_IRQ){
            MODULE_EGTM.CLS[cluster].TOM.CH[tomChannel].IRQ_EN.B.CCU0TC_IRQ_EN = 1u;              /* Trigger interrupt on CMP0        */
        }
        else{
            MODULE_EGTM.CLS[cluster].TOM.CH[tomChannel].IRQ_EN.B.CCU1TC_IRQ_EN = 1u;              /* Trigger interrupt on CMP1        */
        }


        volatile Ifx_SRC_SRCR *src;
        src = IfxEgtm_Tom_Ch_getSrcPointer(&MODULE_EGTM, cluster, tomChannel);            /* Get pointer from service src     */
        IfxSrc_init(src, serviceProvider, interruptPriority, IfxSrc_VmId_0);                /* Init service provider            */
        IfxSrc_enable(src);                                                                 /* Enable service                   */
    }

    if(debugOutput != NULL){
        IfxEgtm_PinMap_setTomTout(&debugOutput->ToutMap_ds, IfxPort_Mode_outputPushPullGeneral, debugOutput->PadDriver_de);
    }

    MODULE_EGTM.CLS[cluster].TOM.TGC[glbCtrlIdx].ENDIS_CTRL.U |= 2u<< ((tomChannel - (8u * glbCtrlIdx))*2u);                       /* Enable atom channel            */
    MODULE_EGTM.CLS[cluster].TOM.TGC[glbCtrlIdx].OUTEN_CTRL.U |= 2u<< ((tomChannel - (8u * glbCtrlIdx))*2u);                       /* Enable output of atom channel  */
//    MODULE_EGTM.CLS[0].TOM.TGC[1].ENDIS_CTRL.B.ENDIS_CTRL1 = 2u;
}


/* Activate output of HVHV PWM signals on next trigger synchronously */
void eGtmEnablePwmSyncDab(void){
}


//#pragma clang section text=".cpu0_psram"
//////////////////////////////////////////////////////////////////_MEMMAP_PSPR0_CODE
/* Activate output of HVHV PWM signals immediately */
void eGtmEnablePwmImmediateBridges(uint32 bitmaskActivation){
    Ifx_EGTM_CLS_CDTM_DTM_CH_CTRL2 CLS0_DTM_5_CH_CTRL2;
    Ifx_EGTM_CLS_CDTM_DTM_CH_CTRL2 CLS0_DTM_4_CH_CTRL2;
    CLS0_DTM_5_CH_CTRL2.U = 0xAAAA;
    CLS0_DTM_4_CH_CTRL2.U = 0xAAAA;
    if(bitmaskActivation & 1u){
        CLS0_DTM_5_CH_CTRL2.B.OC0_0 = 0;
        CLS0_DTM_5_CH_CTRL2.B.OC1_0 = 0;
    }
    if(bitmaskActivation & 2u){
        CLS0_DTM_5_CH_CTRL2.B.OC0_1 = 0;
        CLS0_DTM_5_CH_CTRL2.B.OC1_1 = 0;
    }
    if(bitmaskActivation & 4u){
        CLS0_DTM_4_CH_CTRL2.B.OC0_0 = 0;
        CLS0_DTM_4_CH_CTRL2.B.OC1_0 = 0;
    }
    if(bitmaskActivation & 8u){
        CLS0_DTM_4_CH_CTRL2.B.OC0_1 = 0;
        CLS0_DTM_4_CH_CTRL2.B.OC1_1 = 0;
    }

    MODULE_EGTM.CLS[IfxEgtm_Cluster_0].CDTM.DTM[IfxEgtm_Dtm_5].CH_CTRL2 = CLS0_DTM_5_CH_CTRL2;
    MODULE_EGTM.CLS[IfxEgtm_Cluster_0].CDTM.DTM[IfxEgtm_Dtm_4].CH_CTRL2 = CLS0_DTM_4_CH_CTRL2;
}

//#pragma clang section text=""


/* Activate output of HVHV PWM signals on next trigger synchronously */
void eGtmEnablePwmSyncDabSide(int hvHvSide){

}

//#pragma clang section text=".cpu0_psram"
/* Activate output of HVHV PWM signals immediately */
void eGtmEnablePwmImmediateDabSide(int hvHvSide){
    IfxEgtm_Cluster cluster = (IfxEgtm_Cluster)hvHvSide;
    IfxEgtm_Dtm noDtm = (hvHvSide == /*E_PRIM*/1) ? IfxEgtm_Dtm_5 : IfxEgtm_Dtm_4;
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_CTRL2.U = 0x8888;
}
//#pragma clang section text=""

//#pragma clang section text=".cpu0_psram"
/* Deactivate output of HVHV PWM signals immediately */
void eGtmDisablePwmDabSide(int hvHvSide){
    IfxEgtm_Cluster cluster = (IfxEgtm_Cluster)hvHvSide;
    IfxEgtm_Dtm noDtm = (hvHvSide == /*E_PRIM*/1) ? IfxEgtm_Dtm_5 : IfxEgtm_Dtm_4;
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_CTRL2.U = 0xAAAA;
}
//#pragma clang section text=""

//#pragma clang section text=".cpu0_psram"
/* Deactivate output of HVHV PWM signals immediately */
void eGtmDisablePwmDab(int hvHvSide){
    MODULE_EGTM.CLS[0].CDTM.DTM[4].CH_CTRL2.U = 0xAAAAAA88;
    MODULE_EGTM.CLS[0].CDTM.DTM[5].CH_CTRL2.U = 0x888888AA;
}
//#pragma clang section text=""


//#pragma clang section text=".cpu0_psram"
/* Deactivate output of HVHV PWM signals immediately */
void eGtmEnablePwmDab(int hvHvSide){
    MODULE_EGTM.CLS[0].CDTM.DTM[4].CH_CTRL2.U = 0x88888888;
    MODULE_EGTM.CLS[0].CDTM.DTM[5].CH_CTRL2.U = 0x88888888;
}
//#pragma clang section text=""

/* Initialize DTM for:
 *      - Fast Shutoff on TIM input
 */
void eGtmDtmInit(IfxEgtm_Cluster cluster, IfxEgtm_Dtm noDtm){
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CTRL.B.CLK_SEL = 1u;          /* Set clock to CMU0 */
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CTRL.B.DTM_SEL = 1u;          /* Selects rising edge on DTM channel 0 input and links TIM_CH_IN0/1 or DTM_AUX_IN to input */
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CTRL.B.UPD_MODE = 1u;         /* Set update mode to shut off release by writing 1 to bit SHUT_OFF_RST */
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CTRL.B.SR_UPD_EN = 0u;        /* Disable shadow register update to hold shutoff path constant */
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].PS_CTRL.B.TIM_SEL = 1u;       /* Use TIM of same cluster as Atom/Dtm  */
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_CTRL1.U = 0u;              /* Clear CH_CTRL1           */
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_CTRL2.U = 0x88888888u;         /* Use deadtime output    */
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_CTRL2_SR.U = 0x22222222u;      /* Constant output 0        */

    /* Configure deadtime */
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_DTV[0].B.RELFALL = DAB_DEADTIME_OP_TICKS;
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_DTV[0].B.RELRISE = DAB_DEADTIME_OP_TICKS;
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_DTV_SR[0].B.RELFALL_UPD_EN = 1;
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_DTV_SR[0].B.RELRISE_UPD_EN = 1;
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_DTV_SR[0].B.RELFALL_SR = DAB_DEADTIME_OP_TICKS;
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_DTV_SR[0].B.RELRISE_SR = DAB_DEADTIME_OP_TICKS;
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_DTV[1].B.RELFALL = DAB_DEADTIME_OP_TICKS;
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_DTV[1].B.RELRISE = DAB_DEADTIME_OP_TICKS;
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_DTV_SR[1].B.RELFALL_SR = DAB_DEADTIME_OP_TICKS;
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_DTV_SR[1].B.RELRISE_SR = DAB_DEADTIME_OP_TICKS;
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_DTV_SR[1].B.RELFALL_UPD_EN = 1;
    MODULE_EGTM.CLS[cluster].CDTM.DTM[noDtm].CH_DTV_SR[1].B.RELRISE_UPD_EN = 1;

}


void eGtmTimChannelInit(IfxEgtm_Cluster cluster, IfxEgtm_Tim_Ch timChannel, uint32 logicalCombination, uint32 timInselCh, boolean holdSignal){
    MODULE_EGTM.CLS[cluster].TIM.IN_SRC.U = 5u << (timChannel*4);         /* Set MODE = 0,  Set VAL = 0 */
    /*LUT_IN1 = TIM_IN(x)*/
    MODULE_EGTM.CLS[cluster].TIM.CH[timChannel].CTRL.B.CICTRL = 0u;
    /*LUT_IN2 = F_OUT_PREV(x)*/
    if(logicalCombination){
        MODULE_EGTM.CLS[cluster].TIM.CH[timChannel].ECTRL.B.USE_LUT = 2u;    /* LUT_IN2(x) = F_OUT_PREV(x), F_IN(x) is output of LUT*/
        MODULE_EGTM.CLS[cluster].TIM.CH[timChannel].TDUC.B.TO_CNT2 = logicalCombination; //0xF0
    }
    else{
        MODULE_EGTM.CLS[cluster].TIM.CH[timChannel].ECTRL.B.USE_LUT = 0u;    /* LUT_IN2(x) = F_OUT_PREV(x), F_IN(x) is output of LUT*/
    }
    MODULE_EGTM.TIMINSEL[cluster].U |= timInselCh << (timChannel * 4u);   /* Select TIM input */

    MODULE_EGTM.CLS[cluster].TIM.CH[timChannel].CTRL.B.TIM_EN = 1u;


    if(holdSignal)
    {
        MODULE_EGTM.CLS[cluster].TIM.CH[timChannel].CTRL.B.FLT_EN = 1u; // enable FLT
        MODULE_EGTM.CLS[cluster].TIM.CH[timChannel].CTRL.B.FLT_CNT_FRQ = 0u; // select CMU0 clk

        MODULE_EGTM.CLS[cluster].TIM.CH[timChannel].CTRL.B.FLT_MODE_RE = 0u;
        MODULE_EGTM.CLS[cluster].TIM.CH[timChannel].CTRL.B.FLT_CTR_RE = 0u;
        MODULE_EGTM.CLS[cluster].TIM.CH[timChannel].ECTRL.B.EFLT_CTR_RE = 0u; // configure FLT falling edge mode to individual de-glitch time mode with counter reset


        MODULE_EGTM.CLS[cluster].TIM.CH[timChannel].FLT_RE.B.FLT_RE = HOLD_ERROR_TICKS; // 1ms for clock frequency of 200 MHz
    }


}

//#pragma clang section text=".cpu0_psram"
void eGtmResetDtmLatches(void){
    MODULE_EGTM.CLS[IfxEgtm_Cluster_0].CDTM.DTM[5].CTRL.B.SHUT_OFF_RST = 1u;
    MODULE_EGTM.CLS[IfxEgtm_Cluster_1].CDTM.DTM[4].CTRL.B.SHUT_OFF_RST = 1u;
}
//#pragma clang section text=""

uint32 getHwErrorHvHv(void){

    uint32 hwErrorHvHv_ldb = 0;

    if(MODULE_EGTM.CLS[IfxEgtm_Cluster_0].TIM.INP_VAL.B.F_OUT7)
    {
        hwErrorHvHv_ldb = 0x08u; // V SEC OV
    }
    else if(MODULE_EGTM.CLS[IfxEgtm_Cluster_0].TIM.INP_VAL.B.F_OUT1)
    {
        hwErrorHvHv_ldb = 0x01u; // I SEC OC
    }
    else if(MODULE_EGTM.CLS[IfxEgtm_Cluster_0].TIM.INP_VAL.B.F_OUT2)
    {
        hwErrorHvHv_ldb = 0x02u; // V DC OV
    }
    else if(MODULE_EGTM.CLS[IfxEgtm_Cluster_0].TIM.INP_VAL.B.F_OUT3)
    {
        hwErrorHvHv_ldb = 0x04u; // I PRIM OC
    }

    return hwErrorHvHv_ldb;
}

//#pragma clang section text=".cpu0_psram"
void eGtmConfigureSinglePhaseShift(boolean singlePhaseShift){
    if(singlePhaseShift){
        MODULE_EGTM.CLS[IfxEgtm_Cluster_0].ATOM.CH[IfxEgtm_Atom_Ch_5].CTRL_SR.B.SL_SR = Ifx_ActiveState_low;         /* Signal Level active low                         */
    }
    else{
        MODULE_EGTM.CLS[IfxEgtm_Cluster_0].ATOM.CH[IfxEgtm_Atom_Ch_5].CTRL_SR.B.SL_SR = Ifx_ActiveState_high;         /* Signal Level active high                         */
    }

}
//#pragma clang section text=""

void eGtmSyncRectInit(void){
    /* DTM initialization to shutoff PWM signal for phase shift detection */
    MODULE_EGTM.CLS[IfxEgtm_Cluster_2].CDTM.DTM[IfxEgtm_Dtm_5].CTRL.B.CLK_SEL = 1u;          /* Set clock to CMU0 */
    MODULE_EGTM.CLS[IfxEgtm_Cluster_2].CDTM.DTM[IfxEgtm_Dtm_5].CTRL.B.DTM_SEL = 1u;          /* Selects rising edge on DTM channel 0 input and links TIM_CH_IN0/1 or DTM_AUX_IN to input */
    MODULE_EGTM.CLS[IfxEgtm_Cluster_2].CDTM.DTM[IfxEgtm_Dtm_5].CTRL.B.UPD_MODE = 2u;         /* Set update mode to Edge on DTM CH0 input */
    MODULE_EGTM.CLS[IfxEgtm_Cluster_2].CDTM.DTM[IfxEgtm_Dtm_5].CTRL.B.SR_UPD_EN = 0u;        /* Disable shadow register update to hold shutoff path constant */
    MODULE_EGTM.CLS[IfxEgtm_Cluster_2].CDTM.DTM[IfxEgtm_Dtm_5].PS_CTRL.B.TIM_SEL = 0u;       /* Use TIM of same cluster as Atom/Dtm  */
    MODULE_EGTM.CLS[IfxEgtm_Cluster_2].CDTM.DTM[IfxEgtm_Dtm_5].CH_CTRL1.U = 0u;              /* Clear CH_CTRL1           */
    MODULE_EGTM.CLS[IfxEgtm_Cluster_2].CDTM.DTM[IfxEgtm_Dtm_5].CH_CTRL2.U = 0x0u;            /* Use deadtime output    */
    MODULE_EGTM.CLS[IfxEgtm_Cluster_2].CDTM.DTM[IfxEgtm_Dtm_5].CH_CTRL2_SR.U = 0x22u;        /* Constant output 0        */


    /* TIM initialization to detect rising edge on FCC */
    MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_1].CTRL.B.CICTRL = 1u;    /* Select EXTCAP input TIM_IN */
    MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_1].ECTRL.B.EXT_CAP_SRC = 3u;    /* Select EXTCAP input TIM_IN */

    MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_1].ECTRL.B.USE_LUT = 1u;    /* LUT_IN2(x) = TIM_EXT_CAPTURE(x), F_IN(x) is output of LUT*/
    MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_1].TDUC.B.TO_CNT2 = 0xF0; //0xF0


    MODULE_EGTM.TIMINSEL[IfxEgtm_Cluster_1].U |= 0xC << (IfxEgtm_Tim_Ch_1 * 4u);   /* Select TIM input */

    MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_1].CTRL.B.TIM_EN = 1u;


    /* TIM initialization to measure phaseshift */
    MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_2].ECTRL.B.USE_LUT = 0u;    /* Don't use LUT */
    MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_2].CTRL.B.CICTRL = 0u;    /* Select TIM_IN */


    MODULE_EGTM.TIMINSEL[IfxEgtm_Cluster_1].U |= 0x3 << (IfxEgtm_Tim_Ch_2 * 4u);   /* Select TIM input */

    MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_2].CTRL.B.TIM_MODE = 0u; /* Select PWM measurement mode */
    MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_2].CTRL.B.DSL = 1u; /* Measure high time */
    MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_2].CTRL.B.GPR0_SEL = 3u;
    MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_2].CTRL.B.GPR1_SEL = 3u;
    MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_2].CTRL.B.EGPR0_SEL = 0u;
    MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_2].CTRL.B.EGPR1_SEL = 0u;


    MODULE_EGTM.CLS[IfxEgtm_Cluster_1].TIM.CH[IfxEgtm_Tim_Ch_2].CTRL.B.TIM_EN = 1u;

}



