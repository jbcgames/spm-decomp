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

static const char * lbl_80409288[] = {
    "A",
    "B",
    "C",
};

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 offX;
    /* 0x14 */ f32 offY;
    /* 0x18 */ f32 velX;
    /* 0x1C */ f32 velY;
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 maxTimer;
    /* 0x28 */ void * handle;
} EffMapWindWork;

EffEntry * func_80096d70(s32 type, f32 x, f32 y, f32 z);
void func_80096efc(EffEntry * entry);
void func_80096fc8(s32 cameraId, void * param);

EffEntry * func_80096d70(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "map_wind";
    EffMapWindWork * wp = (EffMapWindWork *)__memAlloc(HEAP_EFFECT, sizeof(EffMapWindWork));
    entry->userWork = wp;
    entry->mainFunc = func_80096efc;
    entry->flags |= 2;
    wp->type = type;
    wp->handle = func_8005fc64("map_wind", lbl_80409288[type]);
    wp->timer = 0;
    wp->maxTimer = func_8005fe84();
    if (type == 0) {
        wp->velX = 4.0f;
        wp->velY = -3.0f;
    } else {
        wp->velX = 0.0f;
        wp->velY = 0.0f;
    }
    wp->x = x;
    wp->y = y;
    wp->z = z;
    wp->offX = 0.5f * -(wp->velX * (f32)wp->maxTimer);
    wp->offY = 0.5f * -(wp->velY * (f32)wp->maxTimer);
    return entry;
}

void func_80096efc(EffEntry * entry) {
    EffMapWindWork * wp = (EffMapWindWork *)entry->userWork;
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
    wp->offX += wp->velX;
    wp->offY += wp->velY;
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->x;
    pos.y = wp->y;
    pos.z = wp->z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_80096fc8, entry);
}

void func_80096fc8(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffMapWindWork * wp = (EffMapWindWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 rotY;
    PSMTXTrans(mtx, wp->x, wp->y, wp->z);
    PSMTXTrans(tmp, wp->offX, wp->offY, 0.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    switch (wp->type) {
        case 0:
            ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
            break;
    }
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
