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
extern const char * lbl_804e8aa8[];

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ f32 scale;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 maxTimer;
    /* 0x18 */ s32 type;
    /* 0x1C */ void * handle;
    /* 0x20 */ GXColor color;
} EffMiniScoreWork;

EffEntry * func_8024e240(s32 type, f32 x, f32 y, f32 z, f32 scale, GXColor * color);
void func_8024e330(EffEntry * entry);
void func_8024e374(s32 cameraId, void * param);

EffEntry * func_8024e240(s32 type, f32 x, f32 y, f32 z, f32 scale, GXColor * color) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "mini_score";
    EffMiniScoreWork * wp = (EffMiniScoreWork *)__memAlloc(HEAP_EFFECT, sizeof(EffMiniScoreWork));
    entry->userWork = wp;
    entry->mainFunc = func_8024e330;
    entry->flags |= 2;
    wp->type = type;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = scale;
    wp->color = *color;
    wp->handle = func_8005fc64("mini_score", lbl_804e8aa8[type]);
    wp->timer = 0;
    wp->maxTimer = func_8005fe84();
    return entry;
}

void func_8024e330(EffEntry * entry) {
    EffMiniScoreWork * wp = (EffMiniScoreWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    wp->timer++;
    dispEntry(CAM_ID_2D, 4, 800.0f, func_8024e374, entry);
}

void func_8024e374(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffMiniScoreWork * wp = (EffMiniScoreWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, 2.0f * wp->scale, 2.0f * wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    GXColor col = wp->color;
    func_8005fab0(&col);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
    GXColor white = { 255, 255, 255, 255 };
    func_8005fab0(&white);
}

}
