#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/dispdrv.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ s32 handle0;
    /* 0x18 */ s32 handle1;
    /* 0x1C */ s32 handle2;
    /* 0x20 */ s32 duration;
    /* 0x24 */ s32 timer;
    /* 0x28 */ u8 unk_28[0x1C];
} EffJigenTimeWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);

EffEntry *func_8009cfe0(s32 type, f32 x, f32 y, f32 z);
void func_8009d134(EffEntry *entry);
void func_8009d140(EffEntry *entry);
void func_8009d238(s32 cameraId, EffEntry *entry);

EffEntry *func_8009cfe0(s32 type, f32 x, f32 y, f32 z) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "jigen_time";
    EffJigenTimeWork *wp = (EffJigenTimeWork *)__memAlloc(4, sizeof(EffJigenTimeWork));
    entry->userWork = wp;
    entry->mainFunc = func_8009d140;
    entry->flags |= 2;

    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->rotY = 0.0f;
    wp->type = type;
    if (type == 0) {
        wp->handle0 = func_8005fc64("jigen_slow", "A");
        wp->handle1 = func_8005fc64("jigen_slow", "B");
        wp->handle2 = func_8005fc64("jigen_slow", "C");
    } else {
        wp->handle0 = func_8005fc64("jigen_haste", "A");
        wp->handle1 = func_8005fc64("jigen_haste", "B");
    }
    wp->duration = func_8005fe84((s32)((u32)wp->handle0 | 0xFFFF));
    wp->timer = 0;
    ((void (*)(void *))func_80063198)(wp->unk_28);
    return entry;
}

void func_8009d134(EffEntry *entry) {
    EffJigenTimeWork *wp = (EffJigenTimeWork *)entry->userWork;
    ((void (*)(void *))func_800631b8)(wp->unk_28);
}

void func_8009d140(EffEntry *entry) {
    EffJigenTimeWork *wp = (EffJigenTimeWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    if (wp->timer > wp->duration) {
        effDelete(entry);
        return;
    }

    wp->timer++;

    f32 sx;
    f32 sy;
    f32 sp18;
    ((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(
        wp->unk_28, 0, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sx, &sy, 0, &wp->rotY, &sp18, 0.0f, 0.5f);

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_8009d238, entry);
}

void func_8009d238(s32 cameraId, EffEntry *entry) {
    EffJigenTimeWork *wp = (EffJigenTimeWork *)entry->userWork;
    Mtx34 baseMtx;
    Mtx34 tmp;
    Mtx34 drawMtx;
    f32 zOff = -20.0f;
    if ((s32)wp->rotY == 180) {
        zOff *= -1.0f;
    }
    PSMTXTrans(baseMtx, wp->pos.x, wp->pos.y, wp->pos.z);

    if (wp->type == 0) {
        ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'y', 0.017453292f * wp->rotY);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(baseMtx, tmp, drawMtx);
        PSMTXTrans(tmp, 0.0f, 0.0f, zOff);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(drawMtx, tmp, drawMtx);
        func_8005f82c(wp->handle0, drawMtx, (f32)(wp->timer - 1));
        func_8005f82c(wp->handle1, drawMtx, (f32)(wp->timer - 1));

        f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
        ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'y', -camRotY * 0.017453292f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(baseMtx, tmp, drawMtx);
        PSMTXTrans(tmp, 0.0f, 0.0f, zOff);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(drawMtx, tmp, drawMtx);
        func_8005f82c(wp->handle2, drawMtx, (f32)(wp->timer - 1));
    } else {
        ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'y', 0.017453292f * wp->rotY);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(baseMtx, tmp, drawMtx);
        PSMTXTrans(tmp, 0.0f, 0.0f, zOff);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(drawMtx, tmp, drawMtx);
        func_8005f82c(wp->handle0, drawMtx, (f32)(wp->timer - 1));
        func_8005f82c(wp->handle1, drawMtx, (f32)(wp->timer - 1));
    }
}

}
