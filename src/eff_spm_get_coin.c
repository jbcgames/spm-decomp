#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/dispdrv.h>
#include <spm/camdrv.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 pad_01[3];
    /* 0x04 */ s32 timer;
    /* 0x08 */ f32 ox;
    /* 0x0C */ f32 oy;
    /* 0x10 */ f32 unk_10;
} EffSpmGetCoinSlot;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ GXColor color;
    /* 0x08 */ Vec3 pos;
    /* 0x14 */ f32 scale;
    /* 0x18 */ s32 handle;
    /* 0x1C */ s32 duration;
    /* 0x20 */ EffSpmGetCoinSlot slots[4];
} EffSpmGetCoinWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);

EffEntry *func_800a08a8(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_800a0a6c(EffEntry *entry);
void func_800a0bd4(s32 cameraId, EffEntry *entry);

EffEntry *func_800a08a8(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "spm_get_coin";
    EffSpmGetCoinWork *wp = (EffSpmGetCoinWork *)__memAlloc(4, sizeof(EffSpmGetCoinWork));
    entry->userWork = wp;
    entry->mainFunc = func_800a0a6c;
    entry->flags |= 2;

    wp->type = type;
    if (type == 0) {
        GXColor col = { 0xFF, 0xEF, 0x3F, 0xFF };
        wp->color = col;
    } else {
        GXColor col = { 0xFF, 0xAF, 0xAF, 0xFF };
        wp->color = col;
    }
    wp->handle = func_8005fc64("get_coin", NULL);
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = scale;
    wp->duration = func_8005fe84((s32)((u32)wp->handle | 0xFFFF));

    for (s32 i = 0; i < 4; i++) {
        wp->slots[i].active = 1;
        wp->slots[i].timer = -i * 10;
        wp->slots[i].ox = frand(10.0f) - 5.0f;
        wp->slots[i].oy = frand(10.0f) - 5.0f;
    }
    return entry;
}

void func_800a0a6c(EffEntry *entry) {
    EffSpmGetCoinWork *wp = (EffSpmGetCoinWork *)entry->userWork;
    s32 activeCount = 0;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    for (s32 i = 0; i < 4; i++) {
        if (wp->slots[i].active != 0) {
            if (wp->slots[i].timer > wp->duration) {
                wp->slots[i].active = 0;
            } else {
                wp->slots[i].timer++;
                activeCount++;
            }
        }
    }

    if (activeCount == 0) {
        effDelete(entry);
        return;
    }

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_800a0bd4, entry);
}

void func_800a0bd4(s32 cameraId, EffEntry *entry) {
    EffSpmGetCoinWork *wp = (EffSpmGetCoinWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 drawMtx;
    Mtx34 camRot;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(camRot, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, camRot, mtx);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    for (s32 i = 0; i < 4; i++) {
        if (wp->slots[i].active != 0 && wp->slots[i].timer > 0) {
            PSMTXTrans(tmp, wp->slots[i].ox, wp->slots[i].oy, 0.0f);
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, drawMtx);
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(drawMtx, tmp, drawMtx);
            func_8005f82c(wp->handle, drawMtx, (f32)(wp->slots[i].timer - 1));
        }
    }
}

}
