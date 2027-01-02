#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 arg);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void *func_8009983c(f32 x, f32 y, f32 z);
extern void func_800999b0(void *eff, s32 a, void *b);
extern s32 func_801c360c(u8 *npc, s32 a);
extern void func_80099b64(void *eff, f32 s);

s32 func_801f153c(u8 *evt, s32 isFirstCall);

s32 func_801f153c(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 x = evtGetFloat(evt, args[0]);
    f32 y = evtGetFloat(evt, args[1]);
    f32 z = evtGetFloat(evt, args[2]);
    u8 *part = npcGetPartById(npc, 1);
    void *eff = func_8009983c(x, y, z);
    (void)isFirstCall;
    func_800999b0(eff, -1, npc + 0x24);
    if (func_801c360c(npc, 0x17) == 3) {
        func_80099b64(eff, 1.5f);
    }
    *(void **)(part + 0x2b4) = eff;
    return 2;
}

} // extern "C"
