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
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
    /* 0x14 */ s32 timer;
    /* 0x18 */ s32 maxTimer;
    /* 0x1C */ s32 unk1c;
    /* 0x20 */ void * handle;
    /* 0x24 */ s32 camId;
} EffMiniWaterWork;

EffEntry * func_802544b0(s32 unk1c, s32 camId, f32 x, f32 y, f32 z, f32 scaleX, f32 scaleY);
void func_80254580(EffEntry * entry);
void func_8025465c(s32 cameraId, void * param);
void func_80254714(s32 cameraId, void * param);

EffEntry * func_802544b0(s32 unk1c, s32 camId, f32 x, f32 y, f32 z, f32 scaleX, f32 scaleY) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "mini_water";
    EffMiniWaterWork * wp = (EffMiniWaterWork *)__memAlloc(HEAP_EFFECT, sizeof(EffMiniWaterWork));
    entry->userWork = wp;
    entry->mainFunc = func_80254580;
    entry->flags |= 2;
    wp->unk1c = unk1c;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scaleX = scaleX;
    wp->scaleY = scaleY;
    wp->handle = func_8005fc64("mini_water", "A");
    wp->timer = 0;
    wp->maxTimer = func_8005fe84();
    wp->camId = camId;
    return entry;
}

void func_80254580(EffEntry * entry) {
    EffMiniWaterWork * wp = (EffMiniWaterWork *)entry->userWork;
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
    if (wp->camId != 11) {
        ((void (*)(s32, s32, f32, DispCallback *, void *))dispEntry)(wp->camId, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_80254714, entry);
    } else {
        ((void (*)(s32, s32, f32, DispCallback *, void *))dispEntry)(wp->camId, 4, 800.0f, func_8025465c, entry);
    }
}

void func_8025465c(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffMiniWaterWork * wp = (EffMiniWaterWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXScale(tmp, 2.0f, 2.0f, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    PSMTXScale(tmp, wp->scaleX, wp->scaleY, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

void func_80254714(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffMiniWaterWork * wp = (EffMiniWaterWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 rotY;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    PSMTXScale(tmp, wp->scaleX, wp->scaleY, wp->scaleX);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
