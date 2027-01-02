#include <common.h>
#include <spm/evtmgr.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <msl/string.h>

extern "C" {
extern u8 *lbl_80f65668;
extern EvtScriptCode lbl_80df4c08[];

s32 func_80c733d4(EvtEntry *evt, bool isFirstCall);

s32 func_80c733d4(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    if (isFirstCall) {
        lbl_80f65668 = (u8 *)__memAlloc(1, 0x4010);
        memset(lbl_80f65668, 0, 0x4010);
        *(s32 *)(lbl_80f65668 + 0x4000) = 0;
        *(s32 *)(lbl_80f65668 + 0x4004) = 0xff;
        *(EvtEntry **)(lbl_80f65668 + 0x4008) = evtEntryType(lbl_80df4c08, 0, 0x20, 0);
        *(s32 *)(lbl_80f65668 + 0x400c) = (*(EvtEntry **)(lbl_80f65668 + 0x4008))->id;
    }
    *(s32 *)(lbl_80f65668 + 0x4000) += 1;
    if (*(s32 *)(lbl_80f65668 + 0x4000) > *(s32 *)((u8 *)gp + 4) * 8) {
        *(s32 *)(lbl_80f65668 + 0x4004) -= 2;
        if (*(s32 *)(lbl_80f65668 + 0x4004) < 0) {
            *(s32 *)(lbl_80f65668 + 0x4004) = 0;
            evtDeleteID(*(s32 *)(lbl_80f65668 + 0x400c));
            __memFree(1, lbl_80f65668);
            lbl_80f65668 = NULL;
            return 2;
        }
    }
    return 0;
}
}
