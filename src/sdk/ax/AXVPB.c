#include <common.h>

#define AX_MAX_VOICES 96
#define AX_PRIORITY_STACKS 32

#define AX_SYNC_FLAG_SRCSELECT   (1 << 0)
#define AX_SYNC_FLAG_MIXERCTRL   (1 << 1)
#define AX_SYNC_FLAG_STATE       (1 << 2)
#define AX_SYNC_FLAG_TYPE        (1 << 3)
#define AX_SYNC_FLAG_MIX         (1 << 4)
#define AX_SYNC_FLAG_ITD         (1 << 5)
#define AX_SYNC_FLAG_ITDSHIFT    (1 << 6)
#define AX_SYNC_FLAG_DPOP        (1 << 7)
#define AX_SYNC_FLAG_VE          (1 << 8)
#define AX_SYNC_FLAG_VEDELTA     (1 << 9)
#define AX_SYNC_FLAG_ADDR        (1 << 10)
#define AX_SYNC_FLAG_LOOPFLAG    (1 << 11)
#define AX_SYNC_FLAG_LOOPADDR    (1 << 12)
#define AX_SYNC_FLAG_ENDADDR     (1 << 13)
#define AX_SYNC_FLAG_CURRADDR    (1 << 14)
#define AX_SYNC_FLAG_ADPCM       (1 << 15)
#define AX_SYNC_FLAG_SRC         (1 << 16)
#define AX_SYNC_FLAG_SRCRATIO    (1 << 17)
#define AX_SYNC_FLAG_ADPCMLOOP   (1 << 18)
#define AX_SYNC_FLAG_LPF         (1 << 19)
#define AX_SYNC_FLAG_LPFCOEFS    (1 << 20)
#define AX_SYNC_FLAG_BIQUAD      (1 << 21)
#define AX_SYNC_FLAG_BIQUADCOEFS (1 << 22)
#define AX_SYNC_FLAG_REMOTE      (1 << 23)
#define AX_SYNC_FLAG_RMTMIXCTRL  (1 << 24)
#define AX_SYNC_FLAG_RMTMIX      (1 << 25)
#define AX_SYNC_FLAG_RMTDPOP     (1 << 26)
#define AX_SYNC_FLAG_RMTSRC      (1 << 27)
#define AX_SYNC_FLAG_RMTIIR      (1 << 28)
#define AX_SYNC_FLAG_RMTIIRLPF   (1 << 29)
#define AX_SYNC_FLAG_RMTIIRBQ    (1 << 30)
#define AX_SYNC_FLAG_ALL         (1 << 31)

typedef struct {
    u16 vL;
    u16 vDeltaL;
    u16 vR;
    u16 vDeltaR;
    u16 vAuxAL;
    u16 vDeltaAuxAL;
    u16 vAuxAR;
    u16 vDeltaAuxAR;
    u16 vAuxBL;
    u16 vDeltaAuxBL;
    u16 vAuxBR;
    u16 vDeltaAuxBR;
    u16 vAuxCL;
    u16 vDeltaAuxCL;
    u16 vAuxCR;
    u16 vDeltaAuxCR;
    u16 vS;
    u16 vDeltaS;
    u16 vAuxAS;
    u16 vDeltaAuxAS;
    u16 vAuxBS;
    u16 vDeltaAuxBS;
    u16 vAuxCS;
    u16 vDeltaAuxCS;
} AXPBMIX;

typedef struct {
    u16 flag;
    u16 bufferHi;
    u16 bufferLo;
    u16 shiftL;
    u16 shiftR;
    u16 shiftL2;
    u16 shiftR2;
} AXPBITD;

typedef struct {
    s16 aL;
    s16 aAuxAL;
    s16 aAuxBL;
    s16 aAuxCL;
    s16 aR;
    s16 aAuxAR;
    s16 aAuxBR;
    s16 aAuxCR;
    s16 aS;
    s16 aAuxAS;
    s16 aAuxBS;
    s16 aAuxCS;
} AXPBDPOP;

typedef struct {
    u16 currentVolume;
    s16 currentDelta;
} AXPBVE;

typedef struct {
    u16 loopFlag;
    u16 format;
    u16 loopAddressHi;
    u16 loopAddressLo;
    u16 endAddressHi;
    u16 endAddressLo;
    u16 currentAddressHi;
    u16 currentAddressLo;
} AXPBADDR;

typedef struct {
    u16 a[8][2];
    u16 gain;
    u16 pred_scale;
    u16 yn1;
    u16 yn2;
} AXPBADPCM;

typedef struct {
    u16 ratioHi;
    u16 ratioLo;
    u16 currentAddressFrac;
    u16 last_samples[4];
} AXPBSRC;

typedef struct {
    u16 loop_pred_scale;
    u16 loop_yn1;
    u16 loop_yn2;
} AXPBADPCMLOOP;

typedef struct {
    u16 on;
    u16 yn1;
    u16 a0;
    u16 b0;
} AXPBLPF;

typedef struct {
    u16 on;
    u16 xn1;
    u16 xn2;
    u16 yn1;
    u16 yn2;
    u16 b0;
    u16 b1;
    u16 b2;
    u16 a1;
    u16 a2;
} AXPBBIQUAD;

typedef struct {
    u16 vMain0;
    u16 vDeltaMain0;
    u16 vAux0;
    u16 vDeltaAux0;
    u16 vMain1;
    u16 vDeltaMain1;
    u16 vAux1;
    u16 vDeltaAux1;
    u16 vMain2;
    u16 vDeltaMain2;
    u16 vAux2;
    u16 vDeltaAux2;
    u16 vMain3;
    u16 vDeltaMain3;
    u16 vAux3;
    u16 vDeltaAux3;
} AXPBRMTMIX;

typedef struct {
    s16 aMain0;
    s16 aMain1;
    s16 aMain2;
    s16 aMain3;
    s16 aAux0;
    s16 aAux1;
    s16 aAux2;
    s16 aAux3;
} AXPBRMTDPOP;

typedef struct {
    u16 currentAddressFrac;
    u16 last_samples[4];
} AXPBRMTSRC;

typedef union {
    AXPBLPF lpf;
    AXPBBIQUAD biquad;
} AXPBRMTIIR;

typedef struct {
    u16 nextHi;
    u16 nextLo;
    u16 currHi;
    u16 currLo;
    u16 srcSelect;
    u16 coefSelect;
    u32 mixerCtrl;
    u16 state;
    u16 type;
    AXPBMIX mix;
    AXPBITD itd;
    AXPBDPOP dpop;
    AXPBVE ve;
    AXPBADDR addr;
    AXPBADPCM adpcm;
    AXPBSRC src;
    AXPBADPCMLOOP adpcmLoop;
    AXPBLPF lpf;
    AXPBBIQUAD biquad;
    u16 remote;
    u16 rmtMixerCtrl;
    AXPBRMTMIX rmtMix;
    AXPBRMTDPOP rmtDpop;
    AXPBRMTSRC rmtSrc;
    AXPBRMTIIR rmtIIR;
    u16 pad[12];
} AXPB;

typedef struct {
    u32 data[16];
} AXITD;

typedef struct _AXVPB {
    struct _AXVPB *next;
    struct _AXVPB *prev;
    struct _AXVPB *next1;
    u32 priority;
    void (*callback)(void *);
    u32 userContext;
    u32 index;
    u32 sync;
    u32 depop;
    AXITD *itdBuffer;
    AXPB pb;
} AXVPB;

extern void *memcpy(void *dst, const void *src, u32 n);
extern void DCInvalidateRange(void *addr, u32 nBytes);
extern void DCFlushRange(void *addr, u32 nBytes);
extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern u32 __AXGetCommandListCycles(void);
extern AXVPB *__AXGetStackHead(u32 priority);
extern void __AXPushCallbackStack(AXVPB *p);
extern void __AXPushFreeStack(AXVPB *p);
extern void __AXDepopVoice(AXPB *pb);
extern f64 cos(f64 x);
extern f64 sqrt(f64 x);

static AXPB __AXPB[AX_MAX_VOICES];
static AXITD __AXITD[AX_MAX_VOICES];
static AXVPB __AXVPB[AX_MAX_VOICES];

static AXPB *__AXPB_ptr;
static AXITD *__AXITD_ptr;
static AXVPB *__AXVPB_ptr;
static u32 __AXMaxVoices;
static s32 __AXNumVoices;
static u32 __AXRecDspCycles;
static u32 __AXMaxDspCycles;

static const u32 __AXMixCycles[32] = {
    2, 408, 408, 810, 1404, 1404, 1404, 1404,
    408, 816, 816, 1218, 1812, 1812, 1812, 1812,
    707, 1115, 1115, 1517, 2111, 2111, 2111, 2111,
    707, 1115, 1115, 1517, 2111, 2111, 2111, 2111
};

static const u32 __AXRmtMixCycles[4] = {
    4, 86, 151, 151
};

s32 __AXGetNumVoices(void);
void __AXServiceVPB(AXVPB *pvpb);
void __AXSyncPBs(u32 lessDspCycles);
AXPB *__AXGetPBs(void);
void __AXSetPBDefault(AXVPB *p);
void __AXVPBInit(void);
void __AXVPBInitCommon(void);
void __AXVPBQuit(void);
void AXSetVoiceState(AXVPB *p, u16 state);
void AXSetVoiceAddr(AXVPB *p, AXPBADDR *addr);
void AXGetLpfCoefs(u16 freq, u16 *a, u16 *b);
void AXSetMaxDspCycles(u32 cycles);
u32 AXGetMaxVoices(void);

s32 __AXGetNumVoices(void) {
    return __AXNumVoices;
}

void __AXServiceVPB(AXVPB *pvpb) {
    AXPB *ppbDsp;
    AXPB *ppbUser;
    u32 sync;

    __AXNumVoices++;

    ppbDsp = &__AXPB_ptr[pvpb->index];
    ppbUser = &pvpb->pb;
    sync = pvpb->sync;

    if (sync == 0) {
        ppbUser->state = ppbDsp->state;
        ppbUser->ve.currentVolume = ppbDsp->ve.currentVolume;
        ppbUser->addr.currentAddressHi = ppbDsp->addr.currentAddressHi;
        ppbUser->addr.currentAddressLo = ppbDsp->addr.currentAddressLo;
        return;
    }

    if (sync & AX_SYNC_FLAG_ALL) {
        memcpy(ppbDsp, ppbUser, sizeof(AXPB));
        return;
    }

    if (sync & AX_SYNC_FLAG_SRCSELECT) {
        ppbDsp->srcSelect = ppbUser->srcSelect;
        ppbDsp->coefSelect = ppbUser->coefSelect;
    }

    if (sync & AX_SYNC_FLAG_MIXERCTRL) {
        ppbDsp->mixerCtrl = ppbUser->mixerCtrl;
    }

    if (sync & AX_SYNC_FLAG_STATE) {
        ppbDsp->state = ppbUser->state;
    } else {
        ppbUser->state = ppbDsp->state;
    }

    if (sync & AX_SYNC_FLAG_TYPE) {
        ppbDsp->type = ppbUser->type;
    }

    if (sync & AX_SYNC_FLAG_MIX) {
        memcpy(&ppbDsp->mix, &ppbUser->mix, sizeof(AXPBMIX));
    }

    if (sync & AX_SYNC_FLAG_ITDSHIFT) {
        ppbDsp->itd.shiftL2 = ppbUser->itd.shiftL2;
        ppbDsp->itd.shiftR2 = ppbUser->itd.shiftR2;
    } else if (sync & AX_SYNC_FLAG_ITD) {
        u16 *src = (u16 *)&ppbUser->itd;
        u16 *dst = (u16 *)&ppbDsp->itd;
        u32 *itd;

        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;

        itd = pvpb->itdBuffer->data;
        *itd++ = 0;
        *itd++ = 0;
        *itd++ = 0;
        *itd++ = 0;
        *itd++ = 0;
        *itd++ = 0;
        *itd++ = 0;
        *itd++ = 0;
        *itd++ = 0;
        *itd++ = 0;
        *itd++ = 0;
        *itd++ = 0;
        *itd++ = 0;
        *itd++ = 0;
        *itd++ = 0;
        *itd++ = 0;
    }

    if (sync & AX_SYNC_FLAG_DPOP) {
        memcpy(&ppbDsp->dpop, &ppbUser->dpop, sizeof(AXPBDPOP));
    }

    if (sync & AX_SYNC_FLAG_VEDELTA) {
        ppbUser->ve.currentVolume = ppbDsp->ve.currentVolume;
        ppbDsp->ve.currentDelta = ppbUser->ve.currentDelta;
    } else if (sync & AX_SYNC_FLAG_VE) {
        ppbDsp->ve.currentVolume = ppbUser->ve.currentVolume;
        ppbDsp->ve.currentDelta = ppbUser->ve.currentDelta;
    }

    if (sync & (AX_SYNC_FLAG_LOOPFLAG | AX_SYNC_FLAG_LOOPADDR | AX_SYNC_FLAG_ENDADDR | AX_SYNC_FLAG_CURRADDR)) {
        if (sync & AX_SYNC_FLAG_LOOPFLAG) {
            ppbDsp->addr.loopFlag = ppbUser->addr.loopFlag;
        }
        if (sync & AX_SYNC_FLAG_LOOPADDR) {
            *(u32 *)&ppbDsp->addr.loopAddressHi = *(u32 *)&ppbUser->addr.loopAddressHi;
        }
        if (sync & AX_SYNC_FLAG_ENDADDR) {
            *(u32 *)&ppbDsp->addr.endAddressHi = *(u32 *)&ppbUser->addr.endAddressHi;
        }
        if (sync & AX_SYNC_FLAG_CURRADDR) {
            *(u32 *)&ppbDsp->addr.currentAddressHi = *(u32 *)&ppbUser->addr.currentAddressHi;
        } else {
            *(u32 *)&ppbUser->addr.currentAddressHi = *(u32 *)&ppbDsp->addr.currentAddressHi;
        }
    } else if (sync & AX_SYNC_FLAG_ADDR) {
        u32 *src = (u32 *)&ppbUser->addr;
        u32 *dst = (u32 *)&ppbDsp->addr;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
    } else {
        ppbUser->addr.currentAddressHi = ppbDsp->addr.currentAddressHi;
        ppbUser->addr.currentAddressLo = ppbDsp->addr.currentAddressLo;
    }

    if (sync & AX_SYNC_FLAG_ADPCM) {
        u32 *src = (u32 *)&ppbUser->adpcm;
        u32 *dst = (u32 *)&ppbDsp->adpcm;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
    }

    if (sync & AX_SYNC_FLAG_SRCRATIO) {
        ppbDsp->src.ratioHi = ppbUser->src.ratioHi;
        ppbDsp->src.ratioLo = ppbUser->src.ratioLo;
    } else if (sync & AX_SYNC_FLAG_SRC) {
        u16 *src = (u16 *)&ppbUser->src;
        u16 *dst = (u16 *)&ppbDsp->src;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
    }

    if (sync & AX_SYNC_FLAG_ADPCMLOOP) {
        u16 *src = (u16 *)&ppbUser->adpcmLoop;
        u16 *dst = (u16 *)&ppbDsp->adpcmLoop;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
    }

    if (sync & AX_SYNC_FLAG_LPFCOEFS) {
        ppbDsp->lpf.a0 = ppbUser->lpf.a0;
        ppbDsp->lpf.b0 = ppbUser->lpf.b0;
    } else if (sync & AX_SYNC_FLAG_LPF) {
        u16 *src = (u16 *)&ppbUser->lpf;
        u16 *dst = (u16 *)&ppbDsp->lpf;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
    }

    if (sync & AX_SYNC_FLAG_BIQUADCOEFS) {
        ppbDsp->biquad.b0 = ppbUser->biquad.b0;
        ppbDsp->biquad.b1 = ppbUser->biquad.b1;
        ppbDsp->biquad.b2 = ppbUser->biquad.b2;
        ppbDsp->biquad.a1 = ppbUser->biquad.a1;
        ppbDsp->biquad.a2 = ppbUser->biquad.a2;
    } else if (sync & AX_SYNC_FLAG_BIQUAD) {
        u16 *src = (u16 *)&ppbUser->biquad;
        u16 *dst = (u16 *)&ppbDsp->biquad;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
    }

    if (sync & AX_SYNC_FLAG_REMOTE) {
        ppbDsp->remote = ppbUser->remote;
    }

    if (sync & AX_SYNC_FLAG_RMTMIXCTRL) {
        ppbDsp->rmtMixerCtrl = ppbUser->rmtMixerCtrl;
    }

    if (sync & AX_SYNC_FLAG_RMTMIX) {
        memcpy(&ppbDsp->rmtMix, &ppbUser->rmtMix, sizeof(AXPBRMTMIX));
    }

    if (sync & AX_SYNC_FLAG_RMTDPOP) {
        memcpy(&ppbDsp->rmtDpop, &ppbUser->rmtDpop, sizeof(AXPBRMTDPOP));
    }

    if (sync & AX_SYNC_FLAG_RMTSRC) {
        memcpy(&ppbDsp->rmtSrc, &ppbUser->rmtSrc, sizeof(AXPBRMTSRC));
    }

    if (sync & AX_SYNC_FLAG_RMTIIRLPF) {
        ppbDsp->rmtIIR.lpf.a0 = ppbUser->rmtIIR.lpf.a0;
        ppbDsp->rmtIIR.lpf.b0 = ppbUser->rmtIIR.lpf.b0;
    } else if (sync & AX_SYNC_FLAG_RMTIIRBQ) {
        ppbDsp->rmtIIR.biquad.b0 = ppbUser->rmtIIR.biquad.b0;
        ppbDsp->rmtIIR.biquad.b1 = ppbUser->rmtIIR.biquad.b1;
        ppbDsp->rmtIIR.biquad.b2 = ppbUser->rmtIIR.biquad.b2;
        ppbDsp->rmtIIR.biquad.a1 = ppbUser->rmtIIR.biquad.a1;
        ppbDsp->rmtIIR.biquad.a2 = ppbUser->rmtIIR.biquad.a2;
    } else if (sync & AX_SYNC_FLAG_RMTIIR) {
        u16 *src = (u16 *)&ppbUser->rmtIIR;
        u16 *dst = (u16 *)&ppbDsp->rmtIIR;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
    }
}

static u32 __AXGetSrcCycles(AXVPB *p) {
    u32 ratio = ((u32)p->pb.src.ratioHi << 16) | p->pb.src.ratioLo;
    if (p->pb.srcSelect == 0) {
        return ((ratio * 512 + 32768) >> 16) + 1561;
    }
    if (p->pb.srcSelect == 1) {
        return ((ratio * 512 + 32768) >> 16) + 1466;
    }
    return 605;
}

static u32 __AXGetMixCycles(AXVPB *p) {
    u32 ctrl = p->pb.mixerCtrl;
    u32 cycles = 0;

    cycles += __AXMixCycles[(ctrl >> 0) & 0x1F];
    cycles += __AXMixCycles[(ctrl >> 16) & 0x1F];
    cycles += __AXMixCycles[(ctrl >> 21) & 0x1F];
    cycles += __AXMixCycles[(ctrl >> 26) & 0x1F];
    return cycles;
}

static u32 __AXGetRmtMixCycles(AXVPB *p) {
    u16 ctrl = p->pb.rmtMixerCtrl;
    u32 cycles = 0;

    cycles += __AXRmtMixCycles[(ctrl >> 0) & 3];
    cycles += __AXRmtMixCycles[(ctrl >> 2) & 3];
    cycles += __AXRmtMixCycles[(ctrl >> 4) & 3];
    cycles += __AXRmtMixCycles[(ctrl >> 6) & 3];
    cycles += __AXRmtMixCycles[(ctrl >> 8) & 3];
    cycles += __AXRmtMixCycles[(ctrl >> 10) & 3];
    cycles += __AXRmtMixCycles[(ctrl >> 12) & 3];
    cycles += __AXRmtMixCycles[(ctrl >> 14) & 3];
    return cycles;
}

void __AXSyncPBs(u32 lessDspCycles) {
    u32 cycles;
    u32 prio;
    AXVPB *head;

    __AXNumVoices = 0;

    DCInvalidateRange(__AXPB_ptr, __AXMaxVoices * sizeof(AXPB));
    DCInvalidateRange(__AXITD_ptr, __AXMaxVoices * sizeof(AXITD));

    cycles = 32 + __AXGetCommandListCycles() + __AXMaxVoices * 600 + lessDspCycles;

    for (prio = AX_PRIORITY_STACKS - 1; prio > 0; prio--) {
        for (head = __AXGetStackHead(prio); head != NULL; head = head->next) {
            if (head->pb.itd.flag == 1) {
                cycles += 129;
            }
            if (head->depop != 0) {
                __AXDepopVoice(&__AXPB_ptr[head->index]);
            }
            if (head->pb.state == 1) {
                cycles += 387;
                if (head->pb.lpf.on != 0) {
                    cycles += 309;
                }
                if (head->pb.biquad.on != 0) {
                    cycles += 1024;
                }
                if (head->pb.itd.flag == 1) {
                    cycles += 27;
                }
                cycles += __AXGetSrcCycles(head);
                cycles += __AXGetMixCycles(head);
                if (head->pb.remote == 1) {
                    cycles += 613;
                    if (head->pb.rmtIIR.lpf.on == 1) {
                        cycles += 118;
                    } else if (head->pb.rmtIIR.lpf.on == 2) {
                        cycles += 834;
                    }
                    cycles += __AXGetRmtMixCycles(head);
                }

                if (__AXMaxDspCycles > cycles) {
                    __AXServiceVPB(head);
                } else {
                    AXPB *ppb = &__AXPB_ptr[head->index];
                    if (ppb->state == 1) {
                        __AXDepopVoice(ppb);
                    }
                    head->pb.state = 0;
                    ppb->state = 0;
                    __AXPushCallbackStack(head);
                }
            } else {
                __AXServiceVPB(head);
            }
            head->sync = 0;
            head->depop = 0;
        }
    }

    __AXRecDspCycles = cycles;

    for (head = __AXGetStackHead(0); head != NULL; head = head->next) {
        if (head->depop != 0) {
            __AXDepopVoice(&__AXPB_ptr[head->index]);
        }
        head->depop = 0;
        __AXPB_ptr[head->index].state = 0;
    }

    DCFlushRange(__AXPB_ptr, __AXMaxVoices * sizeof(AXPB));
    DCFlushRange(__AXITD_ptr, __AXMaxVoices * sizeof(AXITD));
}

AXPB *__AXGetPBs(void) {
    return __AXPB_ptr;
}

void __AXSetPBDefault(AXVPB *p) {
    p->pb.state = 0;
    p->pb.itd.flag = 0;
    p->sync = AX_SYNC_FLAG_STATE | AX_SYNC_FLAG_ITD | AX_SYNC_FLAG_LPF |
              AX_SYNC_FLAG_BIQUAD | AX_SYNC_FLAG_REMOTE | AX_SYNC_FLAG_RMTSRC |
              AX_SYNC_FLAG_RMTIIR;
    p->pb.lpf.on = 0;
    p->pb.biquad.on = 0;
    p->pb.remote = 0;
    p->pb.rmtIIR.lpf.on = 0;
    p->pb.rmtSrc.currentAddressFrac = 0;
    p->pb.rmtSrc.last_samples[0] = 0;
    p->pb.rmtSrc.last_samples[1] = 0;
    p->pb.rmtSrc.last_samples[2] = 0;
    p->pb.rmtSrc.last_samples[3] = 0;
}

void __AXVPBInit(void) {
    __AXMaxVoices = AX_MAX_VOICES;
    __AXPB_ptr = __AXPB;
    __AXITD_ptr = __AXITD;
    __AXVPB_ptr = __AXVPB;
    __AXVPBInitCommon();
}

static void __AXZeroMem(u32 *dst, u32 count) {
    u32 i;
    for (i = 0; i < count; i++) {
        *dst++ = 0;
    }
}

void __AXVPBInitCommon(void) {
    u32 i;
    u32 *p;

    __AXMaxDspCycles = (*(u32 *)0x800000F8) / 667;
    __AXRecDspCycles = 0;

    p = (u32 *)__AXPB_ptr;
    for (i = __AXMaxVoices * (sizeof(AXPB) / 4); i != 0; i--) {
        *p++ = 0;
    }

    p = (u32 *)__AXITD_ptr;
    for (i = __AXMaxVoices * (sizeof(AXITD) / 4); i != 0; i--) {
        *p++ = 0;
    }

    p = (u32 *)__AXVPB_ptr;
    for (i = __AXMaxVoices * (sizeof(AXVPB) / 4); i != 0; i--) {
        *p++ = 0;
    }

    for (i = 0; i < __AXMaxVoices; i++) {
        AXPB *pb = &__AXPB_ptr[i];
        AXITD *itd = &__AXITD_ptr[i];
        AXVPB *vpb = &__AXVPB_ptr[i];

        vpb->index = i;
        vpb->itdBuffer = itd;
        __AXSetPBDefault(vpb);

        if (i == __AXMaxVoices - 1) {
            pb->nextLo = 0;
            pb->nextHi = 0;
            vpb->pb.nextLo = 0;
            vpb->pb.nextHi = 0;
        } else {
            u32 nextAddr = (u32)(pb + 1);
            vpb->pb.nextHi = (u16)(nextAddr >> 16);
            vpb->pb.nextLo = (u16)nextAddr;
            pb->nextHi = (u16)(nextAddr >> 16);
            pb->nextLo = (u16)nextAddr;
        }

        vpb->pb.currHi = (u16)((u32)pb >> 16);
        vpb->pb.currLo = (u16)(u32)pb;
        pb->currHi = (u16)((u32)pb >> 16);
        pb->currLo = (u16)(u32)pb;

        vpb->pb.itd.bufferHi = (u16)((u32)itd >> 16);
        vpb->pb.itd.bufferLo = (u16)(u32)itd;
        pb->itd.bufferHi = (u16)((u32)itd >> 16);
        pb->itd.bufferLo = (u16)(u32)itd;

        vpb->priority = 1;
        __AXPushFreeStack(vpb);
    }

    DCFlushRange(__AXPB_ptr, __AXMaxVoices * sizeof(AXPB));
}

void __AXVPBQuit(void) {
    __AXPB_ptr = NULL;
    __AXITD_ptr = NULL;
    __AXVPB_ptr = NULL;
    __AXMaxVoices = 0;
}

void AXSetVoiceState(AXVPB *p, u16 state) {
    s32 enabled;

    enabled = OSDisableInterrupts();
    if (p->pb.state == state) {
        OSRestoreInterrupts(enabled);
        return;
    }

    p->pb.state = state;
    p->sync |= AX_SYNC_FLAG_STATE;
    if (state == 0) {
        p->depop = 1;
    }
    OSRestoreInterrupts(enabled);
}

void AXSetVoiceAddr(AXVPB *p, AXPBADDR *addr) {
    s32 enabled;
    u32 *dst;
    u32 *src;

    enabled = OSDisableInterrupts();

    dst = (u32 *)&p->pb.addr;
    src = (u32 *)addr;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;

    switch (addr->format) {
        case 10:
            dst = (u32 *)&p->pb.adpcm;
            *dst++ = 0;
            *dst++ = 0;
            *dst++ = 0;
            *dst++ = 0;
            *dst++ = 0;
            *dst++ = 0;
            *dst++ = 0;
            *dst++ = 0;
            *dst++ = 0x08000000;
            *dst++ = 0;
            break;
        case 25:
            dst = (u32 *)&p->pb.adpcm;
            *dst++ = 0;
            *dst++ = 0;
            *dst++ = 0;
            *dst++ = 0;
            *dst++ = 0;
            *dst++ = 0;
            *dst++ = 0;
            *dst++ = 0;
            *dst++ = 0x01000000;
            *dst++ = 0;
            break;
        case 0:
        default:
            break;
    }

    p->sync &= ~(AX_SYNC_FLAG_LOOPFLAG | AX_SYNC_FLAG_LOOPADDR | AX_SYNC_FLAG_ENDADDR | AX_SYNC_FLAG_CURRADDR);
    p->sync |= (AX_SYNC_FLAG_ADDR | AX_SYNC_FLAG_ADPCM);

    OSRestoreInterrupts(enabled);
}

void AXGetLpfCoefs(u16 freq, u16 *a, u16 *b) {
    f32 rf31 = 2.0f - (f32)cos(6.2831854820251465f * (f32)freq / 32000.0f);
    f32 rf30 = (f32)sqrt(rf31 * rf31 - 1.0f) - rf31;
    *b = (u16)(-rf30 * 32768.0f);
    *a = (u16)(0x7FFF - *b);
}

void AXSetMaxDspCycles(u32 cycles) {
    __AXMaxDspCycles = cycles;
}

u32 AXGetMaxVoices(void) {
    return __AXMaxVoices;
}
