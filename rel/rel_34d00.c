#include <common.h>
#include <spm/camdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/seqdrv.h>
#include <msl/math.h>

extern "C" {
void func_800b357c(s32, f32, f32, f32);

s32 func_80c7a5fc(EvtEntry *evt, bool isFirstCall);
s32 func_80c7a680(EvtEntry *evt, bool isFirstCall);
void func_80c7a6e4(void);

s32 func_80c7a5fc(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    f32 x = evtGetFloat(evt, args[0]);
    f32 y = evtGetFloat(evt, args[1]);
    f32 z = evtGetFloat(evt, args[2]);
    (void)isFirstCall;
    func_800b357c(0, x, y, z);
    return 2;
}

s32 func_80c7a680(EvtEntry *evt, bool isFirstCall) {
    u8 *cam = (u8 *)camGetPtr(*(s32 *)((u8 *)marioGetPtr() + 0x120));
    (void)evt;
    (void)isFirstCall;
    if (seqGetSeq() != 2) {
        return 2;
    }
    return (*(s32 *)(cam + 0x158) != 1) ? 0 : 2;
}

void func_80c7a6e4(void) {
    u8 *mp = (u8 *)marioGetPtr();
    s32 idx = *(s32 *)(mp + 0x1550);
    f32 *arr = *(f32 **)(mp + 0x1554);
    f32 z;
    if (fabs(*(f32 *)(mp + 0x64) - arr[idx * 2]) < fabs(*(f32 *)(mp + 0x64) - arr[idx * 2 + 1])) {
        z = 30.0f + arr[idx * 2];
    } else {
        z = arr[idx * 2 + 1] - 30.0f;
    }
    *(f32 *)(mp + 0x64) = z;
    *(f32 *)(mp + 0xe8) = z;
    *(f32 *)(mp + 0xf4) = z;
}
}
