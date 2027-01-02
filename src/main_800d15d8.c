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
void func_8005fab0(GXColor*);
void func_8005f82c(s32, Mtx, f32);

void func_800d15d8(s32 camId, void* eff);
void func_800d15d8(s32 camId, void* eff) {
    u8* work = (u8*)PTR(eff, 0xc);
    Mtx rotMtx, baseMtx, tmpMtx, subMtx;
    u8* cam = (u8*)camGetPtr(camId);
    s32 i;
    u8* p;
    GXColor col;

    PSMTXRotRad(rotMtx, 'y', -F32(cam, 0x180) * 0.01745329238474369f);
    PSMTXTrans(baseMtx, F32(work, 0x4), F32(work, 0x8), F32(work, 0xc));
    PSMTXConcat(baseMtx, rotMtx, baseMtx);

    p = work;
    for (i = 0; i < 3; i++, p += 0x1c) {
        if (R8(p, 0x24) != 0) {
            f32 sc;
            GXColor c;
            PSMTXTrans(tmpMtx, 0.0f, F32(p, 0x28), 0.0f);
            PSMTXConcat(baseMtx, tmpMtx, subMtx);
            sc = F32(work, 0x10) * F32(p, 0x30);
            PSMTXScale(tmpMtx, sc, sc, 1.0f);
            PSMTXConcat(subMtx, tmpMtx, subMtx);
            PSMTXRotRad(tmpMtx, 'z', F32(p, 0x38) * 0.01745329238474369f);
            PSMTXConcat(subMtx, tmpMtx, subMtx);
            c.r = 255;
            c.g = 255;
            c.b = 255;
            c.a = U8(p, 0x27);
            func_8005fab0(&c);
            func_8005f82c(R32(work, 0x20), subMtx, 0.0f);
        }
    }
    col.r = 255;
    col.g = 255;
    col.b = 255;
    col.a = 255;
    func_8005fab0(&col);
    PSMTXTrans(tmpMtx, 0.0f, F32(work, 0x80), 0.0f);
    PSMTXConcat(baseMtx, tmpMtx, subMtx);
    {
        f32 sc = F32(work, 0x84) * F32(work, 0x10);
        PSMTXScale(tmpMtx, sc, sc, 1.0f);
    }
    PSMTXConcat(subMtx, tmpMtx, subMtx);
    func_8005f82c(R32(work, 0x78), subMtx, 0.0f);
}
}
