#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mapdrv.h>
#include <spm/spmario.h>
#include <msl/math.h>

extern "C" {
void func_80c6c6c0(s32 mode);
s32 func_80c6c720(EvtEntry *evt, bool isFirstCall);

void func_80c6c6c0(s32 mode) {
    switch (mode) {
        case 5: {
            s32 done;
            f32 frame;
            mapCheckAnimation("anm_kao_2", &done, &frame);
            if (done != 0) {
                mapPlayAnimationLv("anm_kao_2", 0, 0);
            }
            break;
        }
    }
}

s32 func_80c6c720(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    f32 base = evtGetFloat(evt, (s32)0xfe363c82);
    (void)isFirstCall;
    {
        f32 t = (f32)sin((f32)(*(u32 *)((u8 *)gp + 0x14)) / 20.0f);
        evtSetFloat(evt, args[0], base + 3.0f * t);
    }
    return 2;
}
}
