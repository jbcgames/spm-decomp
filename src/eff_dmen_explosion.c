#include <common.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

typedef struct EffDmenExplosionWork {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ Vec3 scale;
    /* 0x18 */ s32 handleA;
    /* 0x1C */ s32 handleB;
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 duration;
    /* 0x28 */ Vec3 rot[2];
    /* 0x40 */ f32 rotB;
} EffDmenExplosionWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);

EffEntry *func_8009f888(f32 x, f32 y, f32 z, f32 scale);
void func_8009fa34(EffEntry *entry);
void func_8009fae0(s32 cameraId, EffEntry *entry);

EffEntry *func_8009f888(f32 x, f32 y, f32 z, f32 scale) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "dmen_explosion";
    EffDmenExplosionWork *wp = (EffDmenExplosionWork *)__memAlloc(4, sizeof(EffDmenExplosionWork));
    entry->userWork = wp;
    entry->mainFunc = func_8009fa34;
    entry->flags |= 2;

    wp->handleA = func_8005fc64("dmen_explosion", "A");
    wp->handleB = func_8005fc64("dmen_explosion", "B");
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale.z = scale;
    wp->scale.y = scale;
    wp->scale.x = scale;

    wp->rot[0].x = frand(360.0f);
    wp->rot[0].y = frand(360.0f);
    wp->rot[0].z = frand(360.0f);
    wp->rot[1].x = frand(360.0f);
    wp->rot[1].y = frand(360.0f);
    if (irand(1) != 0) {
        wp->rot[1].x *= -1.0f;
    }
    if (irand(1) != 0) {
        wp->rot[1].y *= -1.0f;
    }
    wp->rot[1].z = frand(360.0f);
    wp->rotB = frand(360.0f);

    wp->timer = 0;
    wp->duration = func_8005fe84((s32)((u32)wp->handleA | 0xFFFF));
    return entry;
}

void func_8009fa34(EffEntry *entry) {
    EffDmenExplosionWork *wp = (EffDmenExplosionWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    if (wp->timer > wp->duration) {
        effDelete(entry);
        return;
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
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_8009fae0, entry);
}

void func_8009fae0(s32 cameraId, EffEntry *entry) {
    (void)cameraId;
    EffDmenExplosionWork *wp = (EffDmenExplosionWork *)entry->userWork;
    Mtx34 baseMtx;
    Mtx34 tmp;
    Mtx34 drawMtx;

    PSMTXTrans(baseMtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale.x, wp->scale.y, wp->scale.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(baseMtx, tmp, baseMtx);

    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'y', wp->rotB * 0.017453292f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(baseMtx, tmp, drawMtx);
    func_8005f82c(wp->handleB, drawMtx, (f32)(wp->timer - 1));

    for (s32 i = 0; i < 2; i++) {
        ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'z', wp->rot[i].z * 0.017453292f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(baseMtx, tmp, drawMtx);
        ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'x', wp->rot[i].x * 0.017453292f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(drawMtx, tmp, drawMtx);
        ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'y', wp->rot[i].y * 0.017453292f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(drawMtx, tmp, drawMtx);
        func_8005f82c(wp->handleA, drawMtx, (f32)(wp->timer - 1));
    }
}

}
