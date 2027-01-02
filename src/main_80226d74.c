#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

extern u8 *npcIdToPtr(s32 id);
extern f32 reviseAngle(f32 a);
extern void PSMTXRotRad(Mtx m, s8 axis, f32 rad);
extern void PSMTXIdentity(Mtx m);
extern void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);

void func_80226d74(u8 *npc, f32 *r, s32 a2, s32 a3, f32 *rz, f32 *ry, f32 *rx);

void func_80226d74(u8 *npc, f32 *r, s32 a2, s32 a3, f32 *rz, f32 *ry, f32 *rx) {
    (void)a2;
    (void)a3;
    u8 *target = npcIdToPtr(*(s32 *)(npc + 0x510));
    if (target == 0) {
        return;
    }
    *rz = reviseAngle(360.0f * *(f32 *)(npc + 0x444) + *rz);
    *ry = reviseAngle(10.0f * *(f32 *)(npc + 0x444) + *ry);
    *rx = reviseAngle(10.0f * *(f32 *)(npc + 0x444) + *rx);
    Mtx mtxX, mtxY, mtxZ, mtxT, mtx;
    PSMTXRotRad(mtxX, 'x', 0.01745329238474369f * *rx);
    PSMTXRotRad(mtxY, 'y', 0.01745329238474369f * *ry);
    PSMTXRotRad(mtxZ, 'z', 0.01745329238474369f * *rz);
    PSMTXIdentity(mtx);
    PSMTXTrans(mtxT, *r, 0.0f, 0.0f);
    PSMTXConcat(mtxT, mtx, mtx);
    PSMTXConcat(mtxZ, mtx, mtx);
    PSMTXConcat(mtxY, mtx, mtx);
    PSMTXConcat(mtxX, mtx, mtx);
    f32 pos[3];
    pos[0] = mtx[0][3];
    pos[1] = mtx[1][3];
    pos[2] = mtx[2][3];
    *(f32 *)(npc + 0x2a0) = *(f32 *)(target + 0x2a0) + pos[0];
    *(f32 *)(npc + 0x2a4) = 30.0f + (*(f32 *)(target + 0x2a4) + pos[1]);
    *(f32 *)(npc + 0x2a8) = (*(f32 *)(target + 0x2a8) + pos[2]) - 0.10000000149011612f;
}

} // extern "C"
