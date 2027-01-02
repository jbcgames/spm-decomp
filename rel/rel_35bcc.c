#include <common.h>
#include <spm/animdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>
#include <wii/gx.h>

extern "C" {
s32 func_80199cf8(void);
void animPoseSetDispCallBack2(s32 id, void *cb, void *param);

s32 func_80c7b4c8(EvtEntry *evt, bool isFirstCall);
s32 func_80c7b4d8(EvtEntry *evt, bool isFirstCall);
void func_80c7b50c(void *param);
s32 func_80c7b624(EvtEntry *evt, bool isFirstCall);

s32 func_80c7b4c8(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    *(s32 *)((u8 *)evt + 0x168) = 0;
    return 2;
}

s32 func_80c7b4d8(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    return (func_80199cf8() == 0) ? 2 : 0;
}

void func_80c7b50c(void *param) {
    u8 *p = (u8 *)param;
    s32 stage = *(s32 *)(p + 0x10);
    s32 v = evtGetValue(NULL, (s32)0xfd050f80);
    u8 c = (u8)v;
    GXColor col = {0, 0, 0, 0};

    col.r = c;
    col.g = c;
    col.b = (u8)((s32)(c * 3) / 4);
    ((void (*)(s32, GXColor))GXSetTevKColor)(1, col);
    ((void (*)(s32, s32, s32, s32))GXSetTevOrder)(stage, 0xff, 0xff, 4);
    ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevColorOp)(stage, 0, 0, 0, 1, 0);
    ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevAlphaOp)(stage, 0, 0, 0, 1, 0);
    ((void (*)(s32, s32, s32, s32, s32))GXSetTevColorIn)(stage, 0xe, 0xf, 0xf, 0);
    ((void (*)(s32, s32, s32, s32, s32))GXSetTevAlphaIn)(stage, 7, 7, 7, 0);
    ((void (*)(s32, s32))GXSetTevKColorSel)(stage, 0xd);
    *(s32 *)(p + 0x10) = stage + 1;
}

s32 func_80c7b624(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    s32 on = evtGetValue(evt, args[1]);
    NPCPart *part;
    NPCEntry *npc = npcNameToPtr(name);
    u32 ids[6] = {1, 6, 13, 14, 15, 16};
    u32 i;
    (void)isFirstCall;

    for (i = 0; i < 6; i++) {
        part = npcGetPartById(npc, ids[i]);
        if (*(s32 *)((u8 *)part + 0x54) >= 0) {
            if (on != 0) {
                animPoseSetDispCallBack2(*(s32 *)((u8 *)part + 0x54), (void *)func_80c7b50c, NULL);
            } else {
                animPoseSetDispCallBack2(*(s32 *)((u8 *)part + 0x54), NULL, NULL);
            }
        }
    }
    return 2;
}
}
