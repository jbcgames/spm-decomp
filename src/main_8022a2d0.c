#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

typedef f32 Mtx[3][4];

extern u8 *lbl_805aea10;
extern u8 lbl_804c7698[];

extern u8 *npcGetPartById(u8 *, s32);
extern u8 *marioGetPtr(void);
extern void PSMTXIdentity(Mtx);
extern void PSMTXRotRad(Mtx, char, f32);
extern void PSMTXConcat(Mtx, Mtx, Mtx);
extern void PSMTXTrans(Mtx, f32, f32, f32);
extern u8 *camGetPtr(s32);
extern f32 func_801c3ba8(u8 *);
extern f32 reviseAngle(f32);
extern s32 camCheck3d(s32);
extern f32 angleABf(f32, f32, f32, f32);
extern void animPoseDrawMtx(s32, Mtx, s32, f32, f32);

void func_8022a2d0(void);

void func_8022a2d0(void) {
    u8 *base = lbl_805aea10;
    u8 *npc = *(u8 **)(base + 0x20);
    u8 *part2 = npcGetPartById(npc, 2);
    u8 *mario = marioGetPtr();
    u8 *w = base + 0x644;
    f32 yRot = 0.0f;
    s32 i;

    for (i = 0; i < 18; i++) {
        u8 *s = w + i * 0x30;
        f32 *tbl = (f32 *)(lbl_804c7698 + i * 0x20);
        Vec off;
        Mtx m, mRot, mT, mN, mP, mR2;
        Vec piv;
        u8 *cam;

        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 0.0f;
        if (*(s32 *)(w + 0x360) == 0) {
            f32 f;
            *(f32 *)(s + 8) = *(f32 *)(npc + 0x2a0);
            *(f32 *)(s + 0xc) = *(f32 *)(npc + 0x2a4);
            *(f32 *)(s + 0x10) = *(f32 *)(npc + 0x2a8);
            f = *(f32 *)(s + 0x14);
            off.x = f * tbl[0] + (1.0f - f) * tbl[3];
            off.y = f * tbl[1] + (1.0f - f) * tbl[4];
            off.z = f * tbl[2] + (1.0f - f) * tbl[5];
        }
        off.z += 5.0f;
        if (*(u32 *)(s + 0) & 1) {
            continue;
        }

        PSMTXIdentity(m);
        PSMTXRotRad(mRot, 'z', 0.017453292f * *(f32 *)(s + 0x20));
        PSMTXConcat(mRot, m, m);
        PSMTXTrans(mT, off.x, off.y, off.z);
        PSMTXConcat(mT, m, m);

        camGetPtr(5);
        piv.x = 0.0f;
        piv.y = func_801c3ba8(npc);
        piv.z = 0.0f;
        PSMTXTrans(mN, -piv.x, -piv.y, piv.z);
        PSMTXTrans(mP, piv.x, piv.y, piv.z);
        PSMTXRotRad(mR2, 'z', 0.017453292f * reviseAngle(*(f32 *)(npc + 0x4b0)));
        PSMTXConcat(mN, m, m);
        PSMTXConcat(mR2, m, m);
        PSMTXConcat(mP, m, m);

        cam = camGetPtr(*(s32 *)(mario + 0x120));
        if (*(u32 *)(part2 + 0x98) & 0x100) {
            if (camCheck3d(*(s32 *)(mario + 0x120))) {
                yRot = -angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), *(f32 *)(s + 8), *(f32 *)(s + 0x10));
            } else {
                yRot = -*(f32 *)(cam + 0x180);
            }
        } else if (*(u32 *)(part2 + 0x98) & 0x200) {
            yRot = -*(f32 *)(cam + 0x180);
        }

        PSMTXRotRad(mRot, 'y', 0.017453292f * yRot);
        PSMTXConcat(mRot, m, m);
        PSMTXRotRad(mRot, 'y', 0.017453292f * *(f32 *)(npc + 0x4e8));
        PSMTXConcat(mRot, m, m);

        if (camCheck3d(*(s32 *)(mario + 0x120))) {
            PSMTXTrans(mT, *(f32 *)(s + 8) - 5.0f, *(f32 *)(s + 0xc), *(f32 *)(s + 0x10));
        } else {
            PSMTXTrans(mT, *(f32 *)(s + 8), *(f32 *)(s + 0xc), *(f32 *)(s + 0x10));
        }
        PSMTXConcat(mT, m, m);

        animPoseDrawMtx(*(s32 *)(lbl_805aea10 + 4 + *(s32 *)(s + 0x24) * 4), m, 2, 0.0f, 2.0f);
    }
}

}
