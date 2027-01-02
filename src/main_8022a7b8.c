#include <common.h>

extern "C" {

typedef struct Vec3Local {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

extern u8 * lbl_805aea10;
extern void func_80227f0c(void);
extern u8 * npcGetPartById(u8 * npc, s32 id);
extern void animPoseMain(s32 id);
extern void func_80228158(void);
extern void func_80228cac(void);
extern f32 dispCalcZ(f32 * pos);
extern void dispEntry(s32 cam, s32 mode, f32 z, void * cb, void * param);
extern void func_8022a668(void);

s32 func_8022a7b8(u8 * evt, s32 isFirstCall);

s32 func_8022a7b8(u8 * evt, s32 isFirstCall)
{
    (void)evt;
    if (isFirstCall != 0)
    {
        s32 i;
        u8 * part;
        func_80227f0c();
        part = npcGetPartById(*(u8 **)(lbl_805aea10 + 0x20), 1);
        for (i = 0; i < 3; i++)
        {
            s32 j;
            *(s32 *)(lbl_805aea10 + 0x2e8 + i * 0x120) = 0;
            *(f32 *)(lbl_805aea10 + 0x2ec + i * 0x120) = 1.0f;
            *(s32 *)(lbl_805aea10 + 0x2f0 + i * 0x120) = 0;
            for (j = 0; j < 16; j++)
            {
                Vec3Local z = { 0.0f, 0.0f, 0.0f };
                *(Vec3Local *)(lbl_805aea10 + 0x2f4 + i * 0x120 + j * 12) = z;
            }
            *(f32 *)(lbl_805aea10 + 0x3b4 + i * 0x120) = *(f32 *)(part + 0x8);
            *(f32 *)(lbl_805aea10 + 0x3b8 + i * 0x120) = *(f32 *)(part + 0xc);
            *(f32 *)(lbl_805aea10 + 0x3bc + i * 0x120) = *(f32 *)(part + 0x10);
        }
    }

    if ((*(u32 *)(*(u8 **)(lbl_805aea10 + 0x20) + 0x8) & 1) == 0)
    {
        return 2;
    }

    for (s32 i = 0; i < 7; i++)
    {
        s32 id = *(s32 *)(lbl_805aea10 + 0x4 + i * 4);
        if (id != -1)
        {
            animPoseMain(id);
        }
    }

    func_80228158();
    func_80228cac();
    dispEntry(5, 4, dispCalcZ((f32 *)(*(u8 **)(lbl_805aea10 + 0x20) + 0x2a0)), (void *)func_8022a668, 0);
    return 0;
}

} // extern "C"
