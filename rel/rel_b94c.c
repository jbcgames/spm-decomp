#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/mapdrv.h>
#include <msl/string.h>

extern "C" {

s32 func_80c51248(EvtEntry *evt, bool isFirstCall);
s32 func_80c51248(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    u8 *mw = (u8 *)mapGetWork();
    for (s32 i = 0; i < *(s32 *)mw; i++) {
        u8 *entry = mw + i * 0x1a4;
        for (s32 j = 0; j < *(s32 *)(entry + 0x190); j++) {
            u8 *objs = *(u8 **)(entry + 0x194) + j * 0x28;
            u8 *d = *(u8 **)(objs + 0x18);
            if (strcmp(*(const char **)d, "hakoou_A02") == 0) {
                *(f32 *)(d + 8) = 50.0f;
            }
            d = *(u8 **)(objs + 0x18);
            if (strcmp(*(const char **)d, "hakoou_A03") == 0) {
                *(f32 *)(d + 8) = 50.0f;
            }
        }
    }
    return 2;
}

}
