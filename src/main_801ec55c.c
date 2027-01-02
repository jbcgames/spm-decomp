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
u8* npcGetPartById(u8*, s32);
f32 intplGetValue(s32, s32, s32, f32, f32);

void func_801ec55c(u8* work);
void func_801ec55c(u8* work) {
    u8* npc = (u8*)PTR(work, 0);
    u8* p6 = npcGetPartById(npc, 6);
    u8* p1 = npcGetPartById(npc, 1);
    npcGetPartById(npc, 9);
    npcGetPartById(npc, 10);
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);
    f32 t = F32(work, 0xc);
    if (t < 0.3499999940395355f) {
        F32(p1, 0x24) = intplGetValue(6, (s32)(1024.0f * t), 0x200, 75.0f, 175.0f);
        F32(p6, 0x24) = intplGetValue(6, (s32)(1024.0f * t), 0x200, 140.0f, 240.0f);
    } else {
        F32(p1, 0x24) = 175.0f;
        F32(p6, 0x24) = 240.0f;
        R32(work, 0x18) = 1;
    }
    if (R32(work, 0x10) <= 0 && F32(work, 0xc) >= 0.10500000417232513f) {
        R32(work, 0x10) = 1;
    }
    p1 = npcGetPartById(npc, 1);
    u8* p2 = npcGetPartById(npc, 2);
    F32(p2, 0x20) = F32(p1, 0x20);
    F32(p2, 0x24) = F32(p1, 0x24);
    F32(p2, 0x28) = F32(p1, 0x28);
    F32(p2, 0x24) += 40.0f;
    u8* p3 = npcGetPartById(npc, 3);
    F32(p3, 0x20) = F32(p1, 0x20);
    F32(p3, 0x24) = F32(p1, 0x24);
    F32(p3, 0x28) = F32(p1, 0x28);
    F32(p3, 0x24) += 20.0f;
    u8* p4 = npcGetPartById(npc, 4);
    F32(p4, 0x20) = F32(p1, 0x20);
    F32(p4, 0x24) = F32(p1, 0x24);
    F32(p4, 0x28) = F32(p1, 0x28);
    u8* p5 = npcGetPartById(npc, 5);
    F32(p5, 0x20) = F32(p1, 0x20);
    F32(p5, 0x24) = F32(p1, 0x24);
    F32(p5, 0x28) = F32(p1, 0x28);
    F32(p5, 0x24) += -20.0f;
}
}
