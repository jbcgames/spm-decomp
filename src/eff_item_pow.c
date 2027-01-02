#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {


extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(u32);
extern void func_8005f82c(s32, Mtx34, f32);

typedef struct {
    s32 type;
    Vec3 pos;
    f32 rotZ;
    f32 scale;
    s32 timer;
    s32 maxTimer;
    s32 handle;
    s32 delay;
    u8 unk_28[0x1c];
    bool flip;
} EffItemPowWork;

void func_800a7ea8(EffEntry * entry);
void func_800a8008(s32 cameraId, void * param);

EffEntry * func_800a7d64(s32 type, s32 delay, f32 x, f32 y, f32 z);
void func_800a7e94(EffEntry * entry, s32 delay);

EffEntry * func_800a7d64(s32 type, s32 delay, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "item_pow";
    EffItemPowWork * wp = (EffItemPowWork *)__memAlloc(HEAP_EFFECT, sizeof(EffItemPowWork));
    entry->userWork = wp;
    entry->mainFunc = func_800a7ea8;
    entry->flags |= 2;

    wp->type = type;
    if (type == 0) {
        wp->handle = func_8005fc64("item_pow", NULL);
    } else {
        wp->handle = func_8005fc64("item_slow", NULL);
    }
    wp->timer = 0;
    wp->delay = delay;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = 1.0f;
    wp->rotZ = 0.0f;
    wp->maxTimer = func_8005fe84((u32)wp->handle | 0xFFFF);
    ((void (*)(void *))func_80063198)(&wp->unk_28);
    ((void (*)(void *))func_800631ac)(&wp->unk_28);
    wp->flip = false;
    return entry;
}

void func_800a7e94(EffEntry * entry, s32 delay) {
    EffItemPowWork * wp = (EffItemPowWork *)entry->userWork;
    wp->delay = delay;
    wp->timer = 0;
}

void func_800a7ea8(EffEntry * entry) {
    EffItemPowWork * wp = (EffItemPowWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }
    if (wp->timer > wp->maxTimer) {
        wp->timer = wp->maxTimer;
    }
    f32 sp2c, sp28, sp24, sp20, sp1c, sp18;
    ((void (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(
        &wp->unk_28, 1, &sp2c, &sp28, &sp24, 0, &sp20, &sp1c, 0, &sp18, &wp->rotZ, 0.0f, 0.0f);
    wp->flip = false;
    if ((wp->rotZ == -90.0f || wp->rotZ == 180.0f) && !camCheck3d(CAM_ID_3D)) {
        wp->flip ^= 1;
    }
    if (wp->delay > 0) {
        wp->delay--;
    } else {
        wp->timer++;
    }
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(7, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_800a8008, entry);
}

void func_800a8008(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffItemPowWork * wp = (EffItemPowWork *)entry->userWork;
    Mtx34 mtx3;
    Mtx34 mtx2;
    Mtx34 mtx1;

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx1, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx3, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx3, mtx1, mtx3);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx2, 'z', 0.017453292f * wp->rotZ);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx3, mtx2, mtx3);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(mtx2, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx3, mtx2, mtx3);
    PSMTXTrans(mtx2, 0.0f, 0.0f, 10.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx3, mtx2, mtx3);
    func_8005f82c(wp->handle, mtx3, (f32)(wp->timer - 1));
}

}
