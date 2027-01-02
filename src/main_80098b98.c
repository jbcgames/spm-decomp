#include <common.h>

extern "C" {

typedef f32 Mtx34[3][4];

typedef struct Cam80098B98 {
    u8 pad_00[0x180];
    f32 unk_180;
} Cam80098B98;

typedef struct EffEntry80098B98 {
    u8 pad_00[0xc];
    void * userWork;
} EffEntry80098B98;

typedef struct EffWork80098B98 {
    s32 type;     // 0x00
    f32 x;        // 0x04
    f32 y;        // 0x08
    f32 z;        // 0x0c
    f32 scale;    // 0x10
    s32 frame;    // 0x14
    s32 unk_18;   // 0x18
    s32 id1;      // 0x1c
    s32 id2;      // 0x20
    f32 rot1;     // 0x24
    f32 rot2;     // 0x28
    s32 unk_2c;   // 0x2c
    u8 flag30;    // 0x30
    u8 flag31;    // 0x31
    s16 rotY;     // 0x32
    s16 rotZ;     // 0x34
} EffWork80098B98;

extern void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);
extern void PSMTXRotRad(Mtx34 m, s32 axis, f32 rad);
extern void PSMTXScale(Mtx34 m, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
extern Cam80098B98 * camGetPtr(s32 cameraId);
extern void func_8005fb68(s32 mode);
extern void func_8005fb5c(s32 mode);
extern void func_8005f82c(s32 id, Mtx34 mtx, f32 frame);

void func_80098b98(s32 cameraId, EffEntry80098B98 * entry);

void func_80098b98(s32 cameraId, EffEntry80098B98 * entry) {
    EffWork80098B98 * wp = (EffWork80098B98 *)entry->userWork;
    Mtx34 baseMtx;
    Mtx34 tmpMtx;
    Mtx34 rotMtx;

    PSMTXTrans(baseMtx, wp->x, wp->y, wp->z);
    if (wp->flag30 != 0) {
        Cam80098B98 * cam = camGetPtr(cameraId);
        PSMTXRotRad(rotMtx, 'y', 0.017453292f * -cam->unk_180);
        PSMTXConcat(baseMtx, rotMtx, baseMtx);
    } else {
        PSMTXRotRad(rotMtx, 'z', 0.017453292f * (f32)wp->rotZ);
        PSMTXConcat(baseMtx, rotMtx, baseMtx);
        PSMTXRotRad(rotMtx, 'y', 0.017453292f * (f32)wp->rotY);
        PSMTXConcat(baseMtx, rotMtx, baseMtx);
        if (wp->flag31 != 0) {
            PSMTXScale(tmpMtx, -1.0f, 1.0f, 1.0f);
            PSMTXConcat(baseMtx, tmpMtx, baseMtx);
        }
    }

    PSMTXScale(tmpMtx, wp->scale, wp->scale, 1.0f);
    PSMTXConcat(baseMtx, tmpMtx, baseMtx);

    switch (wp->type) {
        case 0:
            func_8005fb68(0);
            PSMTXRotRad(tmpMtx, 'z', 0.017453292f * wp->rot2);
            PSMTXConcat(baseMtx, tmpMtx, tmpMtx);
            func_8005f82c(wp->id2, tmpMtx, (f32)(wp->frame - 1));
            PSMTXRotRad(tmpMtx, 'z', 0.017453292f * wp->rot1);
            PSMTXConcat(baseMtx, tmpMtx, tmpMtx);
            func_8005f82c(wp->id1, tmpMtx, (f32)(wp->frame - 1));
            func_8005fb68(-1);
            break;
        case 2:
            PSMTXRotRad(tmpMtx, 'z', 0.017453292f * wp->rot2);
            PSMTXConcat(baseMtx, tmpMtx, tmpMtx);
            func_8005f82c(wp->id2, tmpMtx, (f32)(wp->frame - 1));
            PSMTXRotRad(tmpMtx, 'z', 0.017453292f * wp->rot1);
            PSMTXConcat(baseMtx, tmpMtx, tmpMtx);
            func_8005f82c(wp->id1, tmpMtx, (f32)(wp->frame - 1));
            break;
        case 1:
            func_8005fb5c(1);
            func_8005f82c(wp->id1, baseMtx, (f32)(wp->frame - 1));
            func_8005fb5c(2);
            func_8005f82c(wp->id1, baseMtx, (f32)(wp->frame - 1));
            func_8005fb5c(-1);
            break;
    }
}

}
