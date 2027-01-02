#include <common.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <wii/mtx.h>
#include <msl/string.h>

extern "C" {
EffEntry *func_800c0a04(s32, f32, f32, f32, f32, f32, f32);
void func_800c0b54(EffEntry *, Vec3 *);
void func_800b6738(void);

const char *func_80c6ae5c(const char *name);
const char *func_80c6aec4(const char *name);
s32 func_80c6af2c(EvtEntry *evt, bool isFirstCall);
const char *func_80c6b0a0(const char *name);
s32 func_80c6b108(EvtEntry *evt, bool isFirstCall);

const char *func_80c6ae5c(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) == 1) {
        if (strcmp(name, "S_1") == 0) {
            return "S_1B";
        }
    }
    return name;
}

const char *func_80c6aec4(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) == 1) {
        if (strcmp(name, "S_1") == 0) {
            return "S_1B";
        }
    }
    return name;
}

s32 func_80c6af2c(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    f32 x = evtGetFloat(evt, args[0]);
    f32 y = evtGetFloat(evt, args[1]);
    f32 z = evtGetFloat(evt, args[2]);
    EffEntry *eff;

    if (isFirstCall) {
        Vec3 v;
        eff = func_800c0a04(0, x, y, z, 100.0f, 100.0f, 100.0f);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        func_800c0b54(eff, &v);
        *(EffEntry **)((u8 *)evt + 0x74) = eff;
        *(s32 *)((u8 *)evt + 0x78) = 0;
        effSetName(eff, "dmen_box");
    }
    eff = *(EffEntry **)((u8 *)evt + 0x74);
    *(s32 *)((u8 *)evt + 0x78) += 1;
    if (*(s32 *)((u8 *)evt + 0x78) > 60) {
        return 2;
    }
    {
        Vec3 v;
        f32 s = 100.0f * ((f32)(*(s32 *)((u8 *)evt + 0x78)) / 60.0f);
        v.x = s;
        v.y = s;
        v.z = s;
        func_800c0b54(eff, &v);
    }
    return 0;
}

const char *func_80c6b0a0(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) == 1) {
        if (strcmp(name, "S_1") == 0) {
            return "S_1B";
        }
    }
    return name;
}

s32 func_80c6b108(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    func_800b6738();
    return 2;
}
}
