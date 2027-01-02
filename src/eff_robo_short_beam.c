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
    /* 0x0C */ void * handle;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 maxTimer;
    /* 0x18 */ u8 unk_18[0x34 - 0x18];
} EffRoboShortBeamWork;

EffEntry * func_80252da0(f32 x, f32 y, f32 z);
void func_80252e78(EffEntry * entry);
void func_80252e84(EffEntry * entry);
void func_80252f68(s32 cameraId, void * param);

EffEntry * func_80252da0(f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "robo_short_beam";
    EffRoboShortBeamWork * wp = (EffRoboShortBeamWork *)__memAlloc(HEAP_EFFECT, sizeof(EffRoboShortBeamWork));
    entry->userWork = wp;
    entry->mainFunc = func_80252e84;
    entry->flags |= 2;
    wp->handle = func_8005fc64("robo_short_beam", "A");
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->timer = 0;
    wp->maxTimer = func_8005fe84();
    ((void (*)(void *))func_80063198)(wp->unk_18);
    ((void (*)(void *))func_800631ac)(wp->unk_18);
    return entry;
}

void func_80252e78(EffEntry * entry) {
    EffRoboShortBeamWork * wp = (EffRoboShortBeamWork *)entry->userWork;
    ((void (*)(void *))func_800631b8)(wp->unk_18);
}

void func_80252e84(EffEntry * entry) {
    EffRoboShortBeamWork * wp = (EffRoboShortBeamWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    s32 sp24, sp20, sp1c, sp18;
    ((void (*)(void *, s32, f32 *, f32 *, f32 *, s32, s32 *, s32 *, s32, s32 *, s32 *, f32, f32))func_80061eb8)(
        wp->unk_18, 0, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sp24, &sp20, 0, &sp1c, &sp18, 0.0f, 0.0f);
    wp->timer++;
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_80252f68, entry);
}

void func_80252f68(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffRoboShortBeamWork * wp = (EffRoboShortBeamWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 res;
    if (!((s32 (*)(void *, s32, s32, Mtx34))func_800630b8)(wp->unk_18, 1, 0, mtx)) {
        PSMTXTrans(mtx, wp->pos.x, wp->pos.y + 50.0f, wp->pos.z);
        func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
    } else {
        PSMTXTrans(tmp, 0.0f, 0.0f, 0.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, res);
        func_8005f82c(wp->handle, res, (f32)(wp->timer - 1));
    }
}

}
