#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern void func_8005fab0(GXColor * color);
extern GXColor func_800611e4(s32);
extern const char * lbl_804093f8[];

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ f32 scale;
    /* 0x14 */ void * handle;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 maxTimer;
} EffPureHeartDanceWork;

EffEntry * func_800ad9a0(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_800ada84(EffEntry * entry);
void func_800adb30(s32 cameraId, void * param);

EffEntry * func_800ad9a0(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "pure_heart_dance";
    EffPureHeartDanceWork * wp = (EffPureHeartDanceWork *)__memAlloc(HEAP_EFFECT, sizeof(EffPureHeartDanceWork));
    entry->userWork = wp;
    entry->mainFunc = func_800ada84;
    entry->flags |= 2;
    wp->type = type;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = scale;
    wp->handle = func_8005fc64("heart_dance", lbl_804093f8[type]);
    wp->maxTimer = func_8005fe84();
    wp->timer = 0;
    return entry;
}

void func_800ada84(EffEntry * entry) {
    EffPureHeartDanceWork * wp = (EffPureHeartDanceWork *)entry->userWork;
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
    dispEntry(7, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_800adb30, entry);
}

void func_800adb30(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffPureHeartDanceWork * wp = (EffPureHeartDanceWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    GXColor col = func_800611e4(wp->type & 7);
    func_8005fab0(&col);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
    GXColor white = { 255, 255, 255, 255 };
    func_8005fab0(&white);
}

}
