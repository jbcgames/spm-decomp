#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario_snd.h>
#include <wii/mtx.h>

extern "C" {

typedef struct EffDmenLockonWork {
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ s32 handle;
    /* 0x14 */ s32 timer;
    /* 0x18 */ s32 duration;
    /* 0x1C */ s32 looped;
    /* 0x20 */ u8 unk_20[0x1C];
    /* 0x3C */ u32 sfxId;
} EffDmenLockonWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);

EffEntry *func_80099ca8(s32 type, f32 x, f32 y, f32 z);
s32 func_80099dbc(EffEntry *entry, f32 x, f32 y, f32 z);
void func_80099de8(EffEntry *entry, s32 *state, f32 *x, f32 *y, f32 *z);
void func_80099e40(EffEntry *entry);
void func_80099fe4(s32 cameraId, EffEntry *entry);

EffEntry *func_80099ca8(s32 type, f32 x, f32 y, f32 z) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "dmen_lockon";
    EffDmenLockonWork *wp = (EffDmenLockonWork *)__memAlloc(4, sizeof(EffDmenLockonWork));
    entry->userWork = wp;
    entry->mainFunc = func_80099e40;
    entry->flags |= 2;

    wp->type = type;
    if (type == 0) {
        wp->handle = func_8005fc64("dmen_lockon-S", NULL);
    } else {
        wp->handle = func_8005fc64("dmen_lockon-L", NULL);
    }
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->timer = 0;
    wp->duration = func_8005fe84(wp->handle);
    wp->looped = 0;
    ((void (*)(void *))func_80063198)(wp->unk_20);
    ((void (*)(void *))func_800631ac)(wp->unk_20);
    wp->sfxId = 0xFFFFFFFFU;
    return entry;
}

s32 func_80099dbc(EffEntry *entry, f32 x, f32 y, f32 z) {
    EffDmenLockonWork *wp = (EffDmenLockonWork *)entry->userWork;
    if (wp->timer < 60) {
        wp->pos.x = x;
        wp->pos.y = y;
        wp->pos.z = z;
        return 1;
    }
    return 0;
}

void func_80099de8(EffEntry *entry, s32 *state, f32 *x, f32 *y, f32 *z) {
    EffDmenLockonWork *wp = (EffDmenLockonWork *)entry->userWork;
    if (wp->timer < 60) {
        *state = 0;
    } else if (wp->looped != 0) {
        *state = 2;
    } else {
        *state = 1;
    }
    *x = wp->pos.x;
    *y = wp->pos.y;
    *z = wp->pos.z;
}

void func_80099e40(EffEntry *entry) {
    EffDmenLockonWork *wp = (EffDmenLockonWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        if (wp->sfxId != 0xFFFFFFFFU) {
            spsndSFXOff((s32)wp->sfxId);
        }
        effDelete(entry);
        return;
    }

    if (wp->timer > wp->duration) {
        wp->timer -= 10;
        wp->looped = 1;
    }

    wp->timer++;

    f32 x, y, z, sx, sy, rx, ry;
    if (((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(
            wp->unk_20, 1, &x, &y, &z, 0, &sx, &sy, 0, &rx, &ry, 0.0f, 0.5f) != 0) {
        func_80099dbc(entry, x, y, z);
    }

    Vec3 pos2;
    Vec3 sfxPos;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;

    if (wp->type == 1 && wp->sfxId == 0xFFFFFFFFU && wp->timer > 60) {
        sfxPos.x = wp->pos.x;
        sfxPos.y = wp->pos.y;
        sfxPos.z = wp->pos.z;
        wp->sfxId = (u32)spsndSFXOn_3D("SFX_BS_DMNL_S_JUMP_ROCKON2", &sfxPos);
    }

    dispEntry(7, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_80099fe4, entry);
}

void func_80099fe4(s32 cameraId, EffEntry *entry) {
    EffDmenLockonWork *wp = (EffDmenLockonWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 rotMtx;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(rotMtx, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotMtx, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
