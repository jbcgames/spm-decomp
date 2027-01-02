#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/dispdrv.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ Vec3 pos;
    /* 0x14 */ Vec3 rot;
    /* 0x20 */ Vec3 scale;
} EffRoboAntennaPart;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ s32 handle;
    /* 0x14 */ s32 timer;
    /* 0x18 */ s32 duration;
    /* 0x1C */ s32 level;
    /* 0x20 */ u8 flags[8];
    /* 0x28 */ u8 unk_28[0x1C];
} EffRoboAntennaWork;

extern EffRoboAntennaPart lbl_80329a38[8];
extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);

EffEntry *func_800a71ec(f32 x, f32 y, f32 z);
void func_800a72f4(EffEntry *entry);
void func_800a7300(EffEntry *entry, s32 level);
void func_800a7328(EffEntry *entry);
void func_800a7344(EffEntry *entry);
void func_800a7360(EffEntry *entry);
void func_800a7460(s32 cameraId, EffEntry *entry);

EffEntry *func_800a71ec(f32 x, f32 y, f32 z) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "robo_antenna";
    EffRoboAntennaWork *wp = (EffRoboAntennaWork *)__memAlloc(4, sizeof(EffRoboAntennaWork));
    entry->userWork = wp;
    entry->mainFunc = func_800a7360;
    entry->flags |= 2;

    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->unk_00 = 1;
    wp->level = 4;
    wp->handle = func_8005fc64("robo_beem", "C");
    wp->timer = 0;
    wp->duration = func_8005fe84(wp->handle);
    for (s32 i = 0; i < 8; i++) {
        wp->flags[i] = 1;
    }
    ((void (*)(void *))func_80063198)(wp->unk_28);
    return entry;
}

void func_800a72f4(EffEntry *entry) {
    EffRoboAntennaWork *wp = (EffRoboAntennaWork *)entry->userWork;
    ((void (*)(void *))func_800631b8)(wp->unk_28);
}

void func_800a7300(EffEntry *entry, s32 level) {
    EffRoboAntennaWork *wp = (EffRoboAntennaWork *)entry->userWork;
    if (level < 0) {
        level = 0;
    } else if (level > 4) {
        level = 4;
    }
    wp->level = level;
}

void func_800a7328(EffEntry *entry) {
    EffRoboAntennaWork *wp = (EffRoboAntennaWork *)entry->userWork;
    for (s32 i = 0; i < 4; i++) {
        wp->flags[i] = 0;
    }
}

void func_800a7344(EffEntry *entry) {
    EffRoboAntennaWork *wp = (EffRoboAntennaWork *)entry->userWork;
    for (s32 i = 4; i < 8; i++) {
        wp->flags[i] = 0;
    }
}

void func_800a7360(EffEntry *entry) {
    EffRoboAntennaWork *wp = (EffRoboAntennaWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    f32 sx;
    f32 sy;
    f32 sp1c;
    f32 sp18;
    ((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(
        wp->unk_28, 0, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sx, &sy, 0, &sp1c, &sp18, 0.0f, 0.0f);

    if (wp->timer > wp->duration) {
        wp->timer = 0;
    }
    wp->timer++;

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_800a7460, entry);
}

void func_800a7460(s32 cameraId, EffEntry *entry) {
    (void)cameraId;
    EffRoboAntennaWork *wp = (EffRoboAntennaWork *)entry->userWork;
    Mtx34 tmp;
    Mtx34 finalMtx;
    Mtx34 localMtx;
    Mtx34 baseMtx;

    for (s32 i = 0; i < 8; i++) {
        if (wp->flags[i] != 0 && (i & 3) < wp->level) {
            if (((s32 (*)(void *, s32, s32, Mtx34))func_800630b8)(wp->unk_28, lbl_80329a38[i].unk_00, lbl_80329a38[i].unk_04, baseMtx) != 0) {
                PSMTXTrans(localMtx, 0.5f * lbl_80329a38[i].pos.x, 0.5f * lbl_80329a38[i].pos.y, 0.5f * lbl_80329a38[i].pos.z);
                if (lbl_80329a38[i].rot.z != 0.0f) {
                    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'z', 0.017453292f * lbl_80329a38[i].rot.z);
                    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(localMtx, tmp, localMtx);
                }
                if (lbl_80329a38[i].rot.y != 0.0f) {
                    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'y', 0.017453292f * lbl_80329a38[i].rot.y);
                    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(localMtx, tmp, localMtx);
                }
                if (lbl_80329a38[i].rot.x != 0.0f) {
                    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'x', 0.017453292f * lbl_80329a38[i].rot.x);
                    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(localMtx, tmp, localMtx);
                }
                ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, 0.5f * lbl_80329a38[i].scale.x, 0.5f * lbl_80329a38[i].scale.y, 0.5f * lbl_80329a38[i].scale.z);
                ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(localMtx, tmp, localMtx);
                ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(baseMtx, localMtx, finalMtx);
                func_8005f82c(wp->handle, finalMtx, (f32)(wp->timer - 1));
            }
        }
    }
}

}
