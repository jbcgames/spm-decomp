#include <common.h>
#include <spm/evtmgr.h>
#include <spm/mario.h>
#include <spm/spmario_snd.h>

extern "C" {
void func_800bfc34(s32, f32, f32, f32);

s32 func_80c6c864(EvtEntry *evt, bool isFirstCall);

s32 func_80c6c864(EvtEntry *evt, bool isFirstCall) {
    u8 *mp = (u8 *)marioGetPtr();
    if (isFirstCall) {
        func_800bfc34(0, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64));
        spsndSFXOn_3D("SFX_EVT_7_BABARA_MAGIC1", (Vec3 *)(mp + 0x5c));
        spsndSFXOn_3D("SFX_EVT_7_BABARA_MAGIC2", (Vec3 *)(mp + 0x5c));
        *(s32 *)((u8 *)evt + 0x74) = 120;
    }
    *(s32 *)((u8 *)evt + 0x74) -= 1;
    if (*(s32 *)((u8 *)evt + 0x74) != 0) {
        return 0;
    }
    return 2;
}
}
