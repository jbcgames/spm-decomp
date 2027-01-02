#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern s32 evtGetValue(u8 *evt, s32 expr);
extern void evtSetFloat(u8 *evt, s32 expr, f32 val);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern u8 *animPoseGetAnimPosePtr(s32 id);
extern u8 *lbl_805aea00;

s32 func_8020c734(u8 *evt);

s32 func_8020c734(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 which = evtGetValue(evt, args[0]);
    s32 outX = args[1];
    s32 outY = args[2];
    s32 outZ = args[3];
    u8 *part = npcGetPartById(npc, 1);
    u8 *pose = animPoseGetAnimPosePtr(*(s32 *)(part + 0x54));
    Vec *arr = **(Vec ***)(pose + 0x174);
    if (which == 0) {
        evtSetFloat(evt, outX, arr[*(s32 *)(lbl_805aea00 + 0x18)].x);
        evtSetFloat(evt, outY, arr[*(s32 *)(lbl_805aea00 + 0x18)].y);
        evtSetFloat(evt, outZ, arr[*(s32 *)(lbl_805aea00 + 0x18)].z);
    } else {
        evtSetFloat(evt, outX, arr[*(s32 *)(lbl_805aea00 + 0x1c)].x);
        evtSetFloat(evt, outY, arr[*(s32 *)(lbl_805aea00 + 0x1c)].y);
        evtSetFloat(evt, outZ, arr[*(s32 *)(lbl_805aea00 + 0x1c)].z);
    }
    return 2;
}

} // extern "C"
