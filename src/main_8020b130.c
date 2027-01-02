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
void func_801b4fcc(void*, Vec*);
void PSVECSubtract(Vec*, Vec*, Vec*);
f32 PSVecMag(Vec*);
void PSVECNormalize(Vec*, Vec*);
void PSVECScale(Vec*, Vec*, f32);

s32 func_8020b130(void* evt, s32 isFirstCall);
s32 func_8020b130(void* evt, s32 isFirstCall) {
    u8* npc = (u8*)PTR(evt, 0x168);
    u8* part;
    u8* sub;
    s32 done = 0;
    Vec target, diff;
    f32 dist;

    marioGetPtr();
    part = (u8*)npcGetPartById(npc, 3);
    sub = (u8*)PTR(npc, 0x54c);
    if (isFirstCall) {
        F32(evt, 0x74) = 0.0f;
        F32(evt, 0x78) = 0.5f;
    }
    F32(evt, 0x74) += F32(npc, 0x444);
    if (F32(evt, 0x74) > F32(evt, 0x78)) {
        F32(evt, 0x74) = F32(evt, 0x78);
    }
    func_801b4fcc(part, &target);
    PSVECSubtract(&target, (Vec*)(sub + 0x34), &diff);
    dist = PSVecMag(&diff);
    if (dist != 0.0f) {
        if (diff.x != 0.0f) {
            f32 ay = diff.y < 0.0f ? -diff.y : diff.y;
            if (ay > 20.0f) {
                f32 scale = 1.0f + (ay - 20.0f) / 10.0f;
                if (scale < 0.0f) scale = -scale;
                diff.y *= scale;
            }
        }
        PSVECNormalize(&diff, &diff);
        PSVECScale(&diff, &diff, 200.0f * F32(npc, 0x444));
        if (PSVecMag(&diff) >= dist) {
            F32(sub, 0x34) = target.x;
            F32(sub, 0x38) = target.y;
            F32(sub, 0x3c) = target.z;
            done = 1;
        } else {
            F32(sub, 0x34) += diff.x;
            F32(sub, 0x38) += diff.y;
            F32(sub, 0x3c) += diff.z;
        }
    } else {
        done = 1;
    }
    if (F32(evt, 0x74) / F32(evt, 0x78) > 1.0f) {
    }
    if (F32(evt, 0x74) >= F32(evt, 0x78) && done) {
        return 2;
    }
    return 0;
}
}
