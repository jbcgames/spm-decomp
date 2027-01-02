#define PSVECSubtract PSVECSubtract_unused
#define PSVECNormalize PSVECNormalize_unused
#define PSVECScale PSVECScale_unused
#include <common.h>
#include <evt_cmd.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <msl/string.h>
#undef PSVECSubtract
#undef PSVECNormalize
#undef PSVECScale

extern "C" {

void PSVECSubtract(const Vec3 *, const Vec3 *, Vec3 *);
f32 PSVecMag(const Vec3 *);
void PSVECNormalize(const Vec3 *, Vec3 *);
void PSVECScale(const Vec3 *, Vec3 *, f32);

const char *func_80c4fe64(const char *s);
s32 func_80c4fed8(EvtEntry *evt, bool isFirstCall);

const char *func_80c4fe64(const char *s) {
    if (strcmp(s, "S_1") == 0) {
        return "T_9";
    }
    if (strcmp(s, "T_1") != 0) {
        return s;
    }
    return "T_9B";
}

s32 func_80c4fed8(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    NPCEntry *npc = npcIdToPtr(0x10000004);
    MarioWork *mp = marioGetPtr();
    if (npc != NULL && *(NPCEntry **)((u8 *)mp + 0x3a4) == npc && *(s32 *)((u8 *)mp + 0x3a8) == 1) {
        Vec3 diff;
        PSVECSubtract((Vec3 *)((u8 *)npc + 0x2a0), (Vec3 *)((u8 *)npc + 0x2e0), &diff);
        f32 mag = PSVecMag(&diff);
        if (mag > 125.0f) {
            f32 d = mag - 125.0f;
            f32 maxd = 300.0f * *(f32 *)((u8 *)npc + 0x444);
            if (d > maxd) {
                d = maxd;
            }
            PSVECNormalize(&diff, &diff);
            PSVECScale(&diff, &diff, d);
            *(f32 *)((u8 *)mp + 0x134) += -diff.x;
            *(f32 *)((u8 *)mp + 0x13c) += -diff.z;
        }
    }
    return 0;
}

}
