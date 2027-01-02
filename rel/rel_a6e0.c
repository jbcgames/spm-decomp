#define func_8012b090 func_8012b090_unused
#include <common.h>
#include <evt_cmd.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/evtmgr.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#undef func_8012b090

extern "C" {

f32 func_801318f8(void);
f32 func_801317a0(void);
s32 func_8012b090(void);

s32 func_80c4ffdc(EvtEntry *evt, bool isFirstCall);
s32 func_80c4ffdc(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    MarioWork *mp = marioGetPtr();
    f32 h = func_801318f8();
    s32 hit = 0;
    Vec3 pos;

    if (!camCheck3d(*(s32 *)((u8 *)mp + 0x120))) {
        hitObjGetPos("A2_toga", &pos);
        if (*(f32 *)((u8 *)mp + 0x60) + h > pos.y && *(f32 *)((u8 *)mp + 0x60) < pos.y) {
            hit = 1;
        }
    } else {
        hitObjGetPos("A3_toga", &pos);
        if (*(f32 *)((u8 *)mp + 0x64) > 0.5f * func_801317a0() &&
            *(f32 *)((u8 *)mp + 0x60) + h > pos.y && *(f32 *)((u8 *)mp + 0x60) < pos.y) {
            hit = 1;
        }
    }

    if (hit != 0 && func_8012b090() != 0) {
        marioTakeDamage(0, 0, 1);
    }
    return 0;
}

}
