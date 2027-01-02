#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 scale;
    /* 0x14 */ void * handle;
    /* 0x18 */ s32 maxTimer;
    /* 0x1C */ f32 offX;
    /* 0x20 */ f32 offY;
    /* 0x24 */ f32 velY;
    /* 0x28 */ s32 timer;
} EffItemBlizzardSub3Work;

EffEntry * func_800a2d00(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_800a2e30(EffEntry * entry);
void func_800a2eec(s32 cameraId, void * param);

EffEntry * func_800a2d00(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "item_blizzardSub3";
    EffItemBlizzardSub3Work * wp = (EffItemBlizzardSub3Work *)__memAlloc(HEAP_EFFECT, sizeof(EffItemBlizzardSub3Work));
    entry->userWork = wp;
    entry->mainFunc = func_800a2e30;
    entry->flags |= 2;
    wp->type = type;
    wp->x = x;
    wp->y = y;
    wp->z = z;
    wp->scale = scale;
    wp->handle = func_8005fc64("item_blizzard", "C");
    wp->maxTimer = func_8005fe84();
    wp->timer = 0;
    wp->offX = 0.0f;
    wp->offY = 0.0f;
    wp->velY = -frand(0.5f) - 1.0f;
    return entry;
}

void func_800a2e30(EffEntry * entry) {
    EffItemBlizzardSub3Work * wp = (EffItemBlizzardSub3Work *)entry->userWork;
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
    wp->offY += wp->velY;
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->x;
    pos.y = wp->y;
    pos.z = wp->z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_800a2eec, entry);
}

void func_800a2eec(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffItemBlizzardSub3Work * wp = (EffItemBlizzardSub3Work *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 out;
    Mtx34 rotY;
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx, wp->x + wp->offX, wp->y + wp->offY, wp->z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, 10.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, out);
    func_8005f82c(wp->handle, out, (f32)(wp->timer - 1));
}

}
