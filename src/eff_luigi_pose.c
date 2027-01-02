#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void * handle);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ f32 scale;
    /* 0x14 */ void * handles[2];
    /* 0x1C */ s32 maxTimer;
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 state;
    /* 0x28 */ u8 unk_28[0x44 - 0x28];
} EffLuigiPoseWork;

EffEntry * func_8024f6ec(s32 unk0, f32 x, f32 y, f32 z, f32 scale);
void func_8024f7e4(EffEntry * entry);
void func_8024f7f0(EffEntry * entry);
void func_8024f904(s32 cameraId, void * param);

EffEntry * func_8024f6ec(s32 unk0, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "luigi_pose";
    EffLuigiPoseWork * wp = (EffLuigiPoseWork *)__memAlloc(HEAP_EFFECT, sizeof(EffLuigiPoseWork));
    entry->userWork = wp;
    entry->mainFunc = func_8024f7f0;
    entry->flags |= 2;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->unk0 = unk0;
    wp->scale = scale;
    wp->handles[0] = func_8005fc64("luigi_pose", "A");
    wp->handles[1] = func_8005fc64("luigi_pose", "B");
    wp->maxTimer = func_8005fe84(wp->handles[0]);
    wp->state = 0;
    wp->timer = 0;
    ((void (*)(void *))func_80063198)(wp->unk_28);
    return entry;
}

void func_8024f7e4(EffEntry * entry) {
    EffLuigiPoseWork * wp = (EffLuigiPoseWork *)entry->userWork;
    ((void (*)(void *))func_800631b8)(wp->unk_28);
}

void func_8024f7f0(EffEntry * entry) {
    EffLuigiPoseWork * wp = (EffLuigiPoseWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    switch (wp->state) {
        case 0:
            if (wp->timer > wp->maxTimer) {
                wp->state++;
                wp->timer = 0;
            }
            break;
    }
    wp->timer++;
    s32 sp24;
    s32 sp20;
    s32 sp1c;
    s32 sp18;
    ((void (*)(void *, s32, f32 *, f32 *, f32 *, s32, s32 *, s32 *, s32, s32 *, s32 *, f32, f32))func_80061eb8)(
        wp->unk_28, 1, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sp24, &sp20, 0, &sp1c, &sp18, 0.0f, 0.0f);
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_8024f904, entry);
}

void func_8024f904(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffLuigiPoseWork * wp = (EffLuigiPoseWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 res;
    Mtx34 rotY;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    PSMTXScale(tmp, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, -10.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, res);
    func_8005f82c(wp->handles[wp->state], res, (f32)(wp->timer - 1));
}

}
