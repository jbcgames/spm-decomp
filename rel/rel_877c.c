#define npcFinishFlipInstant npcFinishFlipInstant_unused
#define func_80070790 func_80070790_unused
#define shadowEntry shadowEntry_unused
#define shadowSetType shadowSetType_unused
#define shadowSetCollision shadowSetCollision_unused
#define shadowFlagOff shadowFlagOff_unused
#include <common.h>
#include <evt_cmd.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/mobjdrv.h>
#include <spm/npcdrv.h>
#include <spm/shadowdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>
#undef npcFinishFlipInstant
#undef func_80070790
#undef shadowEntry
#undef shadowSetType
#undef shadowSetCollision
#undef shadowFlagOff

extern "C" {

s32 func_80c4e078(EvtEntry *evt, bool isFirstCall);
s32 func_80c4e078(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    MarioWork *mp = marioGetPtr();
    MobjEntry *b00 = mobjNameToPtrNoAssert("b_00");
    NPCEntry *npc = *(NPCEntry **)((u8 *)mp + 0x3a4);
    if (b00 != NULL && npc != NULL && *(s32 *)((u8 *)mp + 0x3a8) == 1) {
        if (camCheck3d(5)) {
            if (fabsf(*(f32 *)((u8 *)b00 + 0x18) - *(f32 *)((u8 *)npc + 0x2a0)) < 25.0f &&
                fabsf(*(f32 *)((u8 *)b00 + 0x1c) - *(f32 *)((u8 *)npc + 0x2a4)) < 25.0f &&
                fabsf(*(f32 *)((u8 *)b00 + 0x20) - *(f32 *)((u8 *)npc + 0x2a8)) < 25.0f) {
                *(u32 *)b00 |= 8;
            }
        } else {
            if (fabsf(*(f32 *)((u8 *)b00 + 0x18) - *(f32 *)((u8 *)npc + 0x2a0)) < 25.0f &&
                fabsf(*(f32 *)((u8 *)b00 + 0x1c) - *(f32 *)((u8 *)npc + 0x2a4)) < 25.0f) {
                *(u32 *)b00 |= 8;
            }
        }
    }
    return 0;
}

}
