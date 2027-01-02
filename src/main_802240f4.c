#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec3f;
extern const Vec3f lbl_80342cdc;
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void PSVECAdd(void *a, void *b, void *ab);
extern f32 reviseAngle(f32 a);

s32 func_802240f4(u8 *evt, s32 isFirstCall);

s32 func_802240f4(u8 *evt, s32 isFirstCall)
{
    Vec3f ofs = lbl_80342cdc;
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *sub = *(u8 **)(npc + 0x720);
    (void)isFirstCall;
    if (sub != NULL) {
        u8 *part = npcGetPartById(npc, 3);
        ofs.x *= (f32)(*(s32 *)(npc + 0x508));
        PSVECAdd(part + 8, &ofs, sub + 0x2a0);
        *(f32 *)(sub + 0xdc) = *(f32 *)(sub + 0x39c) * 0.5f;
        *(f32 *)(sub + 0xbc) = reviseAngle(105.0f * (f32)(*(s32 *)(npc + 0x508)));
    } else {
        *(void **)(npc + 0x720) = NULL;
    }
    return 2;
}

} // extern "C"
