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

extern f64 sin(f64);
extern f64 cos(f64);
extern f64 tan(f64);
extern f64 atan2(f64, f64);
extern f64 sqrt(f64);
extern f64 fabs(f64);
extern f64 floor(f64);
extern f64 fmod(f64, f64);
extern f32 sinf(f32);
extern f32 cosf(f32);


extern u8 *effEntry(void);
extern s32 irand(s32 max);
extern u8 *__memAlloc(s32 heap, s32 size);
extern void func_800caae4(u8 *eff);
extern s32 func_8005fc64(const char *a, const char *b);
extern s32 func_800603b0(s32 a, s32 b);
extern s32 func_800ca6ec(void *a);
extern void *hitCheckFilter(s32 (*filter)(void *), f32 *hx, f32 *hy, f32 *hz, f32 *dist, f32 *nx, f32 *ny, f32 *nz, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);

u8 *func_800ca6f8(s32 type, f32 x, f32 y, f32 z, f32 ang);
u8 *func_800ca6f8(s32 type, f32 x, f32 y, f32 z, f32 ang) {
    u8 *eff = effEntry();
    s32 count;
    u8 *buf, *p;
    s32 radius;
    s32 i, delay;
    f32 hx, hy, hz, dist, nx, ny, nz;

    switch (type) {
        case 0:
        case 4:
            count = irand(2) + 3;
            break;
        case 1:
        case 5:
            count = irand(5) + 6;
            break;
        case 2:
        case 6:
            count = irand(10) + 11;
            break;
        case 3:
        case 7:
            count = irand(15) + 16;
            break;
    }

    *(const char **)(eff + 0x14) = "mizutama";
    S32(eff, 0x8) = count;
    buf = __memAlloc(4, count * 0x30);
    PTR(eff, 0xc) = buf;
    *(void (**)(u8 *))(eff + 0x10) = func_800caae4;

    S32(buf, 0x0) = type;
    F32(buf, 0x4) = x;
    F32(buf, 0x8) = y;
    F32(buf, 0xc) = z;
    F32(buf, 0x18) = 1.0f;
    S32(buf, 0x1c) = 0;
    S32(buf, 0x20) = 0;
    S32(buf, 0x2c) = func_800603b0(func_8005fc64("map_bubble", "A"), 0);

    radius = (type + 1) * 10;
    p = buf + 0x30;
    delay = 2;
    for (i = 1; i < S32(eff, 0x8); i++, p += 0x30, delay += 2) {
        if (type < 4) {
            f32 r = (f32)radius;
            f32 a = (f32)irand(360);
            F32(p, 0x4) = r * (f32)sin(0.017453292f * a);
            F32(p, 0x8) = r * -(f32)cos(0.017453292f * a);
            F32(p, 0xc) = 0.0f;
            F32(p, 0x10) = 2.0f * (f32)sin(0.017453292f * ang);
            F32(p, 0x14) = 2.0f * (f32)cos(0.017453292f * ang);
            F32(p, 0x18) = (f32)(irand(20) + 80) / 100.0f;
            S32(p, 0x24) = delay;
        } else {
            f32 r = (f32)radius;
            irand(360);
            F32(p, 0x4) = (f32)irand((s32)r * 2) - r;
            F32(p, 0x8) = 0.0f;
            F32(p, 0xc) = 0.0f;
            if (F32(p, 0x4) < 0.0f) {
                ang = 225.0f;
            } else {
                ang = 135.0f;
            }
            F32(p, 0x10) = 2.0f * (f32)sin(0.017453292f * ang);
            F32(p, 0x14) = 2.0f * (f32)cos(0.017453292f * ang);
            F32(p, 0x18) = (f32)(irand(20) + 80) / 100.0f;
            S32(p, 0x24) = delay;
        }
    }

    dist = 10000.0f;
    if (hitCheckFilter(func_800ca6ec, &hx, &hy, &hz, &dist, &nx, &ny, &nz,
                       x, y + 5000.0f, z, 0.0f, -1.0f, 0.0f) != NULL) {
        F32(PTR(eff, 0xc), 0x28) = hy;
    } else {
        F32(PTR(eff, 0xc), 0x28) = 10000.0f;
    }
    return eff;
}
