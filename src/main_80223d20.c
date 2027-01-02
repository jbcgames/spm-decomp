#include <common.h>

extern "C" {

extern char lbl_80342d18[];
extern s32 evtGetValue(u8 *evt, s32 arg);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);
extern s32 strcmp(const char *a, const char *b);
extern u8 *marioGetPtr(void);
extern u8 *evtNpcNameToPtr(u8 *evt, const char *name);
extern s32 camCheck3d(s32 id);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);

s32 func_80223d20(u8 *evt, s32 isFirstCall);

s32 func_80223d20(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    const char *name = (const char *)evtGetValue(evt, args[0]);
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 *pos;
    f32 dist;
    (void)isFirstCall;
    if (strcmp(name, lbl_80342d18 + 0x3e) == 0 || strcmp(name, lbl_80342d18 + 0x45) == 0) {
        pos = (f32 *)(marioGetPtr() + 0x5c);
    } else {
        pos = (f32 *)(evtNpcNameToPtr(evt, name) + 0x2a0);
    }
    if (camCheck3d(5) == 0) {
        dist = *(f32 *)(npc + 0x2a0) - pos[0];
        if (dist < 0.0f) {
            dist = -dist;
        }
    } else {
        dist = distABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8), pos[0], pos[2]);
    }
    evtSetFloat(evt, args[1], dist);
    return 2;
}

} // extern "C"
