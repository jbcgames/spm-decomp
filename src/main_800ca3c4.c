#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];
typedef struct GXTexObj { u32 dummy[8]; } GXTexObj;

void effGetTexObj(s32, GXTexObj *);
void GXLoadTexObj(GXTexObj *, s32);
void GXSetNumChans(u8);
void GXSetChanCtrl(s32, u8, s32, s32, u32, s32, s32);
void GXSetNumTexGens(u8);
void GXSetTexCoordGen2(s32, s32, s32, u32, u8, u32);
void GXSetNumTevStages(u8);
void GXSetTevOrder(s32, s32, s32, s32);
void GXSetTevColorOp(s32, s32, s32, s32, u8, s32);
void GXSetTevAlphaOp(s32, s32, s32, s32, u8, s32);
void GXSetTevColorIn(s32, s32, s32, s32, s32);
void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
void GXSetCullMode(s32);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
void PSMTXTrans(Mtx, f32, f32, f32);
u8 *camGetPtr(s32);
void PSMTXRotRad(Mtx, s8, f32);
void PSMTXScale(Mtx, f32, f32, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
void GXLoadPosMtxImm(Mtx, u32);
void GXSetCurrentMtx(u32);
void GXBegin(u8, s32, u16);

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    *(volatile f32 *)0xcc008000 = x;
    *(volatile f32 *)0xcc008000 = y;
    *(volatile f32 *)0xcc008000 = z;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    *(volatile f32 *)0xcc008000 = s;
    *(volatile f32 *)0xcc008000 = t;
}

void func_800ca3c4(s32 camId, u8 *eff);

void func_800ca3c4(s32 camId, u8 *eff) {
    u8 *p = *(u8 **)(eff + 0xc);
    GXTexObj texObj;
    Mtx mTrans, mScale, mRotY, mRotZ;
    s32 i;

    (void)camId;
    effGetTexObj(13, &texObj);
    GXLoadTexObj(&texObj, 0);
    GXSetNumChans(0);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 0xff);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xf, 0xf, 0xf, 8);
    GXSetTevAlphaIn(0, 7, 7, 7, 4);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);

    for (i = 0; i < *(s32 *)(eff + 8); i++, p += 0x44) {
        if (*(s32 *)(p + 0x28) != 0) {
            break;
        }
        PSMTXTrans(mTrans, *(f32 *)(p + 0), *(f32 *)(p + 4), *(f32 *)(p + 8));
        PSMTXRotRad(mRotY, 'y', 0.01745329238474369f * -*(f32 *)(camGetPtr(5) + 0x180));
        PSMTXRotRad(mRotZ, 'z', 0.01745329238474369f * *(f32 *)(p + 0x2c));
        PSMTXScale(mScale, *(f32 *)(p + 0x38), *(f32 *)(p + 0x38), *(f32 *)(p + 0x38));
        PSMTXConcat(mTrans, mRotY, mTrans);
        PSMTXConcat(mTrans, mRotZ, mTrans);
        PSMTXConcat(mTrans, mScale, mTrans);
        PSMTXConcat(*(Mtx *)(camGetPtr(5) + 0x54), mTrans, mTrans);
        GXLoadPosMtxImm(mTrans, 0);
        GXSetCurrentMtx(0);
        GXBegin(0x80, 0, 4);
        GXPosition3f32(-16.0f, 16.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(16.0f, 16.0f, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(16.0f, -16.0f, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-16.0f, -16.0f, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
    }
}

}
