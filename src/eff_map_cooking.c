#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void *);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern const char * const lbl_80409c80[];

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ s32 type;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 maxTimer;
    /* 0x18 */ void * handle;
} EffMapCookingWork;

EffEntry * func_800bdf8c(s32 type, f32 x, f32 y, f32 z);
void func_800be10c(EffEntry * entry);
void func_800be1c4(s32 cameraId, void * param);

EffEntry * func_800bdf8c(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "map_cooking";
    EffMapCookingWork * wp = (EffMapCookingWork *)__memAlloc(HEAP_EFFECT, sizeof(EffMapCookingWork));
    entry->userWork = wp;
    entry->mainFunc = func_800be10c;
    entry->flags |= 2;
    wp->type = type;
    Vec3 pos = { x, y, z };
    wp->pos = pos;
    wp->handle = func_8005fc64("map_cooking", lbl_80409c80[type]);
    wp->maxTimer = func_8005fe84(wp->handle);
    wp->timer = 0;
    if (type == 1) {
        EffEntry * entry2 = effEntry();
        *(const char **)entry2->unknown_0x14 = "map_cooking";
        EffMapCookingWork * wp2 = (EffMapCookingWork *)__memAlloc(HEAP_EFFECT, sizeof(EffMapCookingWork));
        entry2->userWork = wp2;
        entry2->mainFunc = func_800be10c;
        entry2->flags |= 2;
        wp2->type = 0;
        Vec3 pos2 = { x, y, z };
        wp2->pos = pos2;
        wp2->handle = func_8005fc64("map_cooking", lbl_80409c80[0]);
        wp2->maxTimer = func_8005fe84(wp2->handle);
        wp2->timer = 0;
    }
    return entry;
}

void func_800be10c(EffEntry * entry) {
    EffMapCookingWork * wp = (EffMapCookingWork *)entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, (f32)wp->type + ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_800be1c4, entry);
}

void func_800be1c4(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffMapCookingWork * wp = (EffMapCookingWork *)entry->userWork;
    Mtx34 mtx;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
