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
void mapGetBlend(u8*);
s32 func_800631a4(void*);
u8* camGetPtr(s32);
void PSMTXRotRad(Mtx, s8, f32);
void PSMTXTrans(Mtx, f32, f32, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
void PSMTXScale(Mtx, f32, f32, f32);
void func_8005fb68(s32);
void func_8005f82c(s32, Mtx, f32);

void func_800a2ad0(s32 camId, void* eff);
void func_800a2ad0(s32 camId, void* eff) {
    u8* p;
    u8* work = (u8*)PTR(eff, 0xc);
    u8 blend[4];
    mapGetBlend(blend);
    if (func_800631a4(work + 0x1c) == 1 || blend[3] != 0) {
        Mtx mBase, mTmp, mSub, mRot;
        u8* cam = camGetPtr(camId);
        PSMTXRotRad(mRot, 'y', 0.01745329238474369f * -F32(cam, 0x180));
        PSMTXTrans(mBase, F32(work, 0x4), F32(work, 0x8), F32(work, 0xc));
        PSMTXConcat(mBase, mRot, mBase);
        PSMTXScale(mTmp, F32(work, 0x10), F32(work, 0x14), F32(work, 0x10));
        PSMTXConcat(mBase, mTmp, mBase);
        PSMTXRotRad(mTmp, 'z', 0.01745329238474369f * F32(work, 0x18));
        PSMTXConcat(mBase, mTmp, mBase);
        func_8005fb68(0);
        p = work;
        for (s32 i = 0; i < 4; i++, p += 0x34) {
            PSMTXTrans(mTmp, F32(p, 0x44), F32(p, 0x48), 0.0f);
            PSMTXConcat(mBase, mTmp, mSub);
            PSMTXScale(mTmp, F32(p, 0x54), F32(p, 0x58), F32(p, 0x5c));
            PSMTXConcat(mSub, mTmp, mSub);
            PSMTXRotRad(mTmp, 'x', 0.01745329238474369f * F32(p, 0x60));
            PSMTXConcat(mSub, mTmp, mSub);
            PSMTXRotRad(mTmp, 'y', 0.01745329238474369f * F32(p, 0x64));
            PSMTXConcat(mSub, mTmp, mSub);
            PSMTXRotRad(mTmp, 'z', 0.01745329238474369f * F32(p, 0x68));
            PSMTXConcat(mSub, mTmp, mSub);
            func_8005f82c(R32(work, 0x38), mSub, (f32)(R32(work, 0x40) - 1));
        }
        func_8005fb68(-1);
    }
}
}
