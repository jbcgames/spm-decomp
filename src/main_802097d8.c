#include <common.h>

extern "C" {

typedef struct AnimInner802097D8 {
    u8 pad_00[0xf4];
    u32 flags;        // 0xf4
    u8 pad_f8[0x8];
    u8 color[4];      // 0x100
    u8 pad_104[0x4];
    void * cb;        // 0x108
} AnimInner802097D8;

typedef struct Anim802097D8 {
    u8 pad_00[0x18];
    AnimInner802097D8 * inner; // 0x18
} Anim802097D8;

typedef struct Work802097D8 {
    u16 flags;      // 0x00
    u8 pad_02[0xe6];
    s32 ids4[4];    // 0xe8
    s32 ids8[8];    // 0xf8
} Work802097D8;

typedef struct Global802097D8 {
    u8 pad_00[0x14];
    s32 frame;      // 0x14
} Global802097D8;

typedef struct GXColor802097D8 {
    u8 r, g, b, a;
} GXColor802097D8;

extern Work802097D8 * lbl_805aea00;
extern Global802097D8 * gp;

extern Anim802097D8 * animGetPtr(s32 id);
extern void func_802093ec(void);
extern f32 intplGetValue(s32 mode, f32 start, f32 end, s32 step, s32 maxStep);

s32 func_802097d8(s32 animId, s32 id, s32, s32 flag);

s32 func_802097d8(s32 animId, s32 id, s32, s32 flag) {
    AnimInner802097D8 * inner = animGetPtr(animId)->inner;
    u16 mask1 = 8;
    u16 mask2 = 0x100;
    if (flag != 0) {
        mask1 = 0x10;
        mask2 = 0x100;
    }

    inner->cb = NULL;
    if (lbl_805aea00->flags & mask1) {
        for (s32 i = 0; i < 8; i++) {
            if (id == lbl_805aea00->ids8[i]) {
                inner->cb = (void *)func_802093ec;
                break;
            }
        }
    }

    s32 idx;
    for (idx = 0; idx < 4; idx++) {
        if (id == lbl_805aea00->ids4[idx]) {
            break;
        }
    }

    if (idx < 4) {
        GXColor802097D8 c1 = { 0x00, 0xff, 0x00, 0xff };
        GXColor802097D8 c2 = { 0x32, 0x7f, 0x32, 0xff };
        f32 t = intplGetValue(0xb, 0.0f, 1.0f, gp->frame - idx * 20, 60);
        if (lbl_805aea00->flags & mask2) {
            inner->color[0] = c2.r;
            inner->color[1] = c2.g;
            inner->color[2] = c2.b;
            inner->color[3] = c2.a;
            inner->flags |= 0x1000;
        } else {
            u8 r = (u8)((f32)c1.r * t + (f32)c2.r * (1.0f - t));
            u8 g = (u8)((f32)c1.g * t + (f32)c2.g * (1.0f - t));
            u8 b = (u8)((f32)c1.b * t + (f32)c2.b * (1.0f - t));
            inner->color[0] = r;
            inner->color[1] = g;
            inner->color[2] = b;
            inner->flags |= 0x1000;
            if ((lbl_805aea00->flags & mask1) && t == 0.0f) {
                lbl_805aea00->flags |= mask2;
            }
        }
    } else {
        inner->flags &= ~0x1000;
    }

    return 0;
}

}
