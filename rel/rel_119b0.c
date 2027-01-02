#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/camdrv.h>
#include <spm/memory.h>
#include <msl/string.h>

extern "C" {
extern u8 lbl_80439b70[];
void *marioGetPtr(void);
void func_801d0640(void *, s32, s32, Vec3, Vec3, s32, s32);
void func_801c7f68(s32, void *, s32, s32, s32, s32);
void func_801aaca4(void *);
s32 func_80c572ac(EvtEntry *evt, bool isFirstCall);

s32 func_80c572ac(EvtEntry *evt, bool isFirstCall) {
    s32 arg0;
    u8 *cam;
    u8 **buf;
    Vec3 minPos;
    Vec3 maxPos;
    s32 i;
    (void)isFirstCall;

    arg0 = evtGetValue(evt, evt->pCurData[0]);
    cam = (u8 *)camGetPtr(5);
    marioGetPtr();
    buf = (u8 **)__memAlloc(1, 0x140);
    memset(buf, 0, 0x140);

    if (arg0 == 0) {
        minPos.x = *(f32 *)(cam + 0x168) + *(f32 *)(cam + 0xf8);
        minPos.y = *(f32 *)(cam + 0x16c) + *(f32 *)(cam + 0xf4);
        minPos.z = *(f32 *)(cam + 0x170) - 1000.0f;
        maxPos.x = *(f32 *)(cam + 0x168) + *(f32 *)(cam + 0xfc);
        maxPos.y = *(f32 *)(cam + 0x16c) + *(f32 *)(cam + 0xf0);
        maxPos.z = *(f32 *)(cam + 0x170) + 1000.0f;
    } else {
        minPos.x = -10000.0f;
        minPos.y = -10000.0f;
        minPos.z = -10000.0f;
        maxPos.x = 10000.0f;
        maxPos.y = 10000.0f;
        maxPos.z = 10000.0f;
    }

    minPos.x -= 1000.0f;
    maxPos.x += 1000.0f;
    func_801d0640(buf, 0x50, 0, minPos, maxPos, 0, 0x1e);
    for (i = 0; i < 0x50; i++) {
        if (buf[i] != NULL) {
            *(void **)(buf[i] + 0x4c) = lbl_80439b70;
            *(s32 *)(*(u8 **)(buf[i] + 0x388) + 0x574) = 0;
            func_801c7f68(0, *(u8 **)(buf[i] + 0x388), 0x11, 0x63, 0, 0);
        }
    }

    func_801d0640(buf, 0x50, 1, minPos, maxPos, 0, 0x1e);
    for (i = 0; i < 0x50; i++) {
        if (buf[i] != NULL) {
            func_801aaca4(*(u8 **)(buf[i] + 0x388));
        }
    }

    __memFree(1, buf);
    return 2;
}
}
