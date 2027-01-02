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
extern u8 lbl_804a8d18[];
void func_801c23b0(void*, u16);
void __memFree(s32, void*);
void* __memAlloc(s32, u32);
void* memset(void*, s32, u32);
void* npcAddPart(void*, void*);

s32 func_80214cc4(void* evt, s32 isFirstCall);
s32 func_80214cc4(void* evt, s32 isFirstCall) {
    u8* npc = (u8*)PTR(evt, 0x168);
    u8* work = (u8*)PTR(npc, 0x524);
    s32 i;
    (void)isFirstCall;

    if (work != 0) {
        for (i = 0; i < R32(work, 0x300); i++) {
            u8* part = (u8*)PTR(work, i * 4);
            func_801c23b0(PTR(part, 0x388), U16(part, 0));
        }
        __memFree(1, work);
        PTR(npc, 0x524) = 0;
    }
    work = (u8*)__memAlloc(1, 0x304);
    memset(work, 0, 0x304);
    R32(work, 0x300) = 0xc0;
    for (i = 0; i < R32(work, 0x300); i++) {
        u8* part;
        R16(lbl_804a8d18, 0) = (s16)(i + 0x1b);
        F32(lbl_804a8d18, 0x8) = F32(npc, 0x2a0) - 12.0f * (f32)(i / 4);
        F32(lbl_804a8d18, 0xc) = -50.0f;
        F32(lbl_804a8d18, 0x10) = F32(npc, 0x2a8) + 20.0f * (f32)(i % 4) - 40.0f;
        part = (u8*)npcAddPart(npc, lbl_804a8d18);
        PTR(work, i * 4) = part;
        if (R32(npc, 0x49c) == 0x11c) {
            R32(part, 0x378) = 4;
        } else {
            R32(part, 0x378) = 1;
        }
        U32(part, 0x98) |= 0xc0;
    }
    PTR(npc, 0x524) = work;
    return 2;
}
}
