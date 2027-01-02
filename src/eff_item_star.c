#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/dispdrv.h>
#include <spm/camdrv.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 vx;
    /* 0x0C */ f32 vy;
} EffItemStarParticle;

typedef struct {
    /* 0x00 */ s32 pad_00;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ f32 scale;
    /* 0x14 */ f32 rotZ;
    /* 0x18 */ s32 handle;
    /* 0x1C */ s32 duration;
    /* 0x20 */ s32 timer;
    /* 0x24 */ EffItemStarParticle particles[5];
} EffItemStarWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);
extern void func_8005fb68(s32);

EffEntry *func_800a43e8(f32 x, f32 y, f32 z, f32 scale);
void func_800a4554(EffEntry *entry);
void func_800a46e4(s32 cameraId, EffEntry *entry);

EffEntry *func_800a43e8(f32 x, f32 y, f32 z, f32 scale) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "item_blizzardSub1";
    EffItemStarWork *wp = (EffItemStarWork *)__memAlloc(4, sizeof(EffItemStarWork));
    entry->userWork = wp;
    entry->mainFunc = func_800a4554;
    entry->flags |= 2;

    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = scale;
    wp->rotZ = 0.0f;
    wp->handle = func_8005fc64("item_star", "D");
    wp->duration = func_8005fe84(wp->handle);
    wp->timer = 0;

    for (s32 i = 0; i < 5; i++) {
        wp->particles[i].x = 0.0f;
        wp->particles[i].y = 0.0f;
        wp->particles[i].vx = 2.0f * (frand(3.0f) - 1.5f);
        wp->particles[i].vy = 0.6f * (3.0f + frand(2.0f));
    }
    return entry;
}

void func_800a4554(EffEntry *entry) {
    EffItemStarWork *wp = (EffItemStarWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    if (wp->timer > wp->duration) {
        effDelete(entry);
        return;
    }

    for (s32 i = 0; i < 5; i++) {
        wp->particles[i].x += wp->particles[i].vx;
        wp->particles[i].y += wp->particles[i].vy;
        wp->particles[i].vy -= 0.1f;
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
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_800a46e4, entry);
}

void func_800a46e4(s32 cameraId, EffEntry *entry) {
    EffItemStarWork *wp = (EffItemStarWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 drawMtx;
    Mtx34 camRot;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(camRot, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, camRot, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, 10.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'z', 0.017453292f * wp->rotZ);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    func_8005fb68(0);
    for (s32 i = 0; i < 5; i++) {
        PSMTXTrans(tmp, wp->particles[i].x, wp->particles[i].y, 0.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, drawMtx);
        func_8005f82c(wp->handle, drawMtx, (f32)(wp->timer - 1));
    }
    func_8005fb68(-1);
}

}
