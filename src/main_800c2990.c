#include <common.h>
#include <msl/string.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

extern u8 * gp;

extern s32 rand(void);
extern void * camGetPtr(s32 camId);
extern void * marioGetPtr(void);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 marioGetPaneForPos(Vec3 * pos);
extern void func_800c2f70(s32 camId, void * param);
extern void func_800c3938(s32 camId, void * param);

typedef struct {
    s32 frame;
    f32 scale;
} FireScaleKey;

extern const FireScaleKey lbl_80409d20[];

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ u8 alpha;
    /* 0x11 */ u8 pad_11[3];
    /* 0x14 */ s32 life;
    /* 0x18 */ s32 animTimer;
    /* 0x1C */ f32 scale;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2c;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 keyIdx;
    /* 0x38 */ s32 keyTimer;
    /* 0x3C */ f32 unk_3c;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 paneMode;
} EffWork800c2990;

EffEntry * func_800c2990(s32 type, f64 x, f64 y, f64 z, f32 scale, s32 life);
void func_800c2ba4(EffEntry * entry);

EffEntry * func_800c2990(s32 type, f64 x, f64 y, f64 z, f32 scale, s32 life) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "Fire";
    *(s32 *)entry->unknown_0x8 = 1;
    EffWork800c2990 * wp = (EffWork800c2990 *)__memAlloc(4, sizeof(EffWork800c2990));
    entry->userWork = wp;
    entry->mainFunc = func_800c2ba4;
    entry->flags |= 2;

    if (life <= 0) {
        life = 10000;
    }

    if (type == 1) {
        wp->unk_48 = 1;
    } else {
        wp->unk_48 = 0;
    }

    wp->type = type;
    wp->alpha = 0xff;
    wp->pos.x = (f32)x;
    wp->pos.y = (f32)y;
    wp->pos.z = (f32)z;
    wp->scale = scale;
    wp->life = life;
    wp->animTimer = 0;
    wp->unk_40 = 1.0f;
    wp->unk_44 = 1.0f;
    wp->unk_20 = 0;
    wp->unk_24 = 0;
    wp->unk_2c = 12;
    wp->unk_28 = 24;


    wp->alpha = 0xcc;
    wp->animTimer = rand() % wp->unk_28;
    wp->keyIdx = 0;
    wp->keyTimer = 0;
    wp->unk_3c = 0.0f;

    const char * mapName = (const char *)(gp + 0x44);
    if (strcmp(mapName, "mac_09") == 0) {
        wp->paneMode = 0;
    } else if (strcmp(mapName, "mac_19") == 0) {
        wp->paneMode = 2;
    } else if (strcmp(mapName, "mac_01") == 0 || strcmp(mapName, "mac_11") == 0) {
        wp->paneMode = -2;
    } else {
        wp->paneMode = -1;
    }

    return entry;
}

void func_800c2ba4(EffEntry * entry) {
    EffWork800c2990 * wp = (EffWork800c2990 *)entry->userWork;

    if (entry->flags & 4) {
        entry->flags &= ~4;
        wp->life = 16;
    }

    if (!marioKeyOffChk() && !marioCtrlOffChk()) {
        if (wp->life < 10000) {
            wp->life--;
        }
    }

    if (wp->life < 16) {
        wp->alpha = (u8)(wp->life * 16);
    }

    if (wp->life < 0) {
        effDelete(entry);
        return;
    }

    wp->unk_20 = (s32)((f32)wp->unk_2c * (f32)wp->animTimer / (f32)wp->unk_28);
    wp->unk_24 = (s32)((f32)wp->unk_2c * (f32)(wp->animTimer + 1) / (f32)wp->unk_28);
    if (wp->unk_20 >= wp->unk_2c) {
        wp->unk_20 = 0;
    }
    if (wp->unk_24 >= wp->unk_2c) {
        wp->unk_24 = 0;
    }
    wp->unk_30 = 128;

    wp->animTimer++;
    if (wp->animTimer > wp->unk_28) {
        wp->animTimer = 0;
    }

    while (1) {
        if (wp->keyTimer < lbl_80409d20[wp->keyIdx].frame) {
            break;
        }
        wp->keyIdx++;
        if (wp->keyIdx >= 13) {
            wp->keyIdx = 0;
            wp->keyTimer = 0;
        }
    }

    s32 i1 = wp->keyIdx;
    s32 i0 = i1 - 1;
    f32 t = (f32)(lbl_80409d20[i1].frame - wp->keyTimer) /
            (f32)(lbl_80409d20[i1].frame - lbl_80409d20[i0].frame);
    f32 val = (1.0f - t) * lbl_80409d20[i1].scale + t * lbl_80409d20[i0].scale;
    val *= 1.4f;
    val *= 1.2f;
    wp->unk_3c = val;
    wp->keyTimer++;

    u8 * mario = (u8 *)marioGetPtr();
    if (*(s32 *)((u8 *)camGetPtr(5) + 0x158) == 1) {
        if (wp->paneMode >= 0) {
            if (*(s32 *)(mario + 0x1550) == wp->paneMode) {
                return;
            }
        } else if (wp->paneMode == -2) {
            Vec3 pos = wp->pos;
            pos.z += 5.0f;
            if (*(s32 *)(mario + 0x1550) != marioGetPaneForPos(&pos)) {
                return;
            }
        } else {
            if (*(s32 *)(mario + 0x1550) != marioGetPaneForPos(&wp->pos)) {
                return;
            }
        }
    } else {
        const char * mapName = (const char *)(gp + 0x44);
        if (strcmp(mapName, "mac_02") == 0 || strcmp(mapName, "mac_12") == 0) {
            if (*(f32 *)((u8 *)camGetPtr(5) + 0xe8) <= 0.5f) {
                if (*(s32 *)(mario + 0x1550) != marioGetPaneForPos(&wp->pos)) {
                    return;
                }
            }
        }
    }

    dispEntry(5, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_800c2f70, entry);
    if (((s32 (*)(void))func_800633fc)() >= 0) {
        dispEntry(1, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_800c3938, entry);
    }
}

}
