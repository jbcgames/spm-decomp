#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {


extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(u32);
extern void func_8005fbe4(s32);
extern void func_8005fc3c(s32);
extern void func_8005fab0(GXColor *);
extern void func_8005f82c(s32, Mtx34, f32);
extern void effSpmConfetti(s32, s32);
extern void func_800c7944(s32, f32, f32, f32, f32);

typedef struct {
    Vec3 pos;
    s32 type;
    s32 timer;
    s32 maxTimer;
    s32 handleA;
    s32 handleB;
} EffEventCageWork;

void func_800bda9c(EffEntry * entry);
void func_800bdb24(s32 cameraId, void * param);

EffEntry * func_800bd97c(s32 type, f32 x, f32 y, f32 z);
void func_800bdc68(f32 x, f32 y, f32 z);

EffEntry * func_800bd97c(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "event_cage";
    EffEventCageWork * wp = (EffEventCageWork *)__memAlloc(HEAP_EFFECT, sizeof(EffEventCageWork));
    entry->userWork = wp;
    entry->mainFunc = func_800bda9c;
    entry->flags |= 2;

    wp->type = type;
    Vec3 pos = { x, y, z };
    wp->pos = pos;
    wp->handleA = func_8005fc64("event_cage", "A");
    wp->handleB = func_8005fc64("event_cage", "B");
    wp->maxTimer = func_8005fe84((u32)wp->handleA | 0xFFFF);
    wp->timer = 0;
    return entry;
}

void func_800bda9c(EffEntry * entry) {
    EffEventCageWork * wp = (EffEventCageWork *)entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_800bdb24, entry);
}

void func_800bdb24(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffEventCageWork * wp = (EffEventCageWork *)entry->userWork;
    Mtx34 mtx2;
    Mtx34 mtx1;

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx1, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx2, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx2, mtx1, mtx2);

    func_8005fbe4(1);
    func_8005fc3c(7);
    GXColor col1 = { 0, 0, 0, 255 };
    func_8005fab0(&col1);
    func_8005f82c(wp->handleB, mtx2, (f32)(wp->timer - 1));
    GXColor col2 = { 255, 255, 255, 255 };
    func_8005fab0(&col2);
    func_8005fbe4(0);
    func_8005f82c(wp->handleA, mtx2, (f32)(wp->timer - 1));
}

void func_800bdc68(f32 x, f32 y, f32 z) {
    effSpmConfetti(1, 60);
    func_800c7944(2, x, y, z, 1.0f);
}

}
