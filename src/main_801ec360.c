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
void* npcGetPartById(void*, s32);
f64 sin(f64);

void func_801ec360(void* work);
void func_801ec360(void* work) {
    void* npc = PTR(work, 0x0);
    u8* p6 = (u8*)npcGetPartById(npc, 6);
    u8* p1 = (u8*)npcGetPartById(npc, 1);
    u8* p;
    f32 t;

    npcGetPartById(npc, 9);
    npcGetPartById(npc, 10);
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);

    t = F32(work, 0xc);
    if (t < 2.25f) {
        while (t >= 1.0f) {
            t -= 1.0f;
        }
        F32(p1, 0x24) = 80.0f + -5.0f * (f32)sin(360.0f * t * 0.01745329238474369f);
        F32(p6, 0x24) = 145.0f + -5.0f * (f32)sin(360.0f * t * 0.01745329238474369f);
    } else {
        F32(p1, 0x24) = 75.0f;
        F32(p6, 0x24) = 140.0f;
        R32(work, 0x18) = 1;
    }

    p1 = (u8*)npcGetPartById(npc, 1);
    p = (u8*)npcGetPartById(npc, 2);
    F32(p, 0x20) = F32(p1, 0x20);
    F32(p, 0x24) = F32(p1, 0x24) + 40.0f;
    F32(p, 0x28) = F32(p1, 0x28);

    p = (u8*)npcGetPartById(npc, 3);
    F32(p, 0x20) = F32(p1, 0x20);
    F32(p, 0x24) = F32(p1, 0x24) + 20.0f;
    F32(p, 0x28) = F32(p1, 0x28);

    p = (u8*)npcGetPartById(npc, 4);
    F32(p, 0x20) = F32(p1, 0x20);
    F32(p, 0x24) = F32(p1, 0x24);
    F32(p, 0x28) = F32(p1, 0x28);

    p = (u8*)npcGetPartById(npc, 5);
    F32(p, 0x20) = F32(p1, 0x20);
    F32(p, 0x24) = F32(p1, 0x24) - 20.0f;
    F32(p, 0x28) = F32(p1, 0x28);
}
}
