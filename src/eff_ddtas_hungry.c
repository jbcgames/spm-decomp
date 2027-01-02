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
    /* 0x0C */ f32 scale;
    /* 0x10 */ Vec3 pos;
} EffDdtasHungryWork;

EffEntry * func_8025182c(f32 x, f32 y, f32 z, f32 scale);
void func_8025193c(EffEntry * entry);
void func_802519c4(s32 cameraId, void * param);

EffEntry * func_8025182c(f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "ddtas_hungry";
    EffDdtasHungryWork * wp = (EffDdtasHungryWork *)__memAlloc(HEAP_EFFECT, sizeof(EffDdtasHungryWork));
    entry->userWork = wp;
    entry->mainFunc = func_8025193c;
    entry->flags |= 2;
    wp->h0 = func_8005fc64("ddtas_hungry", "A");
    wp->maxTimer = func_8005fe84();
    wp->timer = 0;
    Vec3 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    wp->pos = pos;
    wp->scale = scale;
    return entry;
}

void func_8025193c(EffEntry * entry) {
    EffDdtasHungryWork * wp = (EffDdtasHungryWork *)entry->userWork;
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
    dispEntry(CAM_ID_3D, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_802519c4, entry);
}

void func_802519c4(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffDdtasHungryWork * wp = (EffDdtasHungryWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 rotY;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, 3.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    PSMTXScale(tmp, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->h0, mtx, (f32)(wp->timer - 1));
}

}
