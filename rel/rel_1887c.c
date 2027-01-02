#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mapdrv.h>

extern "C" {
extern const char *lbl_80db2198[];
void func_80094020(s32, s32, f32, f32, f32);
s32 func_80c5e178(EvtEntry *evt, bool isFirstCall);
s32 func_80c5e1f4(EvtEntry *evt, bool isFirstCall);

s32 func_80c5e178(EvtEntry *evt, bool isFirstCall) {
    s32 idx = evtGetValue(evt, evt->pCurData[0]);
    (void)isFirstCall;
    mapObjFlagOff(0, lbl_80db2198[idx], 1);
    idx--;
    if (idx < 0) {
        idx = 7;
    }
    mapObjFlagOn(0, lbl_80db2198[idx], 1);
    return 2;
}

s32 func_80c5e1f4(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    u8 *mp = (u8 *)marioGetPtr();

    if (isFirstCall) {
        *(s32 *)((u8 *)evt + 0x74) = 0;
        *(s32 *)((u8 *)evt + 0x78) = *(s32 *)(mp + 0x200);
        *(s32 *)((u8 *)evt + 0x7c) = 0;
    }

    if (++*(s32 *)((u8 *)evt + 0x74) > 0x5a) {
        evtSetValue(evt, args[0], 1);
        return 2;
    }

    if (*(s32 *)((u8 *)evt + 0x78) != *(s32 *)(mp + 0x200)) {
        if (++*(s32 *)((u8 *)evt + 0x7c) > 0x1e) {
            evtSetValue(evt, args[0], 0);
            return 2;
        }
    } else {
        *(s32 *)((u8 *)evt + 0x7c) = 0;
    }

    if (*(s32 *)((u8 *)evt + 0x74) % 6 == 0 && *(s32 *)((u8 *)evt + 0x7c) < 6) {
        Vec3 pos;
        mapObjGetPos("fire_iwa", &pos);
        func_80094020(1, 0, pos.x, pos.y, pos.z);
    }

    return 0;
}
}
