#include <common.h>
#include <spm/evtmgr.h>
#include <spm/npcdrv.h>
#include <spm/spmario.h>
#include <msl/math.h>

extern "C" {
s32 func_80c6c7d4(EvtEntry *evt, bool isFirstCall);

s32 func_80c6c7d4(EvtEntry *evt, bool isFirstCall) {
    u8 *npc = (u8 *)npcNameToPtr("angel");
    (void)evt;
    (void)isFirstCall;
    {
        f32 t = (f32)sin((f32)(*(u32 *)((u8 *)gp + 0x14)) / 20.0f);
        *(f32 *)(npc + 0x2a4) = 50.0f + 3.0f * t;
    }
    return 2;
}
}
