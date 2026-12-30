#include <common.h>

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

typedef struct AXFX_BUS {
    s32 *left;
    s32 *right;
    s32 *surround;
} AXFX_BUS;

typedef struct AXFX_REVERBHI_EXP {
    f32 *earlyLine[3];
    u32 earlyPos[3];
    u32 earlyLength;
    u32 earlyMaxLength;
    f32 earlyCoef[3];

    f32 *preDelayLine[3];
    u32 preDelayPos;
    u32 preDelayLength;
    u32 preDelayMaxLength;

    f32 *combLine[3][3];
    u32 combPos[3];
    u32 combLength[3];
    u32 combMaxLength[3];
    f32 combCoef[3];

    f32 *allpassLine[3][2];
    u32 allpassPos[2];
    u32 allpassLength[2];
    u32 allpassMaxLength[2];

    f32 *lastAllpassLine[3];
    u32 lastAllpassPos[3];
    u32 lastAllpassLength[3];
    u32 lastAllpassMaxLength[3];

    f32 allpassCoef;
    f32 lastLpfOut[3];
    f32 lpfCoef;
    u32 active;

    u32 earlyMode;
    f32 preDelayTimeMax;
    f32 preDelayTime;
    u32 fusedMode;
    f32 fusedTime;
    f32 coloration;
    f32 damping;
    f32 crosstalk;
    f32 earlyGain;
    f32 fusedGain;
    AXFX_BUS *busIn;
    AXFX_BUS *busOut;
    f32 outGain;
    f32 sendGain;
} AXFX_REVERBHI_EXP;

typedef struct AXFX_REVERBHI {
    AXFX_REVERBHI_EXP reverbInner;
    f32 coloration;
    f32 mix;
    f32 time;
    f32 damping;
    f32 preDelay;
    f32 crosstalk;
} AXFX_REVERBHI;

extern u32 AXFXReverbHiExpGetMemSize(AXFX_REVERBHI_EXP *fx);
extern BOOL AXFXReverbHiExpInit(AXFX_REVERBHI_EXP *fx);
extern void AXFXReverbHiExpShutdown(AXFX_REVERBHI_EXP *fx);
extern BOOL AXFXReverbHiExpSettings(AXFX_REVERBHI_EXP *fx);
extern void AXFXReverbHiExpCallback(void *chans, void *context);

u32 AXFXReverbHiGetMemSize(AXFX_REVERBHI *fx);
BOOL AXFXReverbHiInit(AXFX_REVERBHI *fx);
BOOL AXFXReverbHiShutdown(AXFX_REVERBHI *fx);
BOOL AXFXReverbHiSettings(AXFX_REVERBHI *fx);
void AXFXReverbHiCallback(void *chans, void *context);

u32 AXFXReverbHiGetMemSize(AXFX_REVERBHI *fx) {
    fx->reverbInner.preDelayTimeMax = fx->preDelay;
    return AXFXReverbHiExpGetMemSize(&fx->reverbInner);
}

BOOL AXFXReverbHiInit(AXFX_REVERBHI *fx) {
    fx->reverbInner.earlyMode = 5;
    fx->reverbInner.preDelayTimeMax = fx->preDelay;
    fx->reverbInner.preDelayTime = fx->preDelay;
    fx->reverbInner.fusedMode = 0;
    fx->reverbInner.fusedTime = fx->time;
    fx->reverbInner.coloration = fx->coloration;
    fx->reverbInner.damping = fx->damping;
    fx->reverbInner.crosstalk = fx->crosstalk;
    fx->reverbInner.earlyGain = 0.0f;
    fx->reverbInner.fusedGain = 1.0f;
    fx->reverbInner.busIn = NULL;
    fx->reverbInner.busOut = NULL;
    fx->reverbInner.outGain = fx->mix;
    fx->reverbInner.sendGain = 0.0f;
    return AXFXReverbHiExpInit(&fx->reverbInner);
}

BOOL AXFXReverbHiShutdown(AXFX_REVERBHI *fx) {
    AXFXReverbHiExpShutdown(&fx->reverbInner);
    return TRUE;
}

BOOL AXFXReverbHiSettings(AXFX_REVERBHI *fx) {
    fx->reverbInner.earlyMode = 5;
    fx->reverbInner.preDelayTimeMax = fx->preDelay;
    fx->reverbInner.preDelayTime = fx->preDelay;
    fx->reverbInner.fusedMode = 0;
    fx->reverbInner.fusedTime = fx->time;
    fx->reverbInner.coloration = fx->coloration;
    fx->reverbInner.damping = fx->damping;
    fx->reverbInner.crosstalk = fx->crosstalk;
    fx->reverbInner.earlyGain = 0.0f;
    fx->reverbInner.fusedGain = 1.0f;
    fx->reverbInner.busIn = NULL;
    fx->reverbInner.busOut = NULL;
    fx->reverbInner.outGain = fx->mix;
    fx->reverbInner.sendGain = 0.0f;
    return AXFXReverbHiExpSettings(&fx->reverbInner);
}

void AXFXReverbHiCallback(void *chans, void *context) {
    AXFXReverbHiExpCallback(chans, context);
}
