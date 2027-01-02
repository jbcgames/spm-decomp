#include <common.h>

extern "C" {

extern u16 *lbl_805aea00;
extern s32 evtGetValue(u8 *evt, s32 arg);
extern void effDelete(void *eff);
extern void *func_800a71ec(s32 a, f32 x, f32 y, f32 z);
extern void func_800a72f4(void *eff, s32 a, void *b);
extern void func_800a7300(void *eff, s32 a);
extern void func_800a7328(void *eff);
extern void func_800a7344(void *eff);

s32 func_8020a254(u8 *evt, s32 isFirstCall);

s32 func_8020a254(u8 *evt, s32 isFirstCall)
{
    s32 val = evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]);
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    if (val < 0) {
        if (*(void **)(npc + 0x538) != NULL) {
            effDelete(*(void **)(npc + 0x538));
            *(void **)(npc + 0x538) = NULL;
        }
    } else if (*(void **)(npc + 0x538) == NULL) {
        void *eff = func_800a71ec(0, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8));
        func_800a72f4(eff, -1, npc + 0x24);
        *(void **)(npc + 0x538) = eff;
        func_800a7300(eff, 0);
        if (*lbl_805aea00 & 8U) {
            func_800a7328(eff);
        }
        if (*lbl_805aea00 & 0x10U) {
            func_800a7344(eff);
        }
    } else if (val != 0) {
        func_800a7300(*(void **)(npc + 0x538), val);
    }
    return 2;
}

} // extern "C"
