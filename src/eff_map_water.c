#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ s16 type;
    /* 0x0E */ s16 frame;
    /* 0x10 */ Vec3 scale;
    /* 0x1C */ f32 unk_1c;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
} EffMapWaterWork;

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(u32 handle);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern void func_8005fb5c(s32 param_1);
extern void func_8005fb00(s32 param_1, GXColor * col1, GXColor * col2);
extern void func_8005fa68(s32 param_1, f32, f32, f32, f32);
extern void func_80060cf4(GXColor * col1, GXColor * col2, f32 y);
extern bool func_800611f8(f32 *, f32 *, f32 *, f32 *, f32 x);

static GXColor lbl_805ae880;
static GXColor lbl_805ae884;
static bool lbl_805ae888;
static void * lbl_805ae88c;
static void * lbl_805ae890;
static void * lbl_8050c898[8];
static void * lbl_805ae894;
static void * lbl_805ae898;
static void * lbl_805ae89c;
static void * lbl_805ae8a0;
static s16 lbl_805ae8a4;

EffEntry * func_8009461c(s32 type, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz);
void func_80094810(EffEntry * entry, s32 p2, s32 p3, s32 p4);
void func_800948f4(EffEntry * entry);
void func_800949dc(s32 cameraId, void * param);

EffEntry * func_8009461c(s32 type, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "map_water";
    EffMapWaterWork * wp = (EffMapWaterWork *)__memAlloc(HEAP_EFFECT, sizeof(EffMapWaterWork));
    entry->userWork = wp;
    entry->mainFunc = func_800948f4;
    entry->flags |= 2;
    wp->type = (s16)type;
    wp->scale.x = sx;
    wp->scale.y = sy;
    wp->scale.z = sz;

    lbl_805ae88c = func_8005fc64("map_water", "A");
    lbl_805ae890 = func_8005fc64("map_water", "B");
    lbl_8050c898[0] = func_8005fc64("map_water", "C1");
    lbl_8050c898[1] = func_8005fc64("map_water", "C2");
    lbl_8050c898[2] = func_8005fc64("map_water", "C3");
    lbl_8050c898[3] = func_8005fc64("map_water", "C4");
    lbl_8050c898[4] = func_8005fc64("map_water", "C5");
    lbl_8050c898[5] = func_8005fc64("map_water", "C6");
    lbl_8050c898[6] = func_8005fc64("map_water", "C7");
    lbl_8050c898[7] = func_8005fc64("map_water", "C8");
    lbl_805ae894 = func_8005fc64("map_water", "D1");
    lbl_805ae898 = func_8005fc64("map_water", "D2");
    lbl_805ae89c = func_8005fc64("map_water", "E");
    lbl_805ae8a0 = func_8005fc64("map_water", "F");

    func_80060cf4(&lbl_805ae880, &lbl_805ae884, y);
    lbl_805ae888 = func_800611f8(&wp->unk_1c, &wp->unk_20, &wp->unk_24, &wp->unk_28, x);
    wp->frame = 0;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    lbl_805ae8a4 = (s16)func_8005fe84((u32)lbl_805ae88c | 0xFFFF);
    return entry;
}

void func_80094810(EffEntry * entry, s32 p2, s32 p3, s32 p4) {
    u8 unk[0x1c];
    f32 v7;
    f32 v8;
    f32 v5;
    f32 v6;
    f32 v2;
    f32 v3;
    f32 v4;
    f32 v9;
    EffMapWaterWork * wp = (EffMapWaterWork *)entry->userWork;

    ((void (*)(void *))func_80063198)(unk);
    ((void (*)(void *, s32, s32))func_800631b8)(unk, p2, p3);
    ((void (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, f32 *, f32 *, f32 *, f32, f32))func_80061eb8)(
        unk, 1, &v2, &v3, &v4, 0, &v7, &v8, &v5, &v6, &v9, 0.0f, 0.0f);
    wp->scale.x = 0.5f * v7;
    wp->scale.y = v8;
    wp->scale.z = 0.5f * v5;
    if (p4 != 0) {
        wp->scale.y *= -1.0f;
    }
}

void func_800948f4(EffEntry * entry) {
    EffMapWaterWork * wp = (EffMapWaterWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    if (wp->frame > lbl_805ae8a4) {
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
    bool isMa = (gp->mapName[0] == 'm' && gp->mapName[1] == 'a');
    dispEntry(CAM_ID_3D, (s8)(isMa ? 10 : 13), ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_800949dc, entry);
}

void func_800949dc(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffMapWaterWork * wp = (EffMapWaterWork *)entry->userWork;
    Mtx34 mtx1;
    Mtx34 mtx2;
    Mtx34 rotMtx;

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(
        rotMtx, 'y', (f32)DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle));
    PSMTXTrans(mtx1, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, rotMtx, mtx1);
    PSMTXScale(mtx2, wp->scale.x, wp->scale.y, wp->scale.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);

    ((void (*)(s32, GXColor, GXColor))func_8005fb00)(1, lbl_805ae880, lbl_805ae884);

    if (lbl_805ae888) {
        func_8005fa68(1, wp->unk_1c, wp->unk_20, wp->unk_24, wp->unk_28);
    }

    func_8005fb5c(1);
    func_8005f82c(lbl_805ae88c, mtx1, (f32)(wp->frame - 1));
    func_8005f82c(lbl_805ae890, mtx1, (f32)(wp->frame - 1));

    func_8005fb5c(2);
    func_8005f82c(lbl_805ae88c, mtx1, (f32)(wp->frame - 1));
    func_8005f82c(lbl_805ae890, mtx1, (f32)(wp->frame - 1));

    func_8005fb5c(0);
    func_8005f82c(lbl_8050c898[1], mtx1, (f32)(wp->frame - 1));
    func_8005f82c(lbl_8050c898[2], mtx1, (f32)(wp->frame - 1));
    func_8005f82c(lbl_8050c898[3], mtx1, (f32)(wp->frame - 1));

    func_8005fb5c(-1);
    func_8005f82c(lbl_805ae89c, mtx1, (f32)(wp->frame - 1));

    func_8005fb5c(2);
    func_8005f82c(lbl_805ae898, mtx1, (f32)(wp->frame - 1));
    func_8005f82c(lbl_805ae894, mtx1, (f32)(wp->frame - 1));

    func_8005fb5c(0);
    func_8005f82c(lbl_805ae8a0, mtx1, (f32)(wp->frame - 1));
    func_8005f82c(lbl_8050c898[0], mtx1, (f32)(wp->frame - 1));
    func_8005f82c(lbl_8050c898[4], mtx1, (f32)(wp->frame - 1));

    func_8005fb5c(0);
    func_8005f82c(lbl_8050c898[5], mtx1, (f32)(wp->frame - 1));
    func_8005f82c(lbl_8050c898[6], mtx1, (f32)(wp->frame - 1));
    func_8005f82c(lbl_8050c898[7], mtx1, (f32)(wp->frame - 1));

    func_8005fb5c(-1);
    GXColor r1 = {0xFF, 0xFF, 0xFF, 0xFF};
    GXColor r2 = {0xFF, 0xFF, 0xFF, 0xFF};
    ((void (*)(s32, GXColor, GXColor))func_8005fb00)(0, r1, r2);

    if (lbl_805ae888) {
        func_8005fa68(0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}

}
