#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(u32 handle);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern void func_8005fbe4(s32 mode);
extern void func_8005fab0(GXColor * color);

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ s32 type;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 maxTimer;
    /* 0x18 */ void * handleA;
    /* 0x1C */ void * handleB;
} EffEventBamagicWork;

EffEntry * func_800bfc34(s32 type, f32 x, f32 y, f32 z);
void func_800bfd54(EffEntry * entry);
void func_800bfddc(s32 cameraId, void * param);

EffEntry * func_800bfc34(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "event_bamagic";
    EffEventBamagicWork * wp = (EffEventBamagicWork *)__memAlloc(HEAP_EFFECT, sizeof(EffEventBamagicWork));
    entry->userWork = wp;
    entry->mainFunc = func_800bfd54;
    entry->flags |= 2;
    wp->type = type;
    Vec3 pos = { x, y, z };
    wp->pos = pos;
    wp->handleA = func_8005fc64("event_bamagic", "A");
    wp->handleB = func_8005fc64("event_bamagic", "B");
    wp->maxTimer = func_8005fe84((u32)wp->handleA | 0xFFFF);
    wp->timer = 0;
    return entry;
}

void func_800bfd54(EffEntry * entry) {
    EffEventBamagicWork * wp = (EffEventBamagicWork *)entry->userWork;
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
    dispEntry(7, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_800bfddc, entry);
}

void func_800bfddc(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffEventBamagicWork * wp = (EffEventBamagicWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 rotY;
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    func_8005fbe4(1);
    GXColor col1 = { 0, 0, 0, 255 };
    func_8005fab0(&col1);
    func_8005f82c(wp->handleB, mtx, (f32)(wp->timer - 1));
    GXColor col2 = { 255, 255, 255, 255 };
    func_8005fab0(&col2);
    func_8005fbe4(0);
    func_8005f82c(wp->handleA, mtx, (f32)(wp->timer - 1));
}

}
