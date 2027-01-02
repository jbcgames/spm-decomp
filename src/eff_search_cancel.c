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
    /* 0x0C */ f32 scale;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 maxTimer;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ void * handle;
} EffSearchCancelWork;

EffEntry * func_80254ea4(s32 unk18, f32 x, f32 y, f32 z, f32 scale);
void func_80254f7c(EffEntry * entry);
void func_80255028(s32 cameraId, void * param);

EffEntry * func_80254ea4(s32 unk18, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "search_cancel";
    EffSearchCancelWork * wp = (EffSearchCancelWork *)__memAlloc(HEAP_EFFECT, sizeof(EffSearchCancelWork));
    entry->userWork = wp;
    entry->mainFunc = func_80254f7c;
    entry->flags |= 2;
    wp->unk18 = unk18;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = scale;
    wp->handle = func_8005fc64("search_cancel", "A");
    wp->timer = 0;
    wp->maxTimer = func_8005fe84();
    return entry;
}

void func_80254f7c(EffEntry * entry) {
    EffSearchCancelWork * wp = (EffSearchCancelWork *)entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_80255028, entry);
}

void func_80255028(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffSearchCancelWork * wp = (EffSearchCancelWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 rotY;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    PSMTXScale(tmp, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
