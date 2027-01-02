#include <common.h>

extern "C" {

extern void wpadGetWork(void);
extern u8 *marioGetPtr(void);
extern u8 *pouchGetPtr(void);
extern s32 acEntry(s32 id);
extern s32 func_8003f5d8(s32 id);
extern void acDelete(s32 id);
extern f32 func_802413fc(s32 id);
extern void npcSetAnim(u8 *npc, s32 anim, s32 flag);
extern void marioTakeDamage(s32 a0, s32 dmg, s32 a2);

s32 func_802024e0(u8 *evt, s32 isFirst);

s32 func_802024e0(u8 *evt, s32 isFirst) {
    u8 *npc = *(u8 **)(evt + 0x168);
    wpadGetWork();
    marioGetPtr();
    u8 *pouch = pouchGetPtr();
    if (isFirst) {
        *(f32 *)(evt + 0x7c) = 1.0f;
        *(f32 *)(evt + 0x78) = 100.0f;
        *(s32 *)(evt + 0x80) = 1;
        *(s32 *)(evt + 0x84) = 1;
        *(s32 *)(evt + 0x88) = 1;
        *(s32 *)(evt + 0x74) = acEntry(0x10);
    }
    if (func_8003f5d8(*(s32 *)(evt + 0x74)) >= 2) {
        acDelete(*(s32 *)(evt + 0x74));
        return 2;
    }
    if (func_802413fc(*(s32 *)(evt + 0x74)) >= 75.0f && *(s32 *)(npc + 0x10c) != 0x35) {
        npcSetAnim(npc, 0x35, 1);
    }
    if (*(s32 *)(pouch + 0xc) <= 1) {
        acDelete(*(s32 *)(evt + 0x74));
        return 2;
    }
    *(f32 *)(evt + 0x7c) -= *(f32 *)(npc + 0x444);
    if (*(f32 *)(evt + 0x7c) <= 0.0f) {
        if (func_802413fc(*(s32 *)(evt + 0x74)) < 100.0f) {
            *(f32 *)(evt + 0x7c) = 1.0f;
            marioTakeDamage(0, 1, 1);
            if (*(s32 *)(pouch + 0xc) <= 1) {
                acDelete(*(s32 *)(evt + 0x74));
                return 2;
            }
        } else {
            *(f32 *)(evt + 0x7c) = 1.0f;
        }
    }
    return 0;
}

} // extern "C"
