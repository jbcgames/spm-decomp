#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void * handle);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ f32 rotZ;
    /* 0x10 */ f32 scale;
    /* 0x14 */ void * handle;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 maxTimer;
    /* 0x20 */ s32 camId;
} EffMiniShotWork;

EffEntry * func_8024f30c(s32 type, s32 camId, f32 x, f32 y, f32 z, f32 scale);
void func_8024f444(EffEntry * entry);
void func_8024f520(s32 cameraId, void * param);
void func_8024f600(s32 cameraId, void * param);

EffEntry * func_8024f30c(s32 type, s32 camId, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "mini_shot";
    EffMiniShotWork * wp = (EffMiniShotWork *)__memAlloc(HEAP_EFFECT, sizeof(EffMiniShotWork));
    entry->userWork = wp;
    entry->mainFunc = func_8024f444;
    entry->flags |= 2;
    wp->handle = func_8005fc64("mini_shot", type == 0 ? "A" : (type == 1 ? "B" : (type == 2 ? "C" : "D")));
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = scale;
    wp->rotZ = frand(360.0f);
    wp->timer = 0;
    wp->maxTimer = func_8005fe84(wp->handle);
    wp->camId = camId;
    return entry;
}

void func_8024f444(EffEntry * entry) {
    EffMiniShotWork * wp = (EffMiniShotWork *)entry->userWork;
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
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    if (wp->camId == 11) {
        ((void (*)(s32, s32, f32, DispCallback *, void *))dispEntry)(wp->camId, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_8024f600, entry);
    } else {
        ((void (*)(s32, s32, f32, DispCallback *, void *))dispEntry)(wp->camId, 4, 800.0f, func_8024f520, entry);
    }
}

void func_8024f520(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffMiniShotWork * wp = (EffMiniShotWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXScale(tmp, 2.0f, 2.0f, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    PSMTXScale(tmp, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(tmp, 'z', wp->rotZ * 0.017453292f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

void func_8024f600(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffMiniShotWork * wp = (EffMiniShotWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 rotY;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    PSMTXScale(tmp, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(tmp, 'z', wp->rotZ * 0.017453292f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
