#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

extern u8 * npcGetPartById(void * npc, s32 id);
extern void * animGetPtr(void);
extern void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXConcat(Mtx a, Mtx b, Mtx ab);

s32 func_80231084(void * npc, s32 nodeId, Mtx mtx);

s32 func_80231084(void * npc, s32 nodeId, Mtx mtx)
{
    u8 * part = npcGetPartById(npc, 2);
    animGetPtr();

    if (nodeId == *(s32 *)(part + 0x2a8))
    {
        Mtx trans;
        Mtx out;
        Vec3Local v = { -15.0f, -15.0f, 0.0f };
        PSMTXTrans(trans, v.x, v.y, v.z);
        PSMTXConcat(mtx, trans, out);
        *(f32 *)(part + 0x2ac) = out[0][3];
        *(f32 *)(part + 0x2b0) = out[1][3];
        *(f32 *)(part + 0x2b4) = out[2][3];
        return 0;
    }
    else if (nodeId == *(s32 *)(part + 0x2b8))
    {
        Mtx trans;
        Mtx out;
        Vec3Local v = { 0.0f, 0.0f, 0.0f };
        PSMTXTrans(trans, v.x, v.y, v.z);
        PSMTXConcat(mtx, trans, out);
        *(f32 *)(part + 0x2bc) = out[0][3];
        *(f32 *)(part + 0x2c0) = out[1][3];
        *(f32 *)(part + 0x2c4) = out[2][3];
        return 0;
    }
    else if (nodeId == *(s32 *)(part + 0x2c8))
    {
        Mtx trans;
        Mtx out;
        Vec3Local v = { 0.0f, 0.0f, 0.0f };
        PSMTXTrans(trans, v.x, v.y, v.z);
        PSMTXConcat(mtx, trans, out);
        *(f32 *)(part + 0x2cc) = out[0][3];
        *(f32 *)(part + 0x2d0) = out[1][3];
        *(f32 *)(part + 0x2d4) = out[2][3];
        return 0;
    }
    else
    {
        for (s32 i = 6; i < 18; i++)
        {
            u8 * p = npcGetPartById(npc, i);
            if (nodeId == *(s32 *)(p + 0x2a8))
            {
                *(f32 *)(p + 0x2ac) = mtx[0][3];
                *(f32 *)(p + 0x2b0) = mtx[1][3];
                *(f32 *)(p + 0x2b4) = mtx[2][3];
            }
            if (nodeId == *(s32 *)(p + 0x2b8))
            {
                *(f32 *)(p + 0x2bc) = mtx[0][3];
                *(f32 *)(p + 0x2c0) = mtx[1][3];
                *(f32 *)(p + 0x2c4) = mtx[2][3];
            }
        }
    }

    return 0;
}

} // extern "C"
