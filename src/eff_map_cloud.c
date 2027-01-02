#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/dispdrv.h>
#include <spm/camdrv.h>
#include <spm/spmario.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ f32 scale;
    /* 0x10 */ s32 handle;
    /* 0x14 */ s16 duration;
    /* 0x16 */ s16 timer;
    /* 0x18 */ f32 zOff;
    /* 0x1C */ u8 unk_1c[0x1C];
    /* 0x38 */ u8 attached;
    /* 0x39 */ bool flip;
    /* 0x3A */ bool baseFlip;
    /* 0x3B */ u8 pad_3b;
} EffMapCloudWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);
extern void func_8005fb74(s32);

EffEntry *func_8009ecc8(s32 type, f32 x, f32 y, f32 z);
void func_8009ee04(EffEntry *entry);
void func_8009ee3c(EffEntry *entry);
void func_8009ee5c(EffEntry *entry, f32 scale);
void func_8009ee68(EffEntry *entry);
void func_8009f03c(s32 cameraId, EffEntry *entry);

EffEntry *func_8009ecc8(s32 type, f32 x, f32 y, f32 z) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "map_cloud";
    EffMapCloudWork *wp = (EffMapCloudWork *)__memAlloc(4, sizeof(EffMapCloudWork));
    entry->userWork = wp;
    entry->mainFunc = func_8009ee68;
    entry->flags |= 2;

    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->zOff = 0.02f * (f32)(*(u32 *)((u8 *)gp + 0x14) & 0xF);
    wp->scale = 1.0f;
    wp->handle = func_8005fc64("map_cloud", type == 0 ? "A" : "B");
    wp->duration = (s16)func_8005fe84(wp->handle);
    ((void (*)(void *))func_80063198)(wp->unk_1c);
    wp->baseFlip = false;
    wp->flip = false;
    wp->attached = 0;
    return entry;
}

void func_8009ee04(EffEntry *entry) {
    EffMapCloudWork *wp = (EffMapCloudWork *)entry->userWork;
    ((void (*)(void *))func_800631ac)(wp->unk_1c);
    wp->attached = 1;
}

void func_8009ee3c(EffEntry *entry) {
    EffMapCloudWork *wp = (EffMapCloudWork *)entry->userWork;
    wp->baseFlip ^= 1;
}

void func_8009ee5c(EffEntry *entry, f32 scale) {
    EffMapCloudWork *wp = (EffMapCloudWork *)entry->userWork;
    wp->scale = scale;
}

void func_8009ee68(EffEntry *entry) {
    EffMapCloudWork *wp = (EffMapCloudWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    if (wp->timer > wp->duration) {
        effDelete(entry);
        return;
    }

    if (wp->attached != 0) {
        wp->flip = false;
        if (wp->baseFlip != false) {
            wp->flip ^= 1;
        }
        f32 sx;
        f32 sy;
        f32 rotY;
        f32 rotZ;
        if (((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(
                wp->unk_1c, 1, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sx, &sy, 0, &rotY, &rotZ, 0.0f, 0.0f) != 0) {
            if (rotY > 90.0f || rotY < -90.0f) {
                wp->flip ^= 1;
            }
            if ((rotZ == -90.0f || rotZ == 180.0f) && !camCheck3d(5)) {
                wp->flip ^= 1;
            }
        }
        wp->attached = 0;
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
    s32 mode = camCheck3d(5) ? 7 : 9;
    dispEntry(5, (s8)mode, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_8009f03c, entry);
}

void func_8009f03c(s32 cameraId, EffEntry *entry) {
    EffMapCloudWork *wp = (EffMapCloudWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 camRot;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(camRot, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, camRot, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, wp->zOff);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    if (!camCheck3d(5)) {
        func_8005fb74(3);
    }

    if (wp->flip == false) {
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, -wp->scale, wp->scale, 1.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    } else {
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale, wp->scale, 1.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    }

    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
    func_8005fb74(0);
}

}
