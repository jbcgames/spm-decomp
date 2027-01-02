#include <common.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/filemgr.h>
#include <spm/fontmgr.h>
#include <spm/gxsub.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/msgdrv.h>
#include <spm/npcdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/windowdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/os/OSTime.h>
#include <wii/tpl.h>
#include <msl/string.h>

#pragma warn_unusedarg off
#pragma warn_implicitconv off

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Rel11Work {
    s32 poseId;
    FileEntry *tplFile;
    s32 state;
    EvtEntry *evt;
    s32 evtId;
    s32 brightness;
    f32 xPos;
} Rel11Work;

extern const char lbl_80cc6400[];
extern const f32 lbl_80cc64f8[];
extern GXColor lbl_80cc59fc;
extern GXColor lbl_80cc5a00;
extern GXColor lbl_80cc5a04;
extern GXColor lbl_80cc5a08;
extern GXColor lbl_80cc5a0c;
extern GXColor lbl_80cc5a10;
extern GXColor lbl_80cc5a14;
extern GXColor lbl_80cc5a18;
extern GXColor lbl_80cc5a1c;
extern GXColor lbl_80cc5a20;
extern GXColor lbl_80cc5a24;
extern GXColor lbl_80cc61b4;
extern const u32 lbl_80cc5a30[];
extern Vec3 lbl_80cc5a58;
extern Vec3 lbl_80cc5a64;
extern Vec3 lbl_80cc5a70;
extern Vec3 lbl_80cc5a7c;
extern Vec3 lbl_80cc5a88;
extern Vec3 lbl_80cc5a94;
extern Vec3 lbl_80cc5aa0;
extern Rel11Work *lbl_80f64f58;
extern f32 lbl_80f64f5c;
extern s32 lbl_80d87e88[];

extern void *func_8009738c(s32, f32, f32, f32, f32);
extern void func_800974f0(void *, s32, const char *);
extern void *func_80098418(s32, f32, f32, f32);
extern void *func_80094e44(s32, f32, f32, f32);
extern void func_800952e4(void *);
extern void func_80095244(void *, f32, f32, f32);
extern void *func_800987a4(s32, f32, f32, f32, f32);
extern void func_80098b8c(void *, s32);
extern void animPoseSetDispCallBack2(s32, void *, void *);

#define F_0      lbl_80cc64f8[0]
#define F_1      lbl_80cc64f8[1]
#define F_M100   lbl_80cc64f8[2]
#define F_1000   lbl_80cc64f8[3]
#define F_60     lbl_80cc64f8[4]
#define F_110    lbl_80cc64f8[5]
#define F_10     lbl_80cc64f8[6]
#define F_85     lbl_80cc64f8[7]
#define F_0005   lbl_80cc64f8[8]
#define F_05     lbl_80cc64f8[9]
#define F_95     lbl_80cc64f8[10]
#define F_M140   lbl_80cc64f8[11]
#define F_M130   lbl_80cc64f8[12]
#define F_120    lbl_80cc64f8[13]
#define F_210    lbl_80cc64f8[14]
#define F_09     lbl_80cc64f8[15]
#define F_M197   lbl_80cc64f8[16]
#define F_M55    lbl_80cc64f8[17]
#define F_M500   lbl_80cc64f8[18]
#define F_M400   lbl_80cc64f8[19]
#define F_800    lbl_80cc64f8[20]
#define F_M240   lbl_80cc64f8[21]
#define F_480    lbl_80cc64f8[22]
#define F_15     lbl_80cc64f8[23]
#define F_M250   lbl_80cc64f8[24]
#define F_180    lbl_80cc64f8[25]
#define F_250    lbl_80cc64f8[26]
#define F_264    lbl_80cc64f8[27]

#define CALL_PSMTXTrans(m, x, y, z) ((void (*)(Mtx34, f32, f32, f32))PSMTXTrans)(m, x, y, z)
#define CALL_PSMTXScale(m, x, y, z) ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(m, x, y, z)
#define CALL_PSMTXConcat(a, b, c) ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(a, b, c)
#define CALL_C_MTXLookAt(m, a, b, c) ((void (*)(Mtx34, Vec3 *, Vec3 *, Vec3 *))C_MTXLookAt)(m, a, b, c)
#define CALL_C_MTXLightOrtho(m, t, b, l, r, ss, st, ts, tt) \
    ((void (*)(Mtx34, f32, f32, f32, f32, f32, f32, f32, f32))C_MTXLightOrtho)(m, t, b, l, r, ss, st, ts, tt)
#define CALL_GXSetTevColorIn(s, a, b, c, d) ((void (*)(u32, u32, u32, u32, u32))GXSetTevColorIn)(s, a, b, c, d)
#define CALL_GXSetTevAlphaIn(s, a, b, c, d) ((void (*)(u32, u32, u32, u32, u32))GXSetTevAlphaIn)(s, a, b, c, d)
#define CALL_GXSetTevColorOp(s, a, b, c, d, e) ((void (*)(u32, u32, u32, u32, u32, u32))GXSetTevColorOp)(s, a, b, c, d, e)
#define CALL_GXSetTevAlphaOp(s, a, b, c, d, e) ((void (*)(u32, u32, u32, u32, u32, u32))GXSetTevAlphaOp)(s, a, b, c, d, e)
#define CALL_GXSetTevColor(id, col) ((void (*)(u32, GXColor *))GXSetTevColor)(id, col)
#define CALL_GXLoadTexObj(obj, id) ((void (*)(GXTexObj *, u32))GXLoadTexObj)(obj, id)
#define CALL_GXSetTexCoordGen2(a, b, c, d, e, f) ((void (*)(u32, u32, u32, u32, u32, u32))GXSetTexCoordGen2)(a, b, c, d, e, f)
#define CALL_GXGetTexObjHeight(obj) ((u16 (*)(GXTexObj *))GXGetTexObjHeight)(obj)
#define CALL_GXGetTexObjWidth(obj) ((u16 (*)(GXTexObj *))GXGetTexObjWidth)(obj)
#define CALL_GXLoadTexMtxImm(m, id, type) ((void (*)(Mtx34, u32, u32))GXLoadTexMtxImm)(m, id, type)
#define CALL_GXSetTevOrder(a, b, c, d) ((void (*)(u32, u32, u32, u32))GXSetTevOrder)(a, b, c, d)
#define CALL_GXSetTevSwapMode(a, b, c) ((void (*)(u32, u32, u32))GXSetTevSwapMode)(a, b, c)
#define CALL_gxsubDrawTextureMtx_val(id, m, col) ((void (*)(u32, Mtx34, GXColor))gxsubDrawTextureMtx)(id, m, col)
#define CALL_FontDrawColor_val(col) ((void (*)(GXColor))FontDrawColor)(col)
#define CALL_GXSetTevDirect(s) ((void (*)(u32))GXSetTevDirect)(s)
#define CALL_spsndSFX_getIdPlayingName(n) ((u32 (*)(const char *))spsndSFX_getIdPlayingName)(n)
#define CALL_spsndBGMOn_f_d_alt(p, n, t) ((void (*)(s32, const char *, s32))spsndBGMOn_f_d_alt)(p, n, t)

#define GXPos3f(x, y, z) do { \
    *(volatile f32 *)0xCC008000 = (x); \
    *(volatile f32 *)0xCC008000 = (y); \
    *(volatile f32 *)0xCC008000 = (z); \
} while (0)

#define GXCol4u8(r, g, b, a) do { \
    *(volatile u8 *)0xCC008000 = (r); \
    *(volatile u8 *)0xCC008000 = (g); \
    *(volatile u8 *)0xCC008000 = (b); \
    *(volatile u8 *)0xCC008000 = (a); \
} while (0)

#define GXTex2f(s, t) do { \
    *(volatile f32 *)0xCC008000 = (s); \
    *(volatile f32 *)0xCC008000 = (t); \
} while (0)

s32 func_80c574f8(EvtEntry *entry, bool firstRun);
s32 func_80c57554(EvtEntry *entry, bool firstRun);
s32 func_80c575ac(EvtEntry *entry, bool firstRun);
void func_80c57824(s32 camId, void *param);
void func_80c578e8(s32 camId, void *param);
void func_80c57980(s32 camId, void *param);
void func_80c582dc(void *param);
void func_80c585bc(void);
s32 func_80c5860c(EvtEntry *entry, bool firstRun);
s32 func_80c58a58(EvtEntry *entry, bool firstRun);
s32 func_80c58c28(EvtEntry *entry, bool firstRun);
s32 func_80c58c60(EvtEntry *entry, bool firstRun);
s32 func_80c58d04(EvtEntry *entry, bool firstRun);
s32 func_80c58f10(EvtEntry *entry, bool firstRun);
s32 func_80c58fa8(EvtEntry *entry, bool firstRun);
void func_80c59020(s32 camId, void *param);
s32 func_80c59268(EvtEntry *entry, bool firstRun);

s32 func_80c574f8(EvtEntry *entry, bool firstRun) {
    void *eff = func_8009738c(1, F_0, F_0, F_0, F_1);
    func_800974f0(eff, *(s32 *)((u8 *)entry + 0x158), lbl_80cc6400);
    return EVT_RET_CONTINUE;
}

s32 func_80c57554(EvtEntry *entry, bool firstRun) {
    u8 *npc = (u8 *)npcNameToPtr(lbl_80cc6400 + 0x04);
    void *eff = func_80098418(0, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8));
    effSetName((EffEntry *)eff, lbl_80cc6400 + 0x0a);
    return EVT_RET_CONTINUE;
}

s32 func_80c575ac(EvtEntry *entry, bool firstRun) {
    u8 *guide = (u8 *)npcNameToPtr(lbl_80cc6400 + 0x04);
    u8 *mario = (u8 *)marioGetPtr();
    u8 *mari = (u8 *)npcNameToPtr(lbl_80cc6400 + 0x14);
    f32 tx, ty, tz;
    s32 ms;

    if (*(s8 *)(mario + 0x38) == 0) {
        tx = *(f32 *)(mario + 0x5c);
        ty = *(f32 *)(guide + 0x2a4);
        tz = *(f32 *)(mario + 0x64);
    } else {
        tx = *(f32 *)(mari + 0x2a0);
        ty = *(f32 *)(guide + 0x2a4);
        tz = *(f32 *)(mari + 0x2a8);
    }

    if (firstRun) {
        void *eff = func_80094e44(0xb, *(f32 *)(guide + 0x2a0), *(f32 *)(guide + 0x2a4), *(f32 *)(guide + 0x2a8));
        *(void **)((u8 *)entry + 0x74) = eff;
        func_800952e4(eff);
        effSetName((EffEntry *)eff, lbl_80cc6400 + 0x19);
        spsndSFXOn_3D(lbl_80cc6400 + 0x1f, (Vec3 *)(guide + 0x2a0));
        *(s64 *)((u8 *)entry + 0x190) = *(s64 *)entry;
        *(f32 *)((u8 *)entry + 0x78) = F_M100;
        *(f32 *)((u8 *)entry + 0x7c) = (ty - *(f32 *)(guide + 0x2a4)) - F_M100;
        *(s32 *)((u8 *)entry + 0x80) = 60;
    }

    if (*(s32 *)((u8 *)entry + 0x80) > 0) {
        *(s32 *)((u8 *)entry + 0x80) -= 1;
        return 0;
    } else if (*(s32 *)((u8 *)entry + 0x80) == 0) {
        *(s64 *)((u8 *)entry + 0x190) = *(s64 *)entry;
        *(s32 *)((u8 *)entry + 0x80) -= 1;
    }

    {
        void *eff = *(void **)((u8 *)entry + 0x74);
        ms = OSTicksToMilliseconds(*(u32 *)((u8 *)entry + 0x4) - *(u32 *)((u8 *)entry + 0x194));
        if (ms < 1000) {
            f32 t = (f32)ms / F_1000;
            f32 px, py, pz;
            px = *(f32 *)(guide + 0x2a0) * (F_1 - t) + tx * t;
            pz = *(f32 *)(guide + 0x2a8) * (F_1 - t) + tz * t;
            py = (*(f32 *)((u8 *)entry + 0x78) * t + *(f32 *)((u8 *)entry + 0x7c)) * t + *(f32 *)(guide + 0x2a4);
            func_80095244(eff, px, py, pz);
            {
                Vec3 sfxPos;
                sfxPos.x = px;
                sfxPos.y = py;
                sfxPos.z = pz;
                spsndSetSfxPlayerPos(CALL_spsndSFX_getIdPlayingName(lbl_80cc6400 + 0x1f), &sfxPos);
            }
            return 0;
        }

        func_80095244(eff, tx, ty, tz);
        {
            Vec3 pos;
            pos.x = tx;
            pos.y = ty;
            pos.z = tz;
            spsndSetSfxPlayerPos(CALL_spsndSFX_getIdPlayingName(lbl_80cc6400 + 0x1f), &pos);
        }
        return EVT_RET_CONTINUE;
    }
}

void func_80c57824(s32 camId, void *param) {
    Mtx34 mtx;
    if (lbl_80f64f58->poseId != -1) {
        CALL_PSMTXTrans(mtx, F_0, F_60, F_110);
        animPoseMain(lbl_80f64f58->poseId);
        animPoseDrawMtx(lbl_80f64f58->poseId, mtx, 1, F_0, F_10);
        animPoseDrawMtx(lbl_80f64f58->poseId, mtx, 2, F_0, F_10);
        animPoseDrawMtx(lbl_80f64f58->poseId, mtx, 3, F_0, F_10);
    }
}

void func_80c578e8(s32 camId, void *param) {
    Mtx34 mtx;
    if (lbl_80f64f58->tplFile != NULL) {
        gxsubInit_Tpl((TPLHeader *)lbl_80f64f58->tplFile->sp->data);
        CALL_PSMTXTrans(mtx, lbl_80f64f58->xPos, F_85, F_0);
        {
            GXColor col = lbl_80cc59fc;
            gxsubDrawTextureMtx(4, mtx, &col);
        }
    }
}

void func_80c57980(s32 camId, void *param) {
    Mtx34 mtx;
    Mtx34 scaleMtx;
    GXTexObj texObj;
    CamEntry *cam;
    f32 fbH, fbW;
    const char *msg;
    s32 i;

    if (lbl_80f64f58->tplFile == NULL) {
        return;
    }

    cam = camGetPtr(0xb);
    fbH = (f32)gp->framebufferHeight;
    fbW = fbH * cam->aspect;
    GXSetProjection(cam->projMtx, cam->projectionType);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(0, 3, 0);
    GXSetCullMode(0);
    ((void (*)(u8, f32, f32, f32, f32, GXColor))GXSetFog)(0, F_0, F_0, F_0, F_0, lbl_80cc5a0c);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetNumTevStages(2);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevOrder(1, 0, 0, 0xff);
    CALL_GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    CALL_GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    CALL_GXSetTevColorIn(1, 0, 8, 3, 0xf);
    CALL_GXSetTevAlphaIn(1, 7, 7, 7, 0);
    GXSetTevSwapMode(1, 0, 0);
    ((void (*)(u32, GXColor))GXSetTevColor)(1, lbl_80cc5a10);
    TPLGetGXTexObjFromPalette((TPLHeader *)lbl_80f64f58->tplFile->sp->data, &texObj, 0);
    CALL_GXLoadTexObj(&texObj, 0);

    lbl_80f64f5c += F_0005;
    if (lbl_80f64f5c > F_10) {
        lbl_80f64f5c -= F_10;
    }

    GXSetNumTexGens(1);
    CALL_GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
    CALL_PSMTXTrans(mtx, lbl_80f64f5c, -lbl_80f64f5c, F_0);
    {
        f32 sy = __fabsf(fbH) / (f32)CALL_GXGetTexObjHeight(&texObj);
        f32 sx = __fabsf(fbW) / (f32)CALL_GXGetTexObjWidth(&texObj);
        CALL_PSMTXScale(scaleMtx, sx, sy, F_1);
    }
    CALL_PSMTXConcat(mtx, scaleMtx, mtx);
    CALL_GXLoadTexMtxImm(mtx, 0x1e, 1);
    GXLoadPosMtxImm(cam->viewMtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xb, 1);
    GXSetVtxDesc(0xd, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xb, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);
    {
        GXColor colTop = lbl_80cc5a00;
        GXColor colBot = lbl_80cc5a04;
        GXBegin(0x80, 0, 4);
        GXPos3f(-fbW * F_05, -fbH * F_05, *(const volatile f32 *)&F_0);
        GXCol4u8(colBot.r, colBot.g, colBot.b, colBot.a);
        GXTex2f(*(const volatile f32 *)&F_0, *(const volatile f32 *)&F_1);
        GXPos3f(fbW * F_05, -fbH * F_05, *(const volatile f32 *)&F_0);
        GXCol4u8(colBot.r, colBot.g, colBot.b, colBot.a);
        GXTex2f(*(const volatile f32 *)&F_1, *(const volatile f32 *)&F_1);
        GXPos3f(fbW * F_05, fbH * F_05, *(const volatile f32 *)&F_0);
        GXCol4u8(colTop.r, colTop.g, colTop.b, colTop.a);
        GXTex2f(*(const volatile f32 *)&F_1, *(const volatile f32 *)&F_0);
        GXPos3f(-fbW * F_05, fbH * F_05, *(const volatile f32 *)&F_0);
        GXCol4u8(colTop.r, colTop.g, colTop.b, colTop.a);
        GXTex2f(*(const volatile f32 *)&F_0, *(const volatile f32 *)&F_0);
    }

    gxsubInit_Tpl((TPLHeader *)lbl_80f64f58->tplFile->sp->data);
    CALL_PSMTXTrans(mtx, F_0, F_95, F_0);
    {
        u8 b = lbl_80f64f58->brightness;
        ((void (*)(u32, Mtx34, GXColor))gxsubDrawTextureMtx)(1, mtx, (GXColor){ b, b, b, lbl_80cc5a08.a });
    }
    CALL_PSMTXTrans(mtx, F_0, F_95, F_0);
    CALL_gxsubDrawTextureMtx_val(2, mtx, lbl_80cc5a14);
    gxsubInit_Tpl((TPLHeader *)lbl_80f64f58->tplFile->sp->data);
    CALL_PSMTXTrans(mtx, F_10, F_M140, F_0);
    CALL_gxsubDrawTextureMtx_val(3, mtx, lbl_80cc5a18);
    CALL_PSMTXTrans(mtx, F_0, F_M130, F_0);
    CALL_gxsubDrawTextureMtx_val(3, mtx, lbl_80cc5a1c);

    msg = msgSearch(lbl_80cc6400 + 0x32);
    { f32 msgW = (f32)FontGetMessageWidth(msg);
    {
        f32 maxW = F_120;
        if (msgW > maxW) {
            CALL_PSMTXTrans(mtx, -maxW * F_05, F_210, F_0);
            CALL_PSMTXScale(scaleMtx, maxW / msgW, F_09, F_09);
            CALL_PSMTXConcat(mtx, scaleMtx, mtx);
        } else {
            CALL_PSMTXTrans(mtx, -msgW * F_05, F_210, F_0);
            CALL_PSMTXScale(scaleMtx, F_1, F_09, F_09);
            CALL_PSMTXConcat(mtx, scaleMtx, mtx);
        }
    }
    }
    FontDrawStart();
    CALL_FontDrawColor_val(lbl_80cc5a20);
    FontDrawMessageMtx(mtx, msg);

    for (i = 0; i < 7; i++) {
        WindowEntry *win = windowGetPointer(i);
        if (win->flags != 0 && *(u16 *)win != 0 && win->type == 0xe) {
            const char *speaker = (const char *)((u8 *)win->speakerSp->data + 0xF204);
            if (speaker != NULL) {
                if (strcmp(speaker, lbl_80cc6400 + 0x3f) == 0) {
                    msg = msgSearch(lbl_80cc6400 + 0x46);
                } else if (strcmp(speaker, lbl_80cc6400 + 0x5c) != 0) {
                    msg = NULL;
                } else {
                    msg = msgSearch(lbl_80cc6400 + 0x50);
                }
                if (msg != NULL) {
                    f32 w = (f32)FontGetMessageWidth(msg);
                    if (w > F_120) {
                        CALL_PSMTXTrans(mtx, F_M197 - F_120 * F_05, F_M55, F_0);
                        CALL_PSMTXScale(scaleMtx, F_120 / w, F_1, F_1);
                        CALL_PSMTXConcat(mtx, scaleMtx, mtx);
                    } else {
                        CALL_PSMTXTrans(mtx, F_M197 - w * F_05, F_M55, F_0);
                    }
                    FontDrawStart();
                    CALL_FontDrawColor_val(lbl_80cc5a24);
                    FontDrawMessageMtx(mtx, msg);
                }
            }
        }
    }

    {
        CamEntry *cam2 = camGetPtr(camId);
        GXSetProjection(cam2->projMtx, cam2->projectionType);
    }
}

void func_80c582dc(void *param) {
    u32 *cb = (u32 *)param;
    u32 tevStage = cb[4];
    u32 texMap = cb[5];
    u32 texCoord = cb[6];
    u32 unk1c = cb[7];
    Mtx34 lightMtx;
    Mtx34 concatMtx;
    Mtx34 lookAtMtx;
    GXTexObj texObj;

    if (lbl_80f64f58->tplFile == NULL) {
        return;
    }

    {
        CamEntry *cam = camGetPtr(0xb);
        f32 fbH = (f32)gp->framebufferHeight;
        f32 fbW = fbH * cam->aspect;
        f32 texW, texH;
        u32 texMtx;

        TPLGetGXTexObjFromPalette((TPLHeader *)lbl_80f64f58->tplFile->sp->data, &texObj, 1);
        CALL_GXLoadTexObj(&texObj, texMap);
        Vec3 camPos = lbl_80cc5a58;
        Vec3 camUp = lbl_80cc5a64;
        Vec3 target = lbl_80cc5a70;
        texW = (f32)CALL_GXGetTexObjWidth(&texObj);
        texH = (f32)CALL_GXGetTexObjHeight(&texObj);
        CALL_C_MTXLookAt(lookAtMtx, &camPos, &camUp, &target);
        CALL_C_MTXLightOrtho(lightMtx, -fbH * F_05, fbH * F_05, -fbW * F_05, fbW * F_05,
                             (fbW * F_05) / texW, (fbH * F_05) / texH, F_05, F_05);
        CALL_PSMTXConcat(lightMtx, lookAtMtx, concatMtx);
        CALL_PSMTXConcat(concatMtx, *(Mtx34 *)cb[2], concatMtx);
        texMtx = lbl_80cc5a30[texMap];
        CALL_GXSetTexCoordGen2(texCoord, 0, 0, texMtx, 0, 0x7d);
        CALL_GXLoadTexMtxImm(concatMtx, texMtx, 0);
        CALL_GXSetTevOrder(tevStage, texCoord, texMap, 0xff);
        CALL_GXSetTevColorOp(tevStage, 0, 0, 0, 1, 0);
        CALL_GXSetTevAlphaOp(tevStage, 0, 0, 0, 1, 0);
        CALL_GXSetTevColorIn(tevStage, 0xf, 0xf, 0xf, 0);
        CALL_GXSetTevAlphaIn(tevStage, 7, 0, 4, 7);
        CALL_GXSetTevSwapMode(tevStage, 0, 0);
        CALL_GXSetTevDirect(tevStage);
        cb[4] = ++tevStage;
        cb[6] = ++texCoord;
        cb[7] = unk1c;
        cb[5] = ++texMap;
    }
}

void func_80c585bc(void) {
    if (lbl_80f64f58 != NULL && lbl_80f64f58->tplFile != NULL) {
        fileFree(lbl_80f64f58->tplFile);
        lbl_80f64f58->tplFile = NULL;
    }
}

s32 func_80c5860c(EvtEntry *entry, bool firstRun) {
    if (firstRun) {
        lbl_80f64f58 = (Rel11Work *)__memAlloc(1, sizeof(Rel11Work));
        lbl_80f64f58->state = 0;
        lbl_80f64f58->poseId = -1;
        lbl_80f64f58->tplFile = NULL;
        lbl_80f64f58->brightness = 0xff;
        lbl_80f64f58->xPos = F_M500;
    }

    switch (lbl_80f64f58->state) {
        case 0:
            if (animGroupBaseAsync(lbl_80cc6400 + 0x65, 0, NULL)) {
                spsndBGMOff_f_d_alt(1, 500);
                spsndSFXOn(lbl_80cc6400 + 0x78);
                lbl_80f64f58->poseId = animPoseEntry(lbl_80cc6400 + 0x65, 0);
                animPoseSetAnim(lbl_80f64f58->poseId, lbl_80cc6400 + 0x95, 1);
                lbl_80f64f58->state++;
            }
            break;
        case 1:
            if (fileAsyncf(4, NULL, lbl_80cc6400 + 0x99, getSpmarioDVDRoot()) != NULL) {
                if (animPoseGetLoopTimes(lbl_80f64f58->poseId) < F_1) {
                    break;
                }
                {
                    u8 *npc;
                    lbl_80f64f58->tplFile = fileAllocf(4, lbl_80cc6400 + 0x99, getSpmarioDVDRoot());
                    *(void (**)(void))((u8 *)mapGetWork() + 0x1a0) = func_80c585bc;

                    npc = (u8 *)npcNameToPtr(lbl_80cc6400 + 0x5c);
                    animPoseSetDispCallBack2(*(s32 *)(npc + 0x44), (void *)func_80c582dc, NULL);
                    {
                        Vec3 v = lbl_80cc5a7c;
                        *(Vec3 *)(npc + 0x2a0) = v;
                    }
                    {
                        Vec3 v = lbl_80cc5a88;
                        *(Vec3 *)(npc + 0xe4) = v;
                    }

                    npc = (u8 *)npcNameToPtr(lbl_80cc6400 + 0x3f);
                    animPoseSetDispCallBack2(*(s32 *)(npc + 0x44), (void *)func_80c582dc, NULL);
                    {
                        Vec3 v = lbl_80cc5a94;
                        *(Vec3 *)(npc + 0x2a0) = v;
                    }
                    {
                        Vec3 v = lbl_80cc5aa0;
                        *(Vec3 *)(npc + 0xe4) = v;
                    }

                    CALL_spsndBGMOn_f_d_alt(1, lbl_80cc6400 + 0xa9, 1000);
                    spsndSFXOn(lbl_80cc6400 + 0xbb);
                    animPoseSetAnim(lbl_80f64f58->poseId, lbl_80cc6400 + 0xd7, 1);
                    lbl_80f64f58->state++;
                }
            }
            break;
        case 2:
            if (animPoseGetLoopTimes(lbl_80f64f58->poseId) < F_1) {
                break;
            }
            animPoseRelease(lbl_80f64f58->poseId);
            lbl_80f64f58->poseId = -1;
            lbl_80f64f58->state++;
            break;
        case 3:
            lbl_80f64f58->evt = evtEntry(lbl_80d87e88, 0, 0);
            lbl_80f64f58->evtId = *(s32 *)((u8 *)lbl_80f64f58->evt + 0x158);
            lbl_80f64f58->state++;
            break;
        case 4:
            if (!evtCheckID(lbl_80f64f58->evtId)) {
                ((void (*)(void *))func_801aaca4)(npcNameToPtr(lbl_80cc6400 + 0x5c));
                ((void (*)(void *))func_801aaca4)(npcNameToPtr(lbl_80cc6400 + 0x3f));
                fileFree(lbl_80f64f58->tplFile);
                lbl_80f64f58->tplFile = NULL;
                __memFree(1, lbl_80f64f58);
                lbl_80f64f58 = NULL;
                return EVT_RET_CONTINUE;
            }
            break;
    }

    dispEntry(0xb, 4, F_0, func_80c57824, NULL);
    dispEntry(0xb, 4, F_1000, func_80c57980, NULL);
    dispEntry(0xb, 0xe, F_0, func_80c578e8, NULL);
    return 0;
}

s32 func_80c58a58(EvtEntry *entry, bool firstRun) {
    EvtVar *args = entry->pCurData;
    s32 target = evtGetValue(entry, args[0]);
    s32 dir = evtGetValue(entry, args[1]);
    u8 *npc;

    if (dir != 0) {
        lbl_80f64f58->brightness += 16;
        if ((u32)target <= 1U) {
            s32 c = lbl_80f64f58->brightness > 0xff ? 0xff : lbl_80f64f58->brightness;
            npc = (u8 *)npcNameToPtr(lbl_80cc6400 + 0x5c);
            npc[0xfc] = c;
            npc[0xfd] = c;
            npc[0xfe] = c;
        }
        if (target == 0 || target == 2) {
            s32 c = lbl_80f64f58->brightness > 0xff ? 0xff : lbl_80f64f58->brightness;
            npc = (u8 *)npcNameToPtr(lbl_80cc6400 + 0x3f);
            npc[0xfc] = c;
            npc[0xfd] = c;
            npc[0xfe] = c;
        }
        if (lbl_80f64f58->brightness > 0xff) {
            lbl_80f64f58->brightness = 0xff;
            return EVT_RET_CONTINUE;
        }
    } else {
        lbl_80f64f58->brightness -= 16;
        if ((u32)target <= 1U) {
            s32 c = lbl_80f64f58->brightness < 100 ? 100 : lbl_80f64f58->brightness;
            npc = (u8 *)npcNameToPtr(lbl_80cc6400 + 0x5c);
            npc[0xfc] = c;
            npc[0xfd] = c;
            npc[0xfe] = c;
        }
        if (target == 0 || target == 2) {
            s32 c = lbl_80f64f58->brightness < 100 ? 100 : lbl_80f64f58->brightness;
            npc = (u8 *)npcNameToPtr(lbl_80cc6400 + 0x3f);
            npc[0xfc] = c;
            npc[0xfd] = c;
            npc[0xfe] = c;
        }
        if (lbl_80f64f58->brightness < 100) {
            lbl_80f64f58->brightness = 100;
            return EVT_RET_CONTINUE;
        }
    }
    return 0;
}

s32 func_80c58c28(EvtEntry *entry, bool firstRun) {
    lbl_80f64f58->xPos = evtGetFloat(entry, entry->pCurData[0]);
    return EVT_RET_CONTINUE;
}

s32 func_80c58c60(EvtEntry *entry, bool firstRun) {
    f32 x = F_M400 + frand(F_800);
    f32 y = F_M240 + frand(F_480);
    f32 scale = F_05 + frand(F_15);
    void *eff = func_800987a4(0, x, y, F_0, scale);
    func_80098b8c(eff, 0xb);
    return EVT_RET_CONTINUE;
}

s32 func_80c58d04(EvtEntry *entry, bool firstRun) {
    EvtVar *args = entry->pCurData;
    s32 side = evtGetValue(entry, args[0]);
    const char *msgName = (const char *)evtGetValue(entry, args[1]);
    s32 prevId = evtGetValue(entry, args[2]);
    WindowEntry *win;

    *(s32 *)((u8 *)entry + 0x174) = ((s32 (*)(const char *, MsgSpeakerFunc *, s16))msgWindow_Entry)(msgSearch(msgName), NULL, (s16)(prevId + 1));
    win = windowGetPointer(*(s32 *)((u8 *)entry + 0x174));
    *(const char **)win->speakerSp->data = msgName;
    *(u32 *)((u8 *)win->speakerSp->data + 4) |= 0x1000;
    win->scale.x = (f32)((u16)FontGetMessageWidth(msgSearch(msgName)) + 60);

    if (side == 0) {
        if (prevId == -1) {
            win->pos.x = F_M250;
            win->pos.y = F_180;
        } else {
            win->pos.x = (windowGetPointer(prevId)->pos.x + windowGetPointer(prevId)->scale.x) - F_10;
            win->pos.y = windowGetPointer(prevId)->pos.y - F_10;
        }
    } else {
        if (prevId == -1) {
            win->pos.x = F_250 - win->scale.x;
            win->pos.y = F_180;
        } else {
            win->pos.x = F_10 + (windowGetPointer(prevId)->pos.x - win->scale.x);
            win->pos.y = windowGetPointer(prevId)->pos.y - F_10;
        }
    }

    if (win->pos.x + win->scale.x > F_264) {
        win->pos.x = F_264 - win->scale.x;
    }

    evtSetValue(entry, args[3], *(s32 *)((u8 *)entry + 0x174));
    return EVT_RET_CONTINUE;
}

s32 func_80c58f10(EvtEntry *entry, bool firstRun) {
    EvtVar *args = entry->pCurData;
    s32 winId = evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    u8 *data = (u8 *)windowGetPointer(winId)->speakerSp->data;

    if (*(s8 *)(data + 0xF243) != val) {
        spsndSFXOn(lbl_80cc6400 + 0xdb);
        *(s8 *)(data + 0xF243) = val;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c58fa8(EvtEntry *entry, bool firstRun) {
    s32 winId = evtGetValue(entry, entry->pCurData[0]);
    WindowEntry *win = windowGetPointer(winId);
    if (firstRun) {
        *(u16 *)win = 7;
    }
    if (windowCheckID(winId)) {
        return 0;
    }
    windowDeleteID(winId);
    return EVT_RET_CONTINUE;
}

void func_80c59020(s32 camId, void *param) {
    s32 barH = (s32)param;
    CamEntry *cam = camGetPtr(camId);
    GXSetZMode(0, 3, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    {
        GXColor col = lbl_80cc61b4;
        GXSetChanMatColor(4, &col);
    }
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    GXSetTevSwapMode(0, 0, 0);
    GXLoadPosMtxImm(cam->viewMtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(2);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXBegin(0x80, 0, 8);
    {
        f32 halfH = (f32)gp->framebufferHeight * F_05;
        f32 halfW = halfH * cam->aspect;
        GXPos3f(-halfW, halfH, *(const volatile f32 *)&F_0);
        GXPos3f(halfW, halfH, *(const volatile f32 *)&F_0);
        GXPos3f(halfW, halfH - (f32)barH, *(const volatile f32 *)&F_0);
        GXPos3f(-halfW, halfH - (f32)barH, *(const volatile f32 *)&F_0);
        GXPos3f(-halfW, -halfH + (f32)barH, *(const volatile f32 *)&F_0);
        GXPos3f(halfW, -halfH + (f32)barH, *(const volatile f32 *)&F_0);
        GXPos3f(halfW, -halfH, *(const volatile f32 *)&F_0);
        GXPos3f(-halfW, -halfH, *(const volatile f32 *)&F_0);
    }
}

s32 func_80c59268(EvtEntry *entry, bool firstRun) {
    s32 barH = evtGetValue(entry, entry->pCurData[0]);
    dispEntry(0xb, 4, F_1000, func_80c59020, (void *)barH);
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
