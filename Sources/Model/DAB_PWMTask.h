#ifndef DAB_PWMTASK_H_
#define DAB_PWMTASK_H_

#include "..\Api\ApiDab.h"
#include "Ifx_Types.h"

#define DAB_MIN_FRQ 50000
#define DAB_MAX_FRQ 200000

typedef struct {
    unsigned short mutex;
    float frq[2];
    float d1[2];
    float d2[2];
    float phi[2];
    float ena[2];
} tsDoubleBufferCtrlFastTaskPwmTask;

typedef struct {
    sint32 PRD;
    sint32 SR0[4];
    sint32 SR1[4];
    sint32 SR0_OLD[4];
    sint32 SR1_OLD[4];
    sint32 CM0_cor[4];          // currently unused
    sint32 CM1_cor[4];          // currently unused
    boolean EdgeCorEna;         // currently unused
    boolean CM0_EdgeCorEna[4];  // currently unused
    boolean CM1_EdgeCorEna[4];  // currently unused
} tsDABModulation;

extern volatile tsDoubleBufferCtrlFastTaskPwmTask DoubleBufferCtrlFastTaskPwmTask;
extern volatile tsDABModulation DABModulation;

/**
 * Wraps a value into the range [0, modulo).
 */
inline sint32 modulo(sint32 value, sint32 mod) {
    if (value >= mod) return value - mod;
    if (value < 0)    return mod + value;
    return value;
}

/**
 * Calculates SR0 and SR1 registers for a given duty cycle value.
 */
inline void calcSRReg(float value, unsigned short idx, sint32 PRD) {
    sint32 PRD_HALF      = PRD / 2;
    sint32 CMP_raw_value = (sint32)(value * PRD);

    // Save old values
    DABModulation.SR0_OLD[idx] = DABModulation.SR0[idx];
    DABModulation.SR1_OLD[idx] = DABModulation.SR1[idx];

    // Update new values
    DABModulation.SR0[idx] = modulo(CMP_raw_value, PRD);
    DABModulation.SR1[idx] = modulo(DABModulation.SR0[idx] + PRD_HALF, PRD);
}

void updatePWMDAB ();

#endif /* DAB_PWMTASK_H_ */
