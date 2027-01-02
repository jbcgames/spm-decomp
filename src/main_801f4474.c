#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern f32 evtGetFloat(u8 *evt, s32 arg);
extern u8 *marioGetPtr(void);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801b4fcc(u8 *part, struct Vec3 *pos);
extern void PSVECSubtract(struct Vec3 *a, u8 *b, struct Vec3 *out);
extern void PSVECNormalize(struct Vec3 *a, struct Vec3 *out);
extern void func_8014b518(struct Vec3 *dir, f32 power);

s32 func_801f4474(u8 *evt, s32 isFirstCall);

s32 func_801f4474(u8 *evt, s32 isFirstCall)
{
    f32 scale = evtGetFloat(evt, (*(s32 **)(evt + 0x14))[0]);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *m = marioGetPtr();
    struct Vec3 pos;
    struct Vec3 diff;
    (void)isFirstCall;
    func_801b4fcc(npcGetPartById(npc, 1), &pos);
    PSVECSubtract(&pos, m + 0x5c, &diff);
    PSVECNormalize(&diff, &diff);
    func_8014b518(&diff, 100.0f * scale);
    return 2;
}

} // extern "C"
