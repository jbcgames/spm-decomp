#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 arg);
extern u8 *npcGetWorkPtr(void);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801b4fcc(u8 *part, f32 *pos);
extern s32 camCheck3d(s32 id);
extern f64 fabs(f64 x);

s32 func_80232ff0(u8 *evt);

s32 func_80232ff0(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    f32 cx = evtGetFloat(evt, args[0]);
    evtGetFloat(evt, args[1]);
    f32 cz = evtGetFloat(evt, args[2]);
    f32 rx = evtGetFloat(evt, args[3]);
    f32 rz = evtGetFloat(evt, args[4]);
    u8 *work = npcGetWorkPtr();
    u8 *npc = *(u8 **)(work + 8);
    f32 partPos[3];
    func_801b4fcc(npcGetPartById(*(u8 **)(evt + 0x168), 2), partPos);
    for (s32 i = 0; i < *(s32 *)(work + 4); i++, npc += 0x748) {
        if ((*(u32 *)(npc + 8) & 1) == 0) {
            continue;
        }
        if (*(s32 *)(npc + 0x49c) != 0x149) {
            continue;
        }
        if (*(s32 *)(npc + 0x518) != 0) {
            continue;
        }
        if (*(f32 *)(npcGetPartById(npc, 1) + 0xf8) < 1.0f) {
            continue;
        }
        if ((f32)fabs(*(f32 *)(npc + 0x2a0) - cx) >= rx) {
            continue;
        }
        if (camCheck3d(5) != 0 && (f32)fabs(*(f32 *)(npc + 0x2a8) - cz) >= rz) {
            continue;
        }
        if ((f32)fabs(*(f32 *)(npc + 0x2a0) - partPos[0]) < 80.0f) {
            continue;
        }
        *(s32 *)(npc + 0x518) = 1;
    }
    return 2;
}

} // extern "C"
