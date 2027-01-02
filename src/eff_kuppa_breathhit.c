#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void * handle);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern void func_8005fb68(s32 param);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 maxTimer;
    /* 0x18 */ void * handle;
    /* 0x1C */ f32 rotZ;
    /* 0x20 */ f32 scale;
} EffKuppaBreathhitWork;

EffEntry * func_80250e78(s32 unk0, f32 x, f32 y, f32 z, f32 scale);
void func_80250f90(EffEntry * entry);
void func_8025103c(s32 cameraId, void * param);

EffEntry * func_80250e78(s32 unk0, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "kuppa_breathhit";
    EffKuppaBreathhitWork * wp = (EffKuppaBreathhitWork *)__memAlloc(HEAP_EFFECT, sizeof(EffKuppaBreathhitWork));
    entry->userWork = wp;
    entry->mainFunc = func_80250f90;
    entry->flags |= 2;
    wp->unk0 = unk0;
    wp->handle = func_8005fc64("kuppa_breathhit", "A");
    wp->timer = 0;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->rotZ = frand(360.0f);
    wp->maxTimer = func_8005fe84(wp->handle);
    wp->scale = scale;
    return entry;
}

void func_80250f90(EffEntry * entry) {
    EffKuppaBreathhitWork * wp = (EffKuppaBreathhitWork *)entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_8025103c, entry);
}

void func_8025103c(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffKuppaBreathhitWork * wp = (EffKuppaBreathhitWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 rotY;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, 10.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(tmp, 'z', wp->rotZ * 0.017453292f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    PSMTXScale(tmp, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005fb68(0);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
    func_8005fb68(-1);
}

}
