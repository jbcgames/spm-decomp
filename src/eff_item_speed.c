#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

typedef struct EffItemSpeedWork {
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ f32 rotZ;
    /* 0x14 */ f32 scale;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 duration;
    /* 0x20 */ s32 handle;
    /* 0x24 */ u8 unk_24[0x1C];
} EffItemSpeedWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);
extern void func_8005f9e8(s32, GXColor *, GXColor *, f32);

EffEntry *func_800a4868(s32 type, f32 x, f32 y, f32 z, f32 rotZ);
void func_800a49a4(EffEntry *entry);
void func_800a49b0(EffEntry *entry);
void func_800a4ac4(s32 cameraId, EffEntry *entry);

static const GXColor s_itemSpeedColors[2] = {
    { 253, 71, 3, 255 },
    { 50, 211, 203, 255 },
};

EffEntry *func_800a4868(s32 type, f32 x, f32 y, f32 z, f32 rotZ) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "item_speed";
    EffItemSpeedWork *wp = (EffItemSpeedWork *)__memAlloc(4, sizeof(EffItemSpeedWork));
    entry->userWork = wp;
    entry->mainFunc = func_800a49b0;
    entry->flags |= 2;

    wp->type = type;
    if (type == 0) {
        wp->handle = func_8005fc64("item_speed", NULL);
    } else {
        wp->handle = func_8005fc64("item_slow", NULL);
    }
    wp->timer = 0;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = 1.0f;
    wp->rotZ = rotZ;
    wp->duration = func_8005fe84((s32)((u32)wp->handle | 0xFFFF));
    ((void (*)(void *))func_80063198)(wp->unk_24);
    return entry;
}

void func_800a49a4(EffEntry *entry) {
    EffItemSpeedWork *wp = (EffItemSpeedWork *)entry->userWork;
    ((void (*)(void *))func_800631ac)(wp->unk_24);
}

void func_800a49b0(EffEntry *entry) {
    EffItemSpeedWork *wp = (EffItemSpeedWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    if (wp->timer > wp->duration) {
        effDelete(entry);
        return;
    }

    f32 sx;
    f32 sy;
    f32 sp18;
    ((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(
        wp->unk_24, 1, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sx, &sy, 0, &sp18, &wp->rotZ, 0.0f, 0.5f);

    wp->scale = 0.5f * (sx + sy);
    wp->timer++;

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_800a4ac4, entry);
}

void func_800a4ac4(s32 cameraId, EffEntry *entry) {
    EffItemSpeedWork *wp = (EffItemSpeedWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 camRot;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(camRot, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, camRot, mtx);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'z', wp->rotZ * 0.017453292f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, -5.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    GXColor c1 = { 225, 225, 225, 255 };
    GXColor c2 = s_itemSpeedColors[wp->type];
    func_8005f9e8(17, &c1, &c2, 1.0f);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
    GXColor r1 = { 225, 225, 225, 255 };
    GXColor r2 = { 225, 225, 225, 255 };
    func_8005f9e8(-1, &r1, &r2, 1.0f);
}

}
