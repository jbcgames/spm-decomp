#include <common.h>

extern "C" {

typedef struct GXColorLocal {
    u8 r, g, b, a;
} GXColorLocal;

extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 reg);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 reg);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern s64 OSGetTime(void);
extern void GXSetTevColor(s32 reg, GXColorLocal color);

void func_801d9d6c(u8 * ctx);

void func_801d9d6c(u8 * ctx)
{
    s32 stage = *(s32 *)(ctx + 0x10);
    s32 map = *(s32 *)(ctx + 0x14);
    s32 coord = *(s32 *)(ctx + 0x18);

    GXSetTevOrder(stage, coord, map, 0xff);
    GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
    GXSetTevColorIn(stage, 2, 0xf, 0xf, 0xf);
    GXSetTevAlphaIn(stage, 0, 7, 7, 7);

    if ((OSGetTime() / ((*(u32 *)0x800000f8 >> 2) / 1000)) % 240 > 120)
    {
        GXSetTevColor(1, (GXColorLocal){ 255, 255, 255, 255 });
    }
    else
    {
        GXSetTevColor(1, (GXColorLocal){ 0, 0, 0, 255 });
    }

    *(s32 *)(ctx + 0x18) = coord + 1;
    *(s32 *)(ctx + 0x10) = stage + 1;
    *(s32 *)(ctx + 0x14) = map + 1;
}

} // extern "C"
