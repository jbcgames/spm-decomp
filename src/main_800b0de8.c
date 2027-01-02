#include <common.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

void mapGetBlend(GXColor *color);
void func_8005fb80(void *tpl, s32 texId);

typedef struct {
    u8 unknown_0x0[0x1c];
    f32 unk_1c;
    u8 unknown_0x20[0x10];
    Vec3 pos[30];
    Vec3 dirs[30];
    u8 unknown_0x300[0x8];
    s32 count;
    u8 unknown_0x30c[0x7c];
    s32 maxCount;
    u8 unknown_0x38c[0x4];
    void *tpl;
} Eff800b0de8Work;

void func_800b0de8(s32 camId, EffEntry *entry);

void func_800b0de8(s32 camId, EffEntry *entry) {
    Mtx34 mtx;
    Vec3 offset;
    GXColor blend;
    s32 count;
    s32 startIdx;
    s32 i;
    f32 u;
    f32 halfWidth;
    f32 du;
    CamEntry *cam = camGetPtr(camId);
    Eff800b0de8Work *wp = (Eff800b0de8Work *)entry->userWork;
    mapGetBlend(&blend);
    if (blend.a == 0) {
        return;
    }

    ((void (*)(u8))GXSetNumChans)(1);
    ((void (*)(s32, u8, s32, s32, u32, s32, s32))GXSetChanCtrl)(4, 0, 0, 0, 0, 0, 2);
    ((void (*)(u8))GXSetNumTexGens)(1);
    ((void (*)(s32, s32, s32, u32, u8, u32))GXSetTexCoordGen2)(0, 1, 4, 0x3c, 0, 0x7d);
    ((void (*)(u8))GXSetNumTevStages)(1);
    ((void (*)(s32, s32, s32, s32))GXSetTevOrder)(0, 0, 0, 4);
    ((void (*)(s32, s32, s32, s32, u8, s32))GXSetTevColorOp)(0, 0, 0, 0, 1, 0);
    ((void (*)(s32, s32, s32, s32, u8, s32))GXSetTevAlphaOp)(0, 0, 0, 1, 1, 0);
    ((void (*)(s32, s32, s32, s32, s32))GXSetTevColorIn)(0, 0xf, 0xf, 0xf, 0xa);
    ((void (*)(s32, s32, s32, s32, s32))GXSetTevAlphaIn)(0, 7, 4, 5, 7);
    ((void (*)(s32))GXSetCullMode)(0);
    ((void (*)(void))GXClearVtxDesc)();
    ((void (*)(s32, s32))GXSetVtxDesc)(9, 1);
    ((void (*)(s32, s32))GXSetVtxDesc)(0xd, 1);
    ((void (*)(s32, s32, s32, s32, u8))GXSetVtxAttrFmt)(0, 9, 1, 4, 0);
    ((void (*)(s32, s32, s32, s32, u8))GXSetVtxAttrFmt)(0, 0xd, 1, 4, 0);

    func_8005fb80(wp->tpl, 0);
    ((void (*)(s32, GXColor))GXSetChanMatColor)(4, blend);

    PSMTXTrans(mtx, 0.0f, 0.0f, 0.0f);
    ((void (*)(void *, Mtx34, Mtx34))PSMTXConcat)((u8 *)cam + 0x54, mtx, mtx);
    ((void (*)(Mtx34, u32))GXLoadPosMtxImm)(mtx, 0);
    ((void (*)(u32))GXSetCurrentMtx)(0);

    count = wp->count;
    startIdx = (count - 1) % wp->maxCount;
    if (count >= wp->maxCount) {
        count = wp->maxCount;
    }
    if (count <= 1) {
        return;
    }

    ((void (*)(s32, s32, u16))GXBegin)(0x98, 0, (u16)(count * 2));

    halfWidth = 12.0f;
    if (wp->unk_1c < 0.0f) {
        u = 0.0f;
        du = 1.0f;
    } else {
        u = 1.0f;
        du = -1.0f;
    }

    for (i = 0; i < count; i++) {
        s32 idx = startIdx - i;
        if (idx < 0) {
            idx += wp->maxCount;
        }
        offset.x = halfWidth * wp->dirs[idx].y;
        offset.y = halfWidth * -wp->dirs[idx].x;

        f32 x1 = offset.x + wp->pos[idx].x;
        f32 y1 = offset.y + wp->pos[idx].y;
        f32 x2 = wp->pos[idx].x - offset.x;
        f32 y2 = wp->pos[idx].y - offset.y;
        f32 z = wp->pos[idx].z;

        if (offset.y > 0.0f) {
            *(volatile f32 *)0xCC008000 = x1;
            *(volatile f32 *)0xCC008000 = y1;
            *(volatile f32 *)0xCC008000 = z;
            *(volatile f32 *)0xCC008000 = u;
            *(volatile f32 *)0xCC008000 = 0.0f;

            *(volatile f32 *)0xCC008000 = x2;
            *(volatile f32 *)0xCC008000 = y2;
            *(volatile f32 *)0xCC008000 = z;
            *(volatile f32 *)0xCC008000 = u;
            *(volatile f32 *)0xCC008000 = 1.0f;
        } else {
            *(volatile f32 *)0xCC008000 = x2;
            *(volatile f32 *)0xCC008000 = y2;
            *(volatile f32 *)0xCC008000 = z;
            *(volatile f32 *)0xCC008000 = u;
            *(volatile f32 *)0xCC008000 = 0.0f;

            *(volatile f32 *)0xCC008000 = x1;
            *(volatile f32 *)0xCC008000 = y1;
            *(volatile f32 *)0xCC008000 = z;
            *(volatile f32 *)0xCC008000 = u;
            *(volatile f32 *)0xCC008000 = 1.0f;
        }

        u += du / (f32)(wp->maxCount - 1);
    }
}

}
