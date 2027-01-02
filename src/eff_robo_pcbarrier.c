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
extern void func_8005fad8(GXColor * color);

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ f32 rotZ;
    /* 0x14 */ f32 scale;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 maxTimer;
    /* 0x20 */ void * handle;
    /* 0x24 */ u8 unk_24[0x40 - 0x24];
    /* 0x40 */ f32 alpha;
    /* 0x44 */ bool fading;
    /* 0x48 */ s32 blinkTimer;
} EffRoboPcbarrierWork;

EffEntry * func_8025241c(s32 type);
void func_80252504(EffEntry * entry);
void func_8025268c(s32 cameraId, void * param);
void func_80252844(EffEntry * entry, s32 count);

EffEntry * func_8025241c(s32 type) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "robo_pcbarrier";
    EffRoboPcbarrierWork * wp = (EffRoboPcbarrierWork *)__memAlloc(HEAP_EFFECT, sizeof(EffRoboPcbarrierWork));
    entry->userWork = wp;
    entry->mainFunc = func_80252504;
    entry->flags |= 2;
    wp->type = type;
    wp->handle = func_8005fc64("robo_PC-barrier", "A");
    wp->timer = 0;
    wp->pos.x = 0.0f;
    wp->pos.y = 0.0f;
    wp->pos.z = 0.0f;
    wp->scale = 1.0f;
    wp->rotZ = 0.0f;
    wp->maxTimer = func_8005fe84();
    wp->alpha = 0.0f;
    wp->fading = false;
    wp->blinkTimer = 0;
    ((void (*)(void *))func_80063198)(wp->unk_24);
    ((void (*)(void *))func_800631ac)(((EffRoboPcbarrierWork *)entry->userWork)->unk_24);
    return entry;
}

void func_80252504(EffEntry * entry) {
    EffRoboPcbarrierWork * wp = (EffRoboPcbarrierWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        wp->fading = true;
    }
    if (wp->fading) {
        wp->alpha -= 1.0f / 30.0f;
        if (wp->alpha < 0.0f) {
            effDelete(entry);
            return;
        }
    } else if (wp->alpha < 1.0f) {
        wp->alpha += 1.0f / 30.0f;
        if (wp->alpha > 1.0f) {
            wp->alpha = 1.0f;
        }
    }
    f32 sx;
    f32 sy;
    s32 sp18;
    ((void (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, s32 *, f32 *, f32, f32))func_80061eb8)(
        wp->unk_24, 1, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sx, &sy, 0, &sp18, &wp->rotZ, 0.0f, 0.5f);
    wp->scale = (sx + sy) * 0.5f;
    wp->timer++;
    if (wp->blinkTimer > 0) {
        wp->blinkTimer--;
        if (wp->blinkTimer % 8 < 4) {
            return;
        }
    }
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_8025268c, entry);
}

void func_8025268c(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffRoboPcbarrierWork * wp = (EffRoboPcbarrierWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(tmp, 'z', wp->rotZ * 0.017453292f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    PSMTXScale(tmp, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, -5.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    GXColor c1 = (GXColor){255, 255, 255, (u8)(255.0f * wp->alpha)};
    func_8005fab0(&c1);
    GXColor c2 = (GXColor){255, 255, 255, (u8)(255.0f * wp->alpha)};
    func_8005fad8(&c2);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
    GXColor c3 = {255, 255, 255, 255};
    func_8005fab0(&c3);
    GXColor c4 = {255, 255, 255, 255};
    func_8005fad8(&c4);
}

void func_80252844(EffEntry * entry, s32 count) {
    EffRoboPcbarrierWork * wp = (EffRoboPcbarrierWork *)entry->userWork;
    if (count <= 0) {
        wp->blinkTimer = 0;
    } else {
        wp->blinkTimer = (count - 1) * 8 + 4;
    }
}

}
