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
void* camGetPtr(s32);
void PSMTXRotRad(Mtx, s8, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
void animPoseSetFlagF0On(s32, u32);
void animPoseSetMaterialEvtColor(s32, GXColor*);
void animPoseDrawMtx(s32, Mtx, s32, f32, f32);

void func_800cf1e0(s32 camId, void* eff);
void func_800cf1e0(s32 camId, void* eff) {
    u8* work = (u8*)PTR(eff, 0xc);
    s32 baseAlpha = R32(work, 0x2c);
    Mtx baseMtx;
    Mtx rotMtx;
    Mtx subMtx;
    u8* cam;
    s32 i;
    u8* p;
    (void)camId;

    PSMTXTrans(baseMtx, F32(work, 0xc), F32(work, 0x10), F32(work, 0x14));
    cam = (u8*)camGetPtr(5);
    PSMTXRotRad(rotMtx, 'y', -F32(cam, 0x180) * 0.01745329238474369f);
    PSMTXConcat(baseMtx, rotMtx, baseMtx);

    p = work + 0x38;
    for (i = 1; i < R32(eff, 0x8); i++, p += 0x38) {
        if (R32(p, 0x2c) != 0) {
            GXColor col;
            PSMTXTrans(subMtx, F32(p, 0xc), F32(p, 0x10), F32(p, 0x14));
            PSMTXConcat(baseMtx, subMtx, subMtx);
            animPoseSetFlagF0On(R32(p, 0x34), 0x2000);
            col.r = 255;
            col.g = 255;
            col.b = 255;
            col.a = (u8)((R32(p, 0x2c) * baseAlpha) / 255);
            animPoseSetMaterialEvtColor(R32(p, 0x34), &col);
            if (F32(p, 0x18) < 0.0f) {
                animPoseDrawMtx(R32(p, 0x34), subMtx, 1, 0.0f, 2.0f);
                animPoseDrawMtx(R32(p, 0x34), subMtx, 2, 0.0f, 2.0f);
                animPoseDrawMtx(R32(p, 0x34), subMtx, 3, 0.0f, 2.0f);
            } else {
                animPoseDrawMtx(R32(p, 0x34), subMtx, 1, 180.0f, 2.0f);
                animPoseDrawMtx(R32(p, 0x34), subMtx, 2, 180.0f, 2.0f);
                animPoseDrawMtx(R32(p, 0x34), subMtx, 3, 180.0f, 2.0f);
            }
        }
    }
}
}
