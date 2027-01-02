#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <msl/string.h>
#include <msl/math.h>

extern "C" {
void *marioGetPtr(void);
void *func_8009738c(s32, f32, f32, f32, f32);
void func_800974f0(void *, s32, const char *);
void func_800974fc(void *);
void effSetName(void *, const char *);
s32 func_8012b090(void *);
void marioTakeDamage(Vec3 *, s32, s32);

s32 func_80c5b8c0(EvtEntry *evt, bool isFirstCall);
s32 func_80c5b93c(EvtEntry *evt, bool isFirstCall);
const char *func_80c5ba78(const char *name);
s32 func_80c5bae8(EvtEntry *evt, bool isFirstCall);

s32 func_80c5b8c0(EvtEntry *evt, bool isFirstCall) {
    void *eff;
    (void)isFirstCall;
    eff = func_8009738c(0, 0.0f, 0.0f, 0.0f, 1.0f);
    func_800974f0(eff, *(s32 *)((u8 *)evt + 0x158), "tmr");
    func_800974fc(eff);
    effSetName(eff, "tmr");
    return 2;
}

s32 func_80c5b93c(EvtEntry *evt, bool isFirstCall) {
    u8 *item = (u8 *)itemNameToPtr("key");
    if (item == NULL) {
        return 2;
    }
    if (isFirstCall) {
        *(s32 *)((u8 *)evt + 0x74) = 0;
        *(f32 *)((u8 *)evt + 0x78) = 0.0f;
    }
    if (*(f32 *)((u8 *)evt + 0x78) < 0.0f) {
        f32 hx, hy, hz, len, nx, ny;
        len = 5.0f + fabsf(*(f32 *)((u8 *)evt + 0x78));
        if (hitCheckFilter(*(f32 *)(item + 0x14), *(f32 *)(item + 0x18), *(f32 *)(item + 0x1c),
                           0.0f, -1.0f, 0.0f, NULL,
                           &hx, &hy, &hz, &len, &nx, &ny, &ny)) {
            *(f32 *)(item + 0x18) = hy;
            *(f32 *)((u8 *)evt + 0x78) *= -0.4f;
            if (*(f32 *)((u8 *)evt + 0x78) < 1.0f) {
                return 2;
            }
        }
    }
    *(f32 *)(item + 0x18) += *(f32 *)((u8 *)evt + 0x78);
    *(f32 *)((u8 *)evt + 0x78) -= 0.2f;
    return 0;
}

const char *func_80c5ba78(const char *name) {
    if (strcmp(name, "T_1") == 0) {
        return "T_1C";
    }
    if (strcmp(name, "S_1") != 0) {
        return name;
    }
    return "S_1C";
}

s32 func_80c5bae8(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    f32 x = evtGetFloat(evt, args[0]);
    f32 y = evtGetFloat(evt, args[1]);
    f32 z = evtGetFloat(evt, args[2]);
    (void)isFirstCall;
    if (func_8012b090(marioGetPtr())) {
        Vec3 pos;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        marioTakeDamage(&pos, 0, 1);
    }
    return 2;
}
}
