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
    /* 0x0C */ s32 type;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 maxTimer;
    /* 0x18 */ void * handle;
} EffEventFlashWork;

EffEntry * func_800bd378(s32 type, f32 x, f32 y, f32 z);
void func_800bd480(EffEntry * entry);
void func_800bd538(s32 cameraId, void * param);

EffEntry * func_800bd378(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "event_flash";
    EffEventFlashWork * wp = (EffEventFlashWork *)__memAlloc(HEAP_EFFECT, sizeof(EffEventFlashWork));
    entry->userWork = wp;
    entry->mainFunc = func_800bd480;
    entry->flags |= 2;
    wp->type = type;
    Vec3 pos = { x, y, z };
    wp->pos = pos;
    wp->handle = func_8005fc64("dimension", "E");
    wp->maxTimer = func_8005fe84();
    wp->timer = 0;
    return entry;
}

void func_800bd480(EffEntry * entry) {
    EffEventFlashWork * wp = (EffEventFlashWork *)entry->userWork;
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
    if (wp->type == 1) {
        dispEntry(CAM_ID_2D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_800bd538, entry);
    } else {
        dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_800bd538, entry);
    }
}

void func_800bd538(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffEventFlashWork * wp = (EffEventFlashWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 rotY;
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
