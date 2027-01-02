#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801b4fcc(u8 *part, struct Vec3 *pos);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);

s32 func_8020a950(u8 *evt, s32 isFirstCall);

s32 func_8020a950(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    s32 vx, vy, vz;
    struct Vec3 pos;
    (void)isFirstCall;
    evtGetValue(evt, args[0]);
    vx = args[1];
    vy = args[2];
    vz = args[3];
    func_801b4fcc(npcGetPartById(npc, 2), &pos);
    evtSetFloat(evt, vx, pos.x);
    evtSetFloat(evt, vy, pos.y);
    evtSetFloat(evt, vz, pos.z);
    return 2;
}

} // extern "C"
