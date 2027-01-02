#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/dispdrv.h>
#include <spm/camdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
    /* 0x14 */ s32 handleA;
    /* 0x18 */ s32 handleB;
    /* 0x1C */ s32 handleC;
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 duration;
    /* 0x28 */ s32 phase;
    /* 0x2C */ u8 unk_2c[0x1C];
    /* 0x48 */ u8 fading;
    /* 0x49 */ u8 pad_49[3];
    /* 0x4C */ f32 alpha;
    /* 0x50 */ s32 type;
} EffJigenParalysisWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);
extern void func_8005fab0(GXColor *);

EffEntry *func_8009d498(s32 type, f32 x, f32 y, f32 z);
void func_8009d61c(EffEntry *entry);
void func_8009d818(s32 cameraId, EffEntry *entry);
void func_8009d8f8(s32 cameraId, EffEntry *entry);

EffEntry *func_8009d498(s32 type, f32 x, f32 y, f32 z) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "jigen_paralysis";
    EffJigenParalysisWork *wp = (EffJigenParalysisWork *)__memAlloc(4, sizeof(EffJigenParalysisWork));
    entry->userWork = wp;
    entry->mainFunc = func_8009d61c;
    entry->flags |= 2;

    wp->type = type;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scaleX = 1.0f;
    wp->scaleY = 1.0f;

    wp->handleA = func_8005fc64("jigen_paralysis", "A");
    wp->handleB = func_8005fc64("jigen_paralysis", "B");
    wp->handleC = func_8005fc64("jigen_paralysis", "C1");

    if (type == 0 || type == 2) {
        wp->duration = func_8005fe84(wp->handleA);
        if (wp->duration < func_8005fe84(wp->handleB)) {
            wp->duration = func_8005fe84(wp->handleB);
        }
    } else {
        wp->duration = func_8005fe84(wp->handleC);
    }

    ((void (*)(void *))func_80063198)(wp->unk_2c);
    if (type == 1) {
        ((void (*)(void *))func_800631ac)(wp->unk_2c);
    }
    wp->phase = 0;
    wp->fading = 0;
    wp->alpha = 1.0f;
    return entry;
}

void func_8009d61c(EffEntry *entry) {
    EffJigenParalysisWork *wp = (EffJigenParalysisWork *)entry->userWork;
    if (wp->type == 0 || wp->type == 2) {
        if (entry->flags & 4) {
            entry->flags &= ~4;
            effDelete(entry);
            return;
        }
        if (wp->timer > wp->duration) {
            effDelete(entry);
            return;
        }
    } else {
        if (entry->flags & 4) {
            entry->flags &= ~4;
            wp->fading = 1;
        }
        if (wp->fading != 0) {
            wp->alpha -= 1.0f / 60.0f;
            if (wp->alpha < 0.0f) {
                effDelete(entry);
                return;
            }
        }
        switch (wp->phase) {
            case 0:
                if (wp->timer > wp->duration) {
                    wp->handleC = func_8005fc64("jigen_paralysis", "C2");
                    wp->timer = 0;
                    wp->phase++;
                }
                break;
        }
    }

    f32 rx, ry;
    ((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(
        wp->unk_2c, 1, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &wp->scaleX, &wp->scaleY, 0, &rx, &ry, 0.0f, 0.5f);
    if (wp->scaleX > wp->scaleY) {
        wp->scaleX = wp->scaleY;
    } else {
        wp->scaleY = wp->scaleX;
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

    DispCallback *cb = (wp->type == 0 || wp->type == 2) ? (DispCallback *)func_8009d818 : (DispCallback *)func_8009d8f8;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), cb, entry);
}

void func_8009d818(s32 cameraId, EffEntry *entry) {
    EffJigenParalysisWork *wp = (EffJigenParalysisWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 camRot;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(camRot, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, camRot, mtx);

    if (wp->type == 0) {
        func_8005f82c(wp->handleB, mtx, (f32)(wp->timer - 1));
    }
    func_8005f82c(wp->handleA, mtx, (f32)(wp->timer - 1));
}

void func_8009d8f8(s32 cameraId, EffEntry *entry) {
    (void)cameraId;
    EffJigenParalysisWork *wp = (EffJigenParalysisWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scaleX, wp->scaleY, wp->scaleX);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    GXColor col2;
    GXColor col = { 0xFF, 0xFF, 0xFF, 0x00 };
    col.a = (u8)(255.0f * wp->alpha);
    col2 = col;
    func_8005fab0(&col2);
    func_8005f82c(wp->handleC, mtx, (f32)(wp->timer - 1));
    GXColor white = { 0xFF, 0xFF, 0xFF, 0xFF };
    func_8005fab0(&white);
}

}
