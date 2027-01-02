#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {


extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(u32);
extern void func_8005fb68(s32);
extern void func_8005f82c(s32, Mtx34, f32);

typedef struct {
    s32 type;
    Vec3 pos;
    s32 timer;
    s32 maxTimer;
    s32 handles[5];
    f32 rotZ[4];
} EffDotHitWork;

static const char * lbl_804092b8[5] = {
    "D_100",
    "D_80",
    "D_60",
    "D_40",
    "E",
};

void func_800a4d90(EffEntry * entry);
void func_800a4e3c(s32 cameraId, void * param);

EffEntry * func_800a4c64(s32 type, f32 x, f32 y, f32 z);

EffEntry * func_800a4c64(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "dot_hit";
    EffDotHitWork * wp = (EffDotHitWork *)__memAlloc(HEAP_EFFECT, sizeof(EffDotHitWork));
    entry->userWork = wp;
    entry->mainFunc = func_800a4d90;
    entry->flags |= 2;

    wp->type = type;
    for (s32 i = 0; i < 5; i++) {
        wp->handles[i] = func_8005fc64("dot_hit", lbl_804092b8[i]);
    }
    wp->timer = 0;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->maxTimer = func_8005fe84((u32)wp->handles[0] | 0xFFFF);
    for (s32 i = 0; i < 4; i++) {
        wp->rotZ[i] = frand(360.0f);
    }
    return entry;
}

void func_800a4d90(EffEntry * entry) {
    EffDotHitWork * wp = (EffDotHitWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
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
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_800a4e3c, entry);
}

void func_800a4e3c(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffDotHitWork * wp = (EffDotHitWork *)entry->userWork;
    Mtx34 mtx3;
    Mtx34 mtx2;
    Mtx34 mtx1;

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx1, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx3, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx3, mtx1, mtx3);
    PSMTXTrans(mtx2, 0.0f, 0.0f, 10.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx3, mtx2, mtx3);

    func_8005fb68(0);
    func_8005f82c(wp->handles[4], mtx3, (f32)(wp->timer - 1));
    for (s32 i = 0; i < 4; i++) {
        ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx2, 'z', 0.017453292f * wp->rotZ[i]);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx3, mtx2, mtx2);
        func_8005f82c(wp->handles[i], mtx2, (f32)(wp->timer - 1));
    }
    func_8005fb68(-1);
}

}
