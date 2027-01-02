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
void GXBegin(u8, u8, u16);

void func_800cd814(s32 type, u8 alpha, f32 x, f32 y, f32 w, f32 h, f32 u, f32 v);
void func_800cd814(s32 type, u8 alpha, f32 x, f32 y, f32 w, f32 h, f32 u, f32 v) {
    u8 tr = 0, tg = 0, tb = 0;
    u8 br = 0, bg = 0, bb = 0;
    u8 a = 0;
    volatile f32* fifoF = (volatile f32*)0xCC008000;
    volatile u8* fifoB = (volatile u8*)0xCC008000;
    f32 x2, y2;

    switch (type) {
        case 0:
            a = alpha;
            tr = 0xff; tg = 0xff; tb = 0xff;
            br = 0xff; bg = 0xff; bb = 0xff;
            break;
        case 1:
            a = alpha;
            tr = 0xe9; tg = 0x4a; tb = 0x3f;
            br = 0xfe; bg = 0xe6; bb = 0x3e;
            break;
        case 2:
            a = alpha;
            tr = 0x3f; tg = 0x3f; tb = 0xe9;
            br = 0x74; bg = 0xc9; bb = 0xff;
            break;
    }
    GXBegin(0x80, 0, 4);
    x2 = x + w;
    y2 = y - h;

    *fifoF = x; *fifoF = y; *fifoF = 0.0f;
    *fifoB = tr; *fifoB = tg; *fifoB = tb; *fifoB = a;
    *fifoF = 0.0f; *fifoF = 0.0f;

    *fifoF = x2; *fifoF = y; *fifoF = 0.0f;
    *fifoB = tr; *fifoB = tg; *fifoB = tb; *fifoB = a;
    *fifoF = u; *fifoF = 0.0f;

    *fifoF = x2; *fifoF = y2; *fifoF = 0.0f;
    *fifoB = br; *fifoB = bg; *fifoB = bb; *fifoB = a;
    *fifoF = u; *fifoF = v;

    *fifoF = x; *fifoF = y2; *fifoF = 0.0f;
    *fifoB = br; *fifoB = bg; *fifoB = bb; *fifoB = a;
    *fifoF = 0.0f; *fifoF = v;
}
}
