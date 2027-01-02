#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/dispdrv.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ s32 phase;
    /* 0x18 */ s32 pad_18;
    /* 0x1C */ s32 pad_1C;
    /* 0x20 */ s32 endMode;
    /* 0x24 */ u8 active0;
    /* 0x25 */ u8 pad_25[3];
    /* 0x28 */ s32 handle0a;
    /* 0x2C */ s32 handle0b;
    /* 0x30 */ s32 timer0;
    /* 0x34 */ s32 duration0;
    /* 0x38 */ u8 active1;
    /* 0x39 */ u8 pad_39[3];
    /* 0x3C */ s32 handle1;
    /* 0x40 */ s32 timer1;
    /* 0x44 */ s32 duration1;
    /* 0x48 */ u8 active2;
    /* 0x49 */ u8 pad_49[3];
    /* 0x4C */ s32 handle2;
    /* 0x50 */ s32 timer2;
    /* 0x54 */ s32 duration2;
    /* 0x58 */ u8 unk_58[0x1C];
} EffKamekMagicWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);

EffEntry *func_800a9fa4(f32 x, f32 y, f32 z);
void func_800aa12c(EffEntry *entry);
void func_800aa138(EffEntry *entry, s32 mode);
void func_800aa148(EffEntry *entry);
void func_800aa330(s32 cameraId, EffEntry *entry);

EffEntry *func_800a9fa4(f32 x, f32 y, f32 z) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "kamek_magic";
    EffKamekMagicWork *wp = (EffKamekMagicWork *)__memAlloc(4, sizeof(EffKamekMagicWork));
    entry->userWork = wp;
    entry->mainFunc = func_800aa148;
    entry->flags |= 2;

    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = 1.0f;
    wp->rotY = 0.0f;
    wp->phase = 0;

    wp->active0 = 1;
    wp->handle0a = func_8005fc64("kamek_magic", "A1");
    wp->handle0b = func_8005fc64("kamek_magic", "A2");
    wp->timer0 = 0;
    wp->duration0 = func_8005fe84(wp->handle0a);
    if (wp->duration0 < func_8005fe84(wp->handle0b)) {
        wp->duration0 = func_8005fe84(wp->handle0b);
    }

    wp->active1 = 0;
    wp->handle1 = func_8005fc64("kamek_magic", "B");
    wp->timer1 = 0;
    wp->duration1 = func_8005fe84(wp->handle1);

    wp->active2 = 0;
    wp->handle2 = func_8005fc64("kamek_magic", "C");
    wp->timer2 = 0;
    wp->duration2 = func_8005fe84(wp->handle2);

    ((void (*)(void *))func_80063198)(wp->unk_58);
    return entry;
}

void func_800aa12c(EffEntry *entry) {
    EffKamekMagicWork *wp = (EffKamekMagicWork *)entry->userWork;
    ((void (*)(void *))func_800631b8)(wp->unk_58);
}

void func_800aa138(EffEntry *entry, s32 mode) {
    EffKamekMagicWork *wp = (EffKamekMagicWork *)entry->userWork;
    wp->endMode = mode + 1;
}

void func_800aa148(EffEntry *entry) {
    EffKamekMagicWork *wp = (EffKamekMagicWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        wp->endMode = 1;
    }

    switch (wp->phase) {
        case 0:
            if (wp->timer0 > wp->duration0) {
                wp->phase++;
                wp->active0 = 0;
                wp->active1 = 1;
            }
            break;
        case 1:
            if (wp->endMode == 1) {
                wp->phase = 2;
                wp->active1 = 0;
                wp->active2 = 1;
            } else if (wp->endMode == 2) {
                wp->scale -= 1.0f / 120.0f;
                if (wp->scale < 0.0f) {
                    effDelete(entry);
                    return;
                }
            }
            break;
        case 2:
            if (wp->timer2 > wp->duration2) {
                effDelete(entry);
                return;
            }
            break;
    }

    if (wp->active0 != 0) {
        wp->timer0++;
    }
    if (wp->active1 != 0) {
        wp->timer1++;
    }
    if (wp->active2 != 0) {
        wp->timer2++;
    }

    f32 sx;
    f32 sy;
    f32 sp18;
    ((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(
        wp->unk_58, 0, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sx, &sy, 0, &wp->rotY, &sp18, 0.0f, 0.5f);

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_800aa330, entry);
}

void func_800aa330(s32 cameraId, EffEntry *entry) {
    (void)cameraId;
    EffKamekMagicWork *wp = (EffKamekMagicWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'y', 0.017453292f * wp->rotY);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    if (wp->active0 != 0) {
        func_8005f82c(wp->handle0a, mtx, (f32)(wp->timer0 - 1));
        func_8005f82c(wp->handle0b, mtx, (f32)(wp->timer0 - 1));
    }
    if (wp->active1 != 0) {
        func_8005f82c(wp->handle1, mtx, (f32)(wp->timer1 - 1));
    }
    if (wp->active2 != 0) {
        func_8005f82c(wp->handle2, mtx, (f32)(wp->timer2 - 1));
    }
}

}
