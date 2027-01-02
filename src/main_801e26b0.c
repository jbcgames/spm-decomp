#include <common.h>

extern "C" {

extern void func_801da938(s32 a0);
extern void func_801e0678(s32 a0);
extern void animPoseSetAnim(s32 poseId, const char *anim, s32 a2);
extern void func_801dace4(void);
extern u8 lbl_80435c28[];
extern u8 *lbl_805ae9f0;

s32 func_801e26b0(u8 *evt, s32 isFirstCall);

s32 func_801e26b0(u8 *evt, s32 isFirstCall)
{
    s32 i;
    (void)*(u8 **)(evt + 0x168);

    if (isFirstCall != 0)
    {
        *(u8 *)(evt + 0xc) = 0;
        func_801da938(0);
        func_801e0678(0xc);

        for (i = 0; i < *(s32 *)(lbl_805ae9f0 + 4); i++)
        {
            u8 *npc = *(u8 **)(lbl_805ae9f0 + 0x7c);
            if (i >= 0 && i < *(s32 *)(lbl_805ae9f0 + 4))
            {
                s32 idx = *(s32 *)(lbl_80435c28 + 0x240 + i * 8);
                if (*(s32 *)(npc + 0x510) == 0)
                {
                    animPoseSetAnim(*(s32 *)(*(u8 **)(lbl_805ae9f0 + 8) + i * 0x130 + 0xc),
                                    *(const char **)(lbl_80435c28 + idx * 0x24 + 0xc), 0);
                }
                else
                {
                    animPoseSetAnim(*(s32 *)(*(u8 **)(lbl_805ae9f0 + 8) + i * 0x130 + 0xc),
                                    *(const char **)(lbl_80435c28 + 0x120 + idx * 0x24 + 0xc), 0);
                }
            }
        }
    }

    func_801dace4();
    return 0;
}

} // extern "C"
