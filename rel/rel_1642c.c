#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {
void *evtNpcNameToPtr(EvtEntry *, const char *);
void *func_800a5ee0(s32, f32, f32, f32, f32);
void func_800a65c0(s32, f32, f32, f32, f32);
void effSetName(void *, const char *);
s32 func_80c5bd28(EvtEntry *evt, bool isFirstCall);
s32 func_80c5bdb0(EvtEntry *evt, bool isFirstCall);

s32 func_80c5bd28(EvtEntry *evt, bool isFirstCall) {
    const char *name = (const char *)evtGetValue(evt, evt->pCurData[0]);
    u8 *npc = (u8 *)evtNpcNameToPtr(evt, "me");
    void *eff;
    (void)isFirstCall;
    eff = func_800a5ee0(0, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4) + 10.0f, *(f32 *)(npc + 0x2a8), 1.0f);
    effSetName(eff, name);
    return 2;
}

s32 func_80c5bdb0(EvtEntry *evt, bool isFirstCall) {
    u8 *npc = (u8 *)evtNpcNameToPtr(evt, "me");
    (void)isFirstCall;
    func_800a65c0(0, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4) + 10.0f, *(f32 *)(npc + 0x2a8), 1.0f);
    return 2;
}
}
