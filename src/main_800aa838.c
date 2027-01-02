#include <common.h>
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];

#define F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define U32(p, off) (*(u32 *)((u8 *)(p) + (off)))
#define S16(p, off) (*(s16 *)((u8 *)(p) + (off)))
#define U16(p, off) (*(u16 *)((u8 *)(p) + (off)))
#define U8(p, off)  (*(u8  *)((u8 *)(p) + (off)))
#define S8(p, off)  (*(s8  *)((u8 *)(p) + (off)))
#define PTR(p, off) (*(u8 **)((u8 *)(p) + (off)))

extern u8 lbl_80409318[];
extern u8 *effEntry(void);
extern u8 *__memAlloc(s32 heap, s32 size);
extern void func_800aac34(u8 *eff);
extern f32 frand(f32 max);
extern s32 func_8005fc64(const char *a, const char *b);

u8 *func_800aa838(s32 type, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, f32 sc);
u8 *func_800aa838(s32 type, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, f32 sc) {
    u8 *eff = effEntry();
    u8 *w;
    s32 step, count, i, j;
    f32 spread;
    (void)vz;

    *(const char **)(eff + 0x14) = "ddtas_block";
    w = __memAlloc(4, 0xb64);
    PTR(eff, 0xc) = w;
    *(void (**)(u8 *))(eff + 0x10) = func_800aac34;
    U16(eff, 0x0) |= 2;

    step = *(s32 *)(lbl_80409318 + type * 4);
    count = *(s32 *)(lbl_80409318 + 0x24 + type * 4);
    spread = *(f32 *)(lbl_80409318 + 0x48 + type * 4);

    S32(w, 0x0) = type;
    F32(w, 0x4) = x;
    F32(w, 0x8) = y;
    F32(w, 0xc) = z;
    F32(w, 0x10) = sc;
    S32(w, 0xb60) = 8;
    F32(w, 0x10) = 1.1f;
    S32(w, 0xb60) = 0;

    for (i = 0; i < count; i++) {
        for (j = 0; j < count; j++) {
            f32 px = (f32)(j * step) - 0.5f * (f32)(step * (count - 1));
            f32 py = (f32)(i * step) + 0.5f * (f32)step;
            f32 pz = (f32)step;
            f32 rx = vx + (((f32)j - 0.5f * (f32)(count - 1)) * spread + frand(1.0f) - 0.5f);
            f32 ry = vy + (((f32)i - 0.5f * (f32)(count - 1)) * spread + frand(1.0f) - 0.5f);
            u8 *p = w + (j + i * count) * 0x14;

            S16(p, 0x20) = (s16)(8.0f * px);
            S16(p, 0x22) = (s16)(8.0f * py);
            S16(p, 0x24) = (s16)(8.0f * pz);
            S8(p, 0x2c) = (s8)(8.0f * rx);
            S8(p, 0x2d) = (s8)(8.0f * ry);
            S8(p, 0x2e) = (s8)(8.0f * 0.0f);
            S16(p, 0x26) = 0;
            S16(p, 0x28) = 0;
            S16(p, 0x2a) = 0;
            S8(p, 0x2f) = (s8)(frand(32.0f) - 16.0f);
            S8(p, 0x30) = (s8)(frand(32.0f) - 16.0f);
            S8(p, 0x31) = (s8)(frand(32.0f) - 16.0f);
            U8(p, 0x33) = 1;
            U8(p, 0x32) = 0;
            S32(w, 0xb60)++;
        }
    }

    S32(w, 0x14) = func_8005fc64(
        *(const char **)(lbl_80409318 + 0x70 + type * 8),
        *(const char **)(lbl_80409318 + 0x74 + type * 8));
    S32(w, 0x18) = 120;
    S32(w, 0x1c) = 0;
    return eff;
}
