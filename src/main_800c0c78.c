#include <common.h>

typedef f32 Mtx[3][4];

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 r, g, b, a;
} GXColor800c0c78;

typedef struct {
    u8 pad00[0x54];
    Mtx viewMtx;
} Cam800c0c78;

typedef struct {
    u8 pad00[0x44];
    char mapName[0x20];
} Gp800c0c78;

typedef struct {
    u8 pad00[0x8];
    f32 x, y, z;
    f32 sx, sy, sz;
    u8 pad20[0x4];
    f32 alpha;
} Work800c0c78;

typedef struct {
    u8 pad00[0xc];
    Work800c0c78 *wp;
} Param800c0c78;

typedef volatile union {
    u8 uc;
    u16 us;
    u32 ui;
    f32 f;
} WGPipe800c0c78;

#define WGPIPE800C (*(WGPipe800c0c78 *)0xCC008000)

static inline void GXPosition3f32_800c(f32 x, f32 y, f32 z) {
    WGPIPE800C.f = x;
    WGPIPE800C.f = y;
    WGPIPE800C.f = z;
}

extern "C" {
extern Gp800c0c78 *gp;

Cam800c0c78 *camGetPtr(s32 id);
void GXSetCullMode(s32 mode);
void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor800c0c78 color);
void GXSetNumChans(u8 nChans);
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
s32 strncmp(const char *s1, const char *s2, u32 n);
s32 strcmp(const char *s1, const char *s2);
void GXSetChanMatColor(s32 chan, GXColor800c0c78 mat_color);
void GXSetNumTevStages(u8 nStages);
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void GXSetTevOp(s32 id, s32 mode);
void GXSetTevSwapMode(s32 stage, s32 ras_sel, s32 tex_sel);
void GXSetNumTexGens(u8 nTexGens);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32 attr, s32 type);
void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void GXLoadPosMtxImm(const Mtx mtx, u32 id);
void GXSetCurrentMtx(u32 id);
void GXSetLineWidth(u8 width, s32 texOffsets);
void GXBegin(s32 type, s32 vtxfmt, u16 nverts);

void func_800c0c78(s32 camId, Param800c0c78 *param);
}

void func_800c0c78(s32 camId, Param800c0c78 *param) {
    const char *mapName;
    Work800c0c78 *wp = param->wp;
    Cam800c0c78 *cam = camGetPtr(camId);
    Mtx mtxT, mtxS;

    GXSetCullMode(0);
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor800c0c78){0xff, 0xff, 0xff, 0xff});
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);

    mapName = gp->mapName;
    if ((strncmp(mapName, "12345678\0ls" + 9, 2) == 0 && strcmp(mapName, "ls4_12") != 0) ||
        strcmp(mapName, "sp4_17") == 0) {
        GXSetChanMatColor(4, (GXColor800c0c78){0xff, 0xff, 0xff, (u8)(255.0f * wp->alpha)});
    } else {
        GXSetChanMatColor(4, (GXColor800c0c78){0, 0, 0, (u8)(255.0f * wp->alpha)});
    }

    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    GXSetTevSwapMode(0, 0, 0);
    GXSetNumTexGens(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);

    PSMTXTrans(mtxT, wp->x, wp->y, wp->z);
    PSMTXScale(mtxS, wp->sx, wp->sy, wp->sz);
    PSMTXConcat(mtxT, mtxS, mtxT);
    PSMTXConcat(cam->viewMtx, mtxT, mtxT);
    GXLoadPosMtxImm(mtxT, 0);
    GXSetCurrentMtx(0);
    GXSetLineWidth(0x10, 0);

    Vec3 vMin = {-0.5f, 0.0f, -0.5f};
    Vec3 vMax = {0.5f, 1.0f, 0.5f};

    GXBegin(0xb0, 0, 5);
    GXPosition3f32_800c(vMin.x, vMin.y, vMin.z);
    GXPosition3f32_800c(vMin.x, vMax.y, vMin.z);
    GXPosition3f32_800c(vMin.x, vMax.y, vMax.z);
    GXPosition3f32_800c(vMin.x, vMin.y, vMax.z);
    GXPosition3f32_800c(vMin.x, vMin.y, vMin.z);

    GXBegin(0xb0, 0, 5);
    GXPosition3f32_800c(vMax.x, vMin.y, vMin.z);
    GXPosition3f32_800c(vMax.x, vMax.y, vMin.z);
    GXPosition3f32_800c(vMax.x, vMax.y, vMax.z);
    GXPosition3f32_800c(vMax.x, vMin.y, vMax.z);
    GXPosition3f32_800c(vMax.x, vMin.y, vMin.z);

    GXBegin(0xb0, 0, 5);
    GXPosition3f32_800c(vMin.x, vMin.y, vMin.z);
    GXPosition3f32_800c(vMax.x, vMin.y, vMin.z);
    GXPosition3f32_800c(vMax.x, vMin.y, vMax.z);
    GXPosition3f32_800c(vMin.x, vMin.y, vMax.z);
    GXPosition3f32_800c(vMin.x, vMin.y, vMin.z);

    GXBegin(0xb0, 0, 5);
    GXPosition3f32_800c(vMin.x, vMax.y, vMin.z);
    GXPosition3f32_800c(vMax.x, vMax.y, vMin.z);
    GXPosition3f32_800c(vMax.x, vMax.y, vMax.z);
    GXPosition3f32_800c(vMin.x, vMax.y, vMax.z);
    GXPosition3f32_800c(vMin.x, vMax.y, vMin.z);

    GXBegin(0xb0, 0, 5);
    GXPosition3f32_800c(vMin.x, vMin.y, vMin.z);
    GXPosition3f32_800c(vMin.x, vMax.y, vMin.z);
    GXPosition3f32_800c(vMax.x, vMax.y, vMin.z);
    GXPosition3f32_800c(vMax.x, vMin.y, vMin.z);
    GXPosition3f32_800c(vMin.x, vMin.y, vMin.z);

    GXBegin(0xb0, 0, 5);
    GXPosition3f32_800c(vMin.x, vMin.y, vMax.z);
    GXPosition3f32_800c(vMin.x, vMax.y, vMax.z);
    GXPosition3f32_800c(vMax.x, vMax.y, vMax.z);
    GXPosition3f32_800c(vMax.x, vMin.y, vMax.z);
    GXPosition3f32_800c(vMin.x, vMin.y, vMax.z);
}
