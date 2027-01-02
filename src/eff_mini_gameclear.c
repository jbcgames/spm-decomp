#include <common.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern const char * lbl_804e8ff8[];

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 maxTimer;
    /* 0x14 */ s32 type;
    /* 0x18 */ void * handle;
    /* 0x1C */ f32 scale;
} EffMiniGameclearWork;

EffEntry * func_802542a0(s32 type, f32 x, f32 y, f32 z);
void func_802543b8(EffEntry * entry);
void func_8025440c(s32 cameraId, void * param);

EffEntry * func_802542a0(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "mini_gameclear";
    EffMiniGameclearWork * wp = (EffMiniGameclearWork *)__memAlloc(HEAP_EFFECT, sizeof(EffMiniGameclearWork));
    entry->userWork = wp;
    entry->mainFunc = func_802543b8;
    entry->flags |= 2;
    wp->type = type;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = 1.0f;
    if (type == 1) {
        wp->scale = 0.7f;
    }
    wp->handle = func_8005fc64("mini_gameclear", lbl_804e8ff8[gp->language]);
    wp->timer = 0;
    wp->maxTimer = func_8005fe84();
    return entry;
}

void func_802543b8(EffEntry * entry) {
    EffMiniGameclearWork * wp = (EffMiniGameclearWork *)entry->userWork;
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
    dispEntry(11, 4, 800.0f, func_8025440c, entry);
}

void func_8025440c(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffMiniGameclearWork * wp = (EffMiniGameclearWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    f32 s = 0.5f * (0.5f * (10.0f * wp->scale));
    PSMTXScale(tmp, s, s, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
