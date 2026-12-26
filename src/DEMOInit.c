#include <common.h>

extern "C" {

typedef struct
{
    u8 r, g, b, a;
} GXColor;

typedef struct
{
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

typedef struct GXFifoObj GXFifoObj;

extern GXRenderModeObj lbl_804fce08; // GXNtsc480IntDf
extern GXRenderModeObj lbl_804fce44; // GXMpal480IntDf
extern GXRenderModeObj lbl_804fce80; // GXPal528IntDf
extern GXRenderModeObj lbl_804fcebc; // GXEurgb60Hz480IntDf

void DVDInit(void);
void VIInit(void);
void DEMOPadInit(void);
void * OSGetMEM1ArenaLo(void);
void * OSGetMEM1ArenaHi(void);
void OSSetMEM1ArenaLo(void * newLo);
void memInit(void);
GXFifoObj * GXInit(void * base, u32 size);
void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
void GXSetViewportJitter(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz, u32 field);
void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight);
u16 GXSetDispCopyYScale(f32 vscale);
void GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void GXSetDispCopyDst(u16 wd, u16 ht);
void GXSetCopyFilter(u8 aa, const u8 sample_pattern[12][2], u8 vf, const u8 vfilter[7]);
void GXSetDispCopyGamma(u32 gamma);
void GXSetPixelFmt(u32 pix_fmt, u32 z_fmt);
void GXSetCopyClear(GXColor clear_clr, u32 clear_z);
void GXCopyDisp(void * dest, u8 clear);
void VIConfigure(const GXRenderModeObj * rm);
void VISetNextFrameBuffer(void * fb);
void VIFlush(void);
void VIWaitForRetrace(void);
u32 VIGetTvFormat(void);
u32 VIGetNextField(void);
void VISetBlack(u8 black);
void OSPanic(const char * file, s32 line, const char * msg, ...);
void GXAdjustForOverscan(const GXRenderModeObj * rmin, GXRenderModeObj * rmout, u16 hor, u16 ver);
void GXInvalidateVtxCache(void);
void GXInvalidateTexAll(void);
void GXSetZMode(u8 compare_enable, u32 func, u8 update_enable);
void GXSetColorUpdate(u8 update_enable);
void GXSetAlphaCompare(u32 comp0, u8 ref0, u32 op, u32 comp1, u8 ref1);
void GXSetAlphaUpdate(u8 update_enable);
void GXDrawDone(void);

void DEMOInit(GXRenderModeObj * mode);
void DEMOSetRenderMode(GXRenderModeObj * mode);
void DEMOBeforeRender(void);
void DEMODoneRender(void);
GXRenderModeObj * DEMOGetRenderModeObj(void);

static GXRenderModeObj rmodeobj;
static u8 DemoFirstFrame = 1;
static void * DefaultFifo;
static GXFifoObj * DefaultFifoObj;
static GXRenderModeObj * rmode;
static u32 fbSize;
static void * DemoFrameBuffer1;
static void * DemoFrameBuffer2;
static void * DemoCurrentBuffer;
s32 DemoUseMEMHeap;

#define OSRoundUp32B(x) (((u32)(x) + 31) & ~31)
#define VIPadFrameBufferWidth(width) ((u16)(((u16)(width) + 15) & ~15))

void DEMOInit(GXRenderModeObj * mode)
{
    void * arenaLo;
    void * arenaHi;
    u32 xfbHeight;

    DVDInit();
    VIInit();
    DEMOPadInit();
    DEMOSetRenderMode(mode);

    arenaLo = OSGetMEM1ArenaLo();
    arenaHi = OSGetMEM1ArenaHi();
    (void)arenaHi;

    fbSize = (u32)(VIPadFrameBufferWidth(rmode->fbWidth) * rmode->xfbHeight * 2);
    DefaultFifo = (void *)OSRoundUp32B(arenaLo);
    DemoFrameBuffer1 = (void *)OSRoundUp32B((u32)DefaultFifo + 0x60000);
    DemoFrameBuffer2 = (void *)OSRoundUp32B((u32)DemoFrameBuffer1 + fbSize);
    arenaLo = (void *)OSRoundUp32B((u32)DemoFrameBuffer2 + fbSize);
    OSSetMEM1ArenaLo(arenaLo);
    memInit();

    DefaultFifoObj = GXInit(DefaultFifo, 0x60000);
    GXSetViewport(0.0f, 0.0f, (f32)rmode->fbWidth, (f32)rmode->efbHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, rmode->fbWidth, rmode->efbHeight);
    xfbHeight = GXSetDispCopyYScale(GXGetYScaleFactor(rmode->efbHeight, rmode->xfbHeight));
    GXSetDispCopySrc(0, 0, rmode->fbWidth, rmode->efbHeight);
    GXSetDispCopyDst(rmode->fbWidth, (u16)xfbHeight);
    GXSetCopyFilter(rmode->aa, rmode->sample_pattern, 1, rmode->vfilter);
    GXSetDispCopyGamma(0);
    if (rmode->aa)
    {
        GXSetPixelFmt(2, 0);
    }
    else
    {
        GXSetPixelFmt(1, 0);
    }
    {
        GXColor clearColor = { 0, 0, 0, 0 };
        GXSetCopyClear(clearColor, 0x00ffffff);
    }
    GXCopyDisp(DemoFrameBuffer2, 1);

    VIConfigure(rmode);
    VISetNextFrameBuffer(DemoFrameBuffer1);
    DemoCurrentBuffer = DemoFrameBuffer2;
    VIFlush();
    VIWaitForRetrace();
    if (rmode->viTVmode & 1)
    {
        VIWaitForRetrace();
    }
}

void DEMOSetRenderMode(GXRenderModeObj * mode)
{
    if (mode != NULL)
    {
        rmodeobj = *mode;
        rmode = &rmodeobj;
    }
    else
    {
        switch (VIGetTvFormat())
        {
            case 0:
                rmode = &lbl_804fce08;
                break;
            case 1:
                rmode = &lbl_804fce80;
                break;
            case 5:
                rmode = &lbl_804fcebc;
                break;
            case 2:
                rmode = &lbl_804fce44;
                break;
            default:
                OSPanic("DEMOInit.c", 169, "DEMOInit: invalid TV format\n");
                break;
        }
        GXAdjustForOverscan(rmode, &rmodeobj, 0, 16);
        rmode = &rmodeobj;
    }
}

void DEMOBeforeRender(void)
{
    if (rmode->field_rendering)
    {
        GXSetViewportJitter(0.0f, 0.0f, (f32)rmode->fbWidth, (f32)rmode->efbHeight, 0.0f, 1.0f,
                            VIGetNextField());
    }
    else
    {
        GXSetViewport(0.0f, 0.0f, (f32)rmode->fbWidth, (f32)rmode->efbHeight, 0.0f, 1.0f);
    }
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
}

void DEMODoneRender(void)
{
    GXSetZMode(1, 3, 1);
    GXSetColorUpdate(1);
    GXSetAlphaCompare(7, 0, 1, 7, 0);
    GXSetAlphaUpdate(1);
    GXCopyDisp(DemoCurrentBuffer, 1);
    GXDrawDone();
    VISetNextFrameBuffer(DemoCurrentBuffer);
    if (DemoFirstFrame)
    {
        VISetBlack(0);
        DemoFirstFrame = 0;
    }
    VIFlush();
    VIWaitForRetrace();
    if (DemoCurrentBuffer == DemoFrameBuffer1)
    {
        DemoCurrentBuffer = DemoFrameBuffer2;
    }
    else
    {
        DemoCurrentBuffer = DemoFrameBuffer1;
    }
}

GXRenderModeObj * DEMOGetRenderModeObj(void)
{
    return rmode;
}

}
