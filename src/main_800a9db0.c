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
void PSMTXTrans(Mtx, f32, f32, f32);
void PSMTXScale(Mtx, f32, f32, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
void PSMTXRotRad(Mtx, s8, f32);
void func_8005fb68(s32);
void func_8005f82c(s32, Mtx, f32);

void func_800a9db0(s32 camId, void* eff);
void func_800a9db0(s32 camId, void* eff) {
    u8* p;
    u8* work = (u8*)PTR(eff, 0xc);
    s32 i;
    Mtx baseMtx, tmpMtx, subMtx;
    (void)camId;

    PSMTXTrans(baseMtx, F32(work, 0x4), F32(work, 0x8), F32(work, 0xc));
    PSMTXScale(tmpMtx, F32(work, 0x10), F32(work, 0x10), F32(work, 0x10));
    PSMTXConcat(baseMtx, tmpMtx, baseMtx);

    p = work;
    for (i = 0; i < R32(work, 0xbc); p += 0x28, i++) {
        PSMTXTrans(tmpMtx, F32(p, 0x1c), F32(p, 0x20), F32(p, 0x24));
        PSMTXConcat(baseMtx, tmpMtx, subMtx);
        PSMTXRotRad(tmpMtx, 'z', 0.01745329238474369f * (0.125f * (f32)R16(p, 0x38)));
        PSMTXConcat(subMtx, tmpMtx, subMtx);
        PSMTXRotRad(tmpMtx, 'y', 0.01745329238474369f * (0.125f * (f32)R16(p, 0x36)));
        PSMTXConcat(subMtx, tmpMtx, subMtx);
        PSMTXRotRad(tmpMtx, 'x', 0.01745329238474369f * (0.125f * (f32)R16(p, 0x34)));
        PSMTXConcat(subMtx, tmpMtx, subMtx);
        if (R32(work, 0x0) <= 1 && R16(p, 0x40) != 0) {
            func_8005fb68(0);
        }
        func_8005f82c(R32(work, 0x14), subMtx, (f32)(R16(work, 0x1a) - 1));
        func_8005fb68(-1);
    }
}
}
