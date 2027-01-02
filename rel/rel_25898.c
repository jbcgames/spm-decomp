#include <common.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/spmario_snd.h>
#include <wii/mtx.h>
#include <msl/math.h>

extern "C" {
extern s32 lbl_80f65650;
extern s32 lbl_80f65654;
extern s32 lbl_80f65658;
EffEntry *func_8009f178(s32, s32, f32, f32, f32);
void func_8009f344(EffEntry *, s32, s32, f32, f32, f32);

s32 func_80c6b194(EvtEntry *evt, bool isFirstCall);
s32 func_80c6b2bc(EvtEntry *evt, bool isFirstCall);
s32 func_80c6b358(EvtEntry *evt, bool isFirstCall);

s32 func_80c6b194(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    s32 side = evtGetValue(evt, args[1]);
    Vec3 pos;

    if (isFirstCall) {
        EffEntry *eff = func_8009f178(0, 0, 0.0f, 0.0f, 0.0f);
        *(EffEntry **)((u8 *)evt + 0x74) = eff;
        effSetName(eff, name);
    }
    mapObjGetPos("Fune", &pos);
    if (side == 0) {
        func_8009f344(*(EffEntry **)((u8 *)evt + 0x74), side != 0, 1, pos.x - 15.0f, 1985.0f, 50.0f + pos.z);
    } else {
        func_8009f344(*(EffEntry **)((u8 *)evt + 0x74), side != 0, 1, 15.0f + pos.x, 1985.0f, 50.0f + pos.z);
    }
    return 0;
}

s32 func_80c6b2bc(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    (void)isFirstCall;
    lbl_80f65650++;
    evtSetFloat(evt, args[0], 5.0f * (f32)sin((f32)lbl_80f65650 / 30.0f) + 5.0f);
    return 2;
}

s32 func_80c6b358(EvtEntry *evt, bool isFirstCall) {
    u8 *mp = (u8 *)marioGetPtr();
    s32 y;
    s32 vol;
    (void)evt;

    if (isFirstCall) {
        lbl_80f65654 = -1;
        lbl_80f65658 = -1;
    }
    y = (s32)(*(f32 *)(mp + 0x60));
    vol = 0;
    if (y > 1250) {
        vol = (y - 1400) * 127 / 400;
        if (vol > 127) {
            vol = 127;
        }
        if (vol < 0) {
            if (lbl_80f65654 >= 0) {
                ((void (*)(s32))spsndBGMOff)(0);
                lbl_80f65654 = -1;
            }
            vol = 0;
        } else if (lbl_80f65654 == -1) {
            spsndBGMOn(0, "BGM_MAP_STG7");
            lbl_80f65654 = vol;
            lbl_80f65658 = -1;
        }
    }
    if (y < 1250) {
        vol = 127 - (y - 750) * 127 / 750;
        if (vol > 127) {
            vol = 127;
        }
        if (vol < 0) {
            if (lbl_80f65658 >= 0) {
                ((void (*)(s32))spsndBGMOff)(0);
                lbl_80f65658 = -1;
            }
            vol = 0;
        } else if (lbl_80f65658 == -1) {
            spsndBGMOn(0, "BGM_MAP_STG7_SANZU1");
            lbl_80f65658 = vol;
            lbl_80f65654 = -1;
        }
    }
    ((void (*)(s32, s8))func_8023d1f8)(0, (s8)vol);
    return 0;
}
}
