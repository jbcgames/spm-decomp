#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern u8 *marioGetPtr(void);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern void func_801b4fcc(u8 *part, Vec *out);
extern f32 func_801318bc(void);
extern f32 func_801317a0(void);

s32 func_802107f4(u8 *evt);

s32 func_802107f4(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 out = args[0];
    u8 *part = npcGetPartById(npc, 3);
    marioGetPtr();
    evtSetValue(evt, out, 0);
    Vec pos;
    func_801b4fcc(part, &pos);
    pos.x += 180.0f * (f32)*(s32 *)(npc + 0x508);
    if (pos.y + func_801318bc() >= 280.0f) {
        return 2;
    }
    if (pos.y <= 100.0f) {
        return 2;
    }
    if (pos.x - 0.5f * func_801317a0() <= -50.0f) {
        return 2;
    }
    if (pos.x + 0.5f * func_801317a0() >= 250.0f) {
        return 2;
    }
    evtSetValue(evt, out, 1);
    return 2;
}

} // extern "C"
