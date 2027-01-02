typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;
typedef double f64;
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];
typedef struct { u8 r, g, b, a; } GXColor;
#define R32(p, o) (*(s32*)((u8*)(p) + (o)))
#define U32(p, o) (*(u32*)((u8*)(p) + (o)))
#define R16(p, o) (*(s16*)((u8*)(p) + (o)))
#define U16(p, o) (*(u16*)((u8*)(p) + (o)))
#define R8(p, o) (*(s8*)((u8*)(p) + (o)))
#define U8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F32(p, o) (*(f32*)((u8*)(p) + (o)))
#define PTR(p, o) (*(void**)((u8*)(p) + (o)))

extern "C" {
extern s32 lbl_8040a758[];
extern f32 lbl_8040a718[];
f32 intplGetValue(s32, s32, s32, f32, f32);
void effDelete(void*);
f32 angleABf(f32, f32, f32, f32);
f64 sin(f64);
f64 cos(f64);
void dispEntry(s32, s32, f32, void*, void*);
void func_800cfa80(s32, void*);

void func_800cf868(void* eff);
void func_800cf868(void* eff) {
    u8* work = (u8*)PTR(eff, 0xc);
    s32 dying = 0;
    f32 radius = 0.0f;
    s32 alpha = 0;
    if (U16(eff, 0) & 4) {
        U16(eff, 0) &= ~4;
        R32(work, 0x24) = 0x10;
    }
    if (R32(work, 0x24) < 1000) {
        R32(work, 0x24) -= 1;
    }
    if (R32(work, 0x24) < 12) {
        R32(work, 0x2c) = R32(work, 0x24) * 23;
        radius = intplGetValue(11, R32(work, 0x24), 11, 100.0f, 0.0f);
        alpha = R32(work, 0x2c);
        dying = 1;
    }
    if (R32(work, 0x24) < 0) {
        effDelete(eff);
        return;
    }
    s32 cnt = lbl_8040a758[R32(work, 0)];
    u8* p = work + 0x34;
    for (s32 i = 1; i < cnt; i++, p += 0x34) {
        f32 ang = angleABf(0.0f, 0.0f, F32(p, 0x10), F32(p, 0x14));
        F32(p, 0x14) += lbl_8040a718[R32(p, 0x28)];
        if (!dying) {
            R32(p, 0x20) += 1;
            if (R32(p, 0x20) < 12) {
                R32(p, 0x2c) = R32(p, 0x20) * 23 + 2;
                radius = intplGetValue(11, R32(p, 0x20), 11, 100.0f, 0.0f);
            } else {
                R32(p, 0x2c) = 0xff;
                radius = 0.0f;
            }
        } else {
            R32(p, 0x2c) = alpha;
        }
        F32(p, 0x4) = F32(p, 0x10) + radius * (f32)sin(0.01745329238474369f * ang);
        F32(p, 0x8) = F32(p, 0x14) + -radius * (f32)cos(0.01745329238474369f * ang);
        F32(p, 0xc) = F32(p, 0x18);
        R32(p, 0x28) = (R32(p, 0x28) + 1) & 0xf;
    }
    dispEntry(11, 4, 800.0f, (void*)func_800cfa80, eff);
}
}
