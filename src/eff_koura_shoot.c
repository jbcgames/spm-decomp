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
extern const char * const lbl_805adff8[2] __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ f32 scale;
    /* 0x10 */ s32 type;
    /* 0x14 */ s32 timer;
    /* 0x18 */ s32 maxTimer;
    /* 0x1C */ void * handle;
} EffKouraShootWork;

EffEntry * func_800bff18(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_800c0040(EffEntry * entry);
void func_800c00c8(s32 cameraId, void * param);

EffEntry * func_800bff18(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "koura_shoot";
    EffKouraShootWork * wp = (EffKouraShootWork *)__memAlloc(HEAP_EFFECT, sizeof(EffKouraShootWork));
    entry->userWork = wp;
    entry->mainFunc = func_800c0040;
    entry->flags |= 2;
    wp->type = type;
    Vec3 pos = { x, y, z };
    wp->pos = pos;
    wp->scale = scale;
    wp->handle = func_8005fc64("koura_shoot", lbl_805adff8[type]);
    wp->maxTimer = func_8005fe84(wp->handle);
    wp->timer = 0;
    return entry;
}

void func_800c0040(EffEntry * entry) {
    EffKouraShootWork * wp = (EffKouraShootWork *)entry->userWork;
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
    dispEntry(CAM_ID_3D, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_800c00c8, entry);
}

void func_800c00c8(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffKouraShootWork * wp = (EffKouraShootWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 res;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, res);
    func_8005f82c(wp->handle, res, (f32)(wp->timer - 1));
}

}
