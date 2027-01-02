#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);
extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern u8 lbl_8045ed78[];

s32 func_801efe28(u8 *evt);

s32 func_801efe28(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 mode = evtGetValue(evt, args[0]);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 v1 = args[1];
    s32 v2 = args[2];
    s32 v3 = args[3];
    s32 v4 = args[4];
    s32 idx = *(s32 *)(npc + 0x510);
    if (mode == 0) {
        u8 *p = lbl_8045ed78 + idx * 0x34;
        evtSetFloat(evt, v1, *(f32 *)(p + 4));
        evtSetFloat(evt, v2, *(f32 *)(p + 8));
        evtSetFloat(evt, v3, *(f32 *)(p + 0xc));
        evtSetValue(evt, v4, *(s32 *)(p + 0x10));
    } else if (mode == -1) {
        u8 *p = lbl_8045ed78 + idx * 0x34;
        evtSetFloat(evt, v1, *(f32 *)(p + 0x24));
        evtSetFloat(evt, v2, *(f32 *)(p + 0x28));
        evtSetFloat(evt, v3, *(f32 *)(p + 0x2c));
        evtSetValue(evt, v4, *(s32 *)(p + 0x30));
    } else {
        u8 *p = lbl_8045ed78 + idx * 0x34;
        evtSetFloat(evt, v1, *(f32 *)(p + 0x14));
        evtSetFloat(evt, v2, *(f32 *)(p + 0x18));
        evtSetFloat(evt, v3, *(f32 *)(p + 0x1c));
        evtSetValue(evt, v4, *(s32 *)(p + 0x20));
    }
    return 2;
}

} // extern "C"
