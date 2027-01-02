#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(u32 handle);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 scaleX;
    /* 0x14 */ f32 scaleY;
    /* 0x18 */ f32 rotZ;
    /* 0x1C */ s32 timer;
    /* 0x20 */ s32 maxTimer;
    /* 0x24 */ void * handle;
    /* 0x28 */ u8 unk_28[0x1C];
} EffSpmSpindashWork;

EffEntry * func_800970ac(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_800971cc(EffEntry * entry);
void func_800971d8(EffEntry * entry);
void func_800972d0(s32 cameraId, void * param);

EffEntry * func_800970ac(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "spm_spindash";
    EffSpmSpindashWork * wp = (EffSpmSpindashWork *)__memAlloc(HEAP_EFFECT, sizeof(EffSpmSpindashWork));
    entry->userWork = wp;
    entry->mainFunc = func_800971d8;
    entry->flags |= 2;
    wp->type = type;
    wp->handle = func_8005fc64("spindash", NULL);
    wp->timer = 0;
    wp->x = x;
    wp->y = y;
    wp->z = z;
    wp->rotZ = 0.0f;
    wp->scaleX = scale;
    wp->scaleY = scale;
    wp->maxTimer = func_8005fe84((u32)wp->handle | 0xFFFF);
    ((void (*)(void *))func_80063198)(wp->unk_28);
    return entry;
}

void func_800971cc(EffEntry * entry) {
    EffSpmSpindashWork * wp = (EffSpmSpindashWork *)entry->userWork;
    ((void (*)(void *))func_800631ac)(wp->unk_28);
}

void func_800971d8(EffEntry * entry) {
    EffSpmSpindashWork * wp = (EffSpmSpindashWork *)entry->userWork;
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
    f32 rx;
    ((void (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, f32, f32, s32, f32 *, f32 *))func_80061eb8)(
        wp->unk_28, 1, &wp->x, &wp->y, &wp->z, 0, &wp->scaleX, &wp->scaleY, 0.0f, 0.0f, 0, &rx, &wp->rotZ);
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->x;
    pos.y = wp->y;
    pos.z = wp->z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_800972d0, entry);
}

void func_800972d0(s32, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffSpmSpindashWork * wp = (EffSpmSpindashWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->x, wp->y, wp->z);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scaleX, wp->scaleY, wp->scaleX);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(tmp, 'z', 0.017453292f * wp->rotZ);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
