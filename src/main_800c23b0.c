#include <common.h>
#include <msl/math.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

extern const u8 lbl_80409cc0[];
extern u8 lbl_80409ce8[];

extern void * camGetPtr(s32 camId);
extern void effGetTexObjN64(s32 id, GXTexObj * obj);
extern void func_800c1c48(void * ptr);
extern void func_800c1d10(s32, s32, s32, s32, s32, s32, s32, s32);

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ Vec3 vel;
    /* 0x1C */ f32 rot;
    /* 0x20 */ f32 rotVel;
    /* 0x24 */ s32 alpha;
    /* 0x28 */ s32 timer;
    /* 0x2C */ s32 frame;
    /* 0x30 */ u8 camId;
    /* 0x31 */ u8 pad_31[3];
} EffWork800c23b0;

void func_800c23b0(EffEntry * entry);
void func_800c26b0(s32 camId, void * param);

void func_800c23b0(EffEntry * entry) {
    EffWork800c23b0 * wp = (EffWork800c23b0 *)entry->userWork;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;

    s32 timer = --wp->timer;
    wp->frame++;
    if (timer < 0) {
        effDelete(entry);
        return;
    }

    s32 angle = wp->frame * 6;
    for (s32 i = 0; i < *(s32 *)entry->unknown_0x8; i++, wp++) {
        if (wp->type == 2) {
            wp->vel.y = 4.0f * (f32)cos(0.017453292f * (f32)angle);
            wp->vel.x *= 0.94f;
            wp->vel.z *= 0.94f;
            if (wp->vel.y < 0.0f) {
                wp->rotVel *= 0.8f;
                wp->alpha *= 0.6f;
            }
        } else {
            if (timer > 5) {
                wp->vel.x *= 0.8f;
                wp->vel.y *= 0.8f;
                wp->vel.z *= 0.8f;
            }
            if (timer < 20 && timer > 5) {
                if (wp->type == 0) {
                    wp->rotVel += 1.0f;
                }
            } else if (timer < 5) {
                wp->rotVel *= 0.8f;
                wp->alpha *= 0.6f;
                wp->vel.x *= 0.7f;
                wp->vel.y *= 0.7f;
                wp->vel.z *= 0.7f;
            }
        }
        wp->pos.x += wp->vel.x;
        wp->pos.y += wp->vel.y;
        wp->pos.z += wp->vel.z;
        wp->rot += wp->rotVel;
    }

    f32 z = ((f32 (*)(Vec3 *))dispCalcZ)(&pos);
    ((void (*)(u8, s32, f32, DispCallback *, void *))dispEntry)(((EffWork800c23b0 *)entry->userWork)->camId, 10, z, func_800c26b0, entry);
}

void func_800c26b0(s32 camId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    u8 * cam = (u8 *)camGetPtr(camId);
    EffWork800c23b0 * wp = (EffWork800c23b0 *)entry->userWork;
    GXTexObj texObj;
    Mtx34 mtx;
    Mtx34 rotY;
    Mtx34 rotZ;

    ((void (*)(s32, s32, s32))GXSetZMode)(0, 7, 0);
    ((void (*)(u8))GXSetNumChans)(0);
    ((void (*)(u8))GXSetNumTexGens)(1);
    ((void (*)(s32, s32, s32, u32, s32, u32))GXSetTexCoordGen2)(0, 1, 4, 60, 0, 125);
    effGetTexObjN64(0, &texObj);
    ((void (*)(GXTexObj *, s32))GXLoadTexObj)(&texObj, 0);
    ((void (*)(u8))GXSetNumTevStages)(1);
    ((void (*)(s32, s32, s32, s32))GXSetTevOrder)(0, 0, 0, 0xff);
    ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevColorOp)(0, 0, 0, 0, 1, 0);
    ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevAlphaOp)(0, 0, 0, 0, 1, 0);
    ((void (*)(s32, s32, s32, s32, s32))GXSetTevColorIn)(0, 15, 15, 15, 2);
    ((void (*)(s32, s32, s32, s32, s32))GXSetTevAlphaIn)(0, 7, 1, 4, 7);
    ((void (*)(s32))GXSetCullMode)(0);
    func_800c1c48(lbl_80409ce8);

    s32 c0 = (wp->frame - 1) * 3;
    c0 %= 36;
    s32 c1 = c0 + 1;
    s32 c2 = c0 + 2;
    s32 i;
    for (i = 0; i < *(s32 *)entry->unknown_0x8; i++, wp++, c0 += 3, c1 += 3, c2 += 3) {
        GXColor col;
        col.r = lbl_80409cc0[c0 % 36];
        col.g = lbl_80409cc0[c1 % 36];
        col.b = lbl_80409cc0[c2 % 36];
        col.a = (u8)wp->alpha;
        ((void (*)(s32, GXColor))GXSetTevColor)(1, col);

        PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
        ((void (*)(Mtx34, s8, f32))PSMTXRotRad)(rotY, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(5) + 0x180));
        ((void (*)(Mtx34, s8, f32))PSMTXRotRad)(rotZ, 'z', 0.017453292f * wp->rot);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotZ, mtx);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(*(Mtx34 *)(cam + 0x54), mtx, mtx);
        ((void (*)(Mtx34, u32))GXLoadPosMtxImm)(mtx, 0);
        ((void (*)(u32))GXSetCurrentMtx)(0);
        ((void (*)(u8, s32, u16))GXBegin)(0x90, 0, 6);
        func_800c1d10(0, 1, 2, 0, 0, 2, 3, 0);
    }
}

}
