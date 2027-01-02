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
void* camGetPtr(s32);
void PSMTXRotRad(Mtx, s8, f32);
void PSMTXTrans(Mtx, f32, f32, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
void PSMTXScale(Mtx, f32, f32, f32);
void func_8005f82c(s32, Mtx, f32);
void func_8005fab0(GXColor);

void func_8009f67c(s32 camId, void* eff);
void func_8009f67c(s32 camId, void* eff) {
    u8* work = (u8*)PTR(eff, 0xc);
    if (!U8(work, 0x31)) return;
    Mtx mBase, mTmp, mRot;
    u8* cam = (u8*)camGetPtr(camId);
    PSMTXRotRad(mRot, 'y', 0.01745329238474369f * -F32(cam, 0x180));
    PSMTXTrans(mBase, F32(work, 0x14), F32(work, 0x18), F32(work, 0x1c));
    PSMTXConcat(mBase, mRot, mBase);
    if (U8(work, 0x30)) {
        PSMTXScale(mTmp, -1.0f, 1.0f, -1.0f);
        PSMTXConcat(mBase, mTmp, mBase);
    }
    func_8005f82c(*(s32*)((work + R32(work, 0x10) * 4) + 0x20), mBase, (f32)(R32(work, 0) - 1));
    u8* p = work;
    for (s32 i = 0; i < 4; i++, p += 0x18) {
        if (R16(p, 0x4c) > 0 && U8(p, 0x4e)) {
            PSMTXTrans(mTmp, F32(p, 0x3c), F32(p, 0x40), 3.0f);
            PSMTXConcat(mBase, mTmp, mTmp);
            func_8005fab0((GXColor){ 0xff, 0xff, 0xff, (u8)(s32)(255.0f * F32(p, 0x50)) });
            func_8005f82c(R32(work, 0x34), mTmp, (f32)(R16(p, 0x4c) - 1));
        }
    }
    GXColor white = { 0xff, 0xff, 0xff, 0xff };
    func_8005fab0(white);
}
}
