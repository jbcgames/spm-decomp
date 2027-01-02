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
f32 frand(f32);
s32 npcSetAnim(void*, s32, s32);
void func_801c24cc(void*, s32);

s32 func_8021e084(void* evt, s32 isFirstCall);
s32 func_8021e084(void* evt, s32 isFirstCall) {
    u8* npc = (u8*)PTR(evt, 0x168);
    s32 anim;
    (void)isFirstCall;

    if (R32(npc, 0x524) != 0) {
        return 2;
    }
    if (R32(evt, 0x98) == 0) {
        switch (R32(npc, 0x49c)) {
            case 0xd3:
                F32(npc, 0x45c) = 2.0f + frand(2.0f);
                break;
            case 0xd6:
                F32(npc, 0x45c) = 1.5f + frand(1.5f);
                break;
            case 0xd9:
            case 0xdc:
                F32(npc, 0x45c) = 1.0f + frand(1.0f);
                break;
        }
        F32(npc, 0x44c) = 0.0f;
        R32(evt, 0x9c) = -1;
        R32(evt, 0x98) = 1;
    }
    anim = R32(npc, 0x528);
    if (R32(evt, 0x9c) != anim) {
        if (npcSetAnim(npc, anim, 1)) {
            func_801c24cc(npc, 1);
        }
    }
    R32(evt, 0x9c) = anim;
    R32(evt, 0xc0) = 0;
    if (R32(npc, 0x520) == 0) {
        F32(npc, 0x44c) = 0.0f;
    }
    if (F32(npc, 0x45c) <= F32(npc, 0x44c)) {
        switch (R32(npc, 0x49c)) {
            case 0xd3:
                F32(npc, 0x45c) = 1.0f + frand(2.0f);
                break;
            case 0xd6:
                F32(npc, 0x45c) = 0.800000011920929f + frand(1.7000000476837158f);
                break;
            case 0xd9:
            case 0xdc:
                F32(npc, 0x45c) = 0.6000000238418579f + frand(1.399999976158142f);
                break;
        }
        F32(npc, 0x44c) = 0.0f;
        if (R32(npc, 0x51c) == 1) {
            R32(evt, 0xc0) = 1;
        } else {
            R32(evt, 0xc0) = 2;
        }
        return 2;
    }
    return 2;
}
}
