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
    /* 0x00 */ void * handle;
    /* 0x04 */ s32 maxTimer;
    /* 0x08 */ s32 timer;
    /* 0x0C */ f32 scale;
    /* 0x10 */ Vec3 pos;
} EffMapBlockDelWork;

EffEntry * func_800b5938(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_800b5a60(EffEntry * entry);
void func_800b5ae8(s32 cameraId, void * param);

EffEntry * func_800b5938(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "map_block_del";
    EffMapBlockDelWork * wp = (EffMapBlockDelWork *)__memAlloc(HEAP_EFFECT, sizeof(EffMapBlockDelWork));
    entry->userWork = wp;
    entry->mainFunc = func_800b5a60;
    entry->flags |= 2;
    wp->handle = func_8005fc64("map_block_del", type == 0 ? "A" : "C");
    wp->maxTimer = func_8005fe84();
    wp->timer = 0;
    Vec3 pos = { x, y, z };
    wp->pos = pos;
    wp->scale = scale;
    return entry;
}

void func_800b5a60(EffEntry * entry) {
    EffMapBlockDelWork * wp = (EffMapBlockDelWork *)entry->userWork;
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
    dispEntry(CAM_ID_3D, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_800b5ae8, entry);
}

void func_800b5ae8(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffMapBlockDelWork * wp = (EffMapBlockDelWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 rotY;
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, 3.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
