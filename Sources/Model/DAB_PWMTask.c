#include "DAB_PWMTask.h"

volatile tsDoubleBufferCtrlFastTaskPwmTask DoubleBufferCtrlFastTaskPwmTask;
volatile tsDABModulation DABModulation;
volatile unsigned short ena_old;
volatile sint32 PRD_old;

void updatePWMDAB(void) {
    unsigned short mutex_loc = DoubleBufferCtrlFastTaskPwmTask.mutex;

    float frq  = DoubleBufferCtrlFastTaskPwmTask.frq[mutex_loc];
    float d1   = DoubleBufferCtrlFastTaskPwmTask.d1[mutex_loc];
    float d2   = DoubleBufferCtrlFastTaskPwmTask.d2[mutex_loc];
    float phi  = DoubleBufferCtrlFastTaskPwmTask.phi[mutex_loc];
    float ena  = DoubleBufferCtrlFastTaskPwmTask.ena[mutex_loc];

    if (ena != ena_old) {
        Api_Dab_PwmEna(ena);
        ena_old = ena;
    }
    if (ena != 0) {
        // Clamp frequency within allowed range
        if (frq < DAB_MIN_FRQ) frq = DAB_MIN_FRQ;
        else if (frq > DAB_MAX_FRQ) frq = DAB_MAX_FRQ;

        // Calculate period
        DABModulation.PRD = (sint32)(EGTM_CLK_FREQ / frq);

        if (DABModulation.PRD!=PRD_old) {
            Api_Dab_SetRefSR(DABModulation.PRD/2, DABModulation.PRD);
            PRD_old = DABModulation.PRD;
        }

        // Phase adjustment
        float phila = phi + 0.5f * (d2 - d1);

        // Update SR registers
        calcSRReg(0.0f,       0, DABModulation.PRD);
        calcSRReg(d1,         1, DABModulation.PRD);
        calcSRReg(phila,      2, DABModulation.PRD);
        calcSRReg(phila + d2, 3, DABModulation.PRD);

        // API calls
        Api_Dab_SetPrimSR(DABModulation.SR0[0], DABModulation.SR1[0], DABModulation.SR0[1], DABModulation.SR1[1]);
        Api_Dab_SetSecSR(DABModulation.SR0[2], DABModulation.SR1[2], DABModulation.SR0[3], DABModulation.SR1[3]);
    }
}
