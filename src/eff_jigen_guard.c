#include <common.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

typedef struct EffJigenGuardWork {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 handleA;
    /* 0x08 */ s32 handleB;
    /* 0x0C */ s32 handleC;
    /* 0x10 */ s32 handleD;
    /* 0x14 */ s32 timer;
    /* 0x18 */ s32 duration;
    /* 0x1C */ u8 unk_1c[0x1C];
    /* 0x38 */ Mtx34 mtx;
    /* 0x68 */ f32 rotZ;
} EffJigenGuardWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);
extern void func_8005fbe4(s32);
extern void func_8005fc3c(s32);
extern void func_8005fab0(GXColor *);
extern void func_8005fb5c(s32);

EffEntry *func_800ba430(s32 type);
void func_800ba550(EffEntry *entry);
void func_800ba55c(EffEntry *entry);
void func_800ba668(s32 cameraId, EffEntry *entry);

EffEntry *func_800ba430(s32 type) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "jigen_guard";
    EffJigenGuardWork *wp = (EffJigenGuardWork *)__memAlloc(4, sizeof(EffJigenGuardWork));
    entry->userWork = wp;
    entry->mainFunc = func_800ba55c;
    entry->flags |= 2;

    wp->type = type;
    if (type == 0) {
        wp->handleA = func_8005fc64("jigen_guard", "A");
        wp->handleB = func_8005fc64("jigen_guard", "B");
        wp->handleC = func_8005fc64("jigen_guard", "C");
        wp->handleD = func_8005fc64("jigen_guard", "D");
    } else {
        wp->handleA = 0;
        wp->handleB = 0;
        wp->handleC = func_8005fc64("event_cage", "B");
        wp->handleD = 0;
    }

    wp->duration = func_8005fe84((s32)((u32)wp->handleC | 0xFFFF));
    wp->rotZ = frand(360.0f);
    ((void (*)(void *))func_80063198)(wp->unk_1c);
    ((void (*)(void *))func_800631ac)(wp->unk_1c);
    return entry;
}

void func_800ba550(EffEntry *entry) {
    EffJigenGuardWork *wp = (EffJigenGuardWork *)entry->userWork;
    ((void (*)(void *))func_800631b8)(wp->unk_1c);
}

void func_800ba55c(EffEntry *entry) {
    EffJigenGuardWork *wp = (EffJigenGuardWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    if (wp->timer > wp->duration) {
        effDelete(entry);
        return;
    }

    if (((s32 (*)(void *, s32, Mtx34, Vec3 *, Vec3 *, f32, f32, f32, f32, f32, f32))func_800623f8)(wp->unk_1c, 0, wp->mtx, NULL, NULL, 0.0f, 0.5f, 0.5f, 1.0f, 1.0f, 1.0f) == 0) {
        return;
    }

    if (wp->type == 1) {
        wp->mtx[1][3] -= 30.0f;
    }

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->mtx[0][3];
    pos.y = wp->mtx[1][3];
    pos.z = wp->mtx[2][3];
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;

    wp->timer++;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_800ba668, entry);
}

void func_800ba668(s32 cameraId, EffEntry *entry) {
    (void)cameraId;
    EffJigenGuardWork *wp = (EffJigenGuardWork *)entry->userWork;
    if (wp->handleC != 0) {
        func_8005fbe4(1);
        func_8005fc3c(7);
        GXColor col1 = { 0, 0, 0, 255 };
        func_8005fab0(&col1);
        func_8005f82c(wp->handleC, wp->mtx, (f32)(wp->timer - 1));
        func_8005fbe4(0);
        GXColor col2 = { 255, 255, 255, 255 };
        func_8005fab0(&col2);
    }

    if (wp->handleB != 0) {
        Mtx34 rotMtx;
        ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(rotMtx, 'z', wp->rotZ * 0.017453292f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(wp->mtx, rotMtx, rotMtx);
        func_8005f82c(wp->handleB, rotMtx, (f32)(wp->timer - 1));
    }

    if (wp->handleA != 0 || wp->handleD != 0) {
        func_8005fb5c(1);
        func_8005f82c(wp->handleA, wp->mtx, (f32)(wp->timer - 1));
        func_8005fb5c(-1);
        func_8005f82c(wp->handleD, wp->mtx, (f32)(wp->timer - 1));
        func_8005fb5c(2);
        func_8005f82c(wp->handleA, wp->mtx, (f32)(wp->timer - 1));
        func_8005fb5c(-1);
    }
}

}
