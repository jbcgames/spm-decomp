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

extern u8 lbl_80496200[];
u8* camGetPtr(s32);
s32 camCheck3d(s32);
f32 angleABf(f32, f32, f32, f32);
f32 reviseAngle(f32);
f32 compAngle(f32, f32);
f64 fabs(f64);
void npcSetAnim(u8*, s32, s32);

void func_80208cc4(u8* npc);

void func_80208cc4(u8* npc) {
    s32 dir = *(s32*)(npc + 0x508);
    u8* cam = camGetPtr(5);
    u32 flags = *(u32*)(npc + 0x88);
    f32 ang;
    if ((flags & 0x01000000u) == 0) {
        if (flags & 0x20) {
            ang = *(f32*)(npc + 0x104);
        } else if (dir > 0) {
            ang = 180.0f;
        } else {
            ang = 0.0f;
        }
    } else {
        ang = 0.0f;
    }
    ang = ang + *(f32*)(npc + 0x4e8) + *(f32*)(npc + 0x3c4) - *(f32*)(npc + 0x3c8) + *(f32*)(npc + 0x3e8) + *(f32*)(npc + 0xb8);
    s32 flip = 0;
    if (flags & 0x100) {
        if (camCheck3d(5) != 0) {
            ang += -angleABf(*(f32*)(cam + 0x15c), *(f32*)(cam + 0x164), *(f32*)(npc + 0x2a0), *(f32*)(npc + 0x2a8));
        } else {
            ang += -*(f32*)(camGetPtr(5) + 0x180);
        }
    }
    ang += angleABf(*(f32*)(cam + 0x15c), *(f32*)(cam + 0x164), *(f32*)(npc + 0x2a0), *(f32*)(npc + 0x2a8));
    if ((f32)fabs(compAngle(0.0f, reviseAngle(ang))) > 90.0f && (*(u32*)(npc + 0x88) & 0x40) == 0) {
        flip = 1;
    }

    switch (*(s32*)(npc + 0x49c)) {
        case 0x1c7:
        case 0x1cb:
            if (flip != 0) {
                if (*(u8**)(npc + 0x8c) != lbl_80496200 + 0x220) {
                    *(u8**)(npc + 0x8c) = lbl_80496200 + 0x220;
                    npcSetAnim(npc, *(s32*)(npc + 0x10c), 1);
                }
            } else {
                if (*(u8**)(npc + 0x8c) != lbl_80496200 + 0x160) {
                    *(u8**)(npc + 0x8c) = lbl_80496200 + 0x160;
                    npcSetAnim(npc, *(s32*)(npc + 0x10c), 1);
                }
            }
            break;
        case 0x1c8:
            if (flip != 0) {
                if (*(u8**)(npc + 0x8c) != lbl_80496200 + 0x388) {
                    *(u8**)(npc + 0x8c) = lbl_80496200 + 0x388;
                    npcSetAnim(npc, *(s32*)(npc + 0x10c), 1);
                }
            } else {
                if (*(u8**)(npc + 0x8c) != lbl_80496200 + 0x2e0) {
                    *(u8**)(npc + 0x8c) = lbl_80496200 + 0x2e0;
                    npcSetAnim(npc, *(s32*)(npc + 0x10c), 1);
                }
            }
            break;
        default:
            if (flip != 0) {
                if (*(u8**)(npc + 0x8c) != lbl_80496200 + 0xb0) {
                    *(u8**)(npc + 0x8c) = lbl_80496200 + 0xb0;
                    npcSetAnim(npc, *(s32*)(npc + 0x10c), 1);
                }
            } else {
                if (*(u8**)(npc + 0x8c) != lbl_80496200) {
                    *(u8**)(npc + 0x8c) = lbl_80496200;
                    npcSetAnim(npc, *(s32*)(npc + 0x10c), 1);
                }
            }
            break;
    }
}
}
