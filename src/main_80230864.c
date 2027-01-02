#include <common.h>

extern "C" {

extern char lbl_803438e4[];
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern const char *mobjGetModelName(u8 *mobj);
extern s32 strcmp(const char *a, const char *b);
extern void func_8002eb0c(u8 *mobj, u32 flag);

s32 func_80230864(u8 *evt, s32 isFirstCall);

s32 func_80230864(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *p;
    s32 res;
    (void)isFirstCall;
    if (80.0f > distABf(*(f32 *)(npc + 0x51c), *(f32 *)(npc + 0x520), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8))) {
        evtSetValue(evt, args[0], 2);
        return 2;
    }
    p = *(u8 **)(npc + 0x408);
    res = 0;
    if (p != NULL) {
        u8 *mobj = *(u8 **)(p + 0x100);
        if (mobj != NULL) {
            const char *name = mobjGetModelName(mobj);
            if (strcmp(name, lbl_803438e4) == 0 || strcmp(name, lbl_803438e4 + 0xd) == 0) {
                func_8002eb0c(mobj, 0x80000000U);
                res = 1;
            }
        }
    }
    evtSetValue(evt, args[0], res);
    return 2;
}

} // extern "C"
