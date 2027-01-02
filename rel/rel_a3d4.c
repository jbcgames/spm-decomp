#define animPoseSetFlagF0On animPoseSetFlagF0On_unused
#define animPoseSetMaterialEvtColor animPoseSetMaterialEvtColor_unused
#include <common.h>
#include <evt_cmd.h>
#include <wii/gx.h>
#include <spm/animdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#undef animPoseSetFlagF0On
#undef animPoseSetMaterialEvtColor

extern "C" {

void *func_8007706c(const char *, s32);
void animPoseSetFlagF0On(s32, s32);
void animPoseSetMaterialEvtColor(s32, GXColor *);
f32 func_801317a0(void);
f32 func_801318bc(void);

s32 func_80c4fcd0(EvtEntry *evt, bool isFirstCall);
s32 func_80c4fd48(EvtEntry *evt, bool isFirstCall);

s32 func_80c4fcd0(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    void *p = func_8007706c("img2", 0);
    animPoseSetFlagF0On(*(s32 *)((u8 *)p + 0x104), 0x2000);
    GXColor col = {0, 0, 0, 0};
    animPoseSetMaterialEvtColor(*(s32 *)((u8 *)p + 0x104), &col);
    return 2;
}

s32 func_80c4fd48(EvtEntry *evt, bool isFirstCall) {
    MarioWork *mp = marioGetPtr();
    f32 v = evtGetFloat(evt, evt->pCurData[0]);

    if (isFirstCall) {
        *(f32 *)((u8 *)mp + 0xbc) = v / func_801317a0();
        *(f32 *)((u8 *)mp + 0xc0) = v / func_801318bc();
        if (*(f32 *)((u8 *)mp + 0xbc) > 1.0f) {
            *(f32 *)((u8 *)mp + 0xbc) = 1.0f;
        }
        if (*(f32 *)((u8 *)mp + 0xc0) > 1.0f) {
            *(f32 *)((u8 *)mp + 0xc0) = 1.0f;
        }
        *(s32 *)((u8 *)evt + 0x74) = 0;
        *(s32 *)((u8 *)evt + 0x78) = 0;
    }

    *(f32 *)((u8 *)mp + 0xbc) += 0.25f * (1.0f - *(f32 *)((u8 *)mp + 0xbc));
    *(f32 *)((u8 *)mp + 0xc0) += 0.25f * (1.0f - *(f32 *)((u8 *)mp + 0xc0));
    *(s32 *)((u8 *)evt + 0x74) += 1;
    if (*(s32 *)((u8 *)evt + 0x74) > 60) {
        *(f32 *)((u8 *)mp + 0xbc) = 1.0f;
        *(f32 *)((u8 *)mp + 0xc0) = 1.0f;
        return 2;
    }
    return 0;
}

}
