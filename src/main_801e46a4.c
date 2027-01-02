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
f32 reviseAngle(f32);
void PSMTXRotRad(Mtx, s8, f32);
void PSMTXTrans(Mtx, f32, f32, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
void PSVECAdd(Vec*, Vec*, Vec*);
s32 func_801cf16c(void*, Vec*, Vec*, f32*, f32);

void func_801e46a4(void* npc);
void func_801e46a4(void* npc) {
    Vec vel;
    f32 savedAng;
    vel.x = F32(npc, 0x3f0);
    vel.y = F32(npc, 0x3f4);
    vel.z = F32(npc, 0x3f8);

    F32(npc, 0x2c8) = F32(npc, 0x2bc);
    F32(npc, 0x2cc) = F32(npc, 0x2c0);
    F32(npc, 0x2d0) = F32(npc, 0x2c4);
    F32(npc, 0x2bc) = F32(npc, 0x2a0);
    F32(npc, 0x2c0) = F32(npc, 0x2a4);
    F32(npc, 0x2c4) = F32(npc, 0x2a8);
    if (U32(npc, 0x46c) & 4) {
        return;
    }
    if (F32(npc, 0x618) != 0.0f) {
        Mtx mNeg, mPos, mTr;
        PSMTXRotRad(mNeg, 'z', reviseAngle(-F32(npc, 0x618)) * 0.01745329238474369f);
        PSMTXRotRad(mPos, 'z', F32(npc, 0x618) * 0.01745329238474369f);
        PSMTXTrans(mTr, vel.x, vel.y, vel.z);
        PSMTXConcat(mNeg, mTr, mTr);
        vel.x = mTr[0][3];
        vel.y = 0.0f;
        vel.z = mTr[2][3];
        PSMTXTrans(mTr, vel.x, vel.y, vel.z);
        PSMTXConcat(mPos, mTr, mTr);
        vel.x = mTr[0][3];
        vel.y = mTr[1][3];
        vel.z = mTr[2][3];
    } else {
        vel.y = 0.0f;
    }
    savedAng = F32(npc, 0x3b4);
    if (U32(npc, 0x8) & 4) {
        PSVECAdd((Vec*)((u8*)npc + 0x2a0), &vel, (Vec*)((u8*)npc + 0x2a0));
    } else {
        Vec pos, v2;
        pos.x = F32(npc, 0x2a0);
        pos.y = F32(npc, 0x2a4);
        pos.z = F32(npc, 0x2a8);
        v2 = vel;
        R32(npc, 0x408) = func_801cf16c(npc, &pos, &v2, &F32(npc, 0x3b4), F32(npc, 0x618));
        if (R32(npc, 0x408) != 0) {
            F32(npc, 0x2a0) = F32(npc, 0x2bc);
            F32(npc, 0x2a4) = F32(npc, 0x2c0);
            F32(npc, 0x2a8) = F32(npc, 0x2c4);
        } else {
            F32(npc, 0x2a0) = pos.x;
            F32(npc, 0x2a4) = pos.y;
            F32(npc, 0x2a8) = pos.z;
        }
    }
    if (R32(npc, 0x2f8) == 3) {
        F32(npc, 0x3b4) = savedAng;
    }
}
}
