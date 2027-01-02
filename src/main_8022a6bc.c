#include <common.h>

extern "C" {

typedef struct Entry804c7030 {
    const char *model;
    const char *anim;
} Entry804c7030;

extern void *__memAlloc(s32 heap, u32 size);
extern void *memset(void *dst, s32 val, u32 size);
extern s32 animPoseEntry(const char *model, s32 a1);
extern void animPoseSetAnim(s32 id, const char *anim, s32 a2);
extern u8 *lbl_805aea10;
extern Entry804c7030 lbl_804c7030[7];

s32 func_8022a6bc(u8 *evt, s32 isFirstCall);

s32 func_8022a6bc(u8 *evt, s32 isFirstCall)
{
    s32 i;

    (void)isFirstCall;
    lbl_805aea10 = (u8 *)__memAlloc(1, 0x9d4);
    memset(lbl_805aea10, 0, 0x9d4);
    for (i = 0; i < 7; i++)
    {
        *(s32 *)(lbl_805aea10 + i * 4 + 4) = -1;
    }
    for (i = 0; i < 7; i++)
    {
        *(s32 *)(lbl_805aea10 + i * 4 + 4) = animPoseEntry(lbl_804c7030[i].model, 0);
        animPoseSetAnim(*(s32 *)(lbl_805aea10 + i * 4 + 4), lbl_804c7030[i].anim, 1);
    }
    *(u8 **)(lbl_805aea10 + 0x20) = *(u8 **)(evt + 0x168);
    return 2;
}

} // extern "C"
