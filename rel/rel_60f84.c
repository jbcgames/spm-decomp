#define effSoftDelete _unused_effSoftDelete
#define spsndSFXOff _unused_spsndSFXOff
#define pouchGetArcadeTokens _unused_pouchGetArcadeTokens
#define pouchSetArcadeTokens _unused_pouchSetArcadeTokens
#define memset _unused_memset

#include <common.h>
#include <wii/mtx.h>
#include <wii/gx.h>

#undef effSoftDelete
#undef spsndSFXOff
#undef pouchGetArcadeTokens
#undef pouchSetArcadeTokens
#undef memset

typedef struct {
    u8 pad_00[0x8];
    s32 state;
    u8 pad_0c[0xac];
    void * eff;
    u32 sfxId;
} RollResult60F84;

typedef struct {
    u32 unk_00;          // 0x00
    s32 sign;            // 0x04
    s32 state;           // 0x08
    s32 digits[6];       // 0x0c
    f32 delays[6];       // 0x24
    void * effs[6];      // 0x3c
    Vec3 pos;            // 0x54
    f32 timer;           // 0x60
} ScorePopup60F84;

extern "C" {
extern const f32 lbl_80cf49c0[];
extern const GXColor lbl_80cf4828;
extern const GXColor lbl_80cf482c;

void * memset(void * dst, s32 val, u32 size);
void effSoftDelete(void * eff);
void spsndSFXOff(u32 sfxId);
void func_80ca6178(RollResult60F84 * r, s32 score, s32 tokens);
s32 pouchGetArcadeTokens(void);
void pouchSetArcadeTokens(s32 tokens);
void * func_8024e240(s32 digit, GXColor col, f32 x, f32 y, f32 z, f32 scale);

void func_80ca6880(RollResult60F84 * r);
s32 func_80ca68f8(s32 score, s32 type);
void func_80ca69a4(s32 delta);
void func_80ca69d8(ScorePopup60F84 * arr);
void func_80ca69e4(ScorePopup60F84 * arr, f32 dt);
void func_80ca6c14(ScorePopup60F84 * arr);
}

void func_80ca6880(RollResult60F84 * r) {
    if (r->eff != NULL) {
        effSoftDelete(r->eff);
        r->eff = NULL;
    }
    if (r->sfxId != 0xffffffff) {
        spsndSFXOff(r->sfxId);
        r->sfxId = 0xffffffff;
    }
    func_80ca6178(r, 0, 0);
    r->state = 0;
}

s32 func_80ca68f8(s32 score, s32 type) {
    s32 ret = 0;
    switch (type) {
        case 0:
            ret = score / 10000;
            break;
        case 1:
            ret = score / 10000;
            break;
        case 2:
            ret = score / 10000;
            break;
        case 3:
            ret = score / 10000;
            break;
    }
    if (ret > 999) {
        ret = 999;
    }
    return ret;
}

void func_80ca69a4(s32 delta) {
    s32 cur = pouchGetArcadeTokens();
    pouchSetArcadeTokens(cur + delta);
}

void func_80ca69d8(ScorePopup60F84 * arr) {
    memset(arr, 0, sizeof(ScorePopup60F84) * 20);
}

void func_80ca69e4(ScorePopup60F84 * arr, f32 dt) {
    s32 i;
    s32 j;
    for (i = 0; i < 20; i++) {
        if (arr[i].state > 0) {
            switch (arr[i].state) {
                case 1:
                    arr[i].timer += dt;
                    for (j = 5; j >= 0; j--) {
                        if (arr[i].effs[j] == NULL && arr[i].digits[j] >= 0 && arr[i].timer >= arr[i].delays[j]) {
                            GXColor col;
                            if (arr[i].sign >= 0) {
                                col = lbl_80cf4828;
                            } else {
                                col = lbl_80cf482c;
                            }
                            arr[i].effs[j] = func_8024e240(
                                arr[i].digits[j],
                                col,
                                arr[i].pos.x - lbl_80cf49c0[48] * (f32)j,
                                arr[i].pos.y,
                                arr[i].pos.z,
                                lbl_80cf49c0[9]
                            );
                        }
                    }
                    if (arr[i].effs[0] != NULL) {
                        arr[i].timer = lbl_80cf49c0[1];
                        arr[i].state++;
                    }
                    break;
                case 2:
                    arr[i].timer += dt;
                    if (arr[i].timer >= lbl_80cf49c0[11]) {
                        for (j = 5; j >= 0; j--) {
                            if (arr[i].effs[j] != NULL) {
                                effSoftDelete(arr[i].effs[j]);
                                arr[i].effs[j] = NULL;
                            }
                        }
                        arr[i].state = 0;
                    }
                    break;
            }
        }
    }
}

void func_80ca6c14(ScorePopup60F84 * arr) {
    s32 i;
    s32 j;
    for (i = 0; i < 20; i++) {
        if (arr[i].state > 0) {
            for (j = 0; j < 6; j++) {
                if (arr[i].effs[j] != NULL) {
                    effSoftDelete(arr[i].effs[j]);
                    arr[i].effs[j] = NULL;
                }
            }
        }
    }
    memset(arr, 0, sizeof(ScorePopup60F84) * 20);
}
