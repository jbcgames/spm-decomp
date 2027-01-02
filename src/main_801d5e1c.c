#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *npcIdToPtr(s32 id);
extern s32 marioCheck3d(void);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern void func_801d5e14(s32 camId, void *param);

s32 func_801d5e1c(u8 *evt, s32 isFirstCall);

s32 func_801d5e1c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 val = evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]);
    u8 *work;
    s32 ok;
    (void)isFirstCall;
    if (val != 0) {
        work = *(u8 **)(npc + 0x520);
    } else {
        work = *(u8 **)(npc + 0x51c);
    }
    if (val != 0) {
        if (npcIdToPtr(*(s32 *)(npc + 0x510)) == NULL) {
            return 2;
        }
    }
    ok = 0;
    if (*(s32 *)(work + 0x50) == 0 && marioCheck3d() == 0) {
        ok = 1;
    }
    if (*(s32 *)(work + 0x50) == 1 && marioCheck3d() == 1) {
        ok = 1;
    }
    if (*(s32 *)(work + 0x4c) != 0 && ok != 0) {
        dispEntry(5, 10, 0.0f, (void *)func_801d5e14, work);
    }
    return 0;
}

} // extern "C"
