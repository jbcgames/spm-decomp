#include <common.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

typedef s64 OSTime;

typedef struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

typedef struct GXRenderModeObj {
    u32 viTVmode;
    u16 fbWidth;
    u16 efbHeight;
    u16 xfbHeight;
    u16 viXOrigin;
    u16 viYOrigin;
    u16 viWidth;
    u16 viHeight;
    u32 xFBmode;
    u8 field_rendering;
    u8 aa;
    u8 sample_pattern[12][2];
    u8 vfilter[7];
} GXRenderModeObj;

typedef struct OSContext {
    u8 data[0x2C8];
} OSContext;

typedef struct OSFontHeader {
    u16 fontType;
    u16 firstChar;
    u16 lastChar;
    u16 invalChar;
    u16 ascent;
    u16 descent;
    u16 width;
    u16 leading;
} OSFontHeader;

typedef struct FatalParam {
    GXColor fg;
    GXColor bg;
    const char *msg;
} FatalParam;

extern OSContext lbl_805489e0;
extern FatalParam lbl_80548ca8;
extern const char lbl_805ae270[];

extern char *OSGetFontTexel(const char *string, void *image, s32 pos, s32 stride, s32 *width);
extern u32 VIGetTvFormat(void);
extern void VIConfigure(const GXRenderModeObj *rm);
extern void VIConfigurePan(u16 xOrg, u16 yOrg, u16 width, u16 height);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSEnableInterrupts(void);
extern s32 OSDisableScheduler(void);
extern void OSClearContext(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);
extern void __OSStopAudioSystem(void);
extern void VIInit(void);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern void VISetBlack(BOOL black);
extern void VIFlush(void);
extern void *VISetPreRetraceCallback(void *cb);
extern void *VISetPostRetraceCallback(void *cb);
extern u32 VIGetRetraceCount(void);
extern OSTime OSGetTime(void);
extern BOOL __OSCallShutdownFunctions(BOOL final, u32 event);
extern void *EXISetExiCallback(s32 chan, void *cb);
extern BOOL EXISync(s32 chan);
extern BOOL EXIDeselect(s32 chan);
extern BOOL EXIUnlock(s32 chan);
extern BOOL EXILock(s32 chan, u32 dev, void *cb);
extern void OSDefaultExceptionHandler(u8 exception, OSContext *context);
extern void *__OSSetExceptionHandler(u8 exception, void *handler);
extern void GXAbortFrame(void);
extern void OSSetArenaLo(void *addr);
extern void OSSetArenaHi(void *addr);
extern void *OSGetArenaLo(void);
extern void *OSGetArenaHi(void);
extern void OSSwitchFiber(u32 addr, u32 stack);
extern u32 strlen(const char *s);
extern void *OSAllocFromMEM1ArenaLo(u32 size, u32 align);
extern void *memmove(void *dst, const void *src, u32 n);
extern u32 OSLoadFont(OSFontHeader *fontData, void *temp);
extern void VISetNextFrameBuffer(void *fb);
extern void DCFlushRange(void *addr, u32 nBytes);
extern void OSReport(const char *msg, ...);
extern void PPCHalt(void);

void ScreenReport(void *xfb, u16 xfbWidth, u16 xfbHeight, GXColor *fg, s32 x, s32 y, s32 leading, const char *string);
void ConfigureVideo(u16 xfbWidth, u16 xfbHeight);
void OSFatal(GXColor fg, GXColor bg, const char *msg);
void Halt(void);

void ScreenReport(void *xfb, u16 xfbWidth, u16 xfbHeight, GXColor *fg, s32 x, s32 y, s32 leading, const char *string) {
    u8 *ptr;
    s32 width;
    u32 image[72];
    s32 i, j;
    s32 cx;

    while (y <= (s32)xfbHeight - 24) {
        ptr = (u8 *)xfb + (y * xfbWidth + x) * 2;
        cx = x;

        while (*string != '\0') {
            if (*string == '\n') {
                y += leading;
                string++;
                goto next_line;
            }
            if (cx > (s32)xfbWidth - 48) {
                y += leading;
                goto next_line;
            }

            for (i = 0; i < 24; i++) {
                j = (i & 7) + (i / 8) * 24;
                image[j] = 0;
                image[j + 8] = 0;
                image[j + 16] = 0;
            }

            string = OSGetFontTexel(string, image, 0, 6, &width);

            for (i = 0; i < 24; i++) {
                u32 *row = &image[(i / 8) * 24 + (i & 7)];
                for (j = 0; j < 24; j++) {
                    u32 c = (row[(j / 8) * 8] >> ((7 - (j & 7)) * 4)) & 0xF;
                    if (c != 0) {
                        s32 off = (i * xfbWidth + j) * 2;
                        ptr[off] = (u8)((fg->r * c * 239) / 255 / 15 + 16);
                        if ((cx + j) & 1) {
                            ptr[off - 1] = fg->g;
                            ptr[off + 1] = fg->b;
                        } else {
                            ptr[off - 1] = fg->b;
                            ptr[off + 1] = fg->g;
                        }
                    }
                }
            }

            cx += width;
            ptr += width * 2;
        }
        break;
    next_line:;
    }
}

void ConfigureVideo(u16 xfbWidth, u16 xfbHeight) {
    GXRenderModeObj rmode;

    rmode.fbWidth = xfbWidth;
    rmode.efbHeight = 480;
    rmode.xfbHeight = xfbHeight;
    rmode.viXOrigin = 40;
    rmode.viWidth = 640;
    rmode.viHeight = xfbHeight;

    switch (VIGetTvFormat()) {
        case 0:
        case 2:
            if (*(volatile u16 *)0xCC00206C & 1) {
                rmode.viTVmode = 2;
                rmode.viYOrigin = 0;
                rmode.xFBmode = 0;
            } else {
                rmode.viTVmode = 0;
                rmode.viYOrigin = 0;
                rmode.xFBmode = 1;
            }
            break;
        case 5:
            rmode.viTVmode = 20;
            rmode.viYOrigin = 0;
            rmode.xFBmode = 1;
            break;
        case 1:
            rmode.viTVmode = 4;
            rmode.viYOrigin = 47;
            rmode.xFBmode = 1;
            break;
    }

    VIConfigure(&rmode);
    VIConfigurePan(0, 0, 640, 480);
}

void OSFatal(GXColor fg, GXColor bg, const char *msg) {
    u32 count;
    OSTime t;

    OSDisableInterrupts();
    OSDisableScheduler();
    OSClearContext(&lbl_805489e0);
    OSSetCurrentContext(&lbl_805489e0);
    __OSStopAudioSystem();
    VIInit();
    __OSUnmaskInterrupts(0x80);
    VISetBlack(TRUE);
    VIFlush();
    VISetPreRetraceCallback(NULL);
    VISetPostRetraceCallback(NULL);
    OSEnableInterrupts();

    count = VIGetRetraceCount();
    while ((s32)(VIGetRetraceCount() - count) < 1) {
    }

    t = OSGetTime();
    do {
        if (__OSCallShutdownFunctions(FALSE, 0)) {
            break;
        }
    } while (OSGetTime() - t < (OSTime)(((*(u32 *)0x800000F8 / 4) / 1000) * 1000));

    OSDisableInterrupts();
    __OSCallShutdownFunctions(TRUE, 0);
    EXISetExiCallback(0, NULL);
    EXISetExiCallback(2, NULL);
    while (!EXILock(0, 1, NULL)) {
        EXISync(0);
        EXIDeselect(0);
        EXIUnlock(0);
    }
    EXIUnlock(0);

    while ((*(volatile u32 *)0xCD00680C & 1) == 1) {
    }

    __OSSetExceptionHandler(8, (void *)OSDefaultExceptionHandler);
    GXAbortFrame();
    OSSetArenaLo((void *)0x81400000);
    OSSetArenaHi(*(void **)0x80000038);

    lbl_80548ca8.fg = fg;
    lbl_80548ca8.bg = bg;
    lbl_80548ca8.msg = msg;

    OSSwitchFiber((u32)Halt, (u32)OSGetArenaHi());
}

static inline f32 Clamp(f32 val, f32 lo, f32 hi) {
    return (val > hi) ? hi : (val < lo) ? lo : val;
}

static inline GXColor RGB2YUV(GXColor rgb) {
    f32 y, u, v;
    GXColor yuv;

    y = 16.0f + (0.257f * rgb.r + 0.504f * rgb.g + 0.098f * rgb.b);
    u = 128.0f + (-0.148f * rgb.r - 0.291f * rgb.g + 0.439f * rgb.b);
    v = 128.0f + (0.439f * rgb.r - 0.368f * rgb.g - 0.071f * rgb.b);

    yuv.r = (u8)Clamp(y + 0.5f, 16.0f, 235.0f);
    yuv.g = (u8)Clamp(u + 0.5f, 16.0f, 240.0f);
    yuv.b = (u8)Clamp(v + 0.5f, 16.0f, 240.0f);
    yuv.a = 0;
    return yuv;
}

void Halt(void) {
    u32 len;
    void *msgBuf;
    OSFontHeader *fontData;
    u8 *xfb;
    GXColor bgYuv;
    GXColor fgYuv;
    u8 *p;
    s32 i, j;
    u32 count;

    OSEnableInterrupts();

    len = strlen(lbl_80548ca8.msg) + 1;
    msgBuf = OSAllocFromMEM1ArenaLo(len, 32);
    lbl_80548ca8.msg = (const char *)memmove(msgBuf, lbl_80548ca8.msg, len);

    fontData = (OSFontHeader *)OSAllocFromMEM1ArenaLo(0xA1004, 32);
    OSLoadFont(fontData, OSGetArenaLo());

    xfb = (u8 *)OSAllocFromMEM1ArenaLo(0x96000, 32);
    bgYuv = RGB2YUV(lbl_80548ca8.bg);

    p = xfb;
    for (i = 0; i < 480; i++) {
        for (j = 0; j < 320; j++) {
            p[0] = bgYuv.r;
            p[1] = bgYuv.g;
            p[2] = bgYuv.r;
            p[3] = bgYuv.b;
            p += 4;
        }
    }

    VISetNextFrameBuffer(xfb);
    ConfigureVideo(640, 480);
    VIFlush();

    count = VIGetRetraceCount();
    while ((s32)(VIGetRetraceCount() - count) < 2) {
    }

    fgYuv = RGB2YUV(lbl_80548ca8.fg);
    ScreenReport(xfb, 640, 480, &fgYuv, 48, 100, fontData->leading, lbl_80548ca8.msg);

    DCFlushRange(xfb, 0x96000);
    VISetBlack(FALSE);
    VIFlush();

    count = VIGetRetraceCount();
    while ((s32)(VIGetRetraceCount() - count) < 1) {
    }

    OSDisableInterrupts();
    OSReport(lbl_805ae270, lbl_80548ca8.msg);
    PPCHalt();
}
