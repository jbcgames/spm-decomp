#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern const char * lbl_804e8c08[][5];

typedef struct {
    /* 0x00 */ void * h0;
    /* 0x04 */ s32 maxTimer;
    /* 0x08 */ s32 timer;
    /* 0x0C */ f32 scale;
    /* 0x10 */ Vec3 pos;
} EffRoboPcfontWork;

EffEntry * func_80251aac(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_80251be4(EffEntry * entry);
void func_80251c6c(s32 cameraId, void * param);

EffEntry * func_80251aac(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "robo_pcfont";
    EffRoboPcfontWork * wp = (EffRoboPcfontWork *)__memAlloc(HEAP_EFFECT, sizeof(EffRoboPcfontWork));
    entry->userWork = wp;
    entry->mainFunc = func_80251be4;
    entry->flags |= 2;
    wp->h0 = func_8005fc64("robo_PC-font", lbl_804e8c08[gp->language][type]);
    wp->maxTimer = func_8005fe84();
    wp->timer = 0;
    Vec3 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    wp->pos = pos;
    wp->scale = scale;
    return entry;
}

void func_80251be4(EffEntry * entry) {
    EffRoboPcfontWork * wp = (EffRoboPcfontWork *)entry->userWork;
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
    dispEntry(CAM_ID_3D, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_80251c6c, entry);
}

void func_80251c6c(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffRoboPcfontWork * wp = (EffRoboPcfontWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXTrans(tmp, 0.0f, 0.0f, 3.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    PSMTXScale(tmp, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->h0, mtx, (f32)(wp->timer - 1));
}

}
