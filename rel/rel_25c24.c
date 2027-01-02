#include <common.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/mobjdrv.h>
#include <spm/npcdrv.h>

extern "C" {
EffEntry *func_800aaff4(s32, s32, f32, f32, f32);
void func_800ab0c4(EffEntry *);
EffEntry *func_800a2fe4(s32, s32, s32, s32, f32, f32, f32, f32);
void func_800a3150(EffEntry *);
void func_800afe64(s32, f32, f32, f32, f32);
void func_800952fc(EffEntry *, f32);

s32 func_80c6b520(EvtEntry *evt, bool isFirstCall);
s32 func_80c6b5b4(EvtEntry *evt, bool isFirstCall);
s32 func_80c6b5e4(EvtEntry *evt, bool isFirstCall);
s32 func_80c6b650(EvtEntry *evt, bool isFirstCall);
s32 func_80c6b6b4(EvtEntry *evt, bool isFirstCall);
s32 func_80c6b71c(EvtEntry *evt, bool isFirstCall);
s32 func_80c6b76c(EvtEntry *evt, bool isFirstCall);
s32 func_80c6b800(void *unused, HitObj *hit);

s32 func_80c6b520(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    f32 x = evtGetFloat(evt, args[0]);
    f32 y = evtGetFloat(evt, args[1]);
    f32 z = evtGetFloat(evt, args[2]);
    (void)isFirstCall;
    effSetName(func_800aaff4(0, -1, x, y, z), "enmagic");
    return 2;
}

s32 func_80c6b5b4(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    func_800ab0c4(effNameToPtr("enmagic"));
    return 2;
}

s32 func_80c6b5e4(EvtEntry *evt, bool isFirstCall) {
    s32 v = evtGetValue(evt, evt->pCurData[0]);
    (void)isFirstCall;
    marioGetPtr();
    func_800a3150(func_800a2fe4(v, 1, 0, 0, 0.0f, 0.0f, 0.0f, 1.0f));
    return 2;
}

s32 func_80c6b650(EvtEntry *evt, bool isFirstCall) {
    u8 *npc = (u8 *)npcNameToPtr("enma");
    (void)evt;
    (void)isFirstCall;
    func_800afe64(1, *(f32 *)(npc + 0x2a0), 40.0f + *(f32 *)(npc + 0x2a4), 10.0f + *(f32 *)(npc + 0x2a8), 1.0f);
    return 2;
}

s32 func_80c6b6b4(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    s32 v = evtGetValue(evt, args[1]);
    u8 *mobj = (u8 *)mobjNameToPtr(name);
    (void)isFirstCall;
    *(u8 *)(mobj + 0x4c) = (u8)v;
    return 2;
}

s32 func_80c6b71c(EvtEntry *evt, bool isFirstCall) {
    f32 v = evtGetFloat(evt, evt->pCurData[0]);
    (void)isFirstCall;
    func_800952fc(effNameToPtr("heart"), v);
    return 2;
}

s32 func_80c6b76c(EvtEntry *evt, bool isFirstCall) {
    s32 on = evtGetValue(evt, evt->pCurData[0]);
    u8 *wp = (u8 *)npcGetWorkPtr();
    u8 *npc = *(u8 **)(wp + 8);
    s32 i;
    (void)isFirstCall;

    for (i = 0; i < *(s32 *)(wp + 4); i++, npc += 0x748) {
        if ((*(u32 *)(npc + 8) & 1) && (u32)(*(s32 *)(npc + 0x4a0) - 0x106) <= 2) {
            if (on != 0) {
                *(u32 *)(npc + 8) &= ~0x40000000;
            } else {
                *(u32 *)(npc + 8) |= 0x40000000;
            }
        }
    }
    return 2;
}

s32 func_80c6b800(void *unused, HitObj *hit) {
    (void)unused;
    return (hitGetAttr(hit) & 0x40000000) == 0;
}
}
