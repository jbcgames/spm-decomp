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
void* marioGetPtr(void);
void* npcGetPartById(void*, s32);
void PSVECSubtract(Vec*, Vec*, Vec*);
f32 PSVecMag(Vec*);
void PSVECNormalize(Vec*, Vec*);
void PSVECScale(Vec*, Vec*, f32);
void* npcIdToPtr(s32);
s32 marioCheck3d(void);

void func_801d37a8(void* npc);
void func_801d37a8(void* npc) {
    u8* mario = (u8*)marioGetPtr();
    u8* part = (u8*)npcGetPartById(npc, 9);
    Vec diff;
    f32 dist;

    PSVECSubtract((Vec*)((u8*)npc + 0x2a0), (Vec*)((u8*)npc + 0x2e0), &diff);
    dist = PSVecMag(&diff);
    if (dist > 200.0f) {
        U32(npc, 0x8) |= 0x8000;
    } else {
        U32(npc, 0x8) &= ~0x8000;
    }
    if (PTR(mario, 0x3a4) == npc && R32(mario, 0x3a8) == 1 && dist > 200.0f) {
        f32 pull = dist - 200.0f;
        f32 maxPull = 300.0f * F32(npc, 0x444);
        if (pull > maxPull) {
            pull = maxPull;
        }
        PSVECNormalize(&diff, &diff);
        PSVECScale(&diff, &diff, pull);
        F32(mario, 0x134) += -diff.x;
        F32(mario, 0x13c) += -diff.z;
    }
    U32(part, 0x98) |= 0x80;
    if (R32(npc, 0x49c) == 0x144) {
        U32(part, 0x98) &= ~0x80;
    } else if (R32(npc, 0x49c) == 0x145) {
        if (npcIdToPtr(R32(npc, 0x51c)) == 0) {
            U32(part, 0x98) &= ~0x80;
        }
    } else {
        if (npcIdToPtr(R32(npc, 0x51c)) == 0 && npcIdToPtr(R32(npc, 0x520)) == 0) {
            U32(part, 0x98) &= ~0x80;
        }
    }
    if (!marioCheck3d()) {
        switch (R32(npc, 0x49c)) {
            case 0x144:
                F32(npc, 0x2a8) = F32(npc, 0x2e8);
                break;
            case 0x145:
                F32(npc, 0x2a8) = F32(npc, 0x2e8) + 20.0f;
                break;
            case 0x146:
                F32(npc, 0x2a8) = F32(npc, 0x2e8) + 40.0f;
                break;
        }
    }
}
}
