#include <common.h>

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

typedef void *(*AXFXAllocHook)(u32 size);
typedef void (*AXFXFreeHook)(void *block);

extern AXFXAllocHook __AXFXAlloc;
extern AXFXFreeHook __AXFXFree;
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void *memset(void *dst, int val, u32 n);
extern double pow(double x, double y);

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

static u32 s_earlyTime[8][3] = {
    {157, 479, 829},
    {317, 809, 1117},
    {479, 941, 1487},
    {641, 1259, 1949},
    {797, 1667, 2579},
    {967, 1901, 2903},
    {1123, 2179, 3413},
    {1279, 2477, 3889},
};

static f32 s_earlyGain[8][3] = {
    {0.40f, -1.00f, 0.30f},
    {0.50f, -0.95f, 0.30f},
    {0.60f, -0.90f, 0.30f},
    {0.75f, -0.85f, 0.30f},
    {-0.90f, 0.80f, 0.30f},
    {-1.00f, 0.70f, 0.30f},
    {-1.00f, 0.70f, 0.30f},
    {-1.00f, 0.70f, 0.30f},
};

static u32 s_fusedTime[7][8] = {
    {1789, 1999, 2333, 433, 149, 47, 73, 67},
    {149, 293, 449, 251, 103, 47, 73, 67},
    {947, 1361, 1531, 433, 137, 47, 73, 67},
    {1279, 1531, 1973, 509, 149, 47, 73, 67},
    {1531, 1847, 2297, 563, 179, 47, 73, 67},
    {1823, 2357, 2693, 571, 137, 47, 73, 67},
    {1823, 2357, 2693, 571, 179, 47, 73, 67},
};

u32 AXFXReverbHiExpGetMemSize(AXFX_REVERBHI_EXP *fx);
BOOL AXFXReverbHiExpInit(AXFX_REVERBHI_EXP *fx);
BOOL AXFXReverbHiExpSettings(AXFX_REVERBHI_EXP *fx);
void AXFXReverbHiExpShutdown(AXFX_REVERBHI_EXP *fx);
void AXFXReverbHiExpCallback(void *chans, void *context);
static BOOL __AllocDelayLine(AXFX_REVERBHI_EXP *fx);
static void __BzeroDelayLines(AXFX_REVERBHI_EXP *fx);
static void __FreeDelayLine(AXFX_REVERBHI_EXP *fx);
static BOOL __InitParams(AXFX_REVERBHI_EXP *fx);

u32 AXFXReverbHiExpGetMemSize(AXFX_REVERBHI_EXP *fx) {
    u32 size = 0;

    size += s_earlyTime[7][2];
    size += (u32)(s32)(32000.0f * fx->preDelayTimeMax);
    size += s_fusedTime[6][0];
    size += s_fusedTime[6][1];
    size += s_fusedTime[6][2];
    size += s_fusedTime[6][3];
    size += s_fusedTime[6][4];
    size *= 3;
    size += s_fusedTime[6][5];
    size += s_fusedTime[6][6];
    size += s_fusedTime[6][7];
    size *= sizeof(f32);
    return size;
}

BOOL AXFXReverbHiExpInit(AXFX_REVERBHI_EXP *fx) {
    BOOL enabled = OSDisableInterrupts();

    fx->active = 1;

    if (fx->preDelayTimeMax < 0.0f) {
        AXFXReverbHiExpShutdown(fx);
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    fx->earlyMaxLength = s_earlyTime[7][2];
    fx->preDelayMaxLength = (u32)(32000.0f * fx->preDelayTimeMax);
    fx->combMaxLength[0] = s_fusedTime[6][0];
    fx->combMaxLength[1] = s_fusedTime[6][1];
    fx->combMaxLength[2] = s_fusedTime[6][2];
    fx->allpassMaxLength[0] = s_fusedTime[6][3];
    fx->allpassMaxLength[1] = s_fusedTime[6][4];
    fx->lastAllpassMaxLength[0] = s_fusedTime[6][5];
    fx->lastAllpassMaxLength[1] = s_fusedTime[6][6];
    fx->lastAllpassMaxLength[2] = s_fusedTime[6][7];

    if (!__AllocDelayLine(fx)) {
        AXFXReverbHiExpShutdown(fx);
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    __BzeroDelayLines(fx);

    if (!__InitParams(fx)) {
        AXFXReverbHiExpShutdown(fx);
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    fx->active &= ~1;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

BOOL AXFXReverbHiExpSettings(AXFX_REVERBHI_EXP *fx) {
    BOOL enabled = OSDisableInterrupts();

    fx->active |= 1;
    AXFXReverbHiExpShutdown(fx);

    if (!AXFXReverbHiExpInit(fx)) {
        AXFXReverbHiExpShutdown(fx);
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    fx->active |= 2;
    fx->active &= ~1;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

void AXFXReverbHiExpShutdown(AXFX_REVERBHI_EXP *fx) {
    BOOL enabled = OSDisableInterrupts();

    fx->active |= 1;
    __FreeDelayLine(fx);
    OSRestoreInterrupts(enabled);
}

void AXFXReverbHiExpCallback(void *chans, void *context) {
    AXFX_BUS *bus = (AXFX_BUS *)chans;
    AXFX_REVERBHI_EXP *fx = (AXFX_REVERBHI_EXP *)context;
    s32 *in[3];
    s32 *busIn[3];
    s32 *out[3];
    f32 earlyOut;
    f32 preOut;
    f32 combOut;
    f32 allpassIn;
    f32 allpassOut;
    f32 lastOut[3];
    f32 crossOut[3];
    f32 lpfCoef;
    f32 lpfInv;
    f32 allpassCoef;
    f32 fusedGain;
    f32 crosstalk;
    u32 sample;
    u32 ch;

    if (fx->active != 0) {
        fx->active &= ~2;
        return;
    }

    in[0] = bus->left;
    in[1] = bus->right;
    in[2] = bus->surround;

    if (fx->busIn != NULL) {
        busIn[0] = fx->busIn->left;
        busIn[1] = fx->busIn->right;
        busIn[2] = fx->busIn->surround;
    }

    if (fx->busOut != NULL) {
        out[0] = fx->busOut->left;
        out[1] = fx->busOut->right;
        out[2] = fx->busOut->surround;
    }

    lpfCoef = fx->lpfCoef;
    lpfInv = 1.0f - lpfCoef;
    allpassCoef = fx->allpassCoef;
    fusedGain = 0.6f * fx->fusedGain;
    crosstalk = 0.5f * fx->crosstalk;

    for (sample = 0; sample < 96; sample++) {
        for (ch = 0; ch < 3; ch++) {
            f32 input;
            f32 temp;

            if (fx->busIn != NULL) {
                input = (f32)(*in[ch] + *busIn[ch]++);
            } else {
                input = (f32)(*in[ch]);
            }

            earlyOut = fx->earlyCoef[0] * fx->earlyLine[ch][fx->earlyPos[0]] +
                       fx->earlyCoef[1] * fx->earlyLine[ch][fx->earlyPos[1]] +
                       fx->earlyCoef[2] * fx->earlyLine[ch][fx->earlyPos[2]];

            if (fx->preDelayLength != 0) {
                preOut = fx->preDelayLine[ch][fx->preDelayPos];
                fx->preDelayLine[ch][fx->preDelayPos] = input;
            } else {
                preOut = input;
            }

            combOut = 0.0f;

            temp = fx->combLine[ch][0][fx->combPos[0]];
            combOut += temp;
            fx->combLine[ch][0][fx->combPos[0]] = preOut + temp * fx->combCoef[0];

            temp = fx->combLine[ch][1][fx->combPos[1]];
            combOut += temp;
            fx->combLine[ch][1][fx->combPos[1]] = preOut + temp * fx->combCoef[1];

            temp = fx->combLine[ch][2][fx->combPos[2]];
            combOut += temp;
            fx->combLine[ch][2][fx->combPos[2]] = preOut + temp * fx->combCoef[2];

            temp = fx->allpassLine[ch][0][fx->allpassPos[0]];
            allpassIn = combOut + temp * allpassCoef;
            fx->allpassLine[ch][0][fx->allpassPos[0]] = allpassIn;
            allpassOut = temp - allpassIn * allpassCoef;

            temp = fx->allpassLine[ch][1][fx->allpassPos[1]];
            allpassIn = allpassOut + temp * allpassCoef;
            fx->allpassLine[ch][1][fx->allpassPos[1]] = allpassIn;
            allpassOut = temp - allpassIn * allpassCoef;

            allpassOut = lpfInv * allpassOut + lpfCoef * fx->lastLpfOut[ch];
            fx->lastLpfOut[ch] = allpassOut;

            temp = fx->lastAllpassLine[ch][fx->lastAllpassPos[ch]];
            allpassIn = allpassOut + temp * allpassCoef;
            fx->lastAllpassLine[ch][fx->lastAllpassPos[ch]] = allpassIn;
            lastOut[ch] = temp - allpassIn * allpassCoef;

            if (++fx->lastAllpassPos[ch] >= fx->lastAllpassLength[ch]) {
                fx->lastAllpassPos[ch] = 0;
            }

            lastOut[ch] = lastOut[ch] * fusedGain + earlyOut;
        }

        crossOut[0] = lastOut[0] + (lastOut[1] + lastOut[2]) * crosstalk;
        crossOut[1] = lastOut[1] + (lastOut[0] + lastOut[2]) * crosstalk;
        crossOut[2] = lastOut[2] + (lastOut[0] + lastOut[1]) * crosstalk;

        *in[0]++ = (s32)(crossOut[0] * fx->outGain);
        *in[1]++ = (s32)(crossOut[1] * fx->outGain);
        *in[2]++ = (s32)(crossOut[2] * fx->outGain);

        if (fx->busOut != NULL) {
            *out[0]++ = (s32)(crossOut[0] * fx->sendGain);
            *out[1]++ = (s32)(crossOut[1] * fx->sendGain);
            *out[2]++ = (s32)(crossOut[2] * fx->sendGain);
        }

        if (++fx->earlyPos[0] >= fx->earlyLength) {
            fx->earlyPos[0] = 0;
        }
        if (++fx->earlyPos[1] >= fx->earlyLength) {
            fx->earlyPos[1] = 0;
        }
        if (++fx->earlyPos[2] >= fx->earlyLength) {
            fx->earlyPos[2] = 0;
        }

        if (fx->preDelayLength != 0) {
            if (++fx->preDelayPos >= fx->preDelayLength) {
                fx->preDelayPos = 0;
            }
        }

        if (++fx->combPos[0] >= fx->combLength[0]) {
            fx->combPos[0] = 0;
        }
        if (++fx->combPos[1] >= fx->combLength[1]) {
            fx->combPos[1] = 0;
        }
        if (++fx->combPos[2] >= fx->combLength[2]) {
            fx->combPos[2] = 0;
        }

        if (++fx->allpassPos[0] >= fx->allpassLength[0]) {
            fx->allpassPos[0] = 0;
        }
        if (++fx->allpassPos[1] >= fx->allpassLength[1]) {
            fx->allpassPos[1] = 0;
        }
    }
}

static BOOL __AllocDelayLine(AXFX_REVERBHI_EXP *fx) {
    u32 ch;
    u32 i;

    for (ch = 0; ch < 3; ch++) {
        fx->earlyLine[ch] = (f32 *)__AXFXAlloc(fx->earlyMaxLength * sizeof(f32));
        if (fx->earlyLine[ch] == NULL) {
            return FALSE;
        }

        if (fx->preDelayMaxLength != 0) {
            fx->preDelayLine[ch] = (f32 *)__AXFXAlloc(fx->preDelayMaxLength * sizeof(f32));
            if (fx->preDelayLine[ch] == NULL) {
                return FALSE;
            }
        } else {
            fx->preDelayLine[ch] = NULL;
        }

        for (i = 0; i < 3; i++) {
            fx->combLine[ch][i] = (f32 *)__AXFXAlloc(fx->combMaxLength[i] * sizeof(f32));
            if (fx->combLine[ch][i] == NULL) {
                return FALSE;
            }
        }

        for (i = 0; i < 2; i++) {
            fx->allpassLine[ch][i] = (f32 *)__AXFXAlloc(fx->allpassMaxLength[i] * sizeof(f32));
            if (fx->allpassLine[ch][i] == NULL) {
                return FALSE;
            }
        }

        fx->lastAllpassLine[ch] = (f32 *)__AXFXAlloc(fx->lastAllpassMaxLength[ch] * sizeof(f32));
        if (fx->lastAllpassLine[ch] == NULL) {
            return FALSE;
        }
    }

    return TRUE;
}

static void __BzeroDelayLines(AXFX_REVERBHI_EXP *fx) {
    u32 ch;
    u32 i;

    for (ch = 0; ch < 3; ch++) {
        if (fx->earlyLine[ch] != NULL) {
            memset(fx->earlyLine[ch], 0, fx->earlyMaxLength * sizeof(f32));
        }
        if (fx->preDelayLine[ch] != NULL) {
            memset(fx->preDelayLine[ch], 0, fx->preDelayMaxLength * sizeof(f32));
        }
        for (i = 0; i < 3; i++) {
            if (fx->combLine[ch][i] != NULL) {
                memset(fx->combLine[ch][i], 0, fx->combMaxLength[i] * sizeof(f32));
            }
        }
        for (i = 0; i < 2; i++) {
            if (fx->allpassLine[ch][i] != NULL) {
                memset(fx->allpassLine[ch][i], 0, fx->allpassMaxLength[i] * sizeof(f32));
            }
        }
        if (fx->lastAllpassLine[ch] != NULL) {
            memset(fx->lastAllpassLine[ch], 0, fx->lastAllpassMaxLength[ch] * sizeof(f32));
        }
    }
}

static void __FreeDelayLine(AXFX_REVERBHI_EXP *fx) {
    u32 ch;
    u32 i;

    for (ch = 0; ch < 3; ch++) {
        if (fx->earlyLine[ch] != NULL) {
            __AXFXFree(fx->earlyLine[ch]);
            fx->earlyLine[ch] = NULL;
        }
        if (fx->preDelayLine[ch] != NULL) {
            __AXFXFree(fx->preDelayLine[ch]);
            fx->preDelayLine[ch] = NULL;
        }
        for (i = 0; i < 3; i++) {
            if (fx->combLine[ch][i] != NULL) {
                __AXFXFree(fx->combLine[ch][i]);
                fx->combLine[ch][i] = NULL;
            }
        }
        for (i = 0; i < 2; i++) {
            if (fx->allpassLine[ch][i] != NULL) {
                __AXFXFree(fx->allpassLine[ch][i]);
                fx->allpassLine[ch][i] = NULL;
            }
        }
        if (fx->lastAllpassLine[ch] != NULL) {
            __AXFXFree(fx->lastAllpassLine[ch]);
            fx->lastAllpassLine[ch] = NULL;
        }
    }
}

static BOOL __InitParams(AXFX_REVERBHI_EXP *fx) {
    u32 i;

    if (fx->earlyMode >= 8) {
        return FALSE;
    }
    if (fx->preDelayTime < 0.0f || fx->preDelayTime > fx->preDelayTimeMax) {
        return FALSE;
    }
    if (fx->fusedMode >= 6) {
        return FALSE;
    }
    if (fx->fusedTime < 0.0f) {
        return FALSE;
    }
    if (fx->coloration < 0.0f || fx->coloration > 1.0f) {
        return FALSE;
    }
    if (fx->damping < 0.0f || fx->damping > 1.0f) {
        return FALSE;
    }
    if (fx->crosstalk < 0.0f || fx->crosstalk > 1.0f) {
        return FALSE;
    }
    if (fx->earlyGain < 0.0f || fx->earlyGain > 1.0f) {
        return FALSE;
    }
    if (fx->fusedGain < 0.0f || fx->fusedGain > 1.0f) {
        return FALSE;
    }
    if (fx->outGain < 0.0f || fx->outGain > 1.0f) {
        return FALSE;
    }
    if (fx->sendGain < 0.0f || fx->sendGain > 1.0f) {
        return FALSE;
    }

    fx->earlyLength = s_earlyTime[fx->earlyMode][2];
    fx->earlyPos[0] = fx->earlyLength - s_earlyTime[fx->earlyMode][0];
    fx->earlyCoef[0] = 0.6f * (fx->earlyGain * s_earlyGain[fx->earlyMode][0]);
    fx->earlyPos[1] = fx->earlyLength - s_earlyTime[fx->earlyMode][1];
    fx->earlyCoef[1] = 0.6f * (fx->earlyGain * s_earlyGain[fx->earlyMode][1]);
    fx->earlyPos[2] = fx->earlyLength - s_earlyTime[fx->earlyMode][2];
    fx->earlyCoef[2] = 0.6f * (fx->earlyGain * s_earlyGain[fx->earlyMode][2]);

    fx->preDelayPos = 0;
    fx->preDelayLength = (u32)(32000.0f * fx->preDelayTime);

    for (i = 0; i < 3; i++) {
        fx->combPos[i] = 0;
        fx->combLength[i] = s_fusedTime[fx->fusedMode][i];
        fx->combCoef[i] = (f32)pow(10.0, (-3.0f * (f32)fx->combLength[i]) / (32000.0f * fx->fusedTime));
    }

    fx->allpassPos[0] = 0;
    fx->allpassLength[0] = s_fusedTime[fx->fusedMode][3];
    fx->allpassPos[1] = 0;
    fx->allpassLength[1] = s_fusedTime[fx->fusedMode][4];

    fx->lastAllpassPos[0] = 0;
    fx->lastAllpassLength[0] = s_fusedTime[fx->fusedMode][5];
    fx->lastAllpassPos[1] = 0;
    fx->lastAllpassLength[1] = s_fusedTime[fx->fusedMode][6];
    fx->lastAllpassPos[2] = 0;
    fx->lastAllpassLength[2] = s_fusedTime[fx->fusedMode][7];

    fx->allpassCoef = fx->coloration;
    fx->lpfCoef = 1.0f - fx->damping;
    if (fx->lpfCoef > 0.95f) {
        fx->lpfCoef = 0.95f;
    }

    fx->lastLpfOut[0] = 0.0f;
    fx->lastLpfOut[1] = 0.0f;
    fx->lastLpfOut[2] = 0.0f;

    return TRUE;
}
