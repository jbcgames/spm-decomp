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
extern const char * lbl_804e8cc0[];

typedef struct {
    /* 0x00 */ void * h0;
    /* 0x04 */ s32 maxTimer;
    /* 0x08 */ s32 timer;
    /* 0x0C */ f32 scale;
    /* 0x10 */ Vec3 pos;
    /* 0x1C */ s32 state;
    /* 0x20 */ f32 alpha;
} EffRoboPcitemWork;

EffEntry * func_8025202c(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_80252160(EffEntry * entry, f32 x, f32 y, f32 z);
void func_80252194(EffEntry * entry);
void func_8025228c(s32 cameraId, void * param);

EffEntry * func_8025202c(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "robo_pcitem";
    EffRoboPcitemWork * wp = (EffRoboPcitemWork *)__memAlloc(HEAP_EFFECT, sizeof(EffRoboPcitemWork));
    entry->userWork = wp;
    entry->mainFunc = func_80252194;
    const char * animName = lbl_804e8cc0[type];
    entry->flags |= 2;
    wp->h0 = func_8005fc64("robo_PC-item", animName);
    wp->maxTimer = func_8005fe84();
    wp->timer = 0;
    Vec3 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    wp->pos = pos;
    wp->scale = scale;
    wp->state = 0;
    wp->alpha = 1.0f;
    return entry;
}

void func_80252160(EffEntry * entry, f32 x, f32 y, f32 z) {
    EffRoboPcitemWork * wp = (EffRoboPcitemWork *)entry->userWork;
    Vec3 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    wp->pos = pos;
}

void func_80252194(EffEntry * entry) {
    EffRoboPcitemWork * wp = (EffRoboPcitemWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        wp->state = 1;
        wp->h0 = func_8005fc64("robo_PC-itemget", "F");
        wp->maxTimer = func_8005fe84();
        wp->timer = 0;
    }
    if (wp->state == 1) {
        wp->alpha -= 1.0f / 30.0f;
        if (wp->alpha <= 0.0f) {
            effDelete(entry);
            return;
        }
        if (wp->timer > wp->maxTimer) {
            effDelete(entry);
            return;
        }
    }
    wp->timer++;
    dispEntry(CAM_ID_3D, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_8025228c, entry);
}

void func_8025228c(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffRoboPcitemWork * wp = (EffRoboPcitemWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXTrans(tmp, 0.0f, 0.0f, 3.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    PSMTXScale(tmp, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    GXColor c1 = (GXColor){255, 255, 255, (u8)(255.0f * wp->alpha)};
    func_8005fab0(&c1);
    GXColor c2 = (GXColor){255, 255, 255, (u8)(255.0f * wp->alpha)};
    func_8005fad8(&c2);
    func_8005f82c(wp->h0, mtx, (f32)(wp->timer - 1));
    GXColor c3 = {255, 255, 255, 255};
    func_8005fab0(&c3);
    GXColor c4 = {255, 255, 255, 255};
    func_8005fad8(&c4);
}

}
