#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/hitdrv.h>
#include <spm/mapdrv.h>
#include <spm/npcdrv.h>
#include <msl/string.h>

extern "C" {
s32 func_80c661fc(EvtEntry *evt, bool isFirstCall);
s32 func_80c66314(EvtEntry *evt, bool isFirstCall);

s32 func_80c661fc(EvtEntry *evt, bool isFirstCall) {
    const char *animName = (const char *)evtGetValue(evt, evt->pCurData[0]);
    u8 *mp = (u8 *)marioGetPtr();
    Vec3 pos;
    f32 b;
    s32 a;

    if (isFirstCall) {
        hitObjGetPos("A2D_sui", &pos);
        *(f32 *)((u8 *)evt + 0x74) = pos.y;
    }

    hitObjGetPos("A2D_sui", &pos);
    *(f32 *)(mp + 0x138) = 0.0f;
    if (*(void **)(mp + 0x1c4) != NULL) {
        if (strcmp("A2D_sui", hitGetName(*(HitObj **)(mp + 0x1c4))) == 0 ||
            strcmp("A3D_sui", hitGetName(*(HitObj **)(mp + 0x1c4))) == 0) {
            *(f32 *)(mp + 0x138) = pos.y - *(f32 *)((u8 *)evt + 0x74);
        }
    }

    *(f32 *)((u8 *)evt + 0x74) = pos.y;
    mapCheckAnimation(animName, &a, &b);
    return a != 0 ? 2 : 0;
}

s32 func_80c66314(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    u8 *mp = (u8 *)marioGetPtr();
    u8 *npc = (u8 *)npcGetEntries();
    s32 maxNpcs = npcGetMaxEntries();
    s32 count = 0;
    s32 i;
    (void)isFirstCall;

    if (*(void **)(mp + 0x1c4) != NULL) {
        if (strcmp("A2D_sui", hitGetName(*(HitObj **)(mp + 0x1c4))) == 0 ||
            strcmp("A3D_sui", hitGetName(*(HitObj **)(mp + 0x1c4))) == 0) {
            count = 1;
            if (*(void **)(mp + 0x3a4) != NULL) {
                count = 2;
            }
        }
    }

    for (i = 0; i < maxNpcs; i++, npc += 0x748) {
        if ((*(u32 *)(npc + 0x8) & 1) && *(void **)(npc + 0x40c) != NULL && *(s32 *)(npc + 0x2f8) != 4) {
            if (strcmp("A2D_sui", hitGetName(*(HitObj **)(npc + 0x40c))) == 0 ||
                strcmp("A3D_sui", hitGetName(*(HitObj **)(npc + 0x40c))) == 0) {
                count++;
            }
        }
    }

    evtSetValue(evt, args[0], count);
    return 2;
}
}
