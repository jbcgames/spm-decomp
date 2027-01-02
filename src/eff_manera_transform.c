#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);

typedef struct {
    /* 0x00 */ void * h0;
    /* 0x04 */ s32 maxTimer;
    /* 0x08 */ s32 timer;
    /* 0x0C */ Vec3 pos;
} EffManeraTransformWork;

EffEntry * func_80250900(f32 x, f32 y, f32 z);
void func_802509f0(EffEntry * entry);
void func_80250a78(s32 cameraId, void * param);

EffEntry * func_80250900(f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "manera_transform";
    EffManeraTransformWork * wp = (EffManeraTransformWork *)__memAlloc(HEAP_EFFECT, sizeof(EffManeraTransformWork));
    entry->userWork = wp;
    entry->mainFunc = func_802509f0;
    entry->flags |= 2;
    wp->h0 = func_8005fc64("manera_transform", "A");
    wp->maxTimer = func_8005fe84();
    Vec3 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    wp->pos = pos;
    return entry;
}

void func_802509f0(EffEntry * entry) {
    EffManeraTransformWork * wp = (EffManeraTransformWork *)entry->userWork;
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
    Vec3 pos;
    dispEntry(CAM_ID_3D, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&pos), func_80250a78, entry);
}

void func_80250a78(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffManeraTransformWork * wp = (EffManeraTransformWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 rotY;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    func_8005f82c(wp->h0, mtx, (f32)(wp->timer - 1));
}

}
