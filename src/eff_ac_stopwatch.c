#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void *);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern void func_8005fab0(GXColor * color);
extern void func_8005fbe4(s32);
extern void func_8005fc3c(s32);

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 maxTimer;
    /* 0x14 */ s32 type;
    /* 0x18 */ void * handle;
} EffAcStopwatchWork;

EffEntry * func_800bdce4(s32 type, f32 x, f32 y, f32 z);
void func_800bddf8(EffEntry * entry);
void func_800bde4c(s32 cameraId, void * param);

EffEntry * func_800bdce4(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "ac_stopwatch";
    EffAcStopwatchWork * wp = (EffAcStopwatchWork *)__memAlloc(HEAP_EFFECT, sizeof(EffAcStopwatchWork));
    entry->userWork = wp;
    entry->mainFunc = func_800bddf8;
    entry->flags |= 2;
    wp->type = type;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    if (type == 0) {
        wp->handle = func_8005fc64("item_stop", "C");
    } else if (type == 1) {
        wp->handle = func_8005fc64("item_biribiri", "C");
    } else {
        wp->handle = func_8005fc64("item_star", "E");
    }
    wp->timer = 0;
    wp->maxTimer = func_8005fe84(wp->handle);
    return entry;
}

void func_800bddf8(EffEntry * entry) {
    EffAcStopwatchWork * wp = (EffAcStopwatchWork *)entry->userWork;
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
    dispEntry(CAM_ID_2D, 4, 800.0f, func_800bde4c, entry);
}

void func_800bde4c(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffAcStopwatchWork * wp = (EffAcStopwatchWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, 2.0f, 2.0f, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    if ((u32)wp->type <= 1) {
        func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
    } else {
        func_8005fbe4(1);
        GXColor col = { 0, 0, 0, 255 };
        func_8005fab0(&col);
        func_8005fc3c(1);
        func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
        GXColor white = { 255, 255, 255, 255 };
        func_8005fab0(&white);
        func_8005fbe4(0);
    }
}

}
