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
extern const char * lbl_804e8ca8[];

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ f32 rotZ;
    /* 0x14 */ f32 scale;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 maxTimer;
    /* 0x20 */ void * handle;
    /* 0x24 */ u8 unk_24[0x40 - 0x24];
} EffRoboPcitemGetWork;

EffEntry * func_80251d24(s32 type);
void func_80251e08(EffEntry * entry);
void func_80251f1c(s32 cameraId, void * param);

EffEntry * func_80251d24(s32 type) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "robo_pcitem_get";
    EffRoboPcitemGetWork * wp = (EffRoboPcitemGetWork *)__memAlloc(HEAP_EFFECT, sizeof(EffRoboPcitemGetWork));
    entry->userWork = wp;
    entry->mainFunc = func_80251e08;
    const char * animName = lbl_804e8ca8[type];
    entry->flags |= 2;
    wp->type = type;
    wp->handle = func_8005fc64("robo_PC-itemget", animName);
    wp->timer = 0;
    wp->pos.x = 0.0f;
    wp->pos.y = 0.0f;
    wp->pos.z = 0.0f;
    wp->scale = 1.0f;
    wp->rotZ = 0.0f;
    wp->maxTimer = func_8005fe84();
    ((void (*)(void *))func_80063198)(wp->unk_24);
    ((void (*)(void *))func_800631ac)(((EffRoboPcitemGetWork *)entry->userWork)->unk_24);
    return entry;
}

void func_80251e08(EffEntry * entry) {
    EffRoboPcitemGetWork * wp = (EffRoboPcitemGetWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (wp->timer > wp->maxTimer) {
        effDelete(entry);
        return;
    }
    f32 sx;
    f32 sy;
    s32 sp18;
    ((void (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, s32 *, f32 *, f32, f32))func_80061eb8)(
        wp->unk_24, 1, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sx, &sy, 0, &sp18, &wp->rotZ, 0.0f, 0.5f);
    wp->scale = (sx + sy) * 0.5f;
    wp->timer++;
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_80251f1c, entry);
}

void func_80251f1c(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffRoboPcitemGetWork * wp = (EffRoboPcitemGetWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 rotY;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(tmp, 'z', wp->rotZ * 0.017453292f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    PSMTXScale(tmp, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, -5.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
