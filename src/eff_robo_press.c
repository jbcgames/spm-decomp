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
extern void func_8005fb5c(s32);

typedef struct {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 maxTimer;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ Vec3 pos;
    /* 0x18 */ void * handle;
} EffRoboPressWork;

EffEntry * func_80099600(f32 x, f32 y, f32 z);
void func_800996cc(EffEntry * entry);
void func_80099778(s32 cameraId, void * param);

EffEntry * func_80099600(f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "robo_press";
    EffRoboPressWork * wp = (EffRoboPressWork *)__memAlloc(HEAP_EFFECT, sizeof(EffRoboPressWork));
    entry->userWork = wp;
    entry->mainFunc = func_800996cc;
    entry->flags |= 2;
    wp->handle = func_8005fc64("robo_press", "A");
    wp->unk_08 = 0;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->timer = 0;
    wp->maxTimer = func_8005fe84();
    return entry;
}

void func_800996cc(EffEntry * entry) {
    EffRoboPressWork * wp = (EffRoboPressWork *)entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_80099778, entry);
}

void func_80099778(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffRoboPressWork * wp = (EffRoboPressWork *)entry->userWork;
    Mtx34 mtx;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    func_8005fb5c(1);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
    func_8005fb5c(2);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
    func_8005fb5c(-1);
}

}
