#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/dispdrv.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ Vec3 pos;
    /* 0x14 */ Vec3 rot;
    /* 0x20 */ Vec3 scale;
} EffShinigamiPart;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ f32 scale;
    /* 0x14 */ s32 handle;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 duration;
    /* 0x20 */ s32 count;
    /* 0x24 */ EffShinigamiPart *parts;
    /* 0x28 */ u8 unk_28[0x1C];
} EffShinigamiCannonWork;

extern EffShinigamiPart lbl_8032b1c8[];
extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);
extern void func_8005fb5c(s32);

EffEntry *func_800b9f74(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_800ba068(EffEntry *entry);
void func_800ba074(EffEntry *entry);
void func_800ba16c(s32 cameraId, EffEntry *entry);

EffEntry *func_800b9f74(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "shinigami_cannon";
    EffShinigamiCannonWork *wp = (EffShinigamiCannonWork *)__memAlloc(4, sizeof(EffShinigamiCannonWork));
    entry->userWork = wp;
    entry->mainFunc = func_800ba074;
    entry->flags |= 2;

    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = scale;
    wp->type = type;
    wp->handle = func_8005fc64("sinigami_cannon", "A");
    wp->duration = func_8005fe84(wp->handle);
    wp->timer = 0;
    wp->count = 1;
    wp->parts = lbl_8032b1c8;
    ((void (*)(void *))func_80063198)(wp->unk_28);
    return entry;
}

void func_800ba068(EffEntry *entry) {
    EffShinigamiCannonWork *wp = (EffShinigamiCannonWork *)entry->userWork;
    ((void (*)(void *))func_800631b8)(wp->unk_28);
}

void func_800ba074(EffEntry *entry) {
    EffShinigamiCannonWork *wp = (EffShinigamiCannonWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    wp->timer++;
    if (wp->timer > wp->duration) {
        effDelete(entry);
        return;
    }

    f32 sx;
    f32 sy;
    f32 sp1c;
    f32 sp18;
    ((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(
        wp->unk_28, 0, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sx, &sy, 0, &sp1c, &sp18, 0.0f, 0.0f);

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(5, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_800ba16c, entry);
}

void func_800ba16c(s32 cameraId, EffEntry *entry) {
    (void)cameraId;
    EffShinigamiCannonWork *wp = (EffShinigamiCannonWork *)entry->userWork;
    Mtx34 transMtx;
    Mtx34 scaleMtx;
    Mtx34 drawMtx;
    Mtx34 tmp;
    Mtx34 finalMtx;
    Mtx34 localMtx;
    Mtx34 baseMtx;

    if (((s32 (*)(void *))func_800631a4)(wp->unk_28) == 0) {
        PSMTXTrans(transMtx, wp->pos.x, wp->pos.y, wp->pos.z);
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scaleMtx, wp->scale, wp->scale, wp->scale);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(transMtx, scaleMtx, drawMtx);
        func_8005fb5c(1);
        func_8005f82c(wp->handle, drawMtx, (f32)(wp->timer - 1));
        func_8005fb5c(2);
        func_8005f82c(wp->handle, drawMtx, (f32)(wp->timer - 1));
        func_8005fb5c(-1);
    } else {
        f32 (*pLocal)[4] = localMtx;
        for (s32 i = 0; i < wp->count; i++) {
            EffShinigamiPart *part = &wp->parts[i];
            s32 handle = wp->handle;
            s32 frame = wp->timer - 1;
            if (((s32 (*)(void *, s32, s32, Mtx34))func_800630b8)(wp->unk_28, part->unk_00, part->unk_04, baseMtx) != 0) {
                PSMTXTrans(pLocal, part->pos.x, part->pos.y, part->pos.z);
                if (part->rot.z) {
                    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'z', 0.017453292f * part->rot.z);
                    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(pLocal, tmp, pLocal);
                }
                if (part->rot.y) {
                    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'y', 0.017453292f * part->rot.y);
                    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(pLocal, tmp, pLocal);
                }
                if (part->rot.x) {
                    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'x', 0.017453292f * part->rot.x);
                    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(pLocal, tmp, pLocal);
                }
                ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, 0.5f * part->scale.x, 0.5f * part->scale.y, 0.5f * part->scale.z);
                ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(pLocal, tmp, pLocal);
                ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(baseMtx, localMtx, finalMtx);
                func_8005fb5c(1);
                func_8005f82c(handle, finalMtx, (f32)frame);
                func_8005fb5c(2);
                func_8005f82c(handle, finalMtx, (f32)frame);
                func_8005fb5c(-1);
            }
        }
    }
}

}
