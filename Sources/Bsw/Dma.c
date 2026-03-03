/*********************************************************************************************************************\
 * Dma.c
 *
 * Created on: 28.12.2025
 * Author: Dinu Boran
/ *********************************************************************************************************************/

/*********************************************************************************************************************/
/*-----------------------------------------------------Includes------------------------------------------------------*/
/*********************************************************************************************************************/
#include "Dma.h"
#include "IfxAdc_reg.h"

#define NUM_LINKED_LIST_ITEMS   10 /* Dummy for linked list initialization */

/*********************************************************************************************************************/
/*-------------------------------------------------Global variables--------------------------------------------------*/
/*********************************************************************************************************************/


/*************************** Dma Configuration ***************************************/
DmaChannelCfgStruct dmaChsCfg[2] = {
    {
        .noDmaChannel = 0,
        .srcAddr = 0,
        .destAddr = 0,
        .isrPrio = 0,
        .serviceProvider = 0,
        .daisyChain = 0,
        .enableHwReq = 0,
        .moveSize = 0,
    },
    {
        .noDmaChannel = 0,
        .srcAddr = 0,
        .destAddr = 0,
        .isrPrio = 0,
        .serviceProvider = 0,
        .daisyChain = 0,
        .enableHwReq = 0,
        .moveSize = 0,
    },
};

DmaCfgStruct dmaCfg = {
    .channelPtr = 0,
    .noChannels = 5,
};
/*********************************************************************************************************************/
/*------------------------------------------------Function Definitions-----------------------------------------------*/
/*********************************************************************************************************************/

static void DmaChannelInit(IfxDma_Dma * dma, IfxDma_ChannelId noDmaChannel, uint32 srcAddr, uint32 destAddr, uint16 isrPrio, IfxSrc_Tos serviceProvider, IfxDma_ChannelRequestSource daisyChain, boolean enableHwReq, IfxDma_ChannelMoveSize moveSize);
void DmaChannelInit(IfxDma_Dma * dma, IfxDma_ChannelId noDmaChannel, uint32 srcAddr, uint32 destAddr, uint16 isrPrio, IfxSrc_Tos serviceProvider, IfxDma_ChannelRequestSource daisyChain, boolean enableHwReq, IfxDma_ChannelMoveSize moveSize){
    /* Initial configuration for the channel */
    IfxDma_Dma_ChannelConfig dmaChnsCfg;
    IfxDma_Dma_Channel dmaChannel;

    IfxDma_Dma_initChannelConfig(&dmaChnsCfg, dma);

    dmaChnsCfg.transferCount = N_TRANSFER;                                                      /* Number of transfers per transaction                          */
    dmaChnsCfg.requestMode = IfxDma_ChannelRequestMode_completeTransactionPerRequest;           /* Complete a full transaction on request                       */
    dmaChnsCfg.moveSize = moveSize;                                                            /* Size of the data to be moved                                 */
    dmaChnsCfg.operationMode = IfxDma_ChannelOperationMode_continuous;                          /* DMA channel stays enabled after one request                  */
    dmaChnsCfg.hardwareRequestEnabled = enableHwReq;                                           /* DMA as Interrupt Service Provider                            */

    /* Source and destination addresses */
    dmaChnsCfg.destinationAddressCircularRange = IfxDma_ChannelIncrementCircular_none;          /* Source address remains the same after transfer               */
    dmaChnsCfg.sourceCircularBufferEnabled = TRUE;                                              /* Enable the source circular buffering                         */
    dmaChnsCfg.sourceAddressCircularRange = IfxDma_ChannelIncrementCircular_none;               /* Destination address remains the same after transfer          */
    dmaChnsCfg.destinationCircularBufferEnabled = TRUE;                                         /* Enable the destination circular buffering                    */

    /* Interrupt generated after transactions */
    dmaChnsCfg.requestSource = daisyChain;
    if(isrPrio > 0)
    {
        dmaChnsCfg.channelInterruptEnabled = TRUE;                                                  /* Enable the interrupt generation                              */
        dmaChnsCfg.channelInterruptControl = IfxDma_ChannelInterruptControl_thresholdLimitMatch;    /* DMA triggers an interrupt once the full transaction is done  */
        dmaChnsCfg.channelInterruptTypeOfService = serviceProvider;                                 /* CPU0 is the Interrupt Service Provider of this interrupt     */
        dmaChnsCfg.channelInterruptPriority = isrPrio;                                             /* Assign a priority to the interrupt                           */
    }


    /* Channel specific configurations */
    dmaChnsCfg.channelId = (IfxDma_ChannelId) noDmaChannel;                                      /* Select DMA channel                                         */
    dmaChnsCfg.sourceAddress = (uint32) srcAddr;                                                 /* Source address                           */
    dmaChnsCfg.destinationAddress = (uint32) destAddr;                                           /* Destination address                                        */

    /* DMA channel initialization */
    IfxDma_Dma_initChannel(&dmaChannel, &dmaChnsCfg);
}


void DmaInit(DmaCfgStruct *cfgPtr){
        /* Create module configuration */
        IfxDma_Dma_Config dmaConfig0;
        IfxDma_Dma_initModuleConfig(&dmaConfig0, &MODULE_DMA0);

        /*  module init */
        IfxDma_Dma dma0;
        IfxDma_Dma_initModule(&dma0, &dmaConfig0);

        for(int i = 0; i < cfgPtr->noChannels; i++){

            DmaChannelInit(
                    &dma0,
                    cfgPtr->channelPtr[i].noDmaChannel,
                    cfgPtr->channelPtr[i].srcAddr,
                    cfgPtr->channelPtr[i].destAddr,
                    cfgPtr->channelPtr[i].isrPrio,
                    cfgPtr->channelPtr[i].serviceProvider,
                    cfgPtr->channelPtr[i].daisyChain,
                    cfgPtr->channelPtr[i].enableHwReq,
                    cfgPtr->channelPtr[i].moveSize);
            }
    }

