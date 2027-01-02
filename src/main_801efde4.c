#include <common.h>

extern "C" {

struct Unk52 {
    f32 f;
    u8 pad[0x30];
};
extern struct Unk52 lbl_8045ed78[];
extern void evtSetFloat(u8 *evt, s32 var, f32 val);

s32 func_801efde4(u8 *evt, s32 isFirstCall);

s32 func_801efde4(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;
    evtSetFloat(evt, args[0], lbl_8045ed78[*(s32 *)(npc + 0x510)].f);
    return 2;
}

} // extern "C"
