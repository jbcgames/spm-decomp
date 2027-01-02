#include <common.h>

extern "C" {

typedef struct Entry801e82dc {
    u16 unk0;
    u16 flags;
    f32 pos[3];
    f32 scale[3];
    u8 * hits[4];
    u8 pad[0x220 - 0x2c];
} Entry801e82dc;

typedef struct Work801e82dc {
    s32 count;
    Entry801e82dc * entries;
} Work801e82dc;

extern Work801e82dc * lbl_805ae190;
extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(f32 a[3][4], f32 b[3][4], f32 out[3][4]);
extern void hitReCalcMatrix(u8 * hit, f32 mtx[3][4]);

void func_801e82dc(void);

void func_801e82dc(void)
{
    f32 transMtx[3][4];
    f32 scaleMtx[3][4];
    s32 i;
    Entry801e82dc * entry = lbl_805ae190->entries;

    for (i = 0; i < lbl_805ae190->count; i++, entry++)
    {
        if (entry->flags & 1)
        {
            if (entry->flags & 2)
            {
                *(u16 *)entry->hits[0] |= 1;
                *(u16 *)entry->hits[1] |= 1;
                *(u16 *)entry->hits[2] |= 1;
                *(u16 *)entry->hits[3] |= 1;
            }
            else if ((entry->flags & 4) == 0)
            {
                *(u16 *)entry->hits[0] |= 1;
                *(u16 *)entry->hits[1] |= 1;
                *(u16 *)entry->hits[2] &= ~1;
                *(u16 *)entry->hits[3] &= ~1;
            }
            else
            {
                *(u16 *)entry->hits[0] &= ~1;
                *(u16 *)entry->hits[1] &= ~1;
                *(u16 *)entry->hits[2] |= 1;
                *(u16 *)entry->hits[3] |= 1;
            }

            if (entry->flags & 8)
            {
                s32 j;
                PSMTXTrans(transMtx, entry->pos[0], entry->pos[1], entry->pos[2]);
                PSMTXScale(scaleMtx, entry->scale[0], entry->scale[1], entry->scale[2]);
                PSMTXConcat(transMtx, scaleMtx, transMtx);
                for (j = 0; j < 4; j++)
                {
                    hitReCalcMatrix(entry->hits[j], transMtx);
                }
            }
        }
    }
}

} // extern "C"
