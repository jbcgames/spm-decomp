#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/dispdrv.h>
#include <spm/camdrv.h>
#include <spm/mario.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    u32 data[7];
} EffItemThunderAttach;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 rotY;
    /* 0x0C */ f32 rotZ;
    /* 0x10 */ s32 timer;
} EffItemThunderPart;

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ f32 unk_0c;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 scale;
    /* 0x18 */ s32 handle;
    /* 0x1C */ s32 duration;
    /* 0x20 */ EffItemThunderPart parts[3];
    /* 0x5C */ s32 scissor;
    /* 0x60 */ EffItemThunderAttach attach;
} EffItemThunderWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);
extern void func_8005fb68(s32);
extern void dispSetCurScissor(s32);

EffEntry *func_800a3548(EffItemThunderAttach *attach, s32 scissor, f32 unk_0c, f32 unk_10);
void func_800a36ec(EffEntry *entry);
void func_800a3884(s32 cameraId, EffEntry *entry);

EffEntry *func_800a3548(EffItemThunderAttach *attach, s32 scissor, f32 unk_0c, f32 unk_10) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "item_thunderSub1";
    EffItemThunderWork *wp = (EffItemThunderWork *)__memAlloc(4, sizeof(EffItemThunderWork));
    entry->userWork = wp;
    entry->mainFunc = func_800a36ec;
    entry->flags |= 2;

    wp->unk_0c = unk_0c;
    wp->unk_10 = unk_10;
    wp->pos.z = 0.0f;
    wp->pos.y = 0.0f;
    wp->pos.x = 0.0f;

    if (((s32 (*)(void *))func_800631a4)(attach) == 1) {
        wp->scale = ((f32 (*)(void))func_80126e1c)();
    } else {
        wp->scale = 1.0f;
    }

    wp->handle = func_8005fc64("item_thunder", "B");
    wp->duration = func_8005fe84(wp->handle);

    for (s32 i = 0; i < 3; i++) {
        wp->parts[i].timer = -i * 5;
        wp->parts[i].x = 0.0f;
        wp->parts[i].y = 0.0f;
        wp->parts[i].rotY = frand(360.0f);
        wp->parts[i].rotZ = (f32)(irand(3) * 90);
    }

    wp->scissor = scissor;
    wp->attach = *attach;
    return entry;
}

void func_800a36ec(EffEntry *entry) {
    s32 activeCount = 0;
    EffItemThunderWork *wp = (EffItemThunderWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    for (s32 i = 0; i < 3; i++) {
        if (wp->parts[i].timer <= wp->duration) {
            wp->parts[i].timer++;
            if (wp->parts[i].timer > 0) {
                activeCount++;
            }
        }
    }

    if (activeCount == 0) {
        effDelete(entry);
        return;
    }

    f32 targetScale;
    if (((s32 (*)(void *))func_800631a4)(&wp->attach) == 1) {
        targetScale = ((f32 (*)(void))func_80126e1c)();
    } else {
        targetScale = 1.0f;
    }
    wp->scale += 0.2f * (targetScale - wp->scale);

    f32 sx, sy, rx, ry;
    if (((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(
            &wp->attach, 1, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sx, &sy, 0, &rx, &ry, wp->unk_0c, wp->unk_10) != 0) {
        Vec3 pos2;
        Vec3 pos;
        pos.x = wp->pos.x;
        pos.y = wp->pos.y;
        pos.z = wp->pos.z;
        pos2.x = pos.x;
        pos2.y = pos.y;
        pos2.z = pos.z;
        if (wp->scissor >= 0) {
            dispSetCurScissor(wp->scissor);
        }
        dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_800a3884, entry);
    }
}

void func_800a3884(s32 cameraId, EffEntry *entry) {
    EffItemThunderWork *wp = (EffItemThunderWork *)entry->userWork;
    if (*(u32 *)((u8 *)marioGetPtr() + 8) & 0x40) {
        return;
    }

    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 drawMtx;
    Mtx34 camRot;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(camRot, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, camRot, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, 10.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    func_8005fb68(0);
    for (s32 i = 0; i < 3; i++) {
        if (wp->parts[i].timer > 0) {
            PSMTXTrans(tmp, wp->parts[i].x, wp->parts[i].y, 0.0f);
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, drawMtx);
            ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'z', 0.017453292f * wp->parts[i].rotZ);
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(drawMtx, tmp, drawMtx);
            ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'y', 0.017453292f * wp->parts[i].rotY);
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(drawMtx, tmp, drawMtx);
            func_8005f82c(wp->handle, drawMtx, (f32)(wp->parts[i].timer - 1));
        }
    }
    func_8005fb68(-1);
}

}
