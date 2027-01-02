#define effSoftDelete _unused_effSoftDelete
#define memset _unused_memset
#define pow _unused_pow

#include <common.h>

#undef effSoftDelete
#undef memset
#undef pow

typedef struct {
    s32 score;           // 0x00
    s32 numDigits;       // 0x04
    s32 state;           // 0x08
    f32 timer;           // 0x0c
    s32 targetDigits[7]; // 0x10
    s32 curDigits[7];    // 0x2c
    f32 stopTimes[7];    // 0x48
    s32 frameCnt[7];     // 0x64
    s32 fixedDigits;     // 0x80
    void * eff;          // 0x84
} RollScore60470;

typedef struct {
    s32 score;           // 0x00
    s32 tokens;          // 0x04
    s32 state;           // 0x08
    s32 numDigits;       // 0x0c
    f32 timer;           // 0x10
    s32 targetDigits[7]; // 0x14
    s32 curDigits[7];    // 0x30
    f32 stopTimes[7];    // 0x4c
    s32 frameCnt[7];     // 0x68
    s32 tokTarget[3];    // 0x84
    s32 tokCur[3];       // 0x90
    f32 tokStop[3];      // 0x9c
    s32 tokFrame[3];     // 0xa8
    s32 fixedDigits;     // 0xb4
    void * eff;          // 0xb8
    s32 sfxId;           // 0xbc
    u8 pad_c0[0x18];     // 0xc0..0xd8
} RollResult60470;

extern "C" {
extern const f32 lbl_80cf49c0[];
extern const f64 lbl_80cf4ac0[];

void * memset(void * dst, s32 val, u32 size);
f64 pow(f64 base, f64 exp);
void * func_80253058(s32 a, f32 x, f32 y, f32 z);
void func_802531c0(void * eff, s32 val);
void func_80253394(void * eff);
void effSoftDelete(void * eff);

void func_80ca5d6c(RollScore60470 * r);
void func_80ca5d80(RollScore60470 * r, s32 score);
void func_80ca5e6c(RollScore60470 * r, f32 dt);
void func_80ca60dc(RollScore60470 * r);
void func_80ca6134(RollResult60470 * r);
void func_80ca6178(RollResult60470 * r, s32 score, s32 tokens);
}

void func_80ca5d6c(RollScore60470 * r) {
    r->score = 0;
    r->state = 0;
    r->eff = NULL;
}

void func_80ca5d80(RollScore60470 * r, s32 score) {
    s32 i;
    s32 div = 1;
    r->score = score;
    r->numDigits = 1;
    r->fixedDigits = 0;
    for (i = 0; i < 7; i++) {
        div *= 10;
        r->targetDigits[i] = (score % div) / (div / 10);
        r->curDigits[i] = 0;
        r->stopTimes[i] = lbl_80cf49c0[47] * (f32)i;
        r->frameCnt[i] = 0;
        if (i + 1 > r->numDigits && r->targetDigits[i] > 0) {
            r->numDigits = i + 1;
        }
    }
    if (r->numDigits < 7) {
        r->numDigits++;
    }
    r->state = 1;
}

void func_80ca5e6c(RollScore60470 * r, f32 dt) {
    s32 i;
    switch (r->state) {
        case 1:
            r->state = 2;
            r->timer = lbl_80cf49c0[1];
            r->eff = func_80253058(0, lbl_80cf49c0[1], lbl_80cf49c0[1], lbl_80cf49c0[1]);
            r->fixedDigits = r->numDigits;
        case 2: {
            s32 val;
            if (dt > lbl_80cf49c0[1]) {
                r->timer += dt;
                for (i = 0; i < 7; i++) {
                    if (i < r->fixedDigits) {
                        r->curDigits[i] = r->targetDigits[i];
                    } else {
                        r->frameCnt[i]++;
                        if ((r->frameCnt[i] & 1) == 0) {
                            r->curDigits[i] = (r->curDigits[i] + 1) % 10;
                        }
                        if (r->timer >= r->stopTimes[i]) {
                            r->curDigits[i] = r->targetDigits[i];
                            if (r->fixedDigits <= i) {
                                r->fixedDigits++;
                            }
                        }
                    }
                }
            }
            val = 0;
            for (i = 0; i < 7; i++) {
                val += r->curDigits[i] * pow(lbl_80cf4ac0[1], (f64)i);
            }
            func_802531c0(r->eff, val);
            if (r->fixedDigits >= r->numDigits) {
                r->state = 3;
            }
            break;
        }
        case 3:
            r->state = 4;
            r->timer = lbl_80cf49c0[1];
            func_802531c0(r->eff, r->score);
            func_80253394(r->eff);
        case 4:
            r->timer += dt;
            if (r->timer > lbl_80cf49c0[28]) {
                r->state = 5;
            }
            break;
        case 5:
            break;
    }
}

void func_80ca60dc(RollScore60470 * r) {
    if (r->eff != NULL) {
        effSoftDelete(r->eff);
        r->eff = NULL;
    }
    func_80ca5d80(r, 0);
    r->state = 0;
}

void func_80ca6134(RollResult60470 * r) {
    memset(r, 0, sizeof(RollResult60470));
    r->state = 0;
    r->sfxId = -1;
}

void func_80ca6178(RollResult60470 * r, s32 score, s32 tokens) {
    s32 i;
    s32 div;
    r->score = score;
    r->tokens = tokens;
    r->fixedDigits = 0;
    div = 1;
    r->numDigits = 1;
    for (i = 0; i < 7; i++) {
        div *= 10;
        r->targetDigits[i] = (score % div) / (div / 10);
        r->curDigits[i] = 0;
        r->stopTimes[i] = lbl_80cf49c0[47] * (f32)i;
        r->frameCnt[i] = 0;
        if (i + 1 > r->numDigits && r->targetDigits[i] > 0) {
            r->numDigits = i + 1;
        }
    }
    if (r->numDigits < 7) {
        r->numDigits++;
    }
    div = 1;
    for (i = 0; i < 3; i++) {
        div *= 10;
        r->tokTarget[i] = (tokens % div) / (div / 10);
        r->tokCur[i] = 0;
        r->tokStop[i] = lbl_80cf49c0[47] * (f32)i;
        r->tokFrame[i] = 0;
    }
    r->state = 1;
}
