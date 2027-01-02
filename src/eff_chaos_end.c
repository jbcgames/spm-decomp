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
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ void * handle;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 maxTimer;
} EffChaosEndWork;

EffEntry * func_8024fec4(f32 x, f32 y, f32 z);
void func_8024ff8c(EffEntry * entry);
void func_80250040(s32 cameraId, void * param);

EffEntry * func_8024fec4(f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "chaos_end";
    EffChaosEndWork * wp = (EffChaosEndWork *)__memAlloc(HEAP_EFFECT, sizeof(EffChaosEndWork));
    entry->userWork = wp;
    entry->mainFunc = func_8024ff8c;
    entry->flags |= 2;
    wp->handle = func_8005fc64("chaos_end", "C");
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->timer = 0;
    wp->maxTimer = func_8005fe84();
    return entry;
}

void func_8024ff8c(EffEntry * entry) {
    EffChaosEndWork * wp = (EffChaosEndWork *)entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, 10.0f + ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_80250040, entry);
}

void func_80250040(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffChaosEndWork * wp = (EffChaosEndWork *)entry->userWork;
    Mtx34 mtx;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
