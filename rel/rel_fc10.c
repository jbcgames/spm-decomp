#include <common.h>
#include <spm/evtmgr.h>
#include <spm/mario.h>

extern "C" {
void func_8009fc88(s32, f32, f32, f32);
s32 func_80c5550c(EvtEntry *evt, bool isFirstCall);
s32 func_80c5555c(EvtEntry *evt, bool isFirstCall);

s32 func_80c5550c(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    u8 *mp = (u8 *)marioGetPtr();
    f32 x = *(f32 *)(mp + 0x5c);
    if (x > -250.0f && x < -70.0f) {
        *(f32 *)(mp + 0x138) = -0.08f;
    }
    return 0;
}

s32 func_80c5555c(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    func_8009fc88(0, -160.0f, -75.0f, 0.0f);
    return 2;
}
}
