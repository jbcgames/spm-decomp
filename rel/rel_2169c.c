#define camGetPtr _unused_camGetPtr
#define camGetCurPtr _unused_camGetCurPtr
#define camCheck3d _unused_camCheck3d
#define marioGetPtr _unused_marioGetPtr
#define npcNameToPtr_NoAssert _unused_npcNameToPtr_NoAssert
#define animPoseDrawMtx _unused_animPoseDrawMtx
#define GXSetZMode _unused_GXSetZMode
#define GXSetTexCopySrc _unused_GXSetTexCopySrc
#define GXSetTexCopyDst _unused_GXSetTexCopyDst
#define GXCopyTex _unused_GXCopyTex
#define GXPixModeSync _unused_GXPixModeSync
#define GXGetTexBufferSize _unused_GXGetTexBufferSize
#define DCFlushRange _unused_DCFlushRange
#define GXInitTexObj _unused_GXInitTexObj
#define GXLoadTexObj _unused_GXLoadTexObj
#define C_MTXLightOrtho _unused_C_MTXLightOrtho
#define PSMTXConcat _unused_PSMTXConcat
#define GXSetTexCoordGen2 _unused_GXSetTexCoordGen2
#define GXLoadTexMtxImm _unused_GXLoadTexMtxImm
#define GXSetTevColorOp _unused_GXSetTevColorOp
#define GXSetTevOrder _unused_GXSetTevOrder
#define GXSetTevAlphaOp _unused_GXSetTevAlphaOp
#define GXSetTevColorIn _unused_GXSetTevColorIn
#define GXSetTevAlphaIn _unused_GXSetTevAlphaIn
#define GXSetTevSwapMode _unused_GXSetTevSwapMode
#define GXSetTevColor _unused_GXSetTevColor
#define __memAlloc _unused___memAlloc
#define mapGetMapObj _unused_mapGetMapObj
#define mapGrpFlagOff _unused_mapGrpFlagOff
#define dispEntry _unused_dispEntry

#include <common.h>
#include <spm/evtmgr.h>

#undef camGetPtr
#undef camGetCurPtr
#undef camCheck3d
#undef marioGetPtr
#undef npcNameToPtr_NoAssert
#undef animPoseDrawMtx
#undef GXSetZMode
#undef GXSetTexCopySrc
#undef GXSetTexCopyDst
#undef GXCopyTex
#undef GXPixModeSync
#undef GXGetTexBufferSize
#undef DCFlushRange
#undef GXInitTexObj
#undef GXLoadTexObj
#undef C_MTXLightOrtho
#undef PSMTXConcat
#undef GXSetTexCoordGen2
#undef GXLoadTexMtxImm
#undef GXSetTevColorOp
#undef GXSetTevOrder
#undef GXSetTevAlphaOp
#undef GXSetTevColorIn
#undef GXSetTevAlphaIn
#undef GXSetTevSwapMode
#undef GXSetTevColor
#undef __memAlloc
#undef mapGetMapObj
#undef mapGrpFlagOff
#undef dispEntry

extern "C" {

typedef struct Rel2169cWork {
    void * buf;
    u8 ready;
} Rel2169cWork;

extern Rel2169cWork * lbl_80dc02e8;
extern const u32 lbl_80cd1e10[10];
extern const GXColor lbl_80cd1e38;

extern void * camGetPtr(s32 id);
extern void * camGetCurPtr(void);
extern s32 camCheck3d(s32 id);
extern void * marioGetPtr(void);
extern void func_80128d1c(void);
extern void * npcNameToPtr_NoAssert(const char * name);
extern void animPoseDrawMtx(s32 id, Mtx34 mtx, s32 mode, f32 x, f32 y);
extern void GXSetZMode(u8 compareEnable, s32 func, u8 updateEnable);
extern void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
extern void GXSetTexCopyDst(u16 wd, u16 ht, s32 fmt, u8 mipmap);
extern void GXCopyTex(void * dest, u8 clear);
extern void GXPixModeSync(void);
extern u32 GXGetTexBufferSize(u16 w, u16 h, s32 fmt, u8 mipmap, u8 maxLod);
extern void DCFlushRange(void * addr, u32 nBytes);
extern void GXInitTexObj(void * obj, void * img, u16 w, u16 h, s32 fmt, s32 wrapS, s32 wrapT, u8 mipmap);
extern void GXLoadTexObj(void * obj, s32 id);
extern void C_MTXLightOrtho(Mtx34 m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
extern void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);
extern void GXSetTexCoordGen2(s32 dstCoord, s32 func, s32 srcParam, u32 mtx, u8 normalize, u32 postmtx);
extern void GXLoadTexMtxImm(Mtx34 mtx, u32 id, s32 type);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevSwapMode(s32 stage, s32 rasSel, s32 texSel);
extern void GXSetTevColor(s32 reg, GXColor col);
extern void * __memAlloc(s32 heap, u32 size);
extern u8 * mapGetMapObj(const char * name);
extern void mapGrpFlagOff(s32 unk, const char * name, u32 flag);
extern void dispEntry(s32 camId, s32 renderMode, f32 z, void (*cb)(s32, void *), void * param);

void func_80c66f98(s32 camId, void * param);
void func_80c670c4(u8 * info);
s32 func_80c67370(EvtEntry * entry, bool isFirstCall);

void func_80c66f98(s32 camId, void * param)
{
    (void)param;
    camGetPtr(camId);
    marioGetPtr();
    func_80128d1c();
    u8 * npc = (u8 *)npcNameToPtr_NoAssert("\x94\xad\x89\xe8\x90l");
    if (npc != NULL)
    {
        animPoseDrawMtx(*(s32 *)(npc + 0x44), *(Mtx34 *)(npc + 0x118), 1, 0.0f, 2.0f);
        animPoseDrawMtx(*(s32 *)(npc + 0x44), *(Mtx34 *)(npc + 0x118), 2, 0.0f, 2.0f);
        animPoseDrawMtx(*(s32 *)(npc + 0x44), *(Mtx34 *)(npc + 0x118), 3, 0.0f, 2.0f);
    }
    GXSetZMode(1, 3, 1);
    GXSetTexCopySrc(0, 0, 0x260, 0x1e0);
    GXSetTexCopyDst(0x260, 0x1e0, 2, 0);
    GXCopyTex(lbl_80dc02e8->buf, 1);
    GXPixModeSync();
    u32 sz = GXGetTexBufferSize(0x260, 0x1e0, 0, 0, 0);
    DCFlushRange(lbl_80dc02e8->buf, sz);
    lbl_80dc02e8->ready = 1;
}

void func_80c670c4(u8 * info)
{
    s32 stage = *(s32 *)(info + 0x10);
    s32 texMap = *(s32 *)(info + 0x14);
    s32 texCoord = *(s32 *)(info + 0x18);
    s32 unk1c = *(s32 *)(info + 0x1c);
    u8 * cam = (u8 *)camGetCurPtr();
    if (!lbl_80dc02e8->ready)
    {
        return;
    }
    if (camCheck3d(5))
    {
        return;
    }
    u8 texObj[0x20];
    GXInitTexObj(texObj, lbl_80dc02e8->buf, 0x260, 0x1e0, 2, 0, 0, 0);
    GXLoadTexObj(texObj, texMap);
    Mtx34 mtx;
    C_MTXLightOrtho(mtx, *(f32 *)(cam + 0xf4), *(f32 *)(cam + 0xf0), *(f32 *)(cam + 0xf8), *(f32 *)(cam + 0xfc), 0.5f, 0.5f, 0.5f, 0.5f);
    PSMTXConcat(mtx, *(Mtx34 *)(cam + 0x54), mtx);
    PSMTXConcat(mtx, *(Mtx34 *)*(void **)(info + 0x8), mtx);
    u32 texMtx = lbl_80cd1e10[texMap];
    GXSetTexCoordGen2(texCoord, 0, 0, texMtx, 0, 0x7d);
    GXLoadTexMtxImm(mtx, texMtx, 0);
    GXSetTevColorOp(stage - 1, 0, 0, 0, 1, 1);
    GXSetTevOrder(stage, texCoord, texMap, 0xff);
    GXSetTevColorOp(stage, 0xe, 0, 0, 1, 0);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
    GXSetTevColorIn(stage, 9, 0xf, 4, 0xf);
    GXSetTevAlphaIn(stage, 7, 7, 7, 0);
    GXSetTevSwapMode(stage, 0, 0);
    GXColor col = lbl_80cd1e38;
    GXSetTevColor(2, col);
    GXSetTevOrder(stage + 1, 0xff, 0xff, 0xff);
    GXSetTevColorOp(stage + 1, 1, 0, 0, 1, 0);
    GXSetTevAlphaOp(stage + 1, 0, 0, 0, 1, 0);
    GXSetTevColorIn(stage + 1, 0, 0xf, 0xf, 2);
    GXSetTevAlphaIn(stage + 1, 7, 7, 7, 0);
    GXSetTevSwapMode(stage + 1, 0, 0);
    *(s32 *)(info + 0x10) = stage + 2;
    *(s32 *)(info + 0x18) = texCoord + 1;
    *(s32 *)(info + 0x1c) = unk1c;
    *(s32 *)(info + 0x14) = texMap + 1;
}

s32 func_80c67370(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    if (isFirstCall)
    {
        lbl_80dc02e8->buf = __memAlloc(1, GXGetTexBufferSize(0x260, 0x1e0, 2, 0, 0));
        lbl_80dc02e8->ready = 0;
        u8 * obj = mapGetMapObj("pPlane2_q00066");
        *(void (**)(u8 *))(obj + 0x140) = func_80c670c4;
        mapGrpFlagOff(0, "pPlane2_q00066", 0x80);
    }
    dispEntry(1, 4, 0.0f, func_80c66f98, NULL);
    return 0;
}

}
