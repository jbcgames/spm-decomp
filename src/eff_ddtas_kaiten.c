#include <common.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {

typedef struct EffDdtasKaitenWork {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 duration[3];
    /* 0x10 */ s32 state;
    /* 0x14 */ Vec3 pos;
    /* 0x20 */ s32 handleA[3];
    /* 0x2C */ s32 handleB[3];
    /* 0x38 */ s32 endFlag;
    /* 0x3C */ f32 rotA;
    /* 0x40 */ f32 rotB;
    /* 0x44 */ u8 unk_44[0x1C];
    /* 0x60 */ f32 scale;
} EffDdtasKaitenWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);

EffEntry *func_8009983c(f32 x, f32 y, f32 z);
void func_800999b0(EffEntry *entry);
void func_800999bc(EffEntry *entry);
void func_80099b64(EffEntry *entry, f32 scale);
void func_80099b70(s32 cameraId, EffEntry *entry);

EffEntry *func_8009983c(f32 x, f32 y, f32 z) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "ddtas_kaiten";
    EffDdtasKaitenWork *wp = (EffDdtasKaitenWork *)__memAlloc(4, sizeof(EffDdtasKaitenWork));
    entry->userWork = wp;
    entry->mainFunc = func_800999bc;
    entry->flags |= 2;

    wp->handleA[0] = func_8005fc64("ddtas_kaiten", "A1");
    wp->handleA[1] = func_8005fc64("ddtas_kaiten", "A2");
    wp->handleA[2] = func_8005fc64("ddtas_kaiten", "A3");
    wp->handleB[0] = func_8005fc64("ddtas_kaiten", "B1");
    wp->handleB[1] = func_8005fc64("ddtas_kaiten", "B2");
    wp->handleB[2] = func_8005fc64("ddtas_kaiten", "B3");

    wp->state = 0;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->rotA = 0.0f;
    wp->rotB = 180.0f;
    wp->timer = 0;
    wp->duration[0] = func_8005fe84(wp->handleA[0]);
    wp->duration[1] = func_8005fe84(wp->handleA[1]);
    wp->duration[2] = func_8005fe84(wp->handleA[2]);
    wp->endFlag = 0;
    ((void (*)(void *))func_80063198)(wp->unk_44);
    wp->scale = 1.0f;
    return entry;
}

void func_800999b0(EffEntry *entry) {
    EffDdtasKaitenWork *wp = (EffDdtasKaitenWork *)entry->userWork;
    ((void (*)(void *))func_800631b8)(wp->unk_44);
}

void func_800999bc(EffEntry *entry) {
    EffDdtasKaitenWork *wp = (EffDdtasKaitenWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        wp->endFlag = 1;
    }

    switch (wp->state) {
        case 0:
            if (wp->timer > wp->duration[0]) {
                wp->timer = 0;
                wp->state++;
            }
            break;
        case 1:
            if (wp->timer > wp->duration[1]) {
                wp->timer = 0;
                if (wp->endFlag != 0) {
                    wp->state++;
                }
            }
            break;
        case 2:
            if (wp->timer > wp->duration[2]) {
                effDelete(entry);
                return;
            }
            break;
    }

    wp->rotA += 9.0f;
    wp->rotB += 9.0f;
    wp->timer++;

    f32 sx, sy, rx, ry;
    ((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(
        wp->unk_44, 1, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sx, &sy, 0, &rx, &ry, 0.0f, 0.0f);

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_80099b70, entry);
}

void func_80099b64(EffEntry *entry, f32 scale) {
    EffDdtasKaitenWork *wp = (EffDdtasKaitenWork *)entry->userWork;
    wp->scale = scale;
}

void func_80099b70(s32 cameraId, EffEntry *entry) {
    (void)cameraId;
    EffDdtasKaitenWork *wp = (EffDdtasKaitenWork *)entry->userWork;
    Mtx34 baseMtx;
    Mtx34 tmp;

    PSMTXTrans(baseMtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(baseMtx, tmp, baseMtx);

    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'y', wp->rotA * 0.017453292f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(baseMtx, tmp, tmp);
    func_8005f82c(wp->handleA[wp->state], tmp, (f32)(wp->timer - 1));

    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'y', wp->rotB * 0.017453292f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(baseMtx, tmp, tmp);
    func_8005f82c(wp->handleB[wp->state], tmp, (f32)(wp->timer - 1));
}

}
