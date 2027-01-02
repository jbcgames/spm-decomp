#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <msl/string.h>

extern "C" {

extern s32 lbl_80d587b8[];

s32 func_80c511a0(EvtEntry *evt, bool isFirstCall);
s32 func_80c511a0(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtScriptCode *args = evt->pCurData;
    u8 *owner = *(u8 **)((u8 *)evt + 0x168);
    u32 i;
    for (i = 0; i < 13; i++) {
        if (strcmp((const char *)lbl_80d587b8[i * 3], (const char *)(owner + 0x24)) == 0) {
            break;
        }
    }
    evtSetValue(evt, args[0], lbl_80d587b8[i * 3 + 2]);
    evtSetValue(evt, args[1], lbl_80d587b8[i * 3 + 1]);
    return 2;
}

}
