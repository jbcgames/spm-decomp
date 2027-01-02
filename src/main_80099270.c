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
void PSMTXMultVec(Mtx, Vec*, Vec*);
s32 func_800630b8(void*, s32, s32, Mtx);
void func_8005fab0(GXColor*);
void func_8005f82c(s32, Mtx, f32);

void func_80099270(s32 camId, void* eff);
void func_80099270(s32 camId, void* eff) {
    u8* work = (u8*)PTR(eff, 0xc);
    Mtx rotMtx;
    Mtx baseMtx;
    Mtx tmpMtx;
    Mtx subMtx;
    GXColor col;
    GXColor col2;
    Vec v;
    s32 i;
    u8* p;

    void* cam = camGetPtr(camId);
    PSMTXRotRad(rotMtx, 'y', -F32(cam, 0x180) * 0.01745329238474369f);
    if (!func_800630b8(work + 0xc8, 1, 0, baseMtx)) {
        PSMTXTrans(baseMtx, F32(work, 0x8), F32(work, 0xc), F32(work, 0x10));
    }
    col.r = 255;
    col.g = 255;
    col.b = 255;
    col.a = (u8)(s32)(255.0f * F32(work, 0x1c));
    func_8005fab0(&col);
    PSMTXTrans(tmpMtx, -60.0f, 70.0f, 0.0f);
    PSMTXConcat(baseMtx, tmpMtx, baseMtx);
    func_8005f82c(R32(work, 0x14), baseMtx, (f32)(R32(work, 0x0) - 1));

    p = work;
    for (i = 0; i < 6; i++) {
        PSMTXMultVec(baseMtx, (Vec*)(p + 0x20), &v);
        PSMTXTrans(tmpMtx, v.x, v.y, v.z);
        PSMTXConcat(tmpMtx, rotMtx, subMtx);
        func_8005f82c(R32(work, 0x18), subMtx, (f32)(R32(p, 0x38) - 1));
        p += 0x1c;
    }

    col2.r = 255;
    col2.g = 255;
    col2.b = 255;
    col2.a = 255;
    func_8005fab0(&col2);
}
}
