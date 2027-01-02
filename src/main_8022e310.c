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

extern u8 lbl_804cc408[];
f32 animPoseGetLoopTimes(s32);
f64 sin(f64);
f64 cos(f64);
void func_801c2558(u8*, void*);

void func_8022e310(u8* part, void* arg);

void func_8022e310(u8* part, void* arg) {
    u8* npc = *(u8**)(part + 0x388);
    f32 phase[4] = {0.0f, 0.6f, 0.5f, 0.4f};
    f32 loop = animPoseGetLoopTimes(*(s32*)(npc + 0x44));
    u8* p = *(u8**)(npc + 0x714);
    s32 idx = 0;
    while (p != NULL) {
        if (part == p) break;
        p = *(u8**)(p + 0x390);
        idx++;
    }
    s32 rank = *(s32*)(npc + 0x510) - idx;
    if (rank != 0) {
        u8* row = lbl_804cc408 + (3 - rank) * 0x48;
        *(f32*)(part + 0x20) = *(f32*)(row + 0x3c);
        *(f32*)(part + 0x24) = *(f32*)(row + 0x40);
        *(f32*)(part + 0x28) = *(f32*)(row + 0x44);
    } else {
        *(f32*)(part + 0x20) = *(f32*)(lbl_804cc408 + 0x3c);
        *(f32*)(part + 0x24) = *(f32*)(lbl_804cc408 + 0x40);
        *(f32*)(part + 0x28) = *(f32*)(lbl_804cc408 + 0x44);
        if (*(s32*)(npc + 0x510) != 0) {
            u8* row = lbl_804cc408 + (4 - *(s32*)(npc + 0x510)) * 0x48;
            *(f32*)(part + 0x24) = *(f32*)(row + 0x40) + *(f32*)(row + 0x20);
        } else {
            *(f32*)(part + 0x24) = 0.0f;
        }
    }

    s32 anim = *(s32*)(npc + 0x10c);
    if (anim == 0x19) {
        *(f32*)(part + 0x20) += (f32)(-(*(s32*)(npc + 0x508))) * (*(f32*)(part + 0x24) * -(f32)sin(1.5707964f * loop));
        *(f32*)(part + 0x24) += *(f32*)(part + 0x24) * (f32)cos(1.5707964f * loop);
    } else if (anim == 0x1a) {
        *(f32*)(part + 0x20) += (f32)(-(*(s32*)(npc + 0x508))) * (*(f32*)(part + 0x24) * -(f32)cos(3.1415927f * loop));
        *(f32*)(part + 0x24) += *(f32*)(part + 0x24) * (f32)sin(3.1415927f * loop);
    } else if (rank != 0) {
        *(f32*)(part + 0x20) = (f32)(-(*(s32*)(npc + 0x508))) * (5.0f * (f32)sin(6.2831855f * (loop + phase[rank])));
    }
    func_801c2558(part, arg);
}
}
