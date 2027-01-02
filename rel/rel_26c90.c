#include <common.h>
#include <spm/evtmgr.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <msl/math.h>

extern "C" {
void func_800bfc34(s32, f32, f32, f32);

s32 func_80c6c58c(EvtEntry *evt, bool isFirstCall);
s32 func_80c6c61c(EvtEntry *evt, bool isFirstCall);

s32 func_80c6c58c(EvtEntry *evt, bool isFirstCall) {
    u8 *npc = (u8 *)npcNameToPtr("angel");
    (void)evt;
    (void)isFirstCall;
    {
        f32 t = (f32)sin((f32)(*(u32 *)((u8 *)gp + 0x14)) / 20.0f);
        *(f32 *)(npc + 0x2a4) = 50.0f + 3.0f * t;
    }
    return 2;
}

s32 func_80c6c61c(EvtEntry *evt, bool isFirstCall) {
    u8 *mp = (u8 *)marioGetPtr();
    if (isFirstCall) {
        func_800bfc34(0, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64));
        spsndSFXOn_3D("SFX_EVT_7_BABARA_MAGIC1", (Vec3 *)(mp + 0x5c));
        spsndSFXOn_3D("SFX_EVT_7_BABARA_MAGIC2", (Vec3 *)(mp + 0x5c));
        *(s32 *)((u8 *)evt + 0x74) = 150;
    }
    *(s32 *)((u8 *)evt + 0x74) -= 1;
    if (*(s32 *)((u8 *)evt + 0x74) != 0) {
        return 0;
    }
    return 2;
}
}
