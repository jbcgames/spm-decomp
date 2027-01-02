#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/dispdrv.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 pad_01[3];
    /* 0x04 */ s32 handle;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s32 duration;
} EffPansyAttackPart;

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ s32 phase;
    /* 0x18 */ s32 pad_18;
    /* 0x1C */ s32 pad_1C;
    /* 0x20 */ s32 endMode;
    /* 0x24 */ EffPansyAttackPart parts[3];
    /* 0x54 */ u8 unk_54[0x1C];
} EffPansyAttackWork;

extern const char *lbl_80409438[4];
extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);

EffEntry *func_800af52c(f32 x, f32 y, f32 z);
void func_800af68c(EffEntry *entry);
void func_800af698(EffEntry *entry, s32 mode);
void func_800af6a8(EffEntry *entry);
void func_800af890(s32 cameraId, EffEntry *entry);

EffEntry *func_800af52c(f32 x, f32 y, f32 z) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "pansy_attack";
    EffPansyAttackWork *wp = (EffPansyAttackWork *)__memAlloc(4, sizeof(EffPansyAttackWork));
    entry->userWork = wp;
    entry->mainFunc = func_800af6a8;
    entry->flags |= 2;

    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = 1.0f;
    wp->rotY = 0.0f;
    wp->phase = 0;

    wp->parts[0].active = 1;
    wp->parts[0].handle = func_8005fc64("pansy_attack", "A");
    wp->parts[0].timer = 0;
    wp->parts[0].duration = func_8005fe84(wp->parts[0].handle);

    wp->parts[1].active = 0;
    wp->parts[1].handle = func_8005fc64("pansy_attack", lbl_80409438[irand(3)]);
    wp->parts[1].timer = 0;
    wp->parts[1].duration = func_8005fe84(wp->parts[1].handle);

    wp->parts[2].active = 0;
    wp->parts[2].handle = func_8005fc64("pansy_attack", "C");
    wp->parts[2].timer = 0;
    wp->parts[2].duration = func_8005fe84(wp->parts[2].handle);

    ((void (*)(void *))func_80063198)(wp->unk_54);
    return entry;
}

void func_800af68c(EffEntry *entry) {
    EffPansyAttackWork *wp = (EffPansyAttackWork *)entry->userWork;
    ((void (*)(void *))func_800631b8)(wp->unk_54);
}

void func_800af698(EffEntry *entry, s32 mode) {
    EffPansyAttackWork *wp = (EffPansyAttackWork *)entry->userWork;
    wp->endMode = mode + 1;
}

void func_800af6a8(EffEntry *entry) {
    EffPansyAttackWork *wp = (EffPansyAttackWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        wp->endMode = 1;
    }

    switch (wp->phase) {
        case 0:
            if (wp->parts[0].timer > wp->parts[0].duration) {
                wp->phase++;
                wp->parts[0].active = 0;
                wp->parts[1].active = 1;
            }
            break;
        case 1:
            if (wp->endMode == 1) {
                wp->phase = 2;
                wp->parts[1].active = 0;
                wp->parts[2].active = 1;
            } else if (wp->endMode == 2) {
                wp->scale -= 1.0f / 60.0f;
                if (wp->scale < 0.0f) {
                    effDelete(entry);
                    return;
                }
            }
            break;
        case 2:
            if (wp->parts[2].timer > wp->parts[2].duration) {
                effDelete(entry);
                return;
            }
            break;
    }

    if (wp->parts[0].active != 0) {
        wp->parts[0].timer++;
    }
    if (wp->parts[1].active != 0) {
        wp->parts[1].timer++;
    }
    if (wp->parts[2].active != 0) {
        wp->parts[2].timer++;
    }

    f32 sx;
    f32 sy;
    f32 sp18;
    ((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(
        wp->unk_54, 0, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sx, &sy, 0, &wp->rotY, &sp18, 0.0f, 0.5f);

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_800af890, entry);
}

void func_800af890(s32 cameraId, EffEntry *entry) {
    (void)cameraId;
    EffPansyAttackWork *wp = (EffPansyAttackWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'y', 0.017453292f * wp->rotY);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    if (wp->parts[0].active != 0) {
        func_8005f82c(wp->parts[0].handle, mtx, (f32)(wp->parts[0].timer - 1));
    }
    if (wp->parts[1].active != 0) {
        func_8005f82c(wp->parts[1].handle, mtx, (f32)(wp->parts[1].timer - 1));
    }
    if (wp->parts[2].active != 0) {
        func_8005f82c(wp->parts[2].handle, mtx, (f32)(wp->parts[2].timer - 1));
    }
}

}
