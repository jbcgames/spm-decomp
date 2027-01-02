#include <common.h>

extern "C" {

typedef struct EnemyTemplate8022ec54 {
    u8 pad0[0x14];
    s32 tribeId;
    u8 pad1[0x50];
} EnemyTemplate8022ec54;

extern EnemyTemplate8022ec54 npcEnemyTemplates[];
extern s32 evtGetValue(u8 *evt, s32 expr);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern s32 *npcGetTribe(s32 id);

s32 func_8022ec54(u8 *evt, s32 isFirstCall);

s32 func_8022ec54(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 idx = evtGetValue(evt, args[0]);
    s32 var = args[1];
    s32 *tribe = npcGetTribe(npcEnemyTemplates[idx].tribeId);

    (void)isFirstCall;
    evtSetValue(evt, var, *tribe);
    return 2;
}

} // extern "C"
