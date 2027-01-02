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
extern char lbl_8033fe24[];
s32 evtGetValue(void*, s32);
void* npcGetPartById(void*, s32);
void* marioGetPtr(void);
void spsndSFXOn_3D(const char*, Vec*);

s32 func_802022ec(void* evt, s32 isFirstCall);
s32 func_802022ec(void* evt, s32 isFirstCall) {
    s32* args = (s32*)PTR(evt, 0x14);
    u8* npc = (u8*)PTR(evt, 0x168);
    f32 t = (f32)evtGetValue(evt, args[0]);
    u8* part = (u8*)npcGetPartById(npc, 2);
    u8* mario = (u8*)marioGetPtr();
    f32 t1 = 166.6666717529297f;
    f32 t2 = 500.0f;
    f32 t3 = 666.6666870117188f;
    f32 dx = 137.5f;
    f32 bx = 30.0f;
    f32 by = 50.0f;
    f32 dy = -37.5f;
    (void)isFirstCall;

    if (t <= t1) {
        F32(part, 0x20) = bx + (dx * t) / t1;
        F32(part, 0x24) = by + (dy * t) / t1;
    } else if (t <= t2) {
        F32(part, 0x20) = bx + dx;
        F32(part, 0x24) = by + dy;
    } else {
        if (t <= t2) {
            spsndSFXOn_3D(lbl_8033fe24 + 0x19, (Vec*)(npc + 0x2a0));
        }
        F32(part, 0x20) = bx + (dx * (t3 - t)) / (t3 - t2);
        F32(part, 0x24) = by + (dy * (t3 - t)) / (t3 - t2);
    }
    if (R32(npc, 0x520) == 1 || R32(npc, 0x520) == 2) {
        F32(mario, 0x5c) = F32(part, 0x8);
        F32(mario, 0x60) = F32(part, 0xc);
        F32(mario, 0x64) = F32(part, 0x10);
        F32(mario, 0x60) -= 10.0f;
    }
    return 2;
}
}
