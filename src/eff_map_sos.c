#include <common.h>
#include <msl/math.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {


extern s32 func_8005fc64(const char *, const char *);
extern void func_8005fab0(GXColor *);
extern void func_8005f82c(s32, Mtx34, f32);

typedef struct {
    Vec3 pos;
    Vec3 vel;
    s32 type;
    s32 timer;
    s32 maxTimer;
    s32 handle;
} EffMapSosWork;

void func_800bd768(EffEntry * entry);
void func_800bd824(s32 cameraId, void * param);

EffEntry * func_800bd5d8(s32 type, f32 x, f32 y, f32 z);

EffEntry * func_800bd5d8(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "map_sos";
    EffMapSosWork * wp = (EffMapSosWork *)__memAlloc(HEAP_EFFECT, sizeof(EffMapSosWork));
    entry->userWork = wp;
    entry->mainFunc = func_800bd768;
    entry->flags |= 2;

    wp->type = type;
    Vec3 pos = { x, y, z };
    wp->pos = pos;
    wp->vel.x = marioGetPtr()->position.x - wp->pos.x;
    wp->vel.y = marioGetPtr()->position.y - wp->pos.y;
    wp->vel.z = marioGetPtr()->position.z - wp->pos.z;
    f32 magSq = wp->vel.z * wp->vel.z + (wp->vel.x * wp->vel.x + wp->vel.y * wp->vel.y);
    if (magSq) {
        f32 mag = (f32)sqrt(magSq);
        wp->vel.x /= mag;
        wp->vel.y /= mag;
        wp->vel.z /= mag;
    }
    wp->handle = func_8005fc64("map_SOS", "A");
    wp->maxTimer = 1400;
    wp->timer = 0;
    return entry;
}

void func_800bd768(EffEntry * entry) {
    EffMapSosWork * wp = (EffMapSosWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }
    if (wp->timer > wp->maxTimer) {
        effDelete(entry);
        return;
    }
    wp->pos.x += wp->vel.x;
    wp->pos.y += wp->vel.y;
    wp->pos.z += wp->vel.z;
    wp->timer++;
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_800bd824, entry);
}

void func_800bd824(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffMapSosWork * wp = (EffMapSosWork *)entry->userWork;
    Mtx34 mtx2;
    Mtx34 mtx1;

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx1, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx2, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx2, mtx1, mtx2);

    if (wp->timer + 62 >= wp->maxTimer) {
        s32 alpha = (u8)((wp->maxTimer + 1) - wp->timer) * 4;
        if (alpha <= 0) {
            return;
        }
        if (alpha >= 255) {
            alpha = 255;
        }
        GXColor colCopy;
        GXColor col1 = { 255, 255, 255, 0 };
        col1.a = (u8)alpha;
        *(u32 *)&colCopy = *(u32 *)&col1;
        func_8005fab0(&colCopy);
        func_8005f82c(wp->handle, mtx2, (f32)(wp->timer - 1));
        GXColor col2 = { 255, 255, 255, 255 };
        func_8005fab0(&col2);
    } else {
        func_8005f82c(wp->handle, mtx2, (f32)(wp->timer - 1));
    }
}

}
