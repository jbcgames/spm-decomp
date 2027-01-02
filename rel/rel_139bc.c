#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mobjdrv.h>
#include <spm/hitdrv.h>
#include <spm/mapdrv.h>
#include <msl/string.h>

extern "C" {
extern s32 lbl_80f64f60;
s32 func_80c592b8(EvtEntry *evt, bool isFirstCall);
s32 func_80c59484(EvtEntry *evt, bool isFirstCall);

s32 func_80c592b8(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 count;
    MarioWork *mp;
    MobjEntry *mobj;
    (void)isFirstCall;

    evtGetValue(evt, args[0]);
    count = 0;
    mp = marioGetPtr();
    mobj = mobjNameToPtr("catch");

    if (*(void **)((u32 *)mp + 0x71) != NULL) {
        const char *name = hitGetName(*(HitObj **)((u32 *)mp + 0x71));
        if (strcmp(name, "A2D_sui") == 0 || strcmp(name, "A3D_sui") == 0) {
            count = 1;
            if (*(void **)((u32 *)mp + 0xe9) != NULL) {
                count = 2;
            }
        }
    }

    if (lbl_80f64f60 > 0) {
        lbl_80f64f60--;
    }

    if (*(void **)((u32 *)mobj + 0x89) != NULL) {
        const char *name = hitGetName(*(HitObj **)((u32 *)mobj + 0x89));
        if (strcmp(name, "A2D_sui") == 0 || strcmp(name, "A3D_sui") == 0) {
            lbl_80f64f60 = 3;
            count++;
            if (*(void **)((u32 *)mp + 0x71) != NULL) {
                const char *mname = hitGetName(*(HitObj **)((u32 *)mp + 0x71));
                if (strcmp(mname, "MOBJ2_catch") == 0 || strcmp(mname, "MOBJ3_catch") == 0) {
                    count++;
                }
            }
        }
    } else if (lbl_80f64f60 > 0) {
        count++;
        if (*(void **)((u32 *)mp + 0x71) != NULL) {
            const char *mname = hitGetName(*(HitObj **)((u32 *)mp + 0x71));
            if (strcmp(mname, "MOBJ2_catch") == 0 || strcmp(mname, "MOBJ3_catch") == 0) {
                count++;
            }
        }
    }

    if (count >= 2) {
        count = 2;
    }
    evtSetValue(evt, args[1], count);
    return 2;
}

s32 func_80c59484(EvtEntry *evt, bool isFirstCall) {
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
}
