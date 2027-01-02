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
extern u8 lbl_80409520[][4];
void* camGetPtr(s32);
void PSMTXTrans(Mtx, f32, f32, f32);
void PSMTXRotRad(Mtx, s8, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
void func_8005fab0(GXColor);
void func_8005f82c(s32, Mtx, f32);

void func_800b47e8(s32 camId, void* eff);
void func_800b47e8(s32 camId, void* eff) {
    u8* p;
    u8* work = (u8*)PTR(eff, 0xc);
    Mtx mBase, mTmp, mSub;
    PSMTXTrans(mBase, F32(work, 0x10), F32(work, 0x14), F32(work, 0x18));
    u8* cam = (u8*)camGetPtr(camId);
    PSMTXRotRad(mTmp, 'y', 0.01745329238474369f * -F32(cam, 0x180));
    PSMTXConcat(mBase, mTmp, mBase);
    p = work;
    for (s32 i = 0; i < R16(work, 0x26); p += 0x24, i++) {
        if (U8(p, 0x28)) {
            PSMTXTrans(mTmp, F32(p, 0x30), F32(p, 0x34), F32(p, 0x38));
            PSMTXConcat(mBase, mTmp, mSub);
            PSMTXRotRad(mTmp, 'z', 0.01745329238474369f * (f32)R16(p, 0x48));
            PSMTXConcat(mSub, mTmp, mSub);
            PSMTXRotRad(mTmp, 'y', 0.01745329238474369f * (f32)R16(p, 0x46));
            PSMTXConcat(mSub, mTmp, mSub);
            PSMTXRotRad(mTmp, 'x', 0.01745329238474369f * (f32)R16(p, 0x44));
            PSMTXConcat(mSub, mTmp, mSub);
            u8* col = lbl_80409520[i & 7];
            GXColor c;
            c.r = col[0];
            c.g = col[1];
            c.b = col[2];
            c.a = U8(p, 0x29);
            func_8005fab0(c);
            func_8005f82c(R32(work, 0x20), mSub, 0.0f);
        }
    }
    GXColor white = { 0xff, 0xff, 0xff, 0xff };
    func_8005fab0(white);
}
}
