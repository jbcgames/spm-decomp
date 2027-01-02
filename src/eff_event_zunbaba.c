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
    /* 0x00 */ s32 type;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ void * handleA;
    /* 0x14 */ void * handleB;
    /* 0x18 */ void * handleC;
    /* 0x1C */ s32 maxTimer;
    /* 0x20 */ s32 timer;
} EffEventZunbabaWork;

EffEntry * func_800a0210(s32 type, f32 x, f32 y, f32 z);
void func_800a0310(EffEntry * entry);
void func_800a03bc(s32 cameraId, void * param);

EffEntry * func_800a0210(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "event_zunbaba";
    EffEventZunbabaWork * wp = (EffEventZunbabaWork *)__memAlloc(HEAP_EFFECT, sizeof(EffEventZunbabaWork));
    entry->userWork = wp;
    entry->mainFunc = func_800a0310;
    entry->flags |= 2;
    wp->handleA = func_8005fc64("event_zunbaba", "A");
    wp->handleB = func_8005fc64("event_zunbaba", "B");
    wp->handleC = func_8005fc64("event_zunbaba", "C");
    wp->x = x;
    wp->y = y;
    wp->z = z;
    wp->type = type;
    wp->maxTimer = func_8005fe84((u32)wp->handleA | 0xFFFF);
    wp->timer = 0;
    return entry;
}

void func_800a0310(EffEntry * entry) {
    EffEventZunbabaWork * wp = (EffEventZunbabaWork *)entry->userWork;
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
    pos.x = wp->x;
    pos.y = wp->y;
    pos.z = wp->z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_800a03bc, entry);
}

void func_800a03bc(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffEventZunbabaWork * wp = (EffEventZunbabaWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 rotY;
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx, wp->x, wp->y, wp->z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    if (wp->type == 0) {
        func_8005f82c(wp->handleA, mtx, (f32)(wp->timer - 1));
    } else {
        func_8005f82c(wp->handleB, mtx, (f32)(wp->timer - 1));
        func_8005fbe4(1);
        func_8005f82c(wp->handleC, mtx, (f32)(wp->timer - 1));
        func_8005fbe4(0);
    }
}

}
