#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evt_npc.h>
#include <spm/spmario.h>
#include <wii/gx.h>
#include <msl/string.h>

extern "C" {
s32 func_80c77ca8(EvtEntry *evt, bool isFirstCall);
void func_80c77cfc(void *param);
const char *func_80c77f38(const char *name);

s32 func_80c77ca8(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    u8 *npc = (u8 *)evtNpcNameToPtr(evt, "me");
    (void)isFirstCall;
    evtSetFloat(evt, args[0], *(f32 *)(npc + 0x3b8));
    return 2;
}

void func_80c77cfc(void *param) {
    u8 *p = (u8 *)param;
    s32 stage = *(s32 *)(p + 0x10);
    s32 phase = (s32)((*(u32 *)((u8 *)gp + 0x14) / 10) & 3);

    switch (phase) {
        case 0:
            return;
        case 1: {
            GXColor col = {0xff, 0x00, 0x00, 0x00};
            ((void (*)(s32, GXColor))GXSetTevKColor)(1, col);
            break;
        }
        case 2: {
            GXColor col = {0x20, 0x20, 0xff, 0x00};
            ((void (*)(s32, GXColor))GXSetTevKColor)(1, col);
            break;
        }
        default: {
            GXColor col = {0x60, 0x60, 0x60, 0x00};
            ((void (*)(s32, GXColor))GXSetTevKColor)(1, col);
            break;
        }
    }

    if ((u32)phase < 3) {
        ((void (*)(s32, s32, s32, s32))GXSetTevOrder)(stage, 0xff, 0xff, 4);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevColorOp)(stage, 0, 0, 0, 1, 0);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevAlphaOp)(stage, 0, 0, 0, 1, 0);
        ((void (*)(s32, s32, s32, s32, s32))GXSetTevColorIn)(stage, 0xf, 0, 0xe, 0xf);
        ((void (*)(s32, s32, s32, s32, s32))GXSetTevAlphaIn)(stage, 7, 7, 7, 0);
        ((void (*)(s32, s32))GXSetTevKColorSel)(stage, 0xd);
    } else {
        ((void (*)(s32, s32, s32, s32))GXSetTevOrder)(stage, 0xff, 0xff, 4);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevColorOp)(stage, 0, 0, 0, 1, 0);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevAlphaOp)(stage, 0, 0, 0, 1, 0);
        ((void (*)(s32, s32, s32, s32, s32))GXSetTevColorIn)(stage, 0xe, 0xf, 0xf, 0);
        ((void (*)(s32, s32, s32, s32, s32))GXSetTevAlphaIn)(stage, 7, 7, 7, 0);
        ((void (*)(s32, s32))GXSetTevKColorSel)(stage, 0xd);
    }
    *(s32 *)(p + 0x10) = stage + 1;
}

const char *func_80c77f38(const char *name) {
    if (strcmp(name, "S_1") != 0) {
        return name;
    }
    return "S_1B";
}
}
