#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/dispdrv.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ s32 handle;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 duration;
    /* 0x18 */ u8 unk_18[0x1C];
} EffDmenEyeWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);
extern void func_8005fb68(s32);

EffEntry *func_800b5bd0(f32 x, f32 y, f32 z);
void func_800b5ca8(EffEntry *entry);
void func_800b5cb4(EffEntry *entry);
void func_800b5db0(s32 cameraId, EffEntry *entry);

EffEntry *func_800b5bd0(f32 x, f32 y, f32 z) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "dmen_eye";
    EffDmenEyeWork *wp = (EffDmenEyeWork *)__memAlloc(4, sizeof(EffDmenEyeWork));
    entry->userWork = wp;
    entry->mainFunc = func_800b5cb4;
    entry->flags |= 2;

    wp->handle = func_8005fc64("dmen_eye", "A");
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->timer = 0;
    wp->duration = func_8005fe84(wp->handle);
    ((void (*)(void *))func_80063198)(wp->unk_18);
    ((void (*)(void *))func_800631ac)(wp->unk_18);
    return entry;
}

void func_800b5ca8(EffEntry *entry) {
    EffDmenEyeWork *wp = (EffDmenEyeWork *)entry->userWork;
    ((void (*)(void *))func_800631b8)(wp->unk_18);
}

void func_800b5cb4(EffEntry *entry) {
    EffDmenEyeWork *wp = (EffDmenEyeWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    if (wp->timer > wp->duration) {
        effDelete(entry);
        return;
    }

    f32 sx;
    f32 sy;
    f32 sp1c;
    f32 sp18;
    ((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(
        wp->unk_18, 0, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sx, &sy, 0, &sp1c, &sp18, 0.0f, 0.0f);

    wp->timer++;

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_800b5db0, entry);
}

void func_800b5db0(s32 cameraId, EffEntry *entry) {
    EffDmenEyeWork *wp = (EffDmenEyeWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 drawMtx;
    Mtx34 camRot;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(camRot, 'y', -camRotY * 0.017453292f);

    if (((s32 (*)(void *, s32, s32, Mtx34))func_800630b8)(wp->unk_18, 6, 0, mtx) == 0) {
        PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, camRot, mtx);
        func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
    } else {
        PSMTXTrans(tmp, -17.0f, 83.0f, 17.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, drawMtx);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(drawMtx, camRot, drawMtx);
        func_8005fb68(0);
        func_8005f82c(wp->handle, drawMtx, (f32)(wp->timer - 1));
        func_8005fb68(-1);

        PSMTXTrans(tmp, -17.0f, 83.0f, -17.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, drawMtx);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(drawMtx, camRot, drawMtx);
        func_8005fb68(0);
        func_8005f82c(wp->handle, drawMtx, (f32)(wp->timer - 1));
        func_8005fb68(-1);
    }
}

}
