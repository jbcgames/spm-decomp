#include <common.h>
#include <spm/camdrv.h>
#include <spm/evtmgr.h>
#include <spm/mario.h>
#include <spm/seqdrv.h>
#include <msl/math.h>

extern "C" {
s32 func_80c7a768(EvtEntry *evt, bool isFirstCall);
void func_80c7a7cc(void);

s32 func_80c7a768(EvtEntry *evt, bool isFirstCall) {
    u8 *cam = (u8 *)camGetPtr(*(s32 *)((u8 *)marioGetPtr() + 0x120));
    (void)evt;
    (void)isFirstCall;
    if (seqGetSeq() != 2) {
        return 2;
    }
    return (*(s32 *)(cam + 0x158) != 1) ? 0 : 2;
}

void func_80c7a7cc(void) {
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
