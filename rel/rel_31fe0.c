#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <wii/mtx.h>
#include <msl/string.h>

extern "C" {
void func_80068e60(s32, Vec3 *, f32, f32);
void *func_80068254(s32);

const char *func_80c778dc(const char *name);
const char *func_80c77950(const char *name);
s32 func_80c779a4(EvtEntry *evt, bool isFirstCall);
s32 func_80c77b4c(EvtEntry *evt, bool isFirstCall);

const char *func_80c778dc(const char *name) {
    if (strcmp(name, "S_1") == 0) {
        return "S_1D";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_1C";
}

const char *func_80c77950(const char *name) {
    if (strcmp(name, "S_1") != 0) {
        return name;
    }
    return "S_1B";
}

s32 func_80c779a4(EvtEntry *evt, bool isFirstCall) {
    s32 id = evtGetValue(evt, evt->pCurData[0]);
    u8 *mp = (u8 *)marioGetPtr();
    f32 target = 100.0f;
    Vec3 basePos;
    u8 *obj;

    basePos.x = *(f32 *)(mp + 0x5c);
    basePos.y = 30.0f + *(f32 *)(mp + 0x60);
    basePos.z = *(f32 *)(mp + 0x64);

    if (isFirstCall) {
        Vec3 pos = basePos;
        func_80068e60(id, &pos, 0.0f, 0.0f);
        *(s32 *)((u8 *)evt + 0x74) = 0;
        *(s32 *)((u8 *)evt + 0x78) = 0;
    }

    obj = (u8 *)func_80068254(id);
    switch (*(s32 *)((u8 *)evt + 0x74)) {
        case 0:
            *(s32 *)((u8 *)evt + 0x78) += 1;
            if (*(s32 *)((u8 *)evt + 0x78) < 30) {
                f32 t = (f32)(*(s32 *)((u8 *)evt + 0x78)) / 30.0f;
                f32 inv = 1.0f - t;
                f32 half = 0.5f * target;
                *(f32 *)(obj + 0xc4) = basePos.x - half * inv;
                *(f32 *)(obj + 0xc8) = basePos.y + half * inv;
                *(f32 *)(obj + 0x60) = target * t;
                *(f32 *)(obj + 0x64) = target * t;
            } else {
                *(f32 *)(obj + 0xc4) = basePos.x;
                *(f32 *)(obj + 0xc8) = basePos.y;
                *(f32 *)(obj + 0xcc) = basePos.z;
                *(f32 *)(obj + 0x60) = target;
                *(f32 *)(obj + 0x64) = target;
                *(s32 *)((u8 *)evt + 0x74) += 1;
            }
            break;
        case 1:
            return 2;
    }
    return 0;
}

s32 func_80c77b4c(EvtEntry *evt, bool isFirstCall) {
    u8 *obj = (u8 *)func_80068254(evtGetValue(evt, evt->pCurData[0]));

    if (isFirstCall) {
        *(s32 *)((u8 *)evt + 0x74) = 0;
        *(s32 *)((u8 *)evt + 0x78) = 0;
        *(s32 *)((u8 *)evt + 0x7c) = (s32)(*(f32 *)(obj + 0x60));
        *(s32 *)((u8 *)evt + 0x80) = (s32)(*(f32 *)(obj + 0x64));
    }

    switch (*(s32 *)((u8 *)evt + 0x74)) {
        case 0:
            *(s32 *)((u8 *)evt + 0x78) += 1;
            if (*(s32 *)((u8 *)evt + 0x78) < 15) {
                f32 inv = 1.0f - (f32)(*(s32 *)((u8 *)evt + 0x78)) / 15.0f;
                *(f32 *)(obj + 0x60) = (f32)(*(s32 *)((u8 *)evt + 0x7c)) * inv;
                *(f32 *)(obj + 0x64) = (f32)(*(s32 *)((u8 *)evt + 0x80)) * inv;
            } else {
                *(f32 *)(obj + 0x60) = 0.0f;
                *(f32 *)(obj + 0x64) = 0.0f;
                *(s32 *)((u8 *)evt + 0x74) += 1;
            }
            break;
        case 1:
            return 2;
    }
    return 0;
}
}
