#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {
extern u8 lbl_80dc06b8[];
s32 func_800e0d78(s32, s32, s32, s32, void *, s32);
void *caseIdToPtr(s32);
s32 func_80c67428(EvtEntry *evt, bool isFirstCall);

s32 func_80c67428(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 a0 = evtGetValue(evt, args[0]);
    s32 a1 = evtGetValue(evt, args[1]);
    s32 a2 = evtGetValue(evt, args[2]);
    s32 a3 = evtGetValue(evt, args[3]);
    s32 id1 = func_800e0d78(0xb, 0, a2, 0, lbl_80dc06b8, 0);
    s32 id2 = func_800e0d78(0xd, 0, a2, 0, lbl_80dc06b8, 0);
    u8 *p1;
    u8 *p2;
    (void)isFirstCall;

    p1 = (u8 *)caseIdToPtr(id1);
    *(s32 *)(p1 + 0x90) = a0;
    *(s32 *)(p1 + 0x94) = a1;
    *(s32 *)(p1 + 0x98) = a2;
    *(s32 *)(p1 + 0x9c) = a3;
    *(s32 *)(p1 + 0xa0) = id2;

    p2 = (u8 *)caseIdToPtr(id2);
    *(s32 *)(p2 + 0x90) = a0;
    *(s32 *)(p2 + 0x94) = a1;
    *(s32 *)(p2 + 0x98) = a2;
    *(s32 *)(p2 + 0x9c) = a3;
    *(s32 *)(p2 + 0xa0) = id1;
    return 2;
}
}
