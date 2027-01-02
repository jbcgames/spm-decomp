#include <common.h>

extern "C" {

typedef struct Vec3Local {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

extern const u8 lbl_80340be0[];
extern void effGetTexObj(s32 id, u8 * texObj);
extern void GXLoadTexObj(u8 * texObj, s32 mapId);
extern void C_MTXLightOrtho(f32 mtx[3][4], f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
extern void C_MTXLookAt(f32 mtx[3][4], const Vec3Local * pos, const Vec3Local * up, const Vec3Local * target);
extern void PSMTXConcat(f32 a[3][4], f32 b[3][4], f32 out[3][4]);
extern void GXSetTexCoordGen2(s32 dst, s32 type, s32 src, s32 mtx, s32 norm, s32 post);
extern void GXLoadTexMtxImm(f32 mtx[3][4], s32 id, s32 type);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 reg);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 reg);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);

void func_802093ec(u8 * ctx);

void func_802093ec(u8 * ctx)
{
    f32 lightMtx[3][4];
    f32 lookMtx[3][4];
    u8 texObj[0x20];
    const u8 * base = lbl_80340be0;
    s32 stage = *(s32 *)(ctx + 0x10);
    s32 map = *(s32 *)(ctx + 0x14);
    s32 coord = *(s32 *)(ctx + 0x18);
    s32 saved = *(s32 *)(ctx + 0x1c);
    s32 mtxId;

    effGetTexObj(0x21, texObj);
    GXLoadTexObj(texObj, map);
    C_MTXLightOrtho(lightMtx, 32.0f, -32.0f, -32.0f, 32.0f, 0.5f, 0.5f, 0.5f, 0.5f);
    {
        Vec3Local pos = *(const Vec3Local *)(base + 0x408);
        Vec3Local up = *(const Vec3Local *)(base + 0x414);
        Vec3Local target = { 0.0f, 0.0f, 0.0f };
        C_MTXLookAt(lookMtx, &pos, &up, &target);
    }
    PSMTXConcat(lightMtx, lookMtx, lightMtx);

    mtxId = ((const s32 *)(base + 0x3e0))[map];
    GXSetTexCoordGen2(coord, 0, 0, mtxId, 0, 0x7d);
    GXLoadTexMtxImm(lightMtx, mtxId, 0);
    GXSetTevOrder(stage, coord, map, 0xff);
    GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
    GXSetTevColorIn(stage, 0, 0xf, 9, 0xf);
    GXSetTevAlphaIn(stage, 7, 7, 7, 0);

    *(s32 *)(ctx + 0x10) = stage + 1;
    *(s32 *)(ctx + 0x18) = coord + 1;
    *(s32 *)(ctx + 0x1c) = saved;
    *(s32 *)(ctx + 0x14) = map + 1;
}

} // extern "C"
