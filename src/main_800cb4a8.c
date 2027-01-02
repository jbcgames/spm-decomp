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
void animPoseRelease(s32);
void effDelete(void*);
f64 sin(f64);
f64 cos(f64);
f32 dispCalcZ(Vec*);
void dispEntry(s32, s32, f32, void*, void*);
void func_800cb6d8(s32, void*);
void func_800cbbd4(s32, void*);

void func_800cb4a8(void* eff);
void func_800cb4a8(void* eff) {
    u8* work = (u8*)PTR(eff, 0xc);
    s32 done = 0;
    Vec pos;
    pos.x = F32(work, 4);
    pos.y = F32(work, 8);
    pos.z = F32(work, 0xc);
    s32 type = R32(work, 0);
    if (U16(eff, 0) & 4) {
        s32 id = R32(PTR(eff, 0xc), 0x2c);
        if (id != -1) animPoseRelease(id);
        effDelete(eff);
        return;
    }
    u8* p = work + 0x30;
    for (s32 i = 1; i < R32(eff, 8); i++, p += 0x30) {
        F32(p, 0x4) += F32(p, 0x20) * (f32)sin(0.01745329238474369f * F32(p, 0x1c));
        F32(p, 0xc) += F32(p, 0x20) * -(f32)cos(0.01745329238474369f * F32(p, 0x1c));
        F32(p, 0x8) += F32(p, 0x24);
        F32(p, 0x24) -= F32(p, 0x28);
        if (type < 6) {
            F32(p, 0x18) += (20.0f - F32(p, 0x18)) * 0.125f;
        } else {
            F32(p, 0x18) += (720.0f - F32(p, 0x18)) * 0.03125f;
        }
        if (F32(p, 0x8) < -100.0f) {
            done++;
        }
    }
    if (done >= R32(eff, 8) - 1) {
        s32 id = R32(PTR(eff, 0xc), 0x2c);
        if (id != -1) animPoseRelease(id);
        effDelete(eff);
        return;
    }
    if (type < 7) {
        dispEntry(5, 0xd, dispCalcZ(&pos), (void*)func_800cb6d8, eff);
    } else {
        dispEntry(5, 0xd, dispCalcZ(&pos), (void*)func_800cbbd4, eff);
    }
}
}
