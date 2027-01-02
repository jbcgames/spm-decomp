#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evt_npc.h>
#include <spm/mario.h>

extern "C" {
s32 func_80c783a8(EvtEntry *evt, bool isFirstCall);
void func_80c783fc(void);

s32 func_80c783a8(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    u8 *npc = (u8 *)evtNpcNameToPtr(evt, "me");
    (void)isFirstCall;
    evtSetFloat(evt, args[0], *(f32 *)(npc + 0x3b8));
    return 2;
}

void func_80c783fc(void) {
    u8 *mp = (u8 *)marioGetPtr();
    if (*(f32 *)(mp + 0x64) > 0.0f) {
        *(f32 *)(mp + 0x64) = 150.0f;
        *(f32 *)(mp + 0xe8) = 150.0f;
        *(f32 *)(mp + 0xf4) = 150.0f;
    } else {
        *(f32 *)(mp + 0x64) = -100.0f;
        *(f32 *)(mp + 0xe8) = -100.0f;
        *(f32 *)(mp + 0xf4) = -100.0f;
    }
}
}
