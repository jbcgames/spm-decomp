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
extern void func_8005fb68(s32 param);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 maxTimer;
    /* 0x18 */ void * handle;
    /* 0x1C */ f32 rotZ;
} EffBarrierHitWork;

EffEntry * func_802500b0(s32 unk0, f32 x, f32 y, f32 z);
void func_802501b0(EffEntry * entry);
void func_8025025c(s32 cameraId, void * param);

EffEntry * func_802500b0(s32 unk0, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "barrier_hit";
    EffBarrierHitWork * wp = (EffBarrierHitWork *)__memAlloc(HEAP_EFFECT, sizeof(EffBarrierHitWork));
    entry->userWork = wp;
    entry->mainFunc = func_802501b0;
    entry->flags |= 2;
    wp->unk0 = unk0;
    wp->handle = func_8005fc64("barrier_hit", "A");
    wp->timer = 0;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->rotZ = frand(360.0f);
    wp->maxTimer = func_8005fe84(wp->handle);
    return entry;
}

void func_802501b0(EffEntry * entry) {
    EffBarrierHitWork * wp = (EffBarrierHitWork *)entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_8025025c, entry);
}

void func_8025025c(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffBarrierHitWork * wp = (EffBarrierHitWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 rotY;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, 10.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(tmp, 'z', wp->rotZ * 0.017453292f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005fb68(0);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
    func_8005fb68(-1);
}

}
