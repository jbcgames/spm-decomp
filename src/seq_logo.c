#include <common.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/debug.h>
#include <spm/dispdrv.h>
#include <spm/evtmgr.h>
#include <spm/fadedrv.h>
#include <spm/filemgr.h>
#include <spm/fontmgr.h>
#include <spm/homebuttondrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/msgdrv.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/sptexture.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <wii/cx.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/os.h>
#include <wii/sc.h>
#include <wii/tpl.h>
#include <wii/vi.h>
#include <msl/string.h>

extern "C" {

typedef struct {
    /* 0x00 */ OSTime startTime;
    /* 0x08 */ bool marioPoseReady;
    /* 0x0C */ s32 effBlockAnimPoseId;
    /* 0x10 */ TPLHeader * healthAndSafetyTPL;
    /* 0x14 */ TPLHeader * holdSidewaysTPL;
    /* 0x18 */ EvtEntry * nandCheckEvtEntry;
    /* 0x1C */ s32 nandCheckEvtEntryId;
} SeqLogoWork;

extern u8 healthAndSafetyTpl_en1[];
extern u8 healthAndSafetyTpl_en2[];
extern u8 healthAndSafetyTpl_ge1[];
extern u8 healthAndSafetyTpl_ge2[];
extern u8 healthAndSafetyTpl_fr1[];
extern u8 healthAndSafetyTpl_fr2[];
extern u8 healthAndSafetyTpl_sp1[];
extern u8 healthAndSafetyTpl_sp2[];
extern u8 healthAndSafetyTpl_it1[];
extern u8 healthAndSafetyTpl_it2[];
extern u8 healthAndSafetyTpl_du1[];
extern u8 healthAndSafetyTpl_du2[];
extern u8 holdSidewaysTpl[];
extern EvtScriptCode lbl_804e5280[];

extern void func_80067914(s32, s32);

static SeqLogoWork work;
static SeqLogoWork * wp = &work;

static void * healthAndSafetyTpls[7][2] = {
    {healthAndSafetyTpl_en1, healthAndSafetyTpl_en2},
    {healthAndSafetyTpl_en1, healthAndSafetyTpl_en2},
    {healthAndSafetyTpl_ge1, healthAndSafetyTpl_ge2},
    {healthAndSafetyTpl_fr1, healthAndSafetyTpl_fr2},
    {healthAndSafetyTpl_sp1, healthAndSafetyTpl_sp2},
    {healthAndSafetyTpl_it1, healthAndSafetyTpl_it2},
    {healthAndSafetyTpl_du1, healthAndSafetyTpl_du2},
};

void seq_logoInit(SeqWork * seqWork);
void seq_logoExit(SeqWork * seqWork);
void seq_logoMain(SeqWork * seqWork);
void seq_logoDisp(s32 cameraId, void * param);

#define GXWGFifo (*(volatile f32 *)0xCC008000)

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo = x;
    GXWGFifo = y;
    GXWGFifo = z;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifo = s;
    GXWGFifo = t;
}

void seq_logoInit(SeqWork * seqWork) {
    (void)seqWork;
    memset(wp, 0, sizeof(SeqLogoWork));
    wp->marioPoseReady = false;
    wp->effBlockAnimPoseId = -1;

    u32 is16_9 = (camGetPtr(CAM_ID_2D)->flag >> 28) & 1;
    void * tpl = healthAndSafetyTpls[((u8 (*)(void))SCGetLanguage)()][is16_9];
    wp->healthAndSafetyTPL = (TPLHeader *)__memAlloc(HEAP_MAP, CXGetUncompressedSize(tpl));
    CXUncompressLZ(tpl, wp->healthAndSafetyTPL);
    TPLBind(wp->healthAndSafetyTPL);
    DCFlushRange(wp->healthAndSafetyTPL, CXGetUncompressedSize(tpl));

    tpl = holdSidewaysTpl;
    wp->holdSidewaysTPL = (TPLHeader *)__memAlloc(HEAP_MAP, CXGetUncompressedSize(tpl));
    CXUncompressLZ(tpl, wp->holdSidewaysTPL);
    TPLBind(wp->holdSidewaysTPL);
    DCFlushRange(wp->holdSidewaysTPL, CXGetUncompressedSize(tpl));

    debugReInit();
    ((void (*)(void))homebuttonForbidOpen)();
}

void seq_logoExit(SeqWork * seqWork) {
    (void)seqWork;
    __memFree(HEAP_MAP, wp->healthAndSafetyTPL);
    __memFree(HEAP_MAP, wp->holdSidewaysTPL);
    ((void (*)(void))func_802421f0)();
    ((void (*)(s32))VISetTimeToDimming)(2);
}

void seq_logoMain(SeqWork * seqWork) {
    msgPreLoad("stg8");
    animGroupBaseAsync("etc_demo", 0, NULL);
    animGroupBaseAsync("n_yogen_demo", 0, NULL);
    fileAsyncf(0, NULL, "%s/aa4_01.bin", getMapdataDvdRoot());
    func_80067914(0, 0);

    if (!wp->marioPoseReady) {
        wp->marioPoseReady = marioPoseInit();
    }

    if (wp->effBlockAnimPoseId == -1 && animGroupBaseAsync("EFF_block", 2, NULL)) {
        wp->effBlockAnimPoseId = animPoseEntry("EFF_block", 2);
    }

    switch (seqWork->stage) {
        case 0: {
            GXColor col = {0, 0, 0, 0xFF};
            fadeEntry(1, 750, col);
            seqWork->stage++;
            break;
        }
        case 1:
            if (fadeIsFinish()) {
                wp->startTime = gp->time;
                seqWork->stage++;
            }
            break;
        case 2:
            if (OSTicksToMilliseconds(gp->time - wp->startTime) < 1250) {
                break;
            }
            ((void (*)(void))sptextureSetUnusedBool)();
            if ((wpadGetButtonsPressed(0) & ~0x8000) != 0) {
                seqWork->stage++;
            } else if (OSTicksToMilliseconds(gp->time - wp->startTime) >= 20000) {
                seqWork->stage++;
            }
            break;
        case 3: {
            GXColor col = {0, 0, 0, 0xFF};
            fadeEntry(2, 750, col);
            seqWork->stage++;
            break;
        }
        case 4:
            if (fadeIsFinish()) {
                wp->startTime = gp->time;
                seqWork->stage++;
            }
            break;
        case 5:
            if (OSTicksToMilliseconds(gp->time - wp->startTime) >= 300) {
                GXColor col = {0, 0, 0, 0xFF};
                fadeEntry(1, 750, col);
                seqWork->stage++;
            }
            break;
        case 6:
            if (fadeIsFinish()) {
                wp->startTime = gp->time;
                seqWork->stage++;
            }
            break;
        case 7:
            if (OSTicksToMilliseconds(gp->time - wp->startTime) < 1500) {
                break;
            }
            if ((wpadGetButtonsPressed(0) & ~0x8000) != 0) {
                seqWork->stage++;
            } else if (OSTicksToMilliseconds(gp->time - wp->startTime) >= 15000) {
                seqWork->stage++;
            }
            break;
        case 8: {
            GXColor col = {0, 0, 0, 0xFF};
            fadeEntry(18, 750, col);
            seqWork->stage++;
            break;
        }
        case 9:
            if (fadeIsFinish() && ((bool (*)(void))sptextureIsLoaded)() && (((u32 (*)(void))spsndGetFlag)() & 8)) {
                ((void (*)(void))homebuttonAllowOpen)();
                wp->nandCheckEvtEntry = evtEntryType(lbl_804e5280, 0, 0, 0);
                wp->nandCheckEvtEntryId = wp->nandCheckEvtEntry->id;
                seqWork->stage++;
            }
            break;
        case 10:
            if (!evtCheckID(wp->nandCheckEvtEntryId)) {
                seqSetSeq(SEQ_MAPCHANGE, "aa4_01", NULL);
            }
            break;
    }

    dispEntry(CAM_ID_3D, 4, 0.0f, seq_logoDisp, seqWork);
}

void seq_logoDisp(s32 cameraId, void * param) {
    (void)cameraId;
    static f32 scrollPos;

    SeqWork * seqWork = (SeqWork *)param;
    Mtx34 transMtx;
    Mtx34 scaleMtx;
    Mtx44 projMtx;
    Mtx34 viewMtx;
    Mtx34 texMtx;
    GXTexObj texObj;
    ((void (*)(Mtx34, const Vec3 *, const Vec3 *, const Vec3 *))C_MTXLookAt)(
        viewMtx, &(Vec3){0.0f, 0.0f, 100.0f}, &(Vec3){0.0f, 1.0f, 0.0f}, &(Vec3){0.0f, 0.0f, 0.0f});

    if (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9) {
        C_MTXOrtho(projMtx, 228.0f, -228.0f, -416.0f, 416.0f, 0.0f, 500.0f);
        GXSetProjection(projMtx, GX_ORTHOGRAPHIC);
        PSMTXIdentity(texMtx);
    } else {
        C_MTXOrtho(projMtx, 228.0f, -228.0f, -304.0f, 304.0f, 0.0f, 500.0f);
        GXSetProjection(projMtx, GX_ORTHOGRAPHIC);
        PSMTXTrans(transMtx, 0.5f, 0.5f, 0.0f);
        PSMTXScale(scaleMtx, 1.15f, 1.15f, 1.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(transMtx, scaleMtx, scaleMtx);
        PSMTXTrans(transMtx, -0.5f, -0.5f, 0.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(scaleMtx, transMtx, texMtx);
    }

    if (seqWork->stage < 5) {
        TPLGetGXTexObjFromPalette(wp->healthAndSafetyTPL, &texObj, 0);
        ((void (*)(GXTexObj *, s32))GXLoadTexObj)(&texObj, 0);
        GXSetNumChans(0);
        GXSetNumTexGens(1);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTexCoordGen2)(0, 1, 4, 0x1E, 0, 0x7D);
        ((void (*)(Mtx34, s32, s32))GXLoadTexMtxImm)(texMtx, 0x1E, 1);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0, 0, 0xFF);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevColorOp)(0, 0, 0, 0, 1, 0);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevAlphaOp)(0, 0, 0, 0, 1, 0);
        ((void (*)(s32, s32, s32, s32, s32))GXSetTevColorIn)(0, 0xF, 0xF, 0xF, 8);
        ((void (*)(s32, s32, s32, s32, s32))GXSetTevAlphaIn)(0, 7, 7, 7, 6);
        GXSetBlendMode(0, 4, 5, 0);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(0, 3, 0);
        GXLoadPosMtxImm(viewMtx, 0);
        GXSetCurrentMtx(0);
        GXSetCullMode(0);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        GXBegin(0x80, 0, 4);

        f32 w = (f32)((u16 (*)(GXTexObj *))GXGetTexObjWidth)(&texObj);
        f32 h = (f32)((u16 (*)(GXTexObj *))GXGetTexObjHeight)(&texObj);

        GXPosition3f32(-w / 2.0f, h / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(w / 2.0f, h / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(w / 2.0f, -h / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-w / 2.0f, -h / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
    } else {
        TPLGetGXTexObjFromPalette(wp->holdSidewaysTPL, &texObj, 2);
        ((void (*)(GXTexObj *, s32))GXLoadTexObj)(&texObj, 0);
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
        GXColor bgCol = {0x84, 0xD8, 0xEA, 0xFF};
        GXSetChanMatColor(4, &bgCol);

        f32 texW = (f32)((u16 (*)(GXTexObj *))GXGetTexObjWidth)(&texObj);
        f32 texH = (f32)((u16 (*)(GXTexObj *))GXGetTexObjHeight)(&texObj);
        f32 bgW = (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9) ? 832.0f : 608.0f;
        f32 bgH = 480.0f;

        scrollPos += 0.005f;
        if (scrollPos > 10.0f) {
            scrollPos -= 10.0f;
        }

        GXSetNumTexGens(1);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTexCoordGen2)(0, 1, 4, 0x1E, 0, 0x7D);
        PSMTXTrans(transMtx, scrollPos, -scrollPos, 0.0f);
        PSMTXScale(scaleMtx, bgW / texW, bgH / texH, 1.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(transMtx, scaleMtx, transMtx);
        ((void (*)(Mtx34, s32, s32))GXLoadTexMtxImm)(transMtx, 0x1E, 1);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTexCoordGen2)(0, 1, 4, 0x1E, 0, 0x7D);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0, 0, 4);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevColorOp)(0, 0, 0, 0, 1, 0);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevAlphaOp)(0, 0, 0, 0, 1, 0);
        ((void (*)(s32, s32, s32, s32, s32))GXSetTevColorIn)(0, 0xA, 0xC, 9, 0xF);
        ((void (*)(s32, s32, s32, s32, s32))GXSetTevAlphaIn)(0, 7, 7, 7, 6);
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(0, 3, 0);
        GXLoadPosMtxImm(viewMtx, 0);
        GXSetCurrentMtx(0);
        GXSetCullMode(0);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        GXBegin(0x80, 0, 4);

        GXPosition3f32(-bgW / 2.0f, bgH / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(bgW / 2.0f, bgH / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(bgW / 2.0f, -bgH / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-bgW / 2.0f, -bgH / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);

        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
        GXSetNumTexGens(1);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTexCoordGen2)(0, 1, 4, 0x3C, 0, 0x7D);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevOp(0, 0);
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(0, 3, 0);
        GXSetCullMode(0);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);

        s32 off;
        for (s32 pass = 0; pass < 2; pass++) {
            off = (1 - pass) * 5;
            for (s32 img = 0; img < 2; img++) {
                TPLGetGXTexObjFromPalette(wp->holdSidewaysTPL, &texObj, (u32)img);
                ((void (*)(GXTexObj *, s32))GXLoadTexObj)(&texObj, 0);
                if (pass == 0) {
                    GXColor col = {0, 0, 0, 0x50};
                    GXSetChanMatColor(4, &col);
                } else {
                    GXColor col = {0xFF, 0xFF, 0xFF, 0xFF};
                    GXSetChanMatColor(4, &col);
                }

                if (img == 0) {
                    PSMTXTrans(transMtx, (f32)off, 125.0f - (f32)off, 0.0f);
                } else {
                    f32 h = (f32)((u16 (*)(GXTexObj *))GXGetTexObjHeight)(&texObj);
                    PSMTXTrans(transMtx, (f32)off, h / 2.0f + (-228.0f) - (f32)off, 0.0f);
                }

                ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(viewMtx, transMtx, transMtx);
                GXLoadPosMtxImm(transMtx, 0);
                GXSetCurrentMtx(0);
                GXBegin(0x80, 0, 4);

                f32 w = (f32)((u16 (*)(GXTexObj *))GXGetTexObjWidth)(&texObj);
                f32 h = (f32)((u16 (*)(GXTexObj *))GXGetTexObjHeight)(&texObj);

                GXPosition3f32(-w / 2.0f, h / 2.0f, 0.0f);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(w / 2.0f, h / 2.0f, 0.0f);
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(w / 2.0f, -h / 2.0f, 0.0f);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(-w / 2.0f, -h / 2.0f, 0.0f);
                GXTexCoord2f32(0.0f, 1.0f);
            }
        }

        if (((bool (*)(void))func_801a2ebc)()) {
            static const char * holdSidewaysMsgs[7] = {
                "\x82\x76\x82\x89\x82\x89\x83\x8A\x83\x82\x83\x52\x83\x93\x82\xF0\x81\x77\x82\xE6\x82\xB1\x82\xE0\x82\xBF\x81\x78\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x42",
                "Hold the Wii Remote sideways.",
                "Halte die Wii-Fernbedienung waagrecht.",
                "Tenez la t\xe9l\xe9" "commande Wii \xe0 l'horizontale.",
                "Sujeta el mando de Wii en posici\xf3n horizontal.",
                "Afferra il telecomando Wii alle estremit\xe0.",
                "Hold the Wii Remote sideways.",
            };
            CamEntry * cam2d = camGetPtr(CAM_ID_2D);
            u8 lang = ((u8 (*)(void))SCGetLanguage)();
            if ((u32)gp->language == 1 && lang == 0) {
                lang = 1;
            }
            const char * msg = holdSidewaysMsgs[lang];
            f32 maxW = 400.0f;
            f32 msgW = (f32)FontGetMessageWidth(msg);

            PSMTXCopy(camGetCurPtr()->viewMtx, viewMtx);
            PSMTXCopy(cam2d->viewMtx, camGetCurPtr()->viewMtx);
            GXSetProjection(cam2d->projMtx, cam2d->projectionType);

            if (msgW > maxW) {
                PSMTXTrans(transMtx, -maxW / 2.0f, 143.0f, 0.0f);
                PSMTXScale(scaleMtx, maxW / msgW, 1.0f, 1.0f);
                ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(transMtx, scaleMtx, transMtx);
            } else {
                PSMTXTrans(transMtx, -msgW / 2.0f, 143.0f, 0.0f);
            }

            FontDrawStart();
            FontDrawMessageMtx(transMtx, msg);
            PSMTXCopy(viewMtx, camGetCurPtr()->viewMtx);
        }
    }
}

}
