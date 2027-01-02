#include <common.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);

typedef struct {
    /* 0x00 */ s32 camId;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 maxTimer;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ void * handle;
} EffMiniLife1Work;

EffEntry * func_8024e7f4(s32 unk18, s32 camId, f32 x, f32 y, f32 z);
void func_8024e8bc(EffEntry * entry);
void func_8024e9b4(s32 cameraId, void * param);

EffEntry * func_8024e7f4(s32 unk18, s32 camId, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "mini_life_1";
    EffMiniLife1Work * wp = (EffMiniLife1Work *)__memAlloc(HEAP_EFFECT, sizeof(EffMiniLife1Work));
    entry->userWork = wp;
    entry->mainFunc = func_8024e8bc;
    entry->flags |= 2;
    wp->camId = camId;
    wp->unk18 = unk18;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->handle = func_8005fc64("mini_life+1", "A");
    wp->timer = 0;
    wp->maxTimer = func_8005fe84();
    return entry;
}

void func_8024e8bc(EffEntry * entry) {
    EffMiniLife1Work * wp = (EffMiniLife1Work *)entry->userWork;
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
    s32 renderMode;
    s32 order;
    if (wp->camId == 11) {
        renderMode = 4;
        order = 800;
    } else {
        renderMode = 10;
        Vec3 pos;
        pos.x = wp->pos.x;
        pos.y = wp->pos.y;
        pos.z = wp->pos.z;
        order = (s32)((f32 (*)(Vec3 *))dispCalcZ)(&pos);
    }
    ((void (*)(s32, s32, f32, DispCallback *, void *))dispEntry)(wp->camId, renderMode, (f32)order, func_8024e9b4, entry);
}

void func_8024e9b4(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffMiniLife1Work * wp = (EffMiniLife1Work *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXScale(tmp, 2.0f, 2.0f, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
