#include <common.h>
#include <wii/gx.h>

extern "C" {

typedef struct Rel617b0Work {
    s32 f00;
    s32 paused;
    s32 state;
    f32 dt;
    f32 timer;
    s32 sel;
    s32 canPause;
    f32 alpha;
    f32 posX1;
    f32 posX2;
    GXColor col1;
    GXColor col2;
    void (*onPause)(void);
    void (*onResume)(void);
    void (*onQuit)(void);
} Rel617b0Work;

extern GXColor lbl_80cf4830;
extern GXColor lbl_80cf4834;
extern GXColor lbl_80cf4838;
extern GXColor lbl_80cf483c;
extern GXColor lbl_80cf4840;
extern GXColor lbl_80cf4844;
extern GXColor lbl_80cf4848;
extern GXColor lbl_80cf484c;
extern GXColor lbl_80cf4850;
extern GXColor lbl_80cf4854;
extern GXColor lbl_80cf4858;
extern GXColor lbl_80cf485c;
extern GXColor lbl_80cf4860;
extern GXColor lbl_80cf4864;
extern GXColor lbl_80cf4868;
extern GXColor lbl_80cf486c;
extern GXColor lbl_80cf4870;
extern GXColor lbl_80cf4874;
extern GXColor lbl_80cf4878;
extern GXColor lbl_80cf487c;
extern GXColor lbl_80cf4880;
extern GXColor lbl_80cf4884;
extern GXColor lbl_80cf4888;
extern GXColor lbl_80cf488c;
extern GXColor lbl_80cf4890;
extern GXColor lbl_80cf4894;
extern GXColor lbl_80cf4898;
extern GXColor lbl_80cf489c;
extern GXColor lbl_80cf48a0;

extern char lbl_80cf48d4[];
extern const f32 lbl_80cf49c0[];

#define F(off) (lbl_80cf49c0[(off) >> 2])

u32 wpadGetButtonsPressed(s32 chan);
void mapPauseAnimationAll(void);
void mapReStartAnimationAll(void);
void func_8023b680(s32 a, s32 b);
void func_8023b77c(s32 a);
void spsndSetFlag(u32 flag);
void spsndClearFlag(u32 flag);
void spsndSFXOn(const char * name);
void spsndBGMOff_f_d_alt(s32 a, s32 b);
f32 intplGetValue(s32 mode, f32 start, f32 end, s32 cur, s32 max);
void dispEntry(s32 camId, s32 renderMode, f32 order, void * cb, void * param);
void fadeEntry(s32 transitionType, s32 lengthMsec, GXColor colour);
f64 cos(f64 x);
void func_80ca8084(s32 camId, void * param);

s32 func_80ca70ac(Rel617b0Work * wp, f32 * dtOut);

s32 func_80ca70ac(Rel617b0Work * wp, f32 * dtOut) {
    wp->dt = *dtOut;
    switch (wp->state) {
        case 0:
            if (!(wpadGetButtonsPressed(0) & 0x10) || wp->canPause == 0) {
                break;
            }
            wp->paused = 1;
            wp->state = 1;
            wp->sel = 1;
            wp->alpha = F(0x04);
            mapPauseAnimationAll();
            wp->timer = F(0x04);
            wp->posX1 = F(0xcc);
            wp->posX2 = F(0xcc);
            wp->col1 = (GXColor) { 0xFF, 0xFF, 0xFF, 0xFF };
            wp->col2 = (GXColor) { 0x80, 0x80, 0x80, 0xFF };
            if (wp->onPause != NULL) {
                wp->onPause();
            }
            func_8023b680(50, 250);
            spsndSetFlag(0x80);
            spsndSFXOn(lbl_80cf48d4 + 0x6c);
            // fallthrough
        case 1:
            wp->timer += wp->dt;
            if (wp->timer >= F(0x1c)) {
                wp->state++;
                wp->alpha = F(0x24);
            } else {
                wp->alpha = F(0xd0) * intplGetValue(11, F(0x04), F(0x30), (s32)(F(0x30) * wp->timer), 250);
                wp->posX1 = intplGetValue(5, F(0xcc), F(0x04), (s32)(F(0x30) * wp->timer), 250);
            }
            dispEntry(0xb, 5, F(0x04), (void *)func_80ca8084, wp);
            break;

        case 2:
            dispEntry(0xb, 5, F(0x04), (void *)func_80ca8084, wp);
            if ((wpadGetButtonsPressed(0) & 0xa) && wp->sel == 2) {
                wp->sel = 1;
                wp->col1 = (GXColor) { 0xFF, 0xFF, 0xFF, 0xFF };
                wp->col2 = (GXColor) { 0x80, 0x80, 0x80, 0xFF };
            }
            if ((wpadGetButtonsPressed(0) & 0x5) && wp->sel == 1) {
                wp->sel = 2;
                wp->col1 = (GXColor) { 0x80, 0x80, 0x80, 0xFF };
                wp->col2 = (GXColor) { 0xFF, 0xFF, 0xFF, 0xFF };
            }
            if ((wpadGetButtonsPressed(0) & 0x10) ||
                ((wpadGetButtonsPressed(0) & 0x900) && wp->sel == 1)) {
                wp->state++;
                wp->sel = 1;
                wp->timer = F(0x04);
                spsndSFXOn(lbl_80cf48d4 + 0x88);
            } else if ((wpadGetButtonsPressed(0) & 0x900) && wp->sel == 2) {
                wp->state++;
                wp->sel = 2;
                wp->timer = F(0x04);
                spsndSFXOn(lbl_80cf48d4 + 0x88);
            }
            break;

        case 3: {
            f32 blink;
            dispEntry(0xb, 5, F(0x04), (void *)func_80ca8084, wp);
            wp->timer += wp->dt;
            blink = (f32)cos(F(0x08) * (F(0xd4) * wp->timer / F(0x14)));
            intplGetValue(5, F(0x30), F(0x04), (s32)(F(0x30) * wp->timer), 500);
            if (wp->timer >= F(0x14)) {
                wp->state++;
                wp->timer = F(0x04);
                if (wp->sel == 1) {
                    wp->col1 = (GXColor) { 0xFF, 0xFF, 0xFF, 0xFF };
                    wp->col2 = (GXColor) { 0x80, 0x80, 0x80, 0xFF };
                } else {
                    wp->col1 = (GXColor) { 0x80, 0x80, 0x80, 0xFF };
                    wp->col2 = (GXColor) { 0xFF, 0xFF, 0xFF, 0xFF };
                }
            } else {
                if (wp->sel == 1) {
                    wp->col1 = (GXColor) {
                        (u8)(F(0x6c) * blink),
                        (u8)(F(0x6c) * blink),
                        (u8)(F(0x6c) * blink),
                        0xFF
                    };
                    wp->col2 = (GXColor) { 0x80, 0x80, 0x80, 0xFF };
                } else {
                    wp->col1 = (GXColor) { 0x80, 0x80, 0x80, 0xFF };
                    wp->col2 = (GXColor) {
                        (u8)(F(0x6c) * blink),
                        (u8)(F(0x6c) * blink),
                        (u8)(F(0x6c) * blink),
                        0xFF
                    };
                }
            }
            break;
        }

        case 4:
            wp->timer += wp->dt;
            if (wp->timer >= F(0x1c)) {
                if (wp->sel == 2) {
                    wp->sel = 1;
                    wp->state = 10;
                    wp->timer = F(0x04);
                    wp->posX2 = F(0xcc);
                    wp->col1 = (GXColor) { 0xFF, 0xFF, 0xFF, 0xFF };
                    wp->col2 = (GXColor) { 0x80, 0x80, 0x80, 0xFF };
                    wp->posX1 = F(0xd8);
                    dispEntry(0xb, 5, F(0x04), (void *)func_80ca8084, wp);
                } else {
                    wp->paused = 0;
                    wp->state = 0;
                    wp->sel = 0;
                    wp->alpha = F(0x04);
                    mapReStartAnimationAll();
                    if (wp->onResume != NULL) {
                        wp->onResume();
                    }
                    func_8023b77c(250);
                    spsndClearFlag(0x80);
                }
            } else {
                if (wp->sel == 1) {
                    wp->alpha = F(0xd0) * intplGetValue(11, F(0x30), F(0x04), (s32)(F(0x30) * wp->timer), 250);
                }
                wp->posX1 = intplGetValue(2, F(0x04), F(0xd8), (s32)(F(0x30) * wp->timer), 250);
                dispEntry(0xb, 5, F(0x04), (void *)func_80ca8084, wp);
            }
            break;

        case 10:
            wp->timer += wp->dt;
            if (wp->timer >= F(0x1c)) {
                wp->state++;
                wp->posX2 = F(0x04);
            } else {
                wp->posX2 = intplGetValue(5, F(0xcc), F(0x04), (s32)(F(0x30) * wp->timer), 250);
            }
            dispEntry(0xb, 5, F(0x04), (void *)func_80ca8084, wp);
            break;

        case 11:
            dispEntry(0xb, 5, F(0x04), (void *)func_80ca8084, wp);
            if ((wpadGetButtonsPressed(0) & 0xa) && wp->sel == 2) {
                wp->sel = 1;
                wp->col1 = (GXColor) { 0xFF, 0xFF, 0xFF, 0xFF };
                wp->col2 = (GXColor) { 0x80, 0x80, 0x80, 0xFF };
            }
            if ((wpadGetButtonsPressed(0) & 0x5) && wp->sel == 1) {
                wp->sel = 2;
                wp->col1 = (GXColor) { 0x80, 0x80, 0x80, 0xFF };
                wp->col2 = (GXColor) { 0xFF, 0xFF, 0xFF, 0xFF };
            }
            if ((wpadGetButtonsPressed(0) & 0x10) ||
                ((wpadGetButtonsPressed(0) & 0x900) && wp->sel == 1)) {
                wp->state++;
                wp->sel = 1;
                wp->timer = F(0x04);
                spsndSFXOn(lbl_80cf48d4 + 0x88);
            } else if ((wpadGetButtonsPressed(0) & 0x900) && wp->sel == 2) {
                wp->state++;
                wp->sel = 2;
                wp->timer = F(0x04);
                spsndSFXOn(lbl_80cf48d4 + 0x88);
            }
            break;

        case 12: {
            f32 blink;
            dispEntry(0xb, 5, F(0x04), (void *)func_80ca8084, wp);
            wp->timer += wp->dt;
            blink = (f32)cos(F(0x08) * (F(0xd4) * wp->timer / F(0x14)));
            intplGetValue(5, F(0x30), F(0x04), (s32)(F(0x30) * wp->timer), 500);
            if (wp->timer >= F(0x14)) {
                wp->state++;
                wp->timer = F(0x04);
                if (wp->sel == 1) {
                    wp->col1 = (GXColor) { 0xFF, 0xFF, 0xFF, 0xFF };
                    wp->col2 = (GXColor) { 0x80, 0x80, 0x80, 0xFF };
                } else {
                    wp->col2 = (GXColor) { 0xFF, 0xFF, 0xFF, 0xFF };
                    wp->col1 = (GXColor) { 0x80, 0x80, 0x80, 0xFF };
                    fadeEntry(2, 200, (GXColor) { 0x00, 0x00, 0x00, 0xFF });
                    spsndBGMOff_f_d_alt(1, 1000);
                }
            } else {
                if (wp->sel == 1) {
                    wp->col1 = (GXColor) {
                        (u8)(F(0x6c) * blink),
                        (u8)(F(0x6c) * blink),
                        (u8)(F(0x6c) * blink),
                        0xFF
                    };
                    wp->col2 = (GXColor) { 0x80, 0x80, 0x80, 0xFF };
                } else {
                    wp->col1 = (GXColor) { 0x80, 0x80, 0x80, 0xFF };
                    wp->col2 = (GXColor) {
                        (u8)(F(0x6c) * blink),
                        (u8)(F(0x6c) * blink),
                        (u8)(F(0x6c) * blink),
                        0xFF
                    };
                }
            }
            break;
        }

        case 13:
            wp->timer += wp->dt;
            if (wp->timer >= F(0x1c)) {
                if (wp->sel == 2) {
                    wp->state = 20;
                } else {
                    wp->paused = 0;
                    wp->state = 0;
                    wp->sel = 0;
                    wp->alpha = F(0x04);
                    mapReStartAnimationAll();
                    if (wp->onResume != NULL) {
                        wp->onResume();
                    }
                    func_8023b77c(250);
                    spsndClearFlag(0x80);
                }
            } else {
                if (wp->sel == 1) {
                    wp->alpha = F(0xd0) * intplGetValue(11, F(0x30), F(0x04), (s32)(F(0x30) * wp->timer), 250);
                }
                wp->posX2 = intplGetValue(2, F(0x04), F(0xd8), (s32)(F(0x30) * wp->timer), 250);
                dispEntry(0xb, 5, F(0x04), (void *)func_80ca8084, wp);
            }
            break;

        case 20:
            if (wp->onQuit != NULL) {
                wp->onQuit();
            }
            func_8023b77c(250);
            spsndClearFlag(0x80);
            wp->state++;
            // fallthrough
        case 21:
            dispEntry(0xb, 5, F(0x04), (void *)func_80ca8084, wp);
            return 1;
    }

    if (wp->paused != 0) {
        *dtOut = F(0x04);
    }
    return 0;
}

}
