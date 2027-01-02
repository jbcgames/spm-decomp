#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern void func_8005fab0(GXColor * color);
extern void func_8005fb68(s32);
extern GXColor func_800611e4(s32);

typedef struct {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 maxTimer;
    /* 0x08 */ s32 type;
    /* 0x0C */ void * handle;
    /* 0x10 */ Vec3 pos;
} EffPureHeartUseWork;

EffEntry * func_800ac9bc(s32 type, f32 x, f32 y, f32 z);
void func_800acaa0(EffEntry * entry);
void func_800acb4c(s32 cameraId, void * param);

EffEntry * func_800ac9bc(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "pure_heart_use";
    EffPureHeartUseWork * wp = (EffPureHeartUseWork *)__memAlloc(HEAP_EFFECT, sizeof(EffPureHeartUseWork));
    entry->userWork = wp;
    entry->mainFunc = func_800acaa0;
    entry->flags |= 2;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->type = type;
    wp->handle = func_8005fc64("heart_use", type < 8 ? "A" : "B");
    wp->timer = 0;
    wp->maxTimer = func_8005fe84();
    return entry;
}

void func_800acaa0(EffEntry * entry) {
    EffPureHeartUseWork * wp = (EffPureHeartUseWork *)entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_800acb4c, entry);
}

void func_800acb4c(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffPureHeartUseWork * wp = (EffPureHeartUseWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 rotY;
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    func_8005fb68(0);
    GXColor col = func_800611e4(wp->type & 7);
    func_8005fab0(&col);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
    GXColor white = { 255, 255, 255, 255 };
    func_8005fab0(&white);
    func_8005fb68(-1);
}

}
