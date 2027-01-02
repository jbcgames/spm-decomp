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
void PSMTXScale(Mtx, f32, f32, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
void func_8005f82c(s32, Mtx, f32);

void func_800a5ce0(s32 camId, void* eff);
void func_800a5ce0(s32 camId, void* eff) {
    u8* work = (u8*)PTR(eff, 0xc);
    Mtx baseMtx, tmpMtx, subMtx, rotMtx;
    u8* cam = (u8*)camGetPtr(camId);
    s32 i;
    u8* p;

    PSMTXRotRad(rotMtx, 'y', -F32(cam, 0x180) * 0.01745329238474369f);
    PSMTXTrans(baseMtx, F32(work, 0x4), F32(work, 0x8), F32(work, 0xc));
    PSMTXConcat(baseMtx, rotMtx, baseMtx);
    PSMTXScale(tmpMtx, F32(work, 0x10), F32(work, 0x10), 1.0f);
    PSMTXConcat(baseMtx, tmpMtx, baseMtx);
    func_8005f82c(*(s32*)((work + R32(work, 0x28) * 4) + 0x18), baseMtx, (f32)(R32(work, 0x24) - 1));

    p = work;
    for (i = 0; i < 6; i++, p += 0x18) {
        if (U8(p, 0x38) && R32(p, 0x3c) > 0) {
            PSMTXTrans(tmpMtx, F32(p, 0x40), F32(p, 0x44), 0.0f);
            PSMTXConcat(baseMtx, tmpMtx, subMtx);
            func_8005f82c(R32(work, 0x2c), subMtx, (f32)(R32(p, 0x3c) - 1));
        }
    }
    p = work;
    for (i = 0; i < 11; i++, p += 0x18) {
        if (U8(p, 0xd4) && R32(p, 0xd8) > 0) {
            PSMTXTrans(tmpMtx, F32(p, 0xdc), F32(p, 0xe0), 0.0f);
            PSMTXConcat(baseMtx, tmpMtx, subMtx);
            func_8005f82c(R32(work, 0xc8), subMtx, (f32)(R32(p, 0xd8) - 1));
        }
    }
}
}
