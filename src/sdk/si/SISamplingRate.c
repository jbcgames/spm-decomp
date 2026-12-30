#include <common.h>

typedef struct XY {
    u16 line;
    u8 count;
} XY;

extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern void OSReport(const char *msg, ...);
extern u32 VIGetTvFormat(void);
extern u32 SISetXY(u32 x, u32 y);
void SISetSamplingRate(u32 msec);
void SIRefreshSamplingRate(void);

static u32 SamplingRate;

static XY XYNTSC[12] = {
    { 246, 2 },
    { 14, 19 },
    { 30, 9 },
    { 44, 6 },
    { 52, 5 },
    { 65, 4 },
    { 87, 3 },
    { 87, 3 },
    { 87, 3 },
    { 131, 2 },
    { 131, 2 },
    { 131, 2 },
};

static XY XYPAL[12] = {
    { 296, 2 },
    { 15, 21 },
    { 29, 11 },
    { 45, 7 },
    { 52, 6 },
    { 63, 5 },
    { 78, 4 },
    { 104, 3 },
    { 104, 3 },
    { 104, 3 },
    { 104, 3 },
    { 156, 2 },
};

void SISetSamplingRate(u32 msec) {
    XY *xy;
    s32 enabled;

    if (msec > 11) {
        msec = 11;
    }

    enabled = OSDisableInterrupts();
    SamplingRate = msec;

    switch (VIGetTvFormat()) {
        case 0:
        case 2:
        case 5:
            xy = XYNTSC;
            break;
        case 1:
            xy = XYPAL;
            break;
        default:
            OSReport("SISetSamplingRate: unknown TV format. Use default.");
            msec = 0;
            xy = XYNTSC;
            break;
    }

    SISetXY((u32)(((*(volatile u16 *)0xCC00206C & 1) + 1) * xy[msec].line), (u32)xy[msec].count);
    OSRestoreInterrupts(enabled);
}

void SIRefreshSamplingRate(void) {
    SISetSamplingRate(SamplingRate);
}
