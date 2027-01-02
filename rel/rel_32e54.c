#include <common.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <msl/math.h>

extern "C" {
EffEntry *func_8009a45c(f32, f32, f32);
void func_8009a6c4(EffEntry *, f32 *, f32 *, f32 *);
void func_8009a6b0(EffEntry *, f32, f32, f32);
void func_8009a6f0(EffEntry *, s32);
f32 func_801318bc(void);
f32 func_801317a0(void);
s32 func_80149680(void);
s32 func_8016bba4(void);
void func_800c9f60(s32, s32, s32, f32, f32, f32);

s32 func_80c78750(EvtEntry *evt, bool isFirstCall);
s32 func_80c78ba0(EvtEntry *evt, bool isFirstCall);

s32 func_80c78750(EvtEntry *evt, bool isFirstCall) {
    const char *name = (const char *)evtGetValue(evt, evt->pCurData[0]);
    u8 *npc = (u8 *)npcNameToPtr(name);
    u8 *mp = (u8 *)marioGetPtr();
    Vec3 pos;
    EffEntry *eff;
    s32 hit;

    if (name == NULL) {
        return 2;
    }

    if (isFirstCall) {
        Vec3 dir;
        Vec3 sfxPos;
        eff = func_8009a45c(*(f32 *)(npc + 0x2a0), 30.0f + (30.0f + *(f32 *)(npc + 0x2a4)), *(f32 *)(npc + 0x2a8));
        *(EffEntry **)((u8 *)evt + 0x74) = eff;
        *(s32 *)((u8 *)evt + 0x78) = 360;
        func_8009a6c4(eff, &pos.x, &pos.y, &pos.z);
        PSVECSubtract((Vec3 *)(mp + 0x5c), &pos, &dir);
        dir.y += 0.8f * func_801318bc();
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 3.0f);
        *(f32 *)((u8 *)evt + 0x7c) = dir.x;
        *(f32 *)((u8 *)evt + 0x80) = dir.y;
        *(f32 *)((u8 *)evt + 0x84) = dir.z;
        sfxPos.x = *(f32 *)(npc + 0x2a0);
        sfxPos.y = 25.0f + *(f32 *)(npc + 0x2a4);
        sfxPos.z = *(f32 *)(npc + 0x2a8);
        spsndSFXOn_3D("SFX_MAP_DMN_FIRE_FLY1", &sfxPos);
        *(s32 *)((u8 *)evt + 0x88) = 0;
    }

    if (*(f32 *)(mp + 0x5c) > *(f32 *)(npc + 0x2a0)) {
        *(s32 *)(npc + 0x508) = 1;
    } else {
        *(s32 *)(npc + 0x508) = -1;
    }

    if (*(s32 *)((u8 *)evt + 0x78) > 300) {
        *(s32 *)((u8 *)evt + 0x78) -= 1;
        return 0;
    }

    eff = *(EffEntry **)((u8 *)evt + 0x74);
    func_8009a6c4(eff, &pos.x, &pos.y, &pos.z);
    pos.x += *(f32 *)((u8 *)evt + 0x7c);
    pos.y += *(f32 *)((u8 *)evt + 0x80);
    pos.z += *(f32 *)((u8 *)evt + 0x84);
    if (pos.z < -100.0f) {
        pos.z = -100.0f;
    }

    if (*(s32 *)((u8 *)evt + 0x88) == 0) {
        func_8009a6b0(eff, pos.x, pos.y, pos.z);
        if (pos.y > 225.0f || pos.y < 0.0f || pos.x < -1250.0f || pos.x > 1250.0f) {
            func_8009a6f0(eff, 0);
            return 2;
        }
    }

    hit = 0;
    if (pos.y > *(f32 *)(mp + 0x60) && pos.y < *(f32 *)(mp + 0x60) + func_801318bc()) {
        if (camCheck3d(5)) {
            f32 rad = func_801317a0();
            if (distABf(*(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64), pos.x, pos.z) < rad) {
                hit = 1;
            }
        } else {
            f32 rad = func_801317a0();
            if (fabs(*(f32 *)(mp + 0x5c) - pos.x) < rad) {
                hit = 1;
            }
        }
    }

    if (!marioChkKey() || !marioCtrlOnChk()) {
        hit = 0;
    }
    if (*(s32 *)((u8 *)evt + 0x88) != 0) {
        hit = 0;
    }

    if (hit != 0) {
        if (!func_80149680() && !func_8016bba4()) {
            if (((s32 (*)(void))func_8012b090)()) {
                marioTakeDamage(&pos, 0, 1);
            }
            func_8009a6f0(eff, 0);
            return 2;
        }
        if (func_80149680()) {
            func_800c9f60(0, 0, 0, (pos.x + *(f32 *)(mp + 0x5c)) / 2.0f, (pos.y + *(f32 *)(mp + 0x60)) / 2.0f, (pos.z + *(f32 *)(mp + 0x64)) / 2.0f);
        }
        if (func_8016bba4()) {
            spsndSFXOn("SFX_F_COUNTER_REBOUND1");
        }
        *(s32 *)((u8 *)evt + 0x88) = 1;
        if (*(s32 *)((u8 *)evt + 0x78) > 32) {
            *(s32 *)((u8 *)evt + 0x78) = 32;
        }
    }

    if (*(s32 *)((u8 *)evt + 0x88) != 0) {
        *(s32 *)((u8 *)evt + 0x78) -= 2;
    } else {
        *(s32 *)((u8 *)evt + 0x78) -= 1;
    }

    if (*(s32 *)((u8 *)evt + 0x78) < 0) {
        func_8009a6f0(eff, 1);
        return 2;
    }
    return 0;
}

s32 func_80c78ba0(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    f32 x = evtGetFloat(evt, args[0]);
    f32 yMin = evtGetFloat(evt, args[1]);
    f32 yMax = evtGetFloat(evt, args[2]);
    s32 dir = evtGetValue(evt, args[3]);
    u8 *mp = (u8 *)marioGetPtr();

    if (isFirstCall) {
        *(f32 *)((u8 *)evt + 0x74) = *(f32 *)(mp + 0x5c);
    }
    if (dir > 0) {
        if (*(f32 *)(mp + 0x60) > yMin && *(f32 *)(mp + 0x60) < yMax && *(f32 *)(mp + 0x5c) > x && *(f32 *)((u8 *)evt + 0x74) < x) {
            return 2;
        }
    } else {
        if (*(f32 *)(mp + 0x60) > yMin && *(f32 *)(mp + 0x60) < yMax && *(f32 *)(mp + 0x5c) < x && *(f32 *)((u8 *)evt + 0x74) > x) {
            return 2;
        }
    }
    *(f32 *)((u8 *)evt + 0x74) = *(f32 *)(mp + 0x5c);
    return 0;
}
}
