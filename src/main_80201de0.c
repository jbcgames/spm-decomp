#include <common.h>

extern "C" {

typedef struct {
    f32 x, y, z;
} Vec;

u8 *marioGetPtr(void);
s32 irand(s32 max);
void *memset(void *dst, s32 val, u32 n);
void func_800c7944(s32 type, f32 x, f32 y, f32 z, f32 scale);
u8 *npcEntryFromSetupEnemy(s32 id, Vec *pos, s32 tribeId, void *setup);
void spsndSFXOn_3D(const char *name, Vec *pos);
s32 evtCheckID(s32 id);
void *npcGetScript(u8 *npc, s32 type);
u8 *evtEntry(void *script, s32 priority, s32 flags);

s32 func_80201de0(u8 *evt, s32 isFirstCall);

s32 func_80201de0(u8 *evt, s32 isFirstCall) {
    u8 setup[0x60];
    Vec pos;
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mario = marioGetPtr();
    u8 *child;

    if (isFirstCall != 0) {
        pos.x = *(f32 *)(mario + 0x5c);
        pos.y = *(f32 *)(mario + 0x60);
        pos.z = *(f32 *)(mario + 0x64);

        do {
            pos.y = *(f32 *)(npc + 0x2a4);
            if (__fabs(pos.x) > 310.0f) {
                pos.x = (pos.x > 0.0f) ? 310.0f : -310.0f;
            }
            pos.y += 180.0f;
            pos.y += (f32)irand(45);
            pos.x += (f32)(irand(300) - 150);
            pos.z += (f32)(irand(100) - 50);
            if (pos.z > 120.0f) {
                pos.z = 120.0f;
            }
            if (pos.z < -120.0f) {
                pos.z = -120.0f;
            }
        } while (__fabs(pos.x) > 310.0f);

        memset(setup, 0, 0x60);
        *(s32 *)(setup + 0x4) = 0xfa0;
        *(s32 *)(setup + 0x8) = 0xfa0;
        *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(s32 *)(setup + 0x58) = 0xffff;
        *(f32 *)(setup + 0x5c) = *(f32 *)(npc + 0x618);

        func_800c7944(0, pos.x, pos.y + 12.0f, pos.z, 2.0f);
        child = npcEntryFromSetupEnemy(0, &pos, 0x87, setup);
        *(u8 **)(evt + 0x74) = child;
        *(f32 *)(child + 0x470) = 0.33f;
        spsndSFXOn_3D("SFX_E_CAMEREBOM2_APPEAR1", &pos);
        *(s32 *)(evt + 0x78) = *(s32 *)(child + 0x390);
    }

    s32 evtId = *(s32 *)(evt + 0x78);
    child = *(u8 **)(evt + 0x74);
    if (evtId != 0) {
        if (evtCheckID(evtId) != 0) {
            return 0;
        }
        *(s32 *)(evt + 0x78) = 0;
    }

    if (*(s32 *)(evt + 0x78) == 0) {
        u8 *newEvt = evtEntry(npcGetScript(child, 1), 0, 0x20);
        *(u8 **)(newEvt + 0x168) = child;
        *(s32 *)(child + 0x394) = *(s32 *)(newEvt + 0x158);
        *(s32 *)(child + 0x42c) = 0;
        *(s32 *)(child + 0x428) = 0;
        return 2;
    }
    return 0;
}

}
