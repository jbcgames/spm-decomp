#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {

typedef struct EffItemKatikatiWork {
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ f32 rotZ;
    /* 0x14 */ f32 scale;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 duration;
    /* 0x20 */ s32 handle;
    /* 0x24 */ u8 unk_24[0x1C];
    /* 0x40 */ bool flip;
    /* 0x41 */ u8 pad_41[3];
    /* 0x44 */ s32 scissor;
} EffItemKatikatiWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);
extern void dispSetCurScissor(s32);

EffEntry *func_800adc1c(s32 type, f32 x, f32 y, f32 z);
void func_800add38(EffEntry *entry);
void func_800add44(EffEntry *entry, s32 scissor);
void func_800add50(EffEntry *entry);
void func_800adec4(s32 cameraId, EffEntry *entry);

EffEntry *func_800adc1c(s32 type, f32 x, f32 y, f32 z) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "item_katikati";
    EffItemKatikatiWork *wp = (EffItemKatikatiWork *)__memAlloc(4, sizeof(EffItemKatikatiWork));
    entry->userWork = wp;
    entry->mainFunc = func_800add50;
    entry->flags |= 2;

    wp->type = type;
    wp->handle = func_8005fc64("item_katikati", "A");
    wp->timer = 0;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = 1.0f;
    wp->rotZ = 0.0f;
    wp->duration = func_8005fe84(wp->handle);
    ((void (*)(void *))func_80063198)(wp->unk_24);
    ((void (*)(void *))func_800631ac)(wp->unk_24);
    wp->flip = false;
    wp->scissor = -1;
    return entry;
}

void func_800add38(EffEntry *entry) {
    EffItemKatikatiWork *wp = (EffItemKatikatiWork *)entry->userWork;
    ((void (*)(void *))func_800631ac)(wp->unk_24);
}

void func_800add44(EffEntry *entry, s32 scissor) {
    EffItemKatikatiWork *wp = (EffItemKatikatiWork *)entry->userWork;
    wp->scissor = scissor;
}

void func_800add50(EffEntry *entry) {
    EffItemKatikatiWork *wp = (EffItemKatikatiWork *)entry->userWork;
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

    wp->flip = false;
    if ((wp->rotZ == -90.0f || wp->rotZ == 180.0f) && camCheck3d(5) == 0) {
        wp->flip ^= 1;
    }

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

    if (wp->scissor >= 0) {
        dispSetCurScissor(wp->scissor);
    }
    dispEntry(7, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_800adec4, entry);
}

void func_800adec4(s32 cameraId, EffEntry *entry) {
    EffItemKatikatiWork *wp = (EffItemKatikatiWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 camRot;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(camRot, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'z', wp->rotZ * 0.017453292f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, camRot, mtx);

    if (wp->flip) {
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, -1.0f, 1.0f, 1.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    }

    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, 0.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
