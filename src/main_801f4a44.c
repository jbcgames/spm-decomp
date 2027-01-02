#include <common.h>

extern "C" {

typedef struct GXColorLocal {
    u8 r, g, b, a;
} GXColorLocal;

extern u8 *gp;
extern void GXSetTevKColor(s32 id, GXColorLocal color);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 reg);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 reg);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevKColorSel(s32 stage, s32 sel);

void func_801f4a44(u8 *ctx);

void func_801f4a44(u8 *ctx)
{
    s32 stage = *(s32 *)(ctx + 0x10);
    s32 map = *(s32 *)(ctx + 0x14);
    s32 coord = *(s32 *)(ctx + 0x18);
    s32 unk = *(s32 *)(ctx + 0x1c);
    s32 t = (s32)(*(u32 *)(gp + 0x14) & 0x7fU);
    u8 val;
    GXColorLocal col;

    if (t < 0x40)
    {
        val = (u8)((t * 0x80) / 0x40);
    }
    else
    {
        val = (u8)(((0x80 - t) * 0x80) / 0x40);
    }

    {
        GXColorLocal init = { 0, 0, 0, 0xff };
        col = init;
        col.r = val;
    col.g = val;
    col.b = val;
        GXSetTevKColor(1, col);
    }
    GXSetTevOrder(stage, 0xff, 0xff, 4);
    GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
    GXSetTevColorIn(stage, 0xe, 0xf, 0xf, 0);
    GXSetTevAlphaIn(stage, 7, 7, 7, 0);
    GXSetTevKColorSel(stage, 0xd);

    *(s32 *)(ctx + 0x14) = map;
    *(s32 *)(ctx + 0x10) = stage + 1;
    *(s32 *)(ctx + 0x18) = coord;
    *(s32 *)(ctx + 0x1c) = unk;
}

} // extern "C"
