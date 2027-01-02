#include <common.h>

extern "C" {

typedef struct Vec { f32 x, y, z; } Vec;

s32 evtGetValue(void *, s32);
s32 evtCheckID(s32);
s32 func_8024bba0(void);
void *memset(void *, s32, u32);
u8 *npcEntryFromSetupEnemy(s32, Vec *, s32, void *);
void func_801ca2d8(u8 *);
void *npcGetScript(u8 *, s32);
u8 *evtEntry(void *, s32, s32);

s32 func_8024bc8c(u8 *evt, s32 isFirstCall);

s32 func_8024bc8c(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 evtId = evtGetValue(evt, args[0]);
    f32 limit = 0.001f * (f32)evtGetValue(evt, args[1]);
    Vec pos;
    u8 buf[0x60];

    if (isFirstCall != 0) {
        *(s32 *)(evt + 0x80) = 0;
        *(f32 *)(evt + 0x7c) = 0.0f;
    }

    switch (*(s32 *)(evt + 0x80)) {
        case 0:
            if (evtCheckID(evtId) == 0) {
                return 2;
            }
            *(f32 *)(evt + 0x7c) += *(f32 *)(npc + 0x444);
            if (*(f32 *)(evt + 0x7c) < limit) {
                break;
            }
            *(s32 *)(evt + 0x80) += 1;
        case 1:
            if (evtCheckID(evtId) == 0) {
                return 2;
            }
            if (*(s32 *)(npc + 0x2f8) != 1) {
                return 2;
            }
            *(s32 *)(evt + 0x80) += 1;
        case 2: {
            u8 *child;
            if (func_8024bba0() >= 4) {
                return 2;
            }
            pos = *(Vec *)(npc + 0x2a0);
            if (*(s32 *)(npc + 0x2ec) == 0) {
                pos.x += (f32)(*(s32 *)(npc + 0x508) * 12);
            } else {
                pos.z += (f32)(*(s32 *)(npc + 0x508) * 12);
            }
            pos.y += 8.0f;
            memset(buf, 0, 0x60);
            *(s32 *)(buf + 4) = 4000;
            *(s32 *)(buf + 8) = 4000;
            *(s32 *)(buf + 0x50) = *(s32 *)(npc + 0x508);
            *(s32 *)(buf + 0x54) = *(s32 *)(npc + 0x2ec);
            *(s32 *)(buf + 0x58) = 0xffff;
            *(f32 *)(buf + 0x5c) = *(f32 *)(npc + 0x618);
            child = npcEntryFromSetupEnemy(0, &pos, 0x1a5, buf);
            *(u8 **)(evt + 0x74) = child;
            *(s32 *)(child + 0x2ec) = *(s32 *)(npc + 0x2ec);
            *(s32 *)(child + 0x508) = *(s32 *)(npc + 0x508);
            func_801ca2d8(child);
            if (*(s32 *)(npc + 0x2ec) == 1) {
                *(f32 *)(child + 0x3c4) = 270.0f;
            }
            *(s32 *)(evt + 0x78) = *(s32 *)(child + 0x390);
            *(s32 *)(evt + 0x80) += 1;
            break;
        }
        case 3: {
            u8 *child = *(u8 **)(evt + 0x74);
            if (*(s32 *)(evt + 0x78) != 0) {
                if (evtCheckID(*(s32 *)(evt + 0x78)) != 0) {
                    return 0;
                }
                *(s32 *)(evt + 0x78) = 0;
            }
            if (*(s32 *)(evt + 0x78) == 0) {
                u8 *e = evtEntry(npcGetScript(child, 1), 0, 0x20);
                *(u8 **)(e + 0x168) = child;
                *(s32 *)(child + 0x394) = *(s32 *)(e + 0x158);
                *(s32 *)(child + 0x42c) = 0;
                *(s32 *)(child + 0x428) = 0;
                return 2;
            }
            break;
        }
    }
    return 0;
}

}
