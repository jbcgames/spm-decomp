#include <common.h>
#include <gx_internal.h>

typedef struct VITimingInfo {
    u8 equ;
    u16 acv;
    u16 prbOdd;
    u16 prbEven;
    u16 psbOdd;
    u16 psbEven;
    u8 bs1;
    u8 bs2;
    u8 bs3;
    u8 bs4;
    u16 be1;
    u16 be2;
    u16 be3;
    u16 be4;
    u16 nhlines;
    u16 hlw;
    u8 hsy;
    u8 hcs;
    u8 hce;
    u8 hbe640;
    u16 hbs640;
    u8 hbeCCIR656;
    u16 hbsCCIR656;
} VITimingInfo;

typedef struct VIPositionInfo {
    u16 dispPosX;
    u16 dispPosY;
    u16 dispSizeX;
    u16 dispSizeY;
    u16 adjDispPosX;
    u16 adjDispPosY;
    u16 adjDispSizeY;
    u16 adjPanPosY;
    u16 adjPanSizeY;
    u16 fbSizeX;
    u16 fbSizeY;
    u16 panPosX;
    u16 panPosY;
    u16 panSizeX;
    u16 panSizeY;
    u32 fbMode;
    u32 nonInter;
    u32 tv;
    u8 wordPerLine;
    u8 std;
    u8 wpl;
    u32 bufAddr;
    u32 tfbb;
    u32 bfbb;
    u8 xof;
    s32 black;
    s32 threeD;
    u32 rbufAddr;
    u32 rtfbb;
    u32 rbfbb;
    VITimingInfo* timing;
} VIPositionInfo;

typedef void (*VIRetraceCallback)(u32 retraceCount);
typedef void (*VIPositionCallback)(s16 x, s16 y);

extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern void OSClearContext(void* ctx);
extern void OSSetCurrentContext(void* ctx);
extern void OSInitThreadQueue(void* queue);
extern void OSSleepThread(void* queue);
extern void OSWakeupThread(void* queue);
extern void OSRegisterVersion(const char* version);
extern void OSRegisterShutdownFunction(void* info);
extern void OSReport(const char* fmt, ...);
extern void OSPanic(const char* file, s32 line, const char* fmt, ...);
extern void __OSSetInterruptHandler(s32 irq, void* handler);
extern void __OSUnmaskInterrupts(u32 mask);
extern s32 __OSSetVIForceDimming(s32 enable, u32 yShift, u32 xShift);
extern void SIRefreshSamplingRate(void);
extern s8 SCGetDisplayOffsetH(void);
extern u8 SCGetScreenSaverMode(void);
extern void __DVDRestartMotor(void);
extern void __DVDStopMotorAsync(void* cb, void* func);
extern void VISetRGBModeImm(void);
extern void __VISetYUVSEL(u32 sel);
extern void __VISetFilter4EURGB60(s32 enable);
extern void __VISetCGMS(void);
extern void __VISetWSS(void);
extern void __VISetClosedCaption(void);
extern void __VISetMacrovision(void);
extern void __VISetGamma(void);
extern void __VISetTrapFilter(void);
extern void __VISetRGBOverDrive(void);
extern void __VISetRGBModeImm(void);
extern void __VISetRevolutionModeSimple(void);

extern VITimingInfo lbl_804f8b08[10];
extern u16 lbl_804f8cac[26];
extern u8 lbl_804f8ce0[];
extern u8 lbl_8054e630[];
extern const char* lbl_805ae2e0;

static u16 regs[60];
static u16 shdwRegs[60];
static VIPositionInfo HorVer;
static s32 pad_idle[10];

static s32 IsInitialized;
static u32 vSyncTimingTestError;
static s32 vSyncTimingTest;
static s32 dimmer_init;
static u32 time_to_dim;
static u32 time_to_dim_base;
static u32 time_to_dvd_stop;
static u32 count_dim;
static u32 count_dvd_stop;
static s32 is_dimmed;
static VIPositionCallback PositionCallback;
static s16 displayOffsetH;
static s16 displayOffsetV;
static volatile u32 shdwChangeMode;
static volatile u64 shdwChanged;
static volatile u32 changeMode;
static volatile u64 changed;
static s32 fbSet;
static VITimingInfo* customTiming;
static u32 shutdownRetraceCount;
static s32 dim_on_req;
static s32 dim_off_req;
static s32 debugPalWarned;
static u32 CurrBufAddr;
static u32 NextBufAddr;
static u32 CurrTvMode;
static VITimingInfo* CurrTiming;
static s32 encoderType;
static VIRetraceCallback PostCB;
static VIRetraceCallback PreCB;
static u32 retraceQueue[2];
static s32 si_idle;
static s32 rf_idle;
static s32 time_to_dim_mode;
static s32 dvd_stop_enable;
static s32 dim_enable;
static volatile s32 flushFlag3in1;
static volatile s32 flushFlag;
static volatile u32 retraceCount;
static u32 change3in1;

static s32 shutdownFirst = 1;
static u32 prevDtvStatus = 0;
static u32 prevTvFormat = 0;
static s32 prevDimEnable = 0;
static s32 prevDvdStopEnable = 0;

#define VI_REGS ((volatile u16*)0xCC002000)
#define OS_TV_FORMAT (*(u32*)0x800000CC)

#define VI_BITMASK(index) ((u64)1 << (63 - (index)))
#define MARK_CHANGED(index) (shdwChanged |= VI_BITMASK(index))

#define CLAMP(val, lo, hi) (((val) > (hi)) ? (hi) : (((val) < (lo)) ? (lo) : (val)))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

s32 func_8028251c(s32 final, s32 event);
void __VIRetraceHandler(s16 irq, void* ctx);
VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback cb);
VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback cb);
VITimingInfo* getTiming(u32 mode);
void __VIInit(u32 mode);
void VIInit(void);
void VIWaitForRetrace(void);
void setFbbRegs(VIPositionInfo* hv, u32* tfbb, u32* bfbb, u32* rtfbb, u32* rbfbb);
void setVerticalRegs(u16 dispPosY, u16 dispSizeY, u8 equ, u16 acv, u16 prbOdd, u16 prbEven, u16 psbOdd, u16 psbEven, s32 black);
void VIConfigure(const GXRenderModeObj* rmode);
void VIConfigurePan(u16 panPosX, u16 panPosY, u16 panSizeX, u16 panSizeY);
void VIFlush(void);
void VISetNextFrameBuffer(void* fb);
void VISetBlack(s32 black);
u32 VIGetRetraceCount(void);
u32 VIGetNextField(void);
u32 VIGetCurrentLine(void);
u32 VIGetTvFormat(void);
u32 VIGetScanMode(void);
u32 VIGetDTVStatus(void);
void __VIDisplayPositionToXY(u32 hct, u32 vct, s16* x, s16* y);
void VISetVSyncTimingTest(void);
s32 VISetTimeToDimming(s32 mode);
s32 __VIResetRFIdle(void);
s32 __VIResetSIIdle(void);

static inline s32 cntlzw64(u64 val) {
    u32 lo = (u32)(val & 0xFFFFFFFF);
    s32 n = (s32)__cntlzw((u32)(val >> 32));
    return (n < 32) ? n : (s32)__cntlzw(lo) + 32;
}

static inline void getCurrentDisplayPosition(u32* hct, u32* vct) {
    u32 v = (u32)(VI_REGS[22] & 0x7FF);
    u32 v0;
    do {
        v0 = v;
        *hct = (u32)(VI_REGS[23] & 0x7FF);
        v = (u32)(VI_REGS[22] & 0x7FF);
    } while (v0 != v);
    *vct = v;
}

static inline u32 getCurrentHalfLine(u32 hct, u32 vct) {
    return (vct - 1) * 2 + (hct - 1) / CurrTiming->hlw;
}

static inline u32 getCurrentFieldEvenOdd(void) {
    u32 hct, vct;
    getCurrentDisplayPosition(&hct, &vct);
    return (getCurrentHalfLine(hct, vct) < (u32)CurrTiming->nhlines) ? 1u : 0u;
}

static inline void AdjustPosition(u16 acv) {
    s32 coeff;
    s32 frac;

    HorVer.adjDispPosX = (u16)CLAMP((s16)HorVer.dispPosX + displayOffsetH, 0, 720 - HorVer.dispSizeX);
    coeff = (HorVer.fbMode == 0) ? 2 : 1;
    frac = HorVer.dispPosY & 1;
    HorVer.adjDispPosY = (u16)MAX((s16)HorVer.dispPosY + displayOffsetV, frac);
    HorVer.adjDispSizeY = (u16)(HorVer.dispSizeY
        + MIN((s16)HorVer.dispPosY + displayOffsetV - frac, 0)
        - MAX((s16)HorVer.dispPosY + (s16)HorVer.dispSizeY + displayOffsetV - ((s16)acv * 2 - frac), 0));
    HorVer.adjPanPosY = (u16)(HorVer.panPosY
        - MIN((s16)HorVer.dispPosY + displayOffsetV - frac, 0) / coeff);
    HorVer.adjPanSizeY = (u16)(HorVer.panSizeY
        + MIN((s16)HorVer.dispPosY + displayOffsetV - frac, 0) / coeff
        - MAX((s16)HorVer.dispPosY + (s16)HorVer.dispSizeY + displayOffsetV - ((s16)acv * 2 - frac), 0) / coeff);
}

static inline void setScalingRegs(u16 panSizeX, u16 dispSizeX, s32 threeD) {
    u32 scale;

    panSizeX = (u16)(threeD ? (panSizeX * 2) : panSizeX);
    if (panSizeX < dispSizeX) {
        scale = ((u32)panSizeX * 256 + (u32)dispSizeX - 1) / (u32)dispSizeX;
        shdwRegs[37] = (u16)(scale | 0x1000);
        MARK_CHANGED(37);
        shdwRegs[56] = panSizeX;
        MARK_CHANGED(56);
    } else {
        shdwRegs[37] = 0x100;
        MARK_CHANGED(37);
    }
}

static inline void calcFbbs(u32 bufAddr, u16 panPosX, u16 panPosY, u8 wordPerLine, u32 fbMode, u16 dispPosY, u32* tfbb, u32* bfbb) {
    u32 bytesPerLine = (u32)wordPerLine << 5;
    u32 xoffInWords = (u32)(panPosX & ~15);

    *tfbb = bufAddr + xoffInWords * 2 + bytesPerLine * panPosY;
    *bfbb = (fbMode == 0) ? *tfbb : (*tfbb + bytesPerLine);

    if (dispPosY % 2 == 1) {
        u32 tmp = *tfbb;
        *tfbb = *bfbb;
        *bfbb = tmp;
    }

    *tfbb &= 0x3FFFFFFF;
    *bfbb &= 0x3FFFFFFF;
}

static inline void setPicConfig(u16 fbSizeX, u32 fbMode, u16 panPosX, u16 panSizeX, u8* wordPerLine, u8* std, u8* wpl, u8* xof) {
    *wordPerLine = (u8)((fbSizeX + 15) / 16);
    *std = (u8)((fbMode == 0) ? (u8)*wordPerLine : (u8)(*wordPerLine * 2));
    *xof = (u8)(panPosX % 16);
    *wpl = (u8)((*xof + panSizeX + 15) / 16);
    shdwRegs[36] = (u16)(*std | (*wpl << 8));
    MARK_CHANGED(36);
}

static inline void setHorizontalRegs(VITimingInfo* tm, u16 dispPosX, u16 dispSizeX) {
    u32 hbe, hbs;

    shdwRegs[3] = tm->hlw;
    MARK_CHANGED(3);

    shdwRegs[2] = (u16)((tm->hcs << 8) | tm->hce);
    MARK_CHANGED(2);

    hbe = (u32)(tm->hbe640 - 40 + dispPosX);
    hbs = (u32)(tm->hbs640 + 40 + dispPosX - (720 - dispSizeX));

    shdwRegs[5] = (u16)(tm->hsy | ((hbe & 0x1FF) << 7));
    MARK_CHANGED(5);

    shdwRegs[4] = (u16)((hbe >> 9) | (hbs << 1));
    MARK_CHANGED(4);
}

static inline void setBBIntervalRegs(VITimingInfo* tm) {
    shdwRegs[11] = (u16)(tm->bs1 | (tm->be1 << 5));
    MARK_CHANGED(11);

    shdwRegs[10] = (u16)(tm->bs3 | (tm->be3 << 5));
    MARK_CHANGED(10);

    shdwRegs[13] = (u16)(tm->bs2 | (tm->be2 << 5));
    MARK_CHANGED(13);

    shdwRegs[12] = (u16)(tm->bs4 | (tm->be4 << 5));
    MARK_CHANGED(12);
}

static inline void setInterruptRegs(VITimingInfo* tm) {
    u16 vct, hct, borrow;

    vct = (u16)(tm->nhlines / 2);
    borrow = (u16)(tm->nhlines % 2);
    hct = (u16)(borrow ? tm->hlw : 0);

    vct++;
    hct++;

    shdwRegs[24] = (u16)(vct | 0x1000);
    MARK_CHANGED(24);

    shdwRegs[25] = hct;
    MARK_CHANGED(25);
}

static inline void setDTVReg(u32 nonInter, u32 tv, s32 threeD) {
    u16 dcr = shdwRegs[1];
    u16 vclk = shdwRegs[54];

    if (nonInter == 2 || nonInter == 3) {
        dcr = (u16)((dcr & ~4) | 4);
        vclk = (u16)((vclk & ~1) | 1);
    } else {
        dcr = (u16)((dcr & ~4) | ((nonInter & 1) << 2));
        vclk = (u16)(vclk & ~1);
    }

    dcr = (u16)((dcr & ~8) | (threeD << 3));

    dcr = (u16)(dcr & ~0x300);
    if (tv == 1 || tv == 2 || tv == 3) {
        dcr = (u16)(dcr | (tv << 8));
    }

    shdwRegs[1] = dcr;
    MARK_CHANGED(1);

    shdwRegs[54] = vclk;
    MARK_CHANGED(54);
}

static inline u32 getTvFormatInline(void) {
    s32 enabled = OSDisableInterrupts();
    u32 format = CurrTvMode;
    switch (format) {
        case 0:
        case 3:
        case 6:
        case 7:
            format = 0;
            break;
        case 1:
        case 4:
            format = 1;
            break;
        case 2:
        case 5:
            break;
    }
    OSRestoreInterrupts(enabled);
    return format;
}

s32 func_8028251c(s32 final, s32 event) {
    if (final == 0) {
        switch (event) {
            case 0:
            case 4:
            case 5:
            case 6:
                return 1;
            case 1:
            case 2:
            case 3:
                if (shutdownFirst != 0) {
                    VISetRGBModeImm();
                    VIFlush();
                    shutdownRetraceCount = retraceCount;
                    shutdownFirst = 0;
                    return 0;
                }
                if (shutdownRetraceCount == retraceCount) {
                    return 0;
                }
                return 1;
        }
    }
    return 1;
}

void __VIRetraceHandler(s16 irq, void* ctx) {
    u8 exceptionContext[0x2C8];
    u16 reg;
    u32 inter = 0;
    u32 dtv;
    u32 tvFormat;
    s32 i;

    (void)irq;

    reg = VI_REGS[24];
    if (reg & 0x8000) {
        VI_REGS[24] = (u16)(reg & ~0x8000);
        inter |= 1;
    }

    reg = VI_REGS[26];
    if (reg & 0x8000) {
        VI_REGS[26] = (u16)(reg & ~0x8000);
        inter |= 2;
    }

    reg = VI_REGS[28];
    if (reg & 0x8000) {
        VI_REGS[28] = (u16)(reg & ~0x8000);
        inter |= 4;
    }

    reg = VI_REGS[30];
    if (reg & 0x8000) {
        VI_REGS[30] = (u16)(reg & ~0x8000);
        inter |= 8;
    }

    reg = VI_REGS[30];
    if ((inter & 4) || (inter & 8)) {
        OSClearContext(exceptionContext);
        OSSetCurrentContext(exceptionContext);
        if (PositionCallback != NULL) {
            u32 hct, vct;
            s16 x, y;
            getCurrentDisplayPosition(&hct, &vct);
            __VIDisplayPositionToXY(hct, vct, &x, &y);
            PositionCallback(x, y);
        }
        OSClearContext(exceptionContext);
        OSSetCurrentContext(ctx);
        return;
    }

    retraceCount++;
    OSClearContext(exceptionContext);
    OSSetCurrentContext(exceptionContext);

    if (PreCB != NULL) {
        PreCB(retraceCount);
    }

    if (vSyncTimingTest != 0) {
        u32 hct, vct;
        getCurrentDisplayPosition(&hct, &vct);
        if (vct != 1 && vct != (u32)(CurrTiming->nhlines / 2 + 1)) {
            vSyncTimingTestError++;
        }
    }

    if (flushFlag != 0) {
        s32 doFlush = 1;
        if (changeMode == 1) {
            if (getCurrentFieldEvenOdd() == 0) {
                doFlush = 0;
            }
        }
        if (doFlush) {
            while (changed != 0) {
                s32 idx = cntlzw64(changed);
                VI_REGS[idx] = regs[idx];
                changed &= ~VI_BITMASK(idx);
            }
            changeMode = 0;
            CurrTiming = HorVer.timing;
            CurrTvMode = HorVer.tv;
            CurrBufAddr = NextBufAddr;
        }
        if (doFlush) {
            flushFlag = 0;
            SIRefreshSamplingRate();
        }
    }

    dtv = VIGetDTVStatus();
    if (dtv != prevDtvStatus) {
        __VISetYUVSEL(dtv);
    }
    prevDtvStatus = dtv;

    tvFormat = getTvFormatInline();
    if (tvFormat != prevTvFormat) {
        if (tvFormat == 5) {
            __VISetFilter4EURGB60(1);
        } else {
            __VISetFilter4EURGB60(0);
        }

        switch (tvFormat) {
            case 1:
                switch (time_to_dim_mode) {
                    case 1:
                        time_to_dim_base = 30000;
                        break;
                    case 2:
                        time_to_dim_base = 45000;
                        break;
                    default:
                        time_to_dim_base = 15000;
                        break;
                }
                time_to_dvd_stop = 90000;
                break;
            default:
                switch (time_to_dim_mode) {
                    case 1:
                        time_to_dim_base = 36000;
                        break;
                    case 2:
                        time_to_dim_base = 54000;
                        break;
                    default:
                        time_to_dim_base = 18000;
                        break;
                }
                time_to_dvd_stop = 108000;
                break;
        }
        count_dim = 0;
        count_dvd_stop = 0;
    }
    prevTvFormat = tvFormat;

    if (flushFlag3in1 != 0) {
        while (change3in1 != 0) {
            u32 bit = 1u << (31 - (s32)__cntlzw(change3in1));
            switch (bit) {
                case 0x01: __VISetCGMS(); break;
                case 0x02: __VISetWSS(); break;
                case 0x04: __VISetClosedCaption(); break;
                case 0x08: __VISetMacrovision(); break;
                case 0x10: __VISetGamma(); break;
                case 0x20: __VISetTrapFilter(); break;
                case 0x40: __VISetRGBOverDrive(); break;
                case 0x80: __VISetRGBModeImm(); break;
            }
            change3in1 &= ~bit;
        }
        flushFlag3in1 = 0;
    }

    if (PostCB != NULL) {
        OSClearContext(exceptionContext);
        PostCB(retraceCount);
    }

    OSWakeupThread(retraceQueue);
    OSClearContext(exceptionContext);
    OSSetCurrentContext(ctx);

    if (dimmer_init == 1) {
        if (__OSSetVIForceDimming(0, 0, 0) == 1) {
            dimmer_init = 0;
            count_dim = 0;
        }
    }

    for (i = 0; i < 10; i++) {
        if (pad_idle[i] == 0) {
            pad_idle[0] = 0;
            break;
        }
    }

    if (rf_idle != 0 && si_idle != 0 && pad_idle[0] != 0) {
        if (dim_enable == 1) {
            if (count_dim < 0xFFFFFFFFu) {
                count_dim++;
            }
        }
        if (dvd_stop_enable == 1) {
            if (count_dvd_stop < 0xFFFFFFFFu) {
                count_dvd_stop++;
            }
        }
    } else {
        if (count_dim >= time_to_dim) {
            dim_off_req = 1;
        }
        if (count_dvd_stop >= time_to_dvd_stop) {
            __DVDRestartMotor();
        }
        count_dim = 0;
        count_dvd_stop = 0;
        time_to_dim = time_to_dim_base;
    }

    if (prevDimEnable != dim_enable) {
        if (dim_enable == 0 && count_dim >= time_to_dim) {
            dim_off_req = 1;
        }
        count_dim = 0;
        time_to_dim = time_to_dim_base;
    }

    if (count_dim == time_to_dim) {
        dim_on_req = 1;
    }

    if (dim_off_req != 0) {
        if (__OSSetVIForceDimming(0, 2, 2) == 1) {
            dim_off_req = 0;
            is_dimmed = 0;
        }
    }

    if (dim_on_req != 0) {
        if (__OSSetVIForceDimming(1, 2, 2) == 1) {
            dim_on_req = 0;
            is_dimmed = 1;
        }
    }

    if (prevDvdStopEnable != dvd_stop_enable) {
        if (dvd_stop_enable == 0 && count_dvd_stop >= time_to_dvd_stop) {
            __DVDRestartMotor();
        }
        count_dvd_stop = 0;
    }

    if (count_dvd_stop == time_to_dvd_stop) {
        __DVDStopMotorAsync(lbl_8054e630, NULL);
    }

    rf_idle = 1;
    si_idle = 1;
    pad_idle[0] = 1;
    pad_idle[1] = 1;
    pad_idle[2] = 1;
    pad_idle[3] = 1;
    pad_idle[4] = 1;
    pad_idle[5] = 1;
    pad_idle[6] = 1;
    pad_idle[7] = 1;
    pad_idle[8] = 1;
    pad_idle[9] = 1;

    prevDimEnable = dim_enable;
    prevDvdStopEnable = dvd_stop_enable;

    if (time_to_dim_base > count_dim && is_dimmed == 0) {
        time_to_dim = time_to_dim_base;
    }
}

VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback cb) {
    s32 enabled;
    VIRetraceCallback old = PreCB;

    enabled = OSDisableInterrupts();
    PreCB = cb;
    OSRestoreInterrupts(enabled);
    return old;
}

VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback cb) {
    s32 enabled;
    VIRetraceCallback old = PostCB;

    enabled = OSDisableInterrupts();
    PostCB = cb;
    OSRestoreInterrupts(enabled);
    return old;
}

VITimingInfo* getTiming(u32 mode) {
    switch (mode) {
        case 0: return &lbl_804f8b08[0];
        case 1: return &lbl_804f8b08[1];
        case 4: return &lbl_804f8b08[2];
        case 5: return &lbl_804f8b08[3];
        case 20: return &lbl_804f8b08[0];
        case 21: return &lbl_804f8b08[1];
        case 8: return &lbl_804f8b08[4];
        case 9: return &lbl_804f8b08[5];
        case 2:
        case 10:
        case 22:
            return &lbl_804f8b08[6];
        case 3: return &lbl_804f8b08[7];
        case 16: return &lbl_804f8b08[2];
        case 17: return &lbl_804f8b08[3];
        case 24: return &lbl_804f8b08[8];
        case 26: return &lbl_804f8b08[9];
        case 28:
        case 29:
        case 30:
            return customTiming;
        default:
            return NULL;
    }
}

void __VIInit(u32 mode) {
    VITimingInfo* tm;
    u32 nonInter;
    u32 tv;
    volatile u32 a;
    u16 hct, vct;

    nonInter = mode & 3;
    tv = mode >> 2;
    OS_TV_FORMAT = tv;
    tm = getTiming(mode);

    VI_REGS[1] = 2;
    for (a = 0; a < 1000; a++) {
    }
    VI_REGS[1] = 0;

    VI_REGS[3] = tm->hlw;
    VI_REGS[2] = (u16)((tm->hcs << 8) | tm->hce);
    VI_REGS[5] = (u16)(tm->hsy | (tm->hbe640 << 7));
    VI_REGS[4] = (u16)(tm->hbs640 << 1);

    if (encoderType == 0) {
        VI_REGS[57] = (u16)(tm->hbeCCIR656 | 0x8000);
        VI_REGS[58] = tm->hbsCCIR656;
    }

    VI_REGS[0] = (u16)tm->equ;
    VI_REGS[7] = (u16)(tm->prbOdd + tm->acv * 2 - 2);
    VI_REGS[6] = (u16)(tm->psbOdd + 2);
    VI_REGS[9] = (u16)(tm->prbEven + tm->acv * 2 - 2);
    VI_REGS[8] = (u16)(tm->psbEven + 2);

    VI_REGS[11] = (u16)(tm->bs1 | (tm->be1 << 5));
    VI_REGS[10] = (u16)(tm->bs3 | (tm->be3 << 5));
    VI_REGS[13] = (u16)(tm->bs2 | (tm->be2 << 5));
    VI_REGS[12] = (u16)(tm->bs4 | (tm->be4 << 5));

    VI_REGS[36] = 0x2828;

    VI_REGS[27] = 1;
    VI_REGS[26] = 0x1001;

    hct = (u16)(tm->hlw + 1);
    vct = (u16)(tm->nhlines / 2 + 1);
    VI_REGS[25] = hct;
    VI_REGS[24] = (u16)(vct | 0x1000);

    switch (tv) {
        case 1:
        case 2:
        case 3:
            break;
        default:
            tv = 0;
            break;
    }

    if (nonInter == 0 || nonInter == 1) {
        VI_REGS[1] = (u16)((tv << 8) | ((nonInter & 1) << 2) | 1);
        VI_REGS[54] = 0;
    } else {
        VI_REGS[1] = (u16)((tv << 8) | 5);
        VI_REGS[54] = 1;
    }
}

void VIInit(void) {
    u16 dspCfg;
    u32 value, tv, tvInBootrom;

    if (IsInitialized != 0) {
        return;
    }

    OSRegisterVersion(lbl_805ae2e0);
    IsInitialized = 1;

    if ((VI_REGS[1] & 1) == 0) {
        __VIInit(0);
    }

    retraceCount = 0;
    shdwChanged = 0;
    changed = 0;
    shdwChangeMode = 0;
    changeMode = 0;
    flushFlag = 0;
    flushFlag3in1 = 0;

    VI_REGS[39] = (u16)(lbl_804f8cac[0] | ((lbl_804f8cac[1] & 0x3F) << 10));
    VI_REGS[38] = (u16)((lbl_804f8cac[1] >> 6) | (lbl_804f8cac[2] << 4));
    VI_REGS[41] = (u16)(lbl_804f8cac[3] | ((lbl_804f8cac[4] & 0x3F) << 10));
    VI_REGS[40] = (u16)((lbl_804f8cac[4] >> 6) | (lbl_804f8cac[5] << 4));
    VI_REGS[43] = (u16)(lbl_804f8cac[6] | ((lbl_804f8cac[7] & 0x3F) << 10));
    VI_REGS[42] = (u16)((lbl_804f8cac[7] >> 6) | (lbl_804f8cac[8] << 4));
    VI_REGS[45] = (u16)(lbl_804f8cac[9] | (lbl_804f8cac[10] << 8));
    VI_REGS[44] = (u16)(lbl_804f8cac[11] | (lbl_804f8cac[12] << 8));
    VI_REGS[47] = (u16)(lbl_804f8cac[13] | (lbl_804f8cac[14] << 8));
    VI_REGS[46] = (u16)(lbl_804f8cac[15] | (lbl_804f8cac[16] << 8));
    VI_REGS[49] = (u16)(lbl_804f8cac[17] | (lbl_804f8cac[18] << 8));
    VI_REGS[48] = (u16)(lbl_804f8cac[19] | (lbl_804f8cac[20] << 8));
    VI_REGS[51] = (u16)(lbl_804f8cac[21] | (lbl_804f8cac[22] << 8));
    VI_REGS[50] = (u16)(lbl_804f8cac[23] | (lbl_804f8cac[24] << 8));
    VI_REGS[56] = 640;

    displayOffsetH = SCGetDisplayOffsetH();
    displayOffsetV = 0;

    tvInBootrom = OS_TV_FORMAT;
    dspCfg = VI_REGS[1];
    HorVer.nonInter = VIGetScanMode();
    HorVer.tv = (u32)((dspCfg >> 8) & 3);

    if (tvInBootrom == 5 || (tvInBootrom == 1 && HorVer.tv == 0)) {
        HorVer.tv = 5;
    }

    tv = (HorVer.tv == 3) ? 0 : HorVer.tv;
    HorVer.timing = getTiming((tv << 2) + HorVer.nonInter);
    CurrTiming = HorVer.timing;
    CurrTvMode = HorVer.tv;
    shdwRegs[1] = dspCfg;

    HorVer.dispSizeX = 640;
    HorVer.dispSizeY = (u16)(HorVer.timing->acv * 2);
    HorVer.dispPosX = (u16)((720 - HorVer.dispSizeX) / 2);
    HorVer.dispPosY = 0;

    AdjustPosition(HorVer.timing->acv);

    HorVer.fbSizeX = 640;
    HorVer.fbSizeY = (u16)(HorVer.timing->acv * 2);
    HorVer.panPosX = 0;
    HorVer.panPosY = 0;
    HorVer.panSizeX = 640;
    HorVer.panSizeY = (u16)(HorVer.timing->acv * 2);
    HorVer.fbMode = 0;
    HorVer.wordPerLine = 40;
    HorVer.std = 40;
    HorVer.wpl = 40;
    HorVer.xof = 0;
    HorVer.black = 1;
    HorVer.threeD = 0;

    OSInitThreadQueue(retraceQueue);

    VI_REGS[24] = (u16)(VI_REGS[24] & ~0x8000);
    VI_REGS[26] = (u16)(VI_REGS[26] & ~0x8000);
    PreCB = NULL;
    PostCB = NULL;

    __OSSetInterruptHandler(24, __VIRetraceHandler);
    __OSUnmaskInterrupts(0x80);
    OSRegisterShutdownFunction(lbl_804f8ce0);

    value = getTvFormatInline();
    switch (value) {
        case 1:
            time_to_dim = 15000;
            time_to_dim_base = 15000;
            time_to_dvd_stop = 90000;
            break;
        default:
            time_to_dim = 18000;
            time_to_dim_base = 18000;
            time_to_dvd_stop = 108000;
            break;
    }

    count_dim = 0;
    count_dvd_stop = 0;
    time_to_dim_mode = 0;
    dimmer_init = 1;
    is_dimmed = 0;

    (void)dim_enable;
    dim_enable = SCGetScreenSaverMode() ? 1 : 0;
    (void)dvd_stop_enable;
    dvd_stop_enable = 0;

    __VISetRevolutionModeSimple();
}

void VIWaitForRetrace(void) {
    s32 enabled;
    u32 count;

    enabled = OSDisableInterrupts();
    count = retraceCount;
    do {
        OSSleepThread(retraceQueue);
    } while (count == retraceCount);
    OSRestoreInterrupts(enabled);
}

void setFbbRegs(VIPositionInfo* hv, u32* tfbb, u32* bfbb, u32* rtfbb, u32* rbfbb) {
    u32 shifted;

    calcFbbs(hv->bufAddr, hv->panPosX, hv->adjPanPosY, hv->wordPerLine, hv->fbMode, hv->adjDispPosY, tfbb, bfbb);
    if (hv->threeD != 0) {
        calcFbbs(hv->rbufAddr, hv->panPosX, hv->adjPanPosY, hv->wordPerLine, hv->fbMode, hv->adjDispPosY, rtfbb, rbfbb);
    }

    if (*tfbb < 0x01000000 && *bfbb < 0x01000000 && *rtfbb < 0x01000000 && *rbfbb < 0x01000000) {
        shifted = 0;
    } else {
        shifted = 1;
    }

    if (shifted != 0) {
        *tfbb >>= 5;
        *bfbb >>= 5;
        *rtfbb >>= 5;
        *rbfbb >>= 5;
    }

    shdwRegs[15] = (u16)(*tfbb & 0xFFFF);
    MARK_CHANGED(15);

    shdwRegs[14] = (u16)((*tfbb >> 16) | ((u32)hv->xof << 8) | (shifted << 12));
    MARK_CHANGED(14);

    shdwRegs[19] = (u16)(*bfbb & 0xFFFF);
    MARK_CHANGED(19);

    shdwRegs[18] = (u16)(*bfbb >> 16);
    MARK_CHANGED(18);

    if (hv->threeD != 0) {
        shdwRegs[17] = (u16)(*rtfbb & 0xFFFF);
        MARK_CHANGED(17);

        shdwRegs[16] = (u16)(*rtfbb >> 16);
        MARK_CHANGED(16);

        shdwRegs[21] = (u16)(*rbfbb & 0xFFFF);
        MARK_CHANGED(21);

        shdwRegs[20] = (u16)(*rbfbb >> 16);
        MARK_CHANGED(20);
    }
}

void setVerticalRegs(u16 dispPosY, u16 dispSizeY, u8 equ, u16 acv, u16 prbOdd, u16 prbEven, u16 psbOdd, u16 psbEven, s32 black) {
    u16 actualPrbOdd, actualPrbEven;
    u16 actualPsbOdd, actualPsbEven;
    u16 actualAcv;
    u16 c, d;

    if (shdwRegs[54] & 1) {
        c = 1;
        d = 2;
    } else {
        c = 2;
        d = 1;
    }

    if (dispPosY % 2 == 0) {
        actualPrbOdd = (u16)(prbOdd + d * dispPosY);
        actualPsbOdd = (u16)(psbOdd + d * ((c * acv - dispSizeY) - dispPosY));
        actualPrbEven = (u16)(prbEven + d * dispPosY);
        actualPsbEven = (u16)(psbEven + d * ((c * acv - dispSizeY) - dispPosY));
    } else {
        actualPrbOdd = (u16)(prbEven + d * dispPosY);
        actualPsbOdd = (u16)(psbEven + d * ((c * acv - dispSizeY) - dispPosY));
        actualPrbEven = (u16)(prbOdd + d * dispPosY);
        actualPsbEven = (u16)(psbOdd + d * ((c * acv - dispSizeY) - dispPosY));
    }

    actualAcv = (u16)(dispSizeY / c);

    if (black != 0) {
        s32 delta = 2 * actualAcv - 2;
        actualPrbOdd = (u16)(actualPrbOdd + delta);
        actualPsbOdd = (u16)(actualPsbOdd + 2);
        actualPrbEven = (u16)(actualPrbEven + delta);
        actualPsbEven = (u16)(actualPsbEven + 2);
        actualAcv = 0;
    }

    shdwRegs[0] = (u16)(equ | (actualAcv << 4));
    MARK_CHANGED(0);

    shdwRegs[7] = actualPrbOdd;
    MARK_CHANGED(7);

    shdwRegs[6] = actualPsbOdd;
    MARK_CHANGED(6);

    shdwRegs[9] = actualPrbEven;
    MARK_CHANGED(9);

    shdwRegs[8] = actualPsbEven;
    MARK_CHANGED(8);
}

void VIConfigure(const GXRenderModeObj* rmode) {
    VITimingInfo* tm;
    u32 regDspCfg;
    s32 enabled;
    u32 newNonInter, tvInBootrom, tvInGame;

    enabled = OSDisableInterrupts();
    newNonInter = (u32)(rmode->viTVmode & 3);

    if (HorVer.nonInter != newNonInter) {
        shdwChangeMode = 1;
        HorVer.nonInter = newNonInter;
    }

    tvInGame = (u32)(rmode->viTVmode >> 2);
    tvInBootrom = OS_TV_FORMAT;

    if (tvInGame == 4 && debugPalWarned == 0) {
        debugPalWarned = 1;
        OSReport("***************************************\n");
        OSReport(" ! ! ! C A U T I O N ! ! !             \n");
        OSReport("This TV format \"DEBUG_PAL\" is only for \n");
        OSReport("temporary solution until PAL DAC board \n");
        OSReport("is available. Please do NOT use this   \n");
        OSReport("mode in real games!!!                  \n");
        OSReport("***************************************\n");
    }

    if (tvInBootrom == 0 || tvInBootrom == 2 || tvInBootrom == 6 || tvInBootrom == 7) {
        if (tvInGame != 0 && tvInGame != 2 && tvInGame != 6 && tvInGame != 7) {
            OSPanic("vi.c", 2544, "VIConfigure(): Tried to change mode from (%d) to (%d), which is forbidden\n", tvInBootrom, tvInGame);
        }
    } else if (tvInBootrom == 1 || tvInBootrom == 5) {
        if (tvInGame != 1 && tvInGame != 5) {
            OSPanic("vi.c", 2544, "VIConfigure(): Tried to change mode from (%d) to (%d), which is forbidden\n", tvInBootrom, tvInGame);
        }
    } else {
        OSPanic("vi.c", 2544, "VIConfigure(): Tried to change mode from (%d) to (%d), which is forbidden\n", tvInBootrom, tvInGame);
    }

    if (tvInGame == 0 || tvInGame == 2) {
        HorVer.tv = tvInBootrom;
    } else {
        HorVer.tv = tvInGame;
    }

    HorVer.dispPosX = rmode->viXOrigin;
    HorVer.dispPosY = (u16)((HorVer.nonInter == 1) ? (rmode->viYOrigin * 2) : rmode->viYOrigin);
    HorVer.dispSizeX = rmode->viWidth;
    HorVer.fbSizeX = rmode->fbWidth;
    HorVer.fbSizeY = rmode->xfbHeight;
    HorVer.fbMode = (u32)rmode->xFBmode;
    HorVer.panSizeX = HorVer.fbSizeX;
    HorVer.panSizeY = HorVer.fbSizeY;
    HorVer.panPosX = 0;
    HorVer.panPosY = 0;

    if (HorVer.nonInter == 2) {
        HorVer.dispSizeY = HorVer.panSizeY;
    } else if (HorVer.nonInter == 3) {
        HorVer.dispSizeY = HorVer.panSizeY;
    } else if (HorVer.fbMode == 0) {
        HorVer.dispSizeY = (u16)(HorVer.panSizeY * 2);
    } else {
        HorVer.dispSizeY = HorVer.panSizeY;
    }

    HorVer.threeD = (HorVer.nonInter == 3) ? 1 : 0;

    tm = getTiming((HorVer.tv << 2) + HorVer.nonInter);
    HorVer.timing = tm;

    AdjustPosition(tm->acv);

    setInterruptRegs(tm);
    setDTVReg(HorVer.nonInter, HorVer.tv, HorVer.threeD);
    setScalingRegs(HorVer.panSizeX, HorVer.dispSizeX, HorVer.threeD);
    setHorizontalRegs(tm, HorVer.adjDispPosX, HorVer.dispSizeX);
    setBBIntervalRegs(tm);
    setPicConfig(HorVer.fbSizeX, HorVer.fbMode, HorVer.panPosX, HorVer.panSizeX,
                 &HorVer.wordPerLine, &HorVer.std, &HorVer.wpl, &HorVer.xof);

    if (fbSet != 0) {
        setFbbRegs(&HorVer, &HorVer.tfbb, &HorVer.bfbb, &HorVer.rtfbb, &HorVer.rbfbb);
    }

    setVerticalRegs(HorVer.adjDispPosY, HorVer.adjDispSizeY, tm->equ, tm->acv,
                    tm->prbOdd, tm->prbEven, tm->psbOdd, tm->psbEven, HorVer.black);

    (void)regDspCfg;
    OSRestoreInterrupts(enabled);
}

void VIConfigurePan(u16 panPosX, u16 panPosY, u16 panSizeX, u16 panSizeY) {
    s32 enabled;
    VITimingInfo* tm;

    enabled = OSDisableInterrupts();
    HorVer.panPosX = panPosX;
    HorVer.panPosY = panPosY;
    HorVer.panSizeX = panSizeX;
    HorVer.panSizeY = panSizeY;

    HorVer.dispSizeY = (u16)((HorVer.nonInter == 2) ? panSizeY :
                             ((HorVer.nonInter == 3) ? panSizeY :
                              ((HorVer.fbMode == 0) ? (u16)(panSizeY * 2) : panSizeY)));

    tm = HorVer.timing;
    AdjustPosition(tm->acv);
    setScalingRegs(HorVer.panSizeX, HorVer.dispSizeX, HorVer.threeD);
    setPicConfig(HorVer.fbSizeX, HorVer.fbMode, HorVer.panPosX, HorVer.panSizeX,
                 &HorVer.wordPerLine, &HorVer.std, &HorVer.wpl, &HorVer.xof);

    if (fbSet != 0) {
        setFbbRegs(&HorVer, &HorVer.tfbb, &HorVer.bfbb, &HorVer.rtfbb, &HorVer.rbfbb);
    }

    setVerticalRegs(HorVer.adjDispPosY, HorVer.dispSizeY, tm->equ, tm->acv,
                    tm->prbOdd, tm->prbEven, tm->psbOdd, tm->psbEven, HorVer.black);

    OSRestoreInterrupts(enabled);
}

void VIFlush(void) {
    s32 enabled;
    s32 idx;

    enabled = OSDisableInterrupts();
    changeMode |= shdwChangeMode;
    shdwChangeMode = 0;
    changed |= shdwChanged;
    while (shdwChanged != 0) {
        idx = cntlzw64(shdwChanged);
        regs[idx] = shdwRegs[idx];
        shdwChanged &= ~VI_BITMASK(idx);
    }
    flushFlag = 1;
    flushFlag3in1 = 1;
    NextBufAddr = HorVer.bufAddr;
    OSRestoreInterrupts(enabled);
}

void VISetNextFrameBuffer(void* fb) {
    s32 enabled;

    enabled = OSDisableInterrupts();
    HorVer.bufAddr = (u32)fb;
    fbSet = 1;
    setFbbRegs(&HorVer, &HorVer.tfbb, &HorVer.bfbb, &HorVer.rtfbb, &HorVer.rbfbb);
    OSRestoreInterrupts(enabled);
}

void VISetBlack(s32 black) {
    s32 enabled;
    VITimingInfo* tm;

    enabled = OSDisableInterrupts();
    HorVer.black = black;
    tm = HorVer.timing;
    setVerticalRegs(HorVer.adjDispPosY, HorVer.dispSizeY, tm->equ, tm->acv,
                    tm->prbOdd, tm->prbEven, tm->psbOdd, tm->psbEven, HorVer.black);
    OSRestoreInterrupts(enabled);
}

u32 VIGetRetraceCount(void) {
    return retraceCount;
}

u32 VIGetNextField(void) {
    s32 enabled;
    u32 nextField;

    enabled = OSDisableInterrupts();
    nextField = getCurrentFieldEvenOdd();
    OSRestoreInterrupts(enabled);
    return (nextField ^ 1) ^ (u32)(HorVer.adjDispPosY & 1);
}

u32 VIGetCurrentLine(void) {
    u32 halfLine;
    VITimingInfo* tm;
    s32 enabled;
    u32 hct, vct;

    tm = CurrTiming;
    enabled = OSDisableInterrupts();
    getCurrentDisplayPosition(&hct, &vct);
    halfLine = getCurrentHalfLine(hct, vct);
    OSRestoreInterrupts(enabled);

    if (halfLine >= tm->nhlines) {
        halfLine -= tm->nhlines;
    }
    return halfLine >> 1;
}

u32 VIGetTvFormat(void) {
    return getTvFormatInline();
}

u32 VIGetScanMode(void) {
    s32 enabled;
    u32 scanMode;

    enabled = OSDisableInterrupts();
    if ((u32)(VI_REGS[54] & 1) == 1) {
        scanMode = 2;
    } else if (((VI_REGS[1] & 4) >> 2) == 0) {
        scanMode = 0;
    } else {
        scanMode = 1;
    }
    OSRestoreInterrupts(enabled);
    return scanMode;
}

u32 VIGetDTVStatus(void) {
    s32 enabled;
    u32 dtvStatus;

    enabled = OSDisableInterrupts();
    dtvStatus = (u32)(VI_REGS[55] & 3);
    OSRestoreInterrupts(enabled);
    return dtvStatus & 1;
}

void __VIDisplayPositionToXY(u32 hct, u32 vct, s16* x, s16* y) {
    u32 halfLine = ((vct - 1) << 1) + ((hct - 1) / CurrTiming->hlw);

    if (HorVer.nonInter == 0) {
        if (halfLine < CurrTiming->nhlines) {
            if (halfLine < (u32)(CurrTiming->equ * 3 + CurrTiming->prbOdd)) {
                *y = -1;
            } else if (halfLine >= (u32)(CurrTiming->nhlines - CurrTiming->psbOdd)) {
                *y = -1;
            } else {
                *y = (s16)((halfLine - CurrTiming->equ * 3 - CurrTiming->prbOdd) & ~1);
            }
        } else {
            halfLine -= CurrTiming->nhlines;
            if (halfLine < (u32)(CurrTiming->equ * 3 + CurrTiming->prbEven)) {
                *y = -1;
            } else if (halfLine >= (u32)(CurrTiming->nhlines - CurrTiming->psbEven)) {
                *y = -1;
            } else {
                *y = (s16)(((halfLine - CurrTiming->equ * 3 - CurrTiming->prbEven) & ~1) + 1);
            }
        }
    } else if (HorVer.nonInter == 1) {
        if (halfLine >= CurrTiming->nhlines) {
            halfLine -= CurrTiming->nhlines;
        }
        if (halfLine < (u32)(CurrTiming->equ * 3 + CurrTiming->prbOdd)) {
            *y = -1;
        } else if (halfLine >= (u32)(CurrTiming->nhlines - CurrTiming->psbOdd)) {
            *y = -1;
        } else {
            *y = (s16)((halfLine - CurrTiming->equ * 3 - CurrTiming->prbOdd) & ~1);
        }
    } else if (HorVer.nonInter == 2) {
        if (halfLine < CurrTiming->nhlines) {
            if (halfLine < (u32)(CurrTiming->equ * 3 + CurrTiming->prbOdd)) {
                *y = -1;
            } else if (halfLine >= (u32)(CurrTiming->nhlines - CurrTiming->psbOdd)) {
                *y = -1;
            } else {
                *y = (s16)(halfLine - CurrTiming->equ * 3 - CurrTiming->prbOdd);
            }
        } else {
            halfLine -= CurrTiming->nhlines;
            if (halfLine < (u32)(CurrTiming->equ * 3 + CurrTiming->prbEven)) {
                *y = -1;
            } else if (halfLine >= (u32)(CurrTiming->nhlines - CurrTiming->psbEven)) {
                *y = -1;
            } else {
                *y = (s16)((halfLine - CurrTiming->equ * 3 - CurrTiming->prbEven) & ~1);
            }
        }
    }

    *x = (s16)(hct - 1);
}

void VISetVSyncTimingTest(void) {
    vSyncTimingTestError = 0;
    vSyncTimingTest = 1;
}

s32 VISetTimeToDimming(s32 mode) {
    s32 old = time_to_dim_mode;
    u32 tvFormat;

    time_to_dim_mode = mode;
    tvFormat = getTvFormatInline();
    switch (tvFormat) {
        case 1:
            switch (time_to_dim_mode) {
                case 1:
                    time_to_dim_base = 30000;
                    break;
                case 2:
                    time_to_dim_base = 45000;
                    break;
                default:
                    time_to_dim_base = 15000;
                    break;
            }
            break;
        default:
            switch (time_to_dim_mode) {
                case 1:
                    time_to_dim_base = 36000;
                    break;
                case 2:
                    time_to_dim_base = 54000;
                    break;
                default:
                    time_to_dim_base = 18000;
                    break;
            }
            break;
    }
    return old;
}

s32 __VIResetRFIdle(void) {
    rf_idle = 0;
    return 1;
}

s32 __VIResetSIIdle(void) {
    si_idle = 0;
    return 1;
}
