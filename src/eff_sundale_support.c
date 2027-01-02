#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void * handle);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern void func_8005fbe4(s32 param);
extern void func_8005fab0(GXColor * color);
extern void func_8005fc3c(s32 param);

typedef struct {
    /* 0x00 */ void * h0;
    /* 0x04 */ void * h1;
    /* 0x08 */ s32 maxTimer;
    /* 0x0C */ s32 timer;
    /* 0x10 */ Vec3 pos;
} EffSundaleSupportWork;

EffEntry * func_8025115c(f32 x, f32 y, f32 z);
void func_80251264(EffEntry * entry);
void func_8025132c(s32 cameraId, void * param);
void func_80251434(s32 cameraId, void * param);

EffEntry * func_8025115c(f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "sundale_support";
    EffSundaleSupportWork * wp = (EffSundaleSupportWork *)__memAlloc(HEAP_EFFECT, sizeof(EffSundaleSupportWork));
    entry->userWork = wp;
    entry->mainFunc = func_80251264;
    entry->flags |= 2;
    wp->h0 = func_8005fc64("sundale_support", "A");
    wp->h1 = func_8005fc64("sundale_support", "B");
    wp->maxTimer = func_8005fe84((void *)((u32)wp->h0 | 0xFFFF));
    Vec3 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    wp->pos = pos;
    return entry;
}

void func_80251264(EffEntry * entry) {
    EffSundaleSupportWork * wp = (EffSundaleSupportWork *)entry->userWork;
    Vec3 pos = wp->pos;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (wp->timer > wp->maxTimer) {
        effDelete(entry);
        return;
    }
    wp->timer++;
    dispEntry(CAM_ID_3D, 11, ((f32 (*)(Vec3 *))dispCalcZ)(&pos), func_8025132c, entry);
    dispEntry(CAM_ID_3D, 11, ((f32 (*)(Vec3 *))dispCalcZ)(&pos) - 1.0f, func_80251434, entry);
}

void func_8025132c(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffSundaleSupportWork * wp = (EffSundaleSupportWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 rotY;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    func_8005fbe4(1);
    GXColor c1 = {0, 0, 0, 255};
    func_8005fab0(&c1);
    func_8005fc3c(1);
    func_8005f82c(wp->h1, mtx, (f32)(wp->timer - 1));
    GXColor c2 = {255, 255, 255, 255};
    func_8005fab0(&c2);
    func_8005fbe4(0);
}

void func_80251434(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffSundaleSupportWork * wp = (EffSundaleSupportWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 rot;
    Mtx34 res;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    for (s32 i = 0; i < 4; i++) {
        ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rot, 'z', (f32)(i * 90) * 0.017453292f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rot, res);
        func_8005f82c(wp->h0, res, (f32)(wp->timer - 1));
    }
}

}
