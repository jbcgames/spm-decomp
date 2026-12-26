#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/hitdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <msl/math.h>

extern "C" {

typedef struct {
    /* 0x00 */ f32 baseX;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 scale;
    /* 0x10 */ s32 phase;
} BubbleSub;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ f32 scale;
    /* 0x14 */ BubbleSub sub[3];
    /* 0x50 */ f32 speedY;
    /* 0x54 */ s32 frame;
    /* 0x58 */ s32 maxFrame;
    /* 0x5C */ void * animHandle;
    /* 0x60 */ f32 waterY;
} EffMapBubbleWork;

extern void * func_8005fc64(const char * group, const char * name);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern void func_80060cf4(GXColor * col1, GXColor * col2, f32 y);
extern void func_8005fb00(s32 param_1, GXColor * col1, GXColor * col2);

u32 func_80096714(void * param_1, void * hit);
EffEntry * func_80096720(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_80096948(EffEntry * entry);
void func_80096b64(s32 cameraId, void * param);

u32 func_80096714(void * param_1, void * hit) {
    (void)param_1;
    return (*(u32 *)((u8 *)hit + 4) >> 9) & 1;
}

EffEntry * func_80096720(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "map_bubble";
    EffMapBubbleWork * wp = (EffMapBubbleWork *)__memAlloc(HEAP_EFFECT, sizeof(EffMapBubbleWork));
    entry->userWork = wp;
    entry->mainFunc = func_80096948;
    entry->flags |= 2;
    wp->type = type;
    wp->animHandle = func_8005fc64("map_bubble", "A");
    wp->frame = 0;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = scale;

    for (s32 i = 0; i < 3; i++) {
        wp->sub[i].x = 0.0f;
        wp->sub[i].baseX = frand(0.5f) - 0.25f;
    }

    wp->sub[0].scale = 1.0f;
    wp->sub[1].scale = 0.6f;
    wp->sub[2].scale = 0.72f;
    wp->sub[0].y = 0.0f;
    wp->sub[1].y = -10.0f;
    wp->sub[2].y = -13.0f;
    wp->sub[0].phase = 20;
    wp->sub[1].phase = 6;
    wp->sub[2].phase = 16;

    wp->speedY = 2.0f * (0.3f + frand(0.2f));

    f32 nrmZ;
    f32 nrmY;
    f32 nrmX;
    f32 dist = 10000.0f;
    f32 hitZ;
    f32 hitY;
    f32 hitX;
    wp->waterY = ((bool (*)(void *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32, f32, f32, f32, f32, f32))hitCheckFilter)(
                     (void *)func_80096714, &hitX, &hitY, &hitZ, &dist, &nrmX, &nrmY, &nrmZ,
                     x, 5000.0f + y, z, 0.0f, -1.0f, 0.0f)
                     ? hitY
                     : 10000.0f;

    wp->maxFrame = irand(60) + 60;
    return entry;
}

void func_80096948(EffEntry * entry) {
    EffMapBubbleWork * wp = (EffMapBubbleWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    if (wp->frame > wp->maxFrame) {
        wp->sub[0].scale -= 0.01f;
        wp->sub[1].scale -= 0.01f;
        wp->sub[2].scale -= 0.01f;
    }

    wp->frame++;
    for (s32 i = 0; i < 3; i++) {
        wp->sub[i].x = 3.0f * (f32)sin((6.2831855f * (f32)(wp->frame + wp->sub[i].phase)) / 20.0f) + wp->sub[i].baseX;
        wp->sub[i].y += wp->speedY;
        if (wp->pos.y + wp->sub[i].y >= wp->waterY) {
            wp->sub[i].scale = 0.0f;
        }
    }

    s32 dead = 0;
    for (s32 i = 0; i < 3; i++) {
        if (wp->sub[i].scale <= 0.0f) {
            dead++;
        }
    }
    if (dead == 3) {
        effDelete(entry);
        return;
    }

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(CAM_ID_3D, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_80096b64, entry);
}

void func_80096b64(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffMapBubbleWork * wp = (EffMapBubbleWork *)entry->userWork;
    Mtx34 mtx1;
    Mtx34 mtx2;
    Mtx34 mtx3;
    Mtx34 rotMtx;
    GXColor col1;
    GXColor col2;

    func_80060cf4(&col1, &col2, wp->pos.y);

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(
        rotMtx, 'y', (f32)DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle));
    PSMTXTrans(mtx1, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, rotMtx, mtx1);
    PSMTXScale(mtx2, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);

    ((void (*)(s32, GXColor, GXColor))func_8005fb00)(1, col1, col2);

    for (s32 i = 0; i < 3; i++) {
        f32 s = wp->sub[i].scale;
        if (s <= 0.0f) {
            continue;
        }
        PSMTXTrans(mtx2, s * wp->sub[i].x, wp->sub[i].y, 20.9f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx3);
        PSMTXScale(mtx2, s, s, s);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx3, mtx2, mtx3);
        func_8005f82c(wp->animHandle, mtx3, (f32)(wp->frame - 1));
    }

    GXColor r1 = {0xFF, 0xFF, 0xFF, 0xFF};
    GXColor r2 = {0xFF, 0xFF, 0xFF, 0xFF};
    ((void (*)(s32, GXColor, GXColor))func_8005fb00)(0, r1, r2);
}

}
