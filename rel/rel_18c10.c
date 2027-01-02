#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>

extern "C" {
void func_80058840(f32);
void func_80c5e50c(void);
s32 func_80c5e54c(EvtEntry *evt, bool isFirstCall);

void func_80c5e50c(void) {
    u8 *mp = (u8 *)marioGetPtr();
    if (*(void **)(mp + 0x1c4) != NULL) {
        *(f32 *)(mp + 0x64) = 0.0f;
        *(f32 *)(mp + 0xe8) = 0.0f;
        *(f32 *)(mp + 0xf4) = 0.0f;
    }
}

s32 func_80c5e54c(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    func_80058840(evtGetFloat(evt, evt->pCurData[0]));
    return 2;
}
}
