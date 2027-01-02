#include <common.h>

extern "C" {

extern u8 *npcGetWorkPtr(void);
extern u8 *marioGetPtr(void);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern s32 animGroupBaseAsync(const char *name, s32 a1, s32 a2);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern char lbl_8033aedc[];
extern u8 *lbl_805ae9f0;

s32 func_801e20bc(u8 *evt);

s32 func_801e20bc(u8 *evt) {
    s32 out = (*(s32 **)(evt + 0x14))[0];
    u8 *wp = npcGetWorkPtr();
    u8 *mario = marioGetPtr();
    evtSetValue(evt, out, -1);
    if (animGroupBaseAsync(lbl_8033aedc + 0x18f, 0, 0) == 0 ||
        animGroupBaseAsync(lbl_8033aedc + 0x197, 0, 0) == 0) {
        return 2;
    }
    if (*(s32 *)(lbl_805ae9f0 + 0xc) != 1) {
        return 2;
    }
    if (*(s32 *)(npcGetPartById(*(u8 **)(evt + 0x168), 1) + 0x2b4) >= 30000) {
        return 2;
    }
    s32 count = 0;
    s32 n = *(s32 *)(wp + 4);
    u8 *cur = *(u8 **)(wp + 8);
    s32 i;
    for (i = 0; i < n; i++, cur += 0x748) {
        if (*(u32 *)(cur + 8) & 1) {
            s32 kind = *(s32 *)(cur + 0x49c);
            if (kind == 0x1c2 || kind == 0x1c3) {
                if (__fabsf(*(f32 *)(mario + 0x60) - *(f32 *)(cur + 0x2a4)) <= 200.0f) {
                    count++;
                }
            }
        }
    }
    if (count >= 4) {
        return 2;
    }
    evtSetValue(evt, out, 1);
    return 2;
}

} // extern "C"
