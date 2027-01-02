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
s32 irand(s32);
s32 func_8014abf8(void);
f32 reviseAngle(f32);
f32 compAngle(f32, f32);
f64 fabs(f64);

s32 func_80208898(u8* npc, f32 ang, f32 dist);
s32 func_80208898(u8* npc, f32 ang, f32 dist) {
    u8* mario = marioGetPtr();
    F32(npc, 0x52c) -= F32(npc, 0x444);
    if (F32(npc, 0x52c) <= 0.0f || R32(npc, 0x408) != 0) {
        return irand(2) + 1;
    }
    if (func_8014abf8() != 0 && R32(mario, 0x1c4) != 0) {
        if ((f32)fabs(compAngle(F32(mario, 0x174), reviseAngle(180.0f + ang))) < 60.0f || F32(mario, 0x148) < 10.0f) {
            if ((f32)fabs(compAngle(F32(npc, 0x520), reviseAngle(ang))) < 60.0f) {
                if (dist <= 100.0f) {
                    return irand(1) + 2;
                }
                if (dist <= 180.0f) {
                    return 3;
                }
                if (dist <= 210.0f) {
                    return 4;
                }
                return 0;
            }
        }
    }
    F32(npc, 0x528) -= F32(npc, 0x444);
    if (F32(npc, 0x528) > 0.0f) {
        return 0;
    }
    if (R32(mario, 0x1c4) != 0 && F32(mario, 0x60) <= 100.0f + F32(npc, 0x2a4)) {
        if ((f32)fabs(compAngle(F32(mario, 0x174), reviseAngle(180.0f + ang))) < 60.0f || F32(mario, 0x148) < 10.0f) {
            if ((f32)fabs(compAngle(F32(npc, 0x520), reviseAngle(ang))) < 60.0f) {
                if (dist <= 100.0f) {
                    return irand(1) + 2;
                }
                if (dist <= 200.0f) {
                    return 3;
                }
            }
        }
    }
    return 0;
}
}
