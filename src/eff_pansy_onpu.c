#include <common.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

typedef struct EffPansyOnpuWork {
    /* 0x00 */ f32 scale;
    /* 0x04 */ Vec3 vel;
    /* 0x10 */ s32 handle;
    /* 0x14 */ s16 type;
    /* 0x16 */ s16 duration;
    /* 0x18 */ s16 timer;
    /* 0x1A */ s16 active;
    /* 0x1C */ u8 unk_1c[0x1C];
    /* 0x38 */ Mtx34 mtx;
} EffPansyOnpuWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);
extern const char *lbl_804094a8[];

EffEntry *func_800afe64(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_800affbc(EffEntry *entry);
void func_800b0124(EffEntry *entry);
void func_800b0234(s32 cameraId, EffEntry *entry);

EffEntry *func_800afe64(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "pansy_onpu";
    EffPansyOnpuWork *wp = (EffPansyOnpuWork *)__memAlloc(4, sizeof(EffPansyOnpuWork));
    entry->userWork = wp;
    entry->mainFunc = func_800b0124;
    entry->flags |= 2;

    wp->type = (s16)type;
    wp->handle = func_8005fc64("pansy_attack", lbl_804094a8[irand(3)]);
    PSMTXIdentity(wp->mtx);
    wp->mtx[0][3] = x;
    wp->mtx[1][3] = y;
    wp->mtx[2][3] = z;
    wp->mtx[0][0] = scale;
    wp->mtx[1][1] = scale;
    wp->mtx[2][2] = scale;
    wp->vel.x = 1.0f;
    wp->vel.y = 0.0f;
    wp->vel.z = 0.0f;
    wp->scale = scale;
    wp->active = 1;
    wp->duration = (s16)func_8005fe84(wp->handle);
    wp->timer = 0;
    ((void (*)(void *))func_80063198)(wp->unk_1c);
    return entry;
}

void func_800affbc(EffEntry *entry) {
    EffPansyOnpuWork *wp = (EffPansyOnpuWork *)entry->userWork;
    ((void (*)(void *))func_800631b8)(wp->unk_1c);
    Vec3 dir2;
    Vec3 dir1;
    wp->active = (s16)((s32 (*)(void *, s32, Mtx34, Vec3 *, Vec3 *, f32, f32, f32, f32, f32, f32))func_800623f8)(
        wp->unk_1c, 1, wp->mtx, &dir1, &dir2, 0.0f, 0.5f, -0.5f, wp->scale, wp->scale, wp->scale);

    f32 s1 = -(0.1f * (f32)(rand() % 5) + -1.0f);
    f32 s2 = 0.1f * (f32)(rand() % 5) + 0.2f;
    wp->vel.x = dir1.x * s1;
    wp->vel.y = dir1.y * s1;
    wp->vel.z = dir1.z * s1;
    wp->vel.x += dir2.x * s2;
    wp->vel.y += dir2.y * s2;
    wp->vel.z += dir2.z * s2;
}

void func_800b0124(EffEntry *entry) {
    EffPansyOnpuWork *wp = (EffPansyOnpuWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    if (wp->timer > wp->duration) {
        effDelete(entry);
        return;
    }

    wp->vel.x += -wp->vel.x * 0.04f;
    wp->vel.y += -wp->vel.y * 0.04f;
    wp->vel.z += -wp->vel.z * 0.04f;

    wp->mtx[0][3] += wp->vel.x;
    wp->mtx[1][3] += wp->vel.y;
    wp->mtx[2][3] += wp->vel.z;

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->mtx[0][3];
    pos.y = wp->mtx[1][3];
    pos.z = wp->mtx[2][3];
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;

    wp->timer++;
    if (wp->active != 0) {
        dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_800b0234, entry);
    }
}

void func_800b0234(s32 cameraId, EffEntry *entry) {
    (void)cameraId;
    EffPansyOnpuWork *wp = (EffPansyOnpuWork *)entry->userWork;
    func_8005f82c(wp->handle, wp->mtx, (f32)(wp->timer - 1));
}

}
