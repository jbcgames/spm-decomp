#include <common.h>

extern "C" {
typedef struct { u8 r, g, b, a; } GXColor;
typedef struct { f32 x, y, z; } Vec;
typedef float Mtx34[3][4];
void PSMTXTrans(Mtx34, f32, f32, f32);
void PSMTXScale(Mtx34, f32, f32, f32);
void PSMTXRotRad(Mtx34, char, f32);
void PSMTXConcat(const Mtx34, const Mtx34, Mtx34);
void PSMTXMultVecSR(const Mtx34, const Vec*, Vec*);
f32 PSVECDotProduct(const Vec*, const Vec*);
void PSVECCrossProduct(const Vec*, const Vec*, Vec*);
void PSVECSubtract(const Vec*, const Vec*, Vec*);

extern f32 lbl_80476e90[];
f32 animPoseGetLoopTimes(s32);
f64 sin(f64);
f64 cos(f64);
void func_801c2558(u8*, void*);

void func_801fa164(u8* part, void* arg);

void func_801fa164(u8* part, void* arg) {
    u8* npc = *(u8**)(part + 0x388);
    f32 loop = animPoseGetLoopTimes(*(s32*)(npc + 0x44));
    u32 frame = (u32)(60.0f * loop);
    *(f32*)(part + 0x20) = lbl_80476e90[0x21];
    *(f32*)(part + 0x24) = lbl_80476e90[0x22];
    *(f32*)(part + 0x28) = lbl_80476e90[0x23];

    if (*(s32*)(npc + 0x10c) == 0x19) {
        f32 off;
        if (frame < 0xf) {
            off = -20.0f * (f32)sin(6.2831855f * loop);
            *(f32*)(part + 0x24) += 5.0f * (f32)sin(6.2831855f * loop);
        } else if (frame < 0x1e) {
            *(f32*)(part + 0x24) += 5.0f;
            off = -20.0f;
        } else if (frame < 0x28) {
            *(f32*)(part + 0x24) += 5.0f;
            off = -20.0f + (f32)(frame - 0x1e);
        } else if (frame < 0x32) {
            off = -10.0f * (f32)cos(6.2831855f * ((f32)(frame - 0x28) / 20.0f));
            *(f32*)(part + 0x24) += 5.0f * (f32)cos(6.2831855f * ((f32)(frame - 0x28) / 20.0f));
        } else {
            off = 10.0f * (f32)cos(6.2831855f * ((f32)(frame - 0x32) / 40.0f));
            *(f32*)(part + 0x24) += -5.0f * (f32)cos(6.2831855f * ((f32)(frame - 0x32) / 40.0f));
        }
        if (*(s32*)(npc + 0x2ec) == 0) {
            *(f32*)(part + 0x20) += off;
        } else {
            *(f32*)(part + 0x28) += off;
        }
    }
    func_801c2558(part, arg);
}
}
