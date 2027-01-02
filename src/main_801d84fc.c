#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern s32 evtCheckID(s32 id);
extern u8 lbl_80432e30[];

s32 func_801d84fc(u8 *evt);

s32 func_801d84fc(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 mode = evtGetValue(evt, args[0]);
    u8 *tbl;
    switch (*(s32 *)(npc + 0x49c)) {
        case 0x6c:
            tbl = (mode != 0) ? (lbl_80432e30 + 0x68) : lbl_80432e30;
            break;
        case 0x1ec:
            tbl = (mode != 0) ? (lbl_80432e30 + 0x138) : (lbl_80432e30 + 0xd0);
            break;
        case 0x214:
            tbl = (mode != 0) ? (lbl_80432e30 + 0x68) : lbl_80432e30;
            break;
        default:
            return 2;
    }
    s32 changed = (*(u8 **)(npc + 0x8c) != tbl);
    *(u8 **)(npc + 0x8c) = tbl;
    u8 *part = npcGetPartById(npc, 1);
    if (mode == 0) {
        *(f32 *)(part + 0x24) = 10.0f;
        *(f32 *)(part + 0x40) = 10.0f;
        if (changed && evtCheckID(*(s32 *)(npc + 0x390)) == 0) {
            *(f32 *)(npc + 0x2a4) -= 20.0f;
        }
    } else {
        *(f32 *)(part + 0x24) = -20.0f;
        *(f32 *)(part + 0x40) = 20.0f;
        if (changed && evtCheckID(*(s32 *)(npc + 0x390)) == 0) {
            *(f32 *)(npc + 0x2a4) += 20.0f;
        }
    }
    return 2;
}

} // extern "C"
