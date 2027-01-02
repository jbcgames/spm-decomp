#include <common.h>
#include <msl/string.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {


extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(u32);
extern void func_8005fbe4(s32);
extern void func_8005fc3c(s32);
extern void func_8005fab0(GXColor *);
extern void func_8005f82c(s32, Mtx34, f32);

typedef struct {
    s32 type;
    Vec3 pos;
    s32 handleA;
    s32 handleB;
    s32 maxTimer;
    s32 timer;
} EffDmenWarpWork;

void func_800a0608(EffEntry * entry);
void func_800a06b4(s32 cameraId, void * param);

EffEntry * func_800a04ec(s32 type, f32 x, f32 y, f32 z);

EffEntry * func_800a04ec(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "dmen_warp";
    EffDmenWarpWork * wp = (EffDmenWarpWork *)__memAlloc(HEAP_EFFECT, sizeof(EffDmenWarpWork));
    entry->userWork = wp;
    entry->mainFunc = func_800a0608;
    entry->flags |= 2;

    if (type == 0) {
        wp->handleA = func_8005fc64("dmen_warp-S", "A");
        wp->handleB = func_8005fc64("dmen_warp-S", "B");
    } else {
        wp->handleA = func_8005fc64("dmen_warp-L", "A");
        wp->handleB = func_8005fc64("dmen_warp-L", "B");
    }
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->type = type;
    wp->maxTimer = func_8005fe84((u32)wp->handleA | 0xFFFF);
    wp->timer = 0;
    return entry;
}

void func_800a0608(EffEntry * entry) {
    EffDmenWarpWork * wp = (EffDmenWarpWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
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
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_800a06b4, entry);
}

void func_800a06b4(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffDmenWarpWork * wp = (EffDmenWarpWork *)entry->userWork;
    Mtx34 mtx2;
    Mtx34 mtx1;

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx1, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx2, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx2, mtx1, mtx2);

    func_8005fbe4(1);
    GXColor col1 = { 0, 0, 0, 255 };
    func_8005fab0(&col1);
    const char * mapName = gp->mapName;
    if ((strncmp(mapName, "ls", 2) == 0 && strcmp(mapName, "ls4_12") != 0) ||
        strcmp(mapName, "sp4_17") == 0) {
        GXColor col2 = { 255, 255, 255, 255 };
        func_8005fab0(&col2);
    }
    func_8005fc3c(5);
    func_8005f82c(wp->handleA, mtx2, (f32)(wp->timer - 1));
    GXColor col3 = { 0, 0, 0, 255 };
    func_8005fab0(&col3);
    func_8005fc3c(1);
    func_8005f82c(wp->handleB, mtx2, (f32)(wp->timer - 1));
    func_8005fbe4(0);
    GXColor col4 = { 255, 255, 255, 255 };
    func_8005fab0(&col4);
}

}
