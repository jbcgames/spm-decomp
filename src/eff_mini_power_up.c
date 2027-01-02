#include <common.h>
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
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 maxTimer;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ void * handle;
} EffMiniPowerUpWork;

EffEntry * func_8024e630(s32 unk14, f32 x, f32 y, f32 z);
void func_8024e708(EffEntry * entry, f32 x, f32 y, f32 z);
void func_8024e71c(EffEntry * entry);
void func_8024e760(s32 cameraId, void * param);

EffEntry * func_8024e630(s32 unk14, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "mini_power_up";
    EffMiniPowerUpWork * wp = (EffMiniPowerUpWork *)__memAlloc(HEAP_EFFECT, sizeof(EffMiniPowerUpWork));
    entry->userWork = wp;
    entry->mainFunc = func_8024e71c;
    entry->flags |= 2;
    wp->unk14 = unk14;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->handle = func_8005fc64("mini_power_up", "A");
    wp->timer = 0;
    wp->maxTimer = func_8005fe84();
    return entry;
}

void func_8024e708(EffEntry * entry, f32 x, f32 y, f32 z) {
    EffMiniPowerUpWork * wp = (EffMiniPowerUpWork *)entry->userWork;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
}

void func_8024e71c(EffEntry * entry) {
    EffMiniPowerUpWork * wp = (EffMiniPowerUpWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    wp->timer++;
    dispEntry(11, 4, 800.0f, func_8024e760, entry);
}

void func_8024e760(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffMiniPowerUpWork * wp = (EffMiniPowerUpWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXScale(tmp, 2.0f, 2.0f, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
