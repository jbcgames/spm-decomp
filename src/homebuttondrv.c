#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/filemgr.h>
#include <spm/memory.h>
#include <spm/romfont.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <wii/cx.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/sc.h>
#include <wii/tpl.h>
#include <wii/wpad.h>
#include <msl/string.h>

#define HOMEBUTTON_FLAG_OPEN 0x10
#define HOMEBUTTON_FLAG_CONTROLLER_DC 0x20
#define HOMEBUTTON_FLAG_FORBIDDEN 0x40

extern "C" {

typedef struct HBMControllerData {
    void * kpad;
    u8 unk_04[0xC];
} HBMControllerData;

typedef struct HomeButtonWorkEx {
    /* 0x00 */ s32 state;
    /* 0x04 */ u16 flags;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0c;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12[2];
    /* 0x14 */ void * layoutBuf;
    /* 0x18 */ void * spkSeBuf;
    /* 0x1C */ void * msgBuf;
    /* 0x20 */ void * configBuf;
    /* 0x24 */ void * mem;
    /* 0x28 */ void * soundCallback;
    /* 0x2C */ s32 backFlag;
    /* 0x30 */ s32 region;
    /* 0x34 */ s32 cursor;
    /* 0x38 */ u32 unk_38;
    /* 0x3C */ u32 configSize;
    /* 0x40 */ u32 memSize;
    /* 0x44 */ f32 frameDelta;
    /* 0x48 */ f32 adjustX;
    /* 0x4C */ f32 adjustY;
    /* 0x50 */ u32 unk_50;
    /* 0x54 */ HBMControllerData controllers[4];
    /* 0x94 */ TPLHeader * tpl;
    /* 0x98 */ SmartAllocation * efbAlloc;
    /* 0x9C */ u8 unk_9c;
    /* 0x9D */ u8 prevCursorStatus;
    /* 0x9E */ u8 unk_9e[2];
} HomeButtonWorkEx;

extern u8 homeButtonNotAllowedTpl[];
extern HomeButtonWorkEx * lbl_805ae1b8;

void ARCInitHandle(void * arcStart, void * handle);
s32 ARCOpen(void * handle, const char * fileName, void * fileInfo);
void * ARCGetStartAddrInMem(void * fileInfo);
u32 ARCGetLength(void * fileInfo);
s32 ARCClose(void * fileInfo);
void func_803105bc(void * info);
void func_803106e4(void);
s32 func_80310710(HBMControllerData * data);
void func_80310754(void);
s32 func_80310880(void);
void func_803108a0(u32);
void func_803108ac(void * src, void * dst, u32 size);
void func_80310968(void);

static const char * lbl_804e5e90[7] = {
    "jp",
    "en",
    "ge",
    "fr",
    "sp",
    "it",
    "du",
};

void homebuttonInit(void);
s32 func_802418c8(s32);
bool homebuttonMain(void);
bool func_80242198(void);
void homebuttonAllowOpen(void);
void homebuttonForbidOpen(void);
void func_802421dc(void);
void func_802421f0(void);
void homebuttonDumpEfb(s32 cameraId, void * param);
void homebuttonDisp(s32 cameraId, void * param);

void homebuttonInit(void) {
    memset(lbl_805ae1b8, 0, sizeof(HomeButtonWorkEx));
    lbl_805ae1b8->tpl = (TPLHeader *)__memAlloc(HEAP_MAIN, CXGetUncompressedSize(homeButtonNotAllowedTpl));
    ((void (*)(const void *, void *))CXUncompressLZ)(homeButtonNotAllowedTpl, lbl_805ae1b8->tpl);
    TPLBind(lbl_805ae1b8->tpl);
    lbl_805ae1b8->unk_10 = 0;
    lbl_805ae1b8->unk_11 = 0;
    lbl_805ae1b8->efbAlloc = smartAlloc(((u32 (*)(u16, u16, u32, u8, u8))GXGetTexBufferSize)(gp->framebufferWidth, gp->framebufferHeight, 4, 0, 0), 0);
    lbl_805ae1b8->flags |= 0x80;
}

s32 func_802418c8(s32 param_1) {
    switch (param_1) {
        case 4:
            if (func_80310880() == 0 && !(lbl_805ae1b8->flags & HOMEBUTTON_FLAG_CONTROLLER_DC)) {
                ((void (*)())spsndUnpause)();
            }
            break;
    }
    return 0;
}

typedef struct {
    u8 unk_00[0x6C];
    u8 kpad[0x5C];
    u8 unk_c8;
    u8 unk_c9;
    u8 unk_ca[0x840 - 0xCA];
} HbmWpadEntry;

bool homebuttonMain(void) {
    u8 arcHandle[0x1C];
    struct { u8 data[0xC]; } fileInfo;
    char arcName[64];
    s32 wpadStatus;
    HbmWpadEntry * wp;
    s32 i;

    wp = (HbmWpadEntry *)wpadGetWork();
    if (!(lbl_805ae1b8->flags & 1)) {
        if (fileAsyncf(0, NULL, "%s/hbm/HomeButton2_%s.bin", getSpmarioDVDRoot(), lbl_804e5e90[((u8 (*)())SCGetLanguage)()]) != NULL) {
            FileEntry * fp = fileAllocf(0, "%s/hbm/HomeButton2_%s.bin", getSpmarioDVDRoot(), lbl_804e5e90[((u8 (*)())SCGetLanguage)()]);
            void * buf;
            u32 size = CXGetUncompressedSize(*(void **)fp->sp);
            buf = __memAlloc(HEAP_MAIN, size);
            ((void (*)(const void *, void *))CXUncompressLZ)(*(void **)fp->sp, buf);
            DCFlushRange(buf, size);
            fileFree(fp);
            void * fi = &fileInfo;
            ARCInitHandle(buf, arcHandle);
            switch (((u8 (*)())SCGetLanguage)()) {
                case 0:
                    lbl_805ae1b8->region = 0;
                    strcpy(arcName, "homeBtn.arc");
                    break;
                case 1:
                    lbl_805ae1b8->region = 1;
                    strcpy(arcName, "homeBtn_ENG.arc");
                    break;
                case 2:
                    lbl_805ae1b8->region = 2;
                    strcpy(arcName, "homeBtn_GER.arc");
                    break;
                case 3:
                    lbl_805ae1b8->region = 3;
                    strcpy(arcName, "homeBtn_FRA.arc");
                    break;
                case 4:
                    lbl_805ae1b8->region = 4;
                    strcpy(arcName, "homeBtn_SPA.arc");
                    break;
                case 5:
                    lbl_805ae1b8->region = 5;
                    strcpy(arcName, "homeBtn_ITA.arc");
                    break;
                case 6:
                    lbl_805ae1b8->region = 6;
                    strcpy(arcName, "homeBtn_NED.arc");
                    break;
                default:
                    lbl_805ae1b8->region = 0;
                    strcpy(arcName, "homeBtn.arc");
                    break;
            }
            ARCOpen(arcHandle, arcName, fi);
            lbl_805ae1b8->layoutBuf = ARCGetStartAddrInMem(fi);
            ARCClose(fi);
            ARCOpen(arcHandle, "SpeakerSE.arc", fi);
            lbl_805ae1b8->spkSeBuf = ARCGetStartAddrInMem(fi);
            ARCClose(fi);
            ARCOpen(arcHandle, "home.csv", fi);
            lbl_805ae1b8->msgBuf = ARCGetStartAddrInMem(fi);
            ARCClose(fi);
            ARCOpen(arcHandle, "config.txt", fi);
            lbl_805ae1b8->configBuf = ARCGetStartAddrInMem(fi);
            lbl_805ae1b8->configSize = ARCGetLength(fi);
            ARCClose(fi);

            lbl_805ae1b8->soundCallback = (void *)func_802418c8;
            lbl_805ae1b8->backFlag = 1;
            lbl_805ae1b8->cursor = 0;
            lbl_805ae1b8->adjustX = 1.3684211f;
            lbl_805ae1b8->adjustY = 1.0f;
            lbl_805ae1b8->frameDelta = 60.0f / (f32)gp->fps;
            lbl_805ae1b8->mem = __memAlloc(HEAP_MAIN, 0x80000);
            lbl_805ae1b8->memSize = 0x80000;
            lbl_805ae1b8->unk_50 = 0;
            func_803105bc(&lbl_805ae1b8->layoutBuf);

            ARCOpen(arcHandle, "HomeButtonSe.brsar", fi);
            func_803108ac(ARCGetStartAddrInMem(fi), __memAlloc(HEAP_SOUND, 0x1D000), 0x1D000);
            ARCClose(fi);
            lbl_805ae1b8->flags |= 1;
        }
    }

    {
        s32 idx = 0;
        u8 * kpadData = wp->kpad;
        for (s32 off = 0; idx < 4; ) {
            s32 res = ((s32 (*)(s32, s32 *))WPADProbe)(idx, &wpadStatus);
            switch (res) {
                case -3:
                case -2:
                    if (res == -2) {
                        u8 b1 = wp->unk_c8;
                        u8 b2 = wp->unk_c9;
                        memset(kpadData, 0, 0x84);
                        wp->unk_c8 = b1;
                        wp->unk_c9 = b2;
                    }
                case 0:
                    *(u8 **)((u8 *)&lbl_805ae1b8->controllers[0].kpad + off) = kpadData;
                    *(*(u8 **)((u8 *)&lbl_805ae1b8->controllers[0].kpad + off) + 0x5C) = 0;
                    break;
                case -1:
                default:
                    *(u8 **)((u8 *)&lbl_805ae1b8->controllers[0].kpad + off) = NULL;
                    break;
            }
            idx++;
            wp++;
            kpadData += 0x840;
            off += 0x10;
        }
    }
#ifndef TARGET_PC
    __asm {
        li r3, 0x4
        oris r3, r3, 0x4
        mtspr GQR2, r3
        li r3, 0x5
        oris r3, r3, 0x5
        mtspr GQR3, r3
        li r3, 0x6
        oris r3, r3, 0x6
        mtspr GQR4, r3
        li r3, 0x7
        oris r3, r3, 0x7
        mtspr GQR5, r3
    }
#endif

    switch (lbl_805ae1b8->state) {
        case 0: {
            for (i = 0; i < 4; i++) {
                if (wpadGetButtonsPressed(i) & 0x8000) {
                    break;
                }
            }
            if (i < 4) {
                bool canOpen;
                if (!(lbl_805ae1b8->flags & HOMEBUTTON_FLAG_CONTROLLER_DC) && (lbl_805ae1b8->flags & HOMEBUTTON_FLAG_FORBIDDEN)) {
                    canOpen = false;
                } else {
                    canOpen = !(lbl_805ae1b8->flags & 1) ? false : !lbl_805ae1b8->unk_10;
                }
                if (canOpen) {
                    lbl_805ae1b8->flags |= HOMEBUTTON_FLAG_OPEN;
                    func_803106e4();
                    lbl_805ae1b8->state = 1;
                    lbl_805ae1b8->unk_9c = 0;
                    lbl_805ae1b8->prevCursorStatus = wpadGetCursorStatus();
                    wpadCursorOn();
                    if (!(lbl_805ae1b8->flags & HOMEBUTTON_FLAG_CONTROLLER_DC)) {
                        dispEntry(13, 14, 0.0f, homebuttonDumpEfb, NULL);
                        ((void (*)())spsndPause)();
                        return false;
                    }
                } else if (!lbl_805ae1b8->unk_10) {
                    lbl_805ae1b8->unk_10 = 1;
                    *(s64 *)&lbl_805ae1b8->unk_08 = *(s64 *)((u8 *)gp + 0xF8);
                    lbl_805ae1b8->unk_11 = 0;
                }
            } else if (!(lbl_805ae1b8->flags & 0x80)) {
                if (!(lbl_805ae1b8->flags & HOMEBUTTON_FLAG_CONTROLLER_DC)) {
                    if (((s32 (*)(s32, s32 *))WPADProbe)(0, &wpadStatus) == -1) {
                        lbl_805ae1b8->flags |= HOMEBUTTON_FLAG_CONTROLLER_DC;
                        dispEntry(13, 14, 0.0f, homebuttonDumpEfb, NULL);
                        ((void (*)())spsndPause)();
                        return false;
                    }
                } else if (((s32 (*)(s32, s32 *))WPADProbe)(0, &wpadStatus) == 0) {
                    lbl_805ae1b8->flags &= ~HOMEBUTTON_FLAG_CONTROLLER_DC;
                    ((void (*)())spsndUnpause)();
                }
            }
            break;
        }

        case 1:
            if (!lbl_805ae1b8->unk_9c) {
                lbl_805ae1b8->unk_9c = 1;
                for (s32 i = 0; i < 4; i++) {
                    wpadRumbleOff(i);
                    WPADControlMotor(i, 0);
                }
            }
            switch (func_80310710(lbl_805ae1b8->controllers)) {
                case 0:
                    lbl_805ae1b8->state = 0;
                    break;
                case 1:
                    returnToWiiMenu();
                    lbl_805ae1b8->state = 10;
                    break;
                case 2:
                    homeButtonRestart();
                    lbl_805ae1b8->state = 10;
                    break;
                case 3:
                    lbl_805ae1b8->state = 10;
                    break;
                case 4:
                    lbl_805ae1b8->state = 10;
                    break;
            }
            func_80310968();
            if (lbl_805ae1b8->state == 0) {
                if (lbl_805ae1b8->prevCursorStatus) {
                    wpadCursorOn();
                } else {
                    wpadCursorOff();
                }
                lbl_805ae1b8->flags &= ~HOMEBUTTON_FLAG_OPEN;
            }
            break;
    }

    if (lbl_805ae1b8->unk_10) {
        u32 ms = (*(u32 *)((u8 *)gp + 0xFC) - lbl_805ae1b8->unk_0c) / ((*(u32 *)((u8 *)0x800000F8) >> 2) / 1000);
        f32 t = (f32)ms;
        if (t < 250.0f) {
            lbl_805ae1b8->unk_11 = (u8)((255.0f * t) / 250.0f);
        } else if (t < 1250.0f) {
            lbl_805ae1b8->unk_11 = 0xFF;
        } else if (t < 1500.0f) {
            lbl_805ae1b8->unk_11 = (u8)((255.0f * (1500.0f - t)) / 250.0f);
        } else {
            lbl_805ae1b8->unk_10 = 0;
        }
    }

    dispEntry(13, 14, 0.0f, homebuttonDisp, NULL);
    return (lbl_805ae1b8->flags & (HOMEBUTTON_FLAG_OPEN | HOMEBUTTON_FLAG_CONTROLLER_DC)) != 0;
}

bool func_80242198(void) {
    return (lbl_805ae1b8->flags & (HOMEBUTTON_FLAG_OPEN | HOMEBUTTON_FLAG_CONTROLLER_DC)) != 0;
}

void homebuttonAllowOpen(void) {
    lbl_805ae1b8->flags &= ~HOMEBUTTON_FLAG_FORBIDDEN;
}

void homebuttonForbidOpen(void) {
    lbl_805ae1b8->flags |= HOMEBUTTON_FLAG_FORBIDDEN;
}

void func_802421dc(void) {
    lbl_805ae1b8->flags &= ~0x80;
}

void func_802421f0(void) {
    lbl_805ae1b8->flags |= 0x80;
}

void homebuttonDumpEfb(s32 cameraId, void * param) {
    (void)cameraId;
    (void)param;
    u16 w = gp->framebufferWidth;
    u16 h = gp->framebufferHeight;
    ((void (*)(u16, u16, u16, u16))GXSetTexCopySrc)(0, 0, w, h);
    ((void (*)(u16, u16, u32, u8))GXSetTexCopyDst)(w, h, 4, 0);
    ((void (*)(void *, u8))GXCopyTex)(*(void **)lbl_805ae1b8->efbAlloc, 0);
    ((void (*)())GXPixModeSync)();
}

void homebuttonDisp(s32 cameraId, void * param) {
    (void)cameraId;
    (void)param;
    Mtx44 ortho;
    f32 w;
    f32 h;

    if (camGetPtr(CAM_ID_2D)->flag & 0x10000000) {
        C_MTXOrtho(ortho, 228.0f, -228.0f, -416.0f, 416.0f, 0.0f, 500.0f);
        GXSetProjection(ortho, GX_ORTHOGRAPHIC);
        w = 832.0f;
        h = 456.0f;
    } else {
        C_MTXOrtho(ortho, 228.0f, -228.0f, -304.0f, 304.0f, 0.0f, 500.0f);
        GXSetProjection(ortho, GX_ORTHOGRAPHIC);
        w = 608.0f;
        h = 456.0f;
    }

    if (lbl_805ae1b8->unk_10) {
        Mtx34 idMtx;
        GXTexObj texObj;
        GXColor tevCol = { 0xFF, 0xFF, 0xFF, 0x00 };
        tevCol.a = lbl_805ae1b8->unk_11;
        GXClearVtxDesc();
        GXSetVtxAttrFmt(5, 9, 0, 3, 0);
        GXSetVtxAttrFmt(5, 0xd, 1, 3, 0);
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xd, 1);
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
        GXSetNumTexGens(1);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTexCoordGen2)(0, 1, 4, 0x3c, 0, 0x7d);
        GXSetNumTevStages(1);
        ((void (*)(u8, GXColor))GXSetTevColor)(1, tevCol);
        GXSetTevOrder(0, 0, 0, 0xFF);
        ((void (*)(u8, u8, u8, u8, u8))GXSetTevColorIn)(0, 0xf, 0xf, 0xf, 8);
        ((void (*)(u8, u8, u8, u8, u8, u8))GXSetTevColorOp)(0, 0, 0, 0, 1, 0);
        ((void (*)(u8, u8, u8, u8, u8))GXSetTevAlphaIn)(0, 7, 1, 4, 7);
        ((void (*)(u8, u8, u8, u8, u8, u8))GXSetTevAlphaOp)(0, 0, 0, 0, 1, 0);
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZMode(0, 3, 0);
        PSMTXIdentity(idMtx);
        GXLoadPosMtxImm(idMtx, 0);
        GXSetCurrentMtx(0);
        TPLGetGXTexObjFromPalette(lbl_805ae1b8->tpl, &texObj, 0);
        ((void (*)(GXTexObj *, s32))GXLoadTexObj)(&texObj, 0);
        GXBegin(0x80, 5, 4);
        *(volatile s16 *)0xCC008000 = -290;
        *(volatile s16 *)0xCC008000 = 94;
        *(volatile s16 *)0xCC008000 = 0;
        *(volatile s16 *)0xCC008000 = 1;

        *(volatile s16 *)0xCC008000 = -290;
        *(volatile s16 *)0xCC008000 = 150;
        *(volatile s16 *)0xCC008000 = 0;
        *(volatile s16 *)0xCC008000 = 0;

        *(volatile s16 *)0xCC008000 = -234;
        *(volatile s16 *)0xCC008000 = 150;
        *(volatile s16 *)0xCC008000 = 1;
        *(volatile s16 *)0xCC008000 = 0;

        *(volatile s16 *)0xCC008000 = -234;
        *(volatile s16 *)0xCC008000 = 94;
        *(volatile s16 *)0xCC008000 = 1;
        *(volatile s16 *)0xCC008000 = 1;
        GXEnd();
    }

    if (lbl_805ae1b8->flags & (HOMEBUTTON_FLAG_OPEN | HOMEBUTTON_FLAG_CONTROLLER_DC)) {
        Mtx34 idMtx;
        GXTexObj texObj;
        GXSetCullMode(0);
        ((void (*)(u8, f32, f32, f32, f32, GXColor))GXSetFog)(0, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){ 0xFF, 0xFF, 0xFF, 0xFF });
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
        if (!(lbl_805ae1b8->flags & HOMEBUTTON_FLAG_CONTROLLER_DC)) {
            ((void (*)(u32, GXColor))GXSetChanMatColor)(4, (GXColor){ 0xFF, 0xFF, 0xFF, 0xFF });
        } else {
            ((void (*)(u32, GXColor))GXSetChanMatColor)(4, (GXColor){ 0x30, 0x30, 0x30, 0xFF });
        }
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevOp(0, 0);
        GXSetTevSwapMode(0, 0, 0);
        GXSetNumTexGens(1);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTexCoordGen2)(0, 1, 4, 0x3c, 0, 0x7d);
        GXSetCullMode(0);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xd, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);
        GXSetZCompLoc(1);
        GXSetBlendMode(0, 4, 5, 0);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(1, 7, 1);
        GXInitTexObj(&texObj, *(void **)lbl_805ae1b8->efbAlloc, gp->framebufferWidth, gp->framebufferHeight, 4, 0, 0, 0);
        ((void (*)(GXTexObj *, s32))GXLoadTexObj)(&texObj, 0);
        PSMTXIdentity(idMtx);
        GXLoadPosMtxImm(idMtx, 0);
        GXSetCurrentMtx(0);

        GXBegin(0x80, 0, 4);
        {
            *(volatile f32 *)0xCC008000 = -w / 2.0f;
            *(volatile f32 *)0xCC008000 = -h / 2.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = 1.0f;

            *(volatile f32 *)0xCC008000 = w / 2.0f;
            *(volatile f32 *)0xCC008000 = -h / 2.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = 1.0f;
            *(volatile f32 *)0xCC008000 = 1.0f;

            *(volatile f32 *)0xCC008000 = w / 2.0f;
            *(volatile f32 *)0xCC008000 = h / 2.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = 1.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;

            *(volatile f32 *)0xCC008000 = -w / 2.0f;
            *(volatile f32 *)0xCC008000 = h / 2.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
        }
        GXEnd();

        if (lbl_805ae1b8->flags & HOMEBUTTON_FLAG_CONTROLLER_DC) {
            u8 lang = ((u8 (*)())SCGetLanguage)();
            s32 msgId = 5;
            if (lang == 3) {
                msgId = 6;
            }
            const char * msg = romFontGetMessage(msgId);
            s32 msgW = (s32)(f32)romFontGetWidth(msg);
            ((void (*)(f32, f32, f32, GXColor, const char *, ...))romFontPrintGX)((f32)(-msgW) / 2.0f, 30.0f, 1.0f, (GXColor){ 0xFF, 0xFF, 0xFF, 0xFF }, msg);
        }

        if (lbl_805ae1b8->flags & HOMEBUTTON_FLAG_OPEN) {
            func_803108a0((camGetPtr(CAM_ID_2D)->flag >> 28) & 1);
            func_80310754();
        }
    }
}

}
