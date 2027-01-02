#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {


extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);

typedef struct {
    Vec3 pos;
    s32 type;
    s32 timer;
    s32 maxTimer;
    s32 handle0;
    s32 handle1;
    s32 handle2;
} EffEventCharmWork;

void func_800bd1d0(EffEntry * entry);
void func_800bd258(s32 cameraId, void * param);

EffEntry * func_800bcfc0(s32 type, f32 x, f32 y, f32 z);

EffEntry * func_800bcfc0(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "event_charm";
    EffEventCharmWork * wp = (EffEventCharmWork *)__memAlloc(HEAP_EFFECT, sizeof(EffEventCharmWork));
    entry->userWork = wp;
    entry->mainFunc = func_800bd1d0;
    entry->flags |= 2;

    wp->type = type;
    Vec3 pos = { x, y, z };
    wp->pos = pos;

    switch (type) {
        case 0:
            wp->handle0 = func_8005fc64("event_charm", "A");
            wp->handle1 = 0;
            wp->handle2 = 0;
            break;
        case 1:
            wp->handle0 = func_8005fc64("event_charm", "A");
            wp->handle1 = func_8005fc64("event_charm", "B");
            wp->handle2 = 0;
            break;
        case 2:
            wp->handle0 = func_8005fc64("event_charm", "A");
            wp->handle1 = func_8005fc64("event_charm", "B");
            wp->handle2 = func_8005fc64("event_charm", "C");
            break;
        case 3:
            wp->handle0 = func_8005fc64("event_charm", "D");
            wp->handle1 = 0;
            wp->handle2 = 0;
            break;
    }

    wp->maxTimer = func_8005fe84(wp->handle0);
    if (wp->handle1 != 0 && wp->maxTimer < func_8005fe84(wp->handle1)) {
        wp->maxTimer = func_8005fe84(wp->handle1);
    }
    if (wp->handle2 != 0 && wp->maxTimer < func_8005fe84(wp->handle2)) {
        wp->maxTimer = func_8005fe84(wp->handle2);
    }
    wp->timer = 0;
    return entry;
}

void func_800bd1d0(EffEntry * entry) {
    EffEventCharmWork * wp = (EffEventCharmWork *)entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_800bd258, entry);
}

void func_800bd258(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffEventCharmWork * wp = (EffEventCharmWork *)entry->userWork;
    Mtx34 mtx2;
    Mtx34 mtx1;

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx1, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx2, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx2, mtx1, mtx2);

    func_8005f82c(wp->handle0, mtx2, (f32)(wp->timer - 1));
    if (wp->handle1 != 0) {
        func_8005f82c(wp->handle1, mtx2, (f32)(wp->timer - 1));
    }
    if (wp->handle2 != 0) {
        func_8005f82c(wp->handle2, mtx2, (f32)(wp->timer - 1));
    }
}

}
