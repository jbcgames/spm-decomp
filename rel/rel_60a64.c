#include <common.h>

extern "C" {

typedef struct {
    s32 f00;
    s32 f04;
    s32 state;
    s32 f0c;
    f32 f10;
    s32 targetDigits[7];
    s32 curDigits[7];
    f32 stopTimes[7];
    s32 timers[7];
    u8 pad84[0xc];
    s32 bonusDigits[3];
    u8 pad9c[0x18];
    s32 fB4;
    void * fB8;
    u32 fBC;
    s32 fC0;
    s32 fC4;
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
} Score60A64;

extern const f32 lbl_80cf49c0[];
extern const f64 lbl_80cf4ac0[];
extern char lbl_80cf48d4[];

void * func_80253674(s32 a, f32 x, f32 y, f32 z);
u32 spsndSFXOn(const char * name);
void spsndSFXOff(u32 id);
f64 pow(f64 x, f64 y);
void func_80253838(void * p, s32 val);
void func_80253a0c(void * p, s32 val);
void func_80253a88(void * p);
u32 wpadGetButtonsPressed(s32 chan);

void func_80ca6360(Score60A64 * s, f32 dt);

void func_80ca6360(Score60A64 * s, f32 dt) {
    s32 i;
    switch (s->state) {
        case 0:
            break;
        case 1:
            s->state = 2;
            s->f10 = lbl_80cf49c0[1];
            s->fB8 = func_80253674(0, lbl_80cf49c0[1], lbl_80cf49c0[1], lbl_80cf49c0[1]);
            s->fBC = spsndSFXOn(lbl_80cf48d4 + 0x3c);
            s->fB4 = s->f0c;
        case 2: {
            if (dt > lbl_80cf49c0[1]) {
                s->f10 += dt;
                for (i = 0; i < 7; i++) {
                    if (i < s->fB4) {
                        s->curDigits[i] = s->targetDigits[i];
                    } else {
                        s->timers[i]++;
                        if (!(s->timers[i] & 1)) {
                            s->curDigits[i] = (s->curDigits[i] + 1) % 10;
                        }
                        if (s->f10 >= s->stopTimes[i]) {
                            s->curDigits[i] = s->targetDigits[i];
                            if (s->fB4 <= i) {
                                s->fB4++;
                            }
                        }
                    }
                }
                s->bonusDigits[0] = 0;
                s->bonusDigits[1] = 0;
                s->bonusDigits[2] = 0;
            }
            s32 total = 0;
            for (i = 0; i < 7; i++) {
                total = (s32)((f64)total + (f64)s->curDigits[i] * pow(lbl_80cf4ac0[1], (f64)i));
            }
            s32 bonus = 0;
            for (i = 0; i < 3; i++) {
                bonus = (s32)((f64)bonus + (f64)s->bonusDigits[i] * pow(lbl_80cf4ac0[1], (f64)i));
            }
            func_80253838(s->fB8, total);
            func_80253a0c(s->fB8, bonus);
            if (s->fB4 >= s->f0c) {
                s->state = 3;
            }
            break;
        }
        case 3:
            s->state = 4;
            s->f10 = lbl_80cf49c0[1];
            s->fB4 = 0;
            s->fC0 = s->f00;
            s->fC4 = 0;
            if (s->f04 == 0) {
                s->fD0 = 100;
            } else {
                s->fD0 = s->f00 / s->f04;
            }
            s->fCC = 0;
            s->fD4 = 0;
            s->fC8 = s->fC0 / 40;
            if (s->fC8 < 1000) {
                s->fC8 = 1000;
            }
            if (s->fC8 > 12500) {
                s->fC8 = 12500;
            }
            if (s->fC0 / s->fC8 > 100) {
                s->fC8 = s->fC0 / 100;
            }
        case 4:
            if (dt > lbl_80cf49c0[1]) {
                if (wpadGetButtonsPressed(0) & 0xf00) {
                    s->state = 5;
                }
                s->f10 += dt;
                if (s->f10 >= lbl_80cf49c0[46] || s->fD4 != 0) {
                    s->f10 -= lbl_80cf49c0[46];
                    if (s->fC0 >= s->fC8) {
                        s->fC0 -= s->fC8;
                        s->fC4 += s->fC8;
                    } else {
                        s->fC4 += s->fC0;
                        s->fC0 = 0;
                    }
                    if (s->fD0 > 0) {
                        while (s->fC4 >= s->fD0) {
                            s->fC4 -= s->fD0;
                            s->fCC++;
                        }
                    }
                }
                func_80253838(s->fB8, s->fC0);
                func_80253a0c(s->fB8, s->fCC);
            }
            if (s->fC0 <= 0) {
                s->state = 5;
            }
            break;
        case 5:
            s->state = 6;
            s->f10 = lbl_80cf49c0[1];
            func_80253838(s->fB8, 0);
            func_80253a0c(s->fB8, s->f04);
            func_80253a88(s->fB8);
            if (s->fBC != 0xffffffffu) {
                spsndSFXOff(s->fBC);
                s->fBC = 0xffffffffu;
            }
            spsndSFXOn(lbl_80cf48d4 + 0x52);
        case 6:
            s->f10 += dt;
            if (wpadGetButtonsPressed(0) & 0xb00) {
                s->state = 7;
            }
            break;
        case 7:
            break;
    }
}

}
