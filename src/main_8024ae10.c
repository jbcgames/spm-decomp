#include <common.h>

extern "C" {

extern u8 *gp;
extern char lbl_8036eb40[];
extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);
extern char *strstr(const char *a, const char *b);

s32 func_8024ae10(u8 *evt, s32 isFirstCall);

s32 func_8024ae10(u8 *evt, s32 isFirstCall)
{
    s32 v0 = (*(s32 **)(evt + 0x14))[0];
    s32 v1 = (*(s32 **)(evt + 0x14))[1];
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    evtSetValue(evt, v0, 0);
    evtSetValue(evt, v1, 0);
    if (*(s32 *)(npc + 0x2ec) != 1) {
        return 2;
    }
    if (strstr(lbl_8036eb40, (const char *)(gp + 0x44)) != NULL) {
        return 2;
    }
    if (*(f32 *)(npc + 0x2a4) < 100.0f) {
        return 2;
    }
    evtSetValue(evt, v0, 1);
    evtSetFloat(evt, v1, 25.0f);
    return 2;
}

} // extern "C"
