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
u8* marioGetPtr(void);
f32 distABf(f32, f32, f32, f32);
void npcSetAnim(u8*, s32, s32);

s32 func_802055a8(u8* evt, s32 isFirst);
s32 func_802055a8(u8* evt, s32 isFirst) {
    u8* npc = (u8*)PTR(evt, 0x168);
    u8* mario = marioGetPtr();
    u8* work = (u8*)PTR(npc, 0x534);
    if (isFirst) {
        R32(work, 0xc) = 0;
    }
    f32 dir = 0.0f;
    if (R32(npc, 0x2ec) == 0) {
        if (R32(npc, 0x508) == 1) {
            if (F32(mario, 0x5c) > F32(npc, 0x2a0)) {
                dir = -1.0f;
            }
        } else {
            if (F32(mario, 0x5c) < F32(npc, 0x2a0)) {
                dir = 1.0f;
            }
        }
    }
    Vec zero = { 0.0f, 0.0f, 0.0f };
    F32(npc, 0x3f0) = zero.x;
    F32(npc, 0x3f4) = zero.y;
    F32(npc, 0x3f8) = zero.z;
    f32 dist = distABf(F32(npc, 0x2a0), 0.0f, F32(mario, 0x5c), 0.0f);
    switch (R32(work, 0xc)) {
        case 0:
            if (dir != 0.0f) {
                R32(work, 0xc) = 10;
            }
            break;
        case 10:
            if (dist <= 100.0f) {
                R32(work, 0xc) = 20;
            }
            if (dist >= 200.0f) {
                R32(work, 0xc) = 30;
            }
            break;
        case 20:
            U32(npc, 8) |= 0x20000000U;
            npcSetAnim(npc, 2, 0);
            R32(work, 0xc) = 21;
            /* fallthrough */
        case 21:
            F32(npc, 0x3f0) = (250.0f * dir) * F32(npc, 0x444);
            if (dist >= 200.0f) {
                R32(work, 0xc) = 30;
            }
            break;
        case 30:
            U32(npc, 8) |= 0x20000000U;
            npcSetAnim(npc, 2, 0);
            R32(work, 0xc) = 31;
            /* fallthrough */
        case 31:
            F32(npc, 0x3f0) = (-250.0f * dir) * F32(npc, 0x444);
            if (dist <= 150.0f) {
                R32(work, 0xc) = 40;
            }
            break;
        case 40:
            npcSetAnim(npc, 0, 0);
            U32(npc, 8) &= ~0x20000000U;
            R32(work, 0xc) = 41;
            break;
        case 41:
            break;
    }
    return (R32(npc, 0x530) == 0) ? 2 : 0;
}
}
