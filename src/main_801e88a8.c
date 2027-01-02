#include <common.h>

extern "C" {

extern u8 *lbl_805ae9f8;
extern u8 lbl_8045d0d8[];
extern u8 *__memAlloc(s32 heap, s32 size);
extern void *memset(void *s, s32 c, u32 n);
extern u8 *evtEntryType(u8 *script, s32 a, s32 b, s32 c);

s32 func_801e88a8(u8 *evt, s32 isFirstCall);

s32 func_801e88a8(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *newEvt;
    u8 *wp;
    f32 z2, z1, z0;
    (void)isFirstCall;
    lbl_805ae9f8 = __memAlloc(1, 0x424);
    memset(lbl_805ae9f8, 0, 0x424);
    *(u8 **)(lbl_805ae9f8 + 0) = npc;
    newEvt = evtEntryType(lbl_8045d0d8, 0, 0x20, 0);
    *(u8 **)(newEvt + 0x168) = npc;
    *(s32 *)(lbl_805ae9f8 + 4) = *(s32 *)(newEvt + 0x158);
    wp = lbl_805ae9f8;
    *(f32 *)(wp + 0x408) = 12.0f;
    *(f32 *)(wp + 0x40c) = 0.0f;
    *(u32 *)&z0 = 0;
    *(u32 *)&z1 = 0;
    *(u32 *)&z2 = 0;
    *(f32 *)(wp + 0x410) = z0;
    *(f32 *)(wp + 0x414) = z1;
    *(f32 *)(wp + 0x418) = z2;
    *(f32 *)(wp + 0x41c) = 150.0f;
    *(f32 *)(wp + 0x420) = 32.0f;
    return 2;
}

} // extern "C"
