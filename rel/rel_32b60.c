#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evt_npc.h>

extern "C" {
s32 func_80c7845c(EvtEntry *evt, bool isFirstCall);

s32 func_80c7845c(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    u8 *npc = (u8 *)evtNpcNameToPtr(evt, "me");
    (void)isFirstCall;
    evtSetFloat(evt, args[0], *(f32 *)(npc + 0x3b8));
    return 2;
}
}
