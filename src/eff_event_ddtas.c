#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(u32 handle);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern void func_8005fbe4(s32 mode);

typedef struct {
    /* 0x00 */ void * handleA;
    /* 0x04 */ void * handleB;
    /* 0x08 */ s32 maxTimer;
    /* 0x0C */ s32 timer;
    /* 0x10 */ Vec3 pos;
} EffEventDdtasWork;

EffEntry * func_800b357c(f32 x, f32 y, f32 z);
void func_800b3684(EffEntry * entry);
void func_800b3734(s32 cameraId, void * param);
void func_800b37e4(s32 cameraId, void * param);

EffEntry * func_800b357c(f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "event_ddtas";
    EffEventDdtasWork * wp = (EffEventDdtasWork *)__memAlloc(HEAP_EFFECT, sizeof(EffEventDdtasWork));
    entry->userWork = wp;
    entry->mainFunc = func_800b3684;
    entry->flags |= 2;
    wp->handleA = func_8005fc64("event_ddtas", "A");
    wp->handleB = func_8005fc64("event_ddtas", "B");
    wp->maxTimer = func_8005fe84((u32)wp->handleA | 0xFFFF);
    Vec3 pos = { x, y, z };
    wp->pos = pos;
    return entry;
}

void func_800b3684(EffEntry * entry) {
    EffEventDdtasWork * wp = (EffEventDdtasWork *)entry->userWork;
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
    dispEntry(CAM_ID_3D, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&pos), func_800b3734, entry);
    dispEntry(CAM_ID_3D, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&pos) - 1.0f, func_800b37e4, entry);
}

void func_800b3734(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffEventDdtasWork * wp = (EffEventDdtasWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 rotY;
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    func_8005fbe4(1);
    func_8005f82c(wp->handleB, mtx, (f32)(wp->timer - 1));
    func_8005fbe4(0);
}

void func_800b37e4(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffEventDdtasWork * wp = (EffEventDdtasWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 rotY;
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    func_8005f82c(wp->handleA, mtx, (f32)(wp->timer - 1));
}

}
