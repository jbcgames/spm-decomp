#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ f32 rotZ;
    /* 0x14 */ s32 frame;
    /* 0x18 */ s32 maxFrame;
    /* 0x1C */ void * animA;
    /* 0x20 */ void * animB;
    /* 0x24 */ void * animC;
} EffSpmUseWork;

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(u32 handle);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern void func_8005f9e8(s32 param_1, GXColor * col1, GXColor * col2, f32 param_4);

EffEntry * func_80093520(s32 type, f32 x, f32 y, f32 z, f32 rotZ);
void func_8009365c(EffEntry * entry);
void func_80093708(s32 cameraId, void * param);

EffEntry * func_80093520(s32 type, f32 x, f32 y, f32 z, f32 rotZ) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "spm_use";
    EffSpmUseWork * wp = (EffSpmUseWork *)__memAlloc(HEAP_EFFECT, sizeof(EffSpmUseWork));
    entry->userWork = wp;
    entry->mainFunc = func_8009365c;
    entry->flags |= 2;
    wp->type = type;
    if (type == 0) {
        wp->animA = func_8005fc64("use", "A");
        wp->animB = func_8005fc64("use", "B");
        wp->animC = func_8005fc64("use", "CD");
    } else {
        wp->animA = func_8005fc64("miss", "A");
        wp->animB = func_8005fc64("miss", "B");
        wp->animC = func_8005fc64("miss", "C");
    }
    wp->frame = 0;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->rotZ = rotZ;
    wp->maxFrame = func_8005fe84((u32)wp->animA | 0xFFFF);
    return entry;
}

void func_8009365c(EffEntry * entry) {
    EffSpmUseWork * wp = (EffSpmUseWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    if (wp->frame > wp->maxFrame) {
        effDelete(entry);
        return;
    }

    wp->frame++;
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(7, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_80093708, entry);
}

void func_80093708(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffSpmUseWork * wp = (EffSpmUseWork *)entry->userWork;
    Mtx34 mtx1;
    Mtx34 mtx2;
    Mtx34 rotMtx;

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(
        rotMtx, 'y', (f32)DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle));
    PSMTXTrans(mtx1, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, rotMtx, mtx1);

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx2, 'z', (f32)DEG_TO_RAD(wp->rotZ));
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);

    PSMTXTrans(mtx2, 0.0f, 0.0f, -5.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);

    static const GXColor cols[2] = {
        {0xFF, 0xB3, 0x00, 0xFF},
        {0xFF, 0xB3, 0x00, 0xFF},
    };
    static const GXColor colB = {0xE1, 0xE1, 0xE1, 0xFF};
    if (wp->type == 0) {
        ((void (*)(s32, GXColor, GXColor, f32))func_8005f9e8)(0x11, colB, cols[0], 1.0f);
        func_8005f82c(wp->animA, mtx1, (f32)(wp->frame - 1));
        func_8005f82c(wp->animC, mtx1, (f32)(wp->frame - 1));
        func_8005f82c(wp->animB, mtx1, (f32)(wp->frame - 1));
        ((void (*)(s32, GXColor, GXColor, f32))func_8005f9e8)(-1, colB, colB, 1.0f);
    } else {
        ((void (*)(s32, GXColor, GXColor, f32))func_8005f9e8)(0x11, colB, cols[1], 1.0f);
        func_8005f82c(wp->animA, mtx1, (f32)(wp->frame - 1));
        func_8005f82c(wp->animB, mtx1, (f32)(wp->frame - 1));
        ((void (*)(s32, GXColor, GXColor, f32))func_8005f9e8)(-1, colB, colB, 1.0f);
        func_8005f82c(wp->animC, mtx1, (f32)(wp->frame - 1));
    }
}

}
