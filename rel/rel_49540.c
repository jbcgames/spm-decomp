#include <common.h>

extern "C" {

typedef struct Rel49540Sub {
    u8 pad_00[0x18];
    s32 mode;
    u8 pad_1c[0x20];
    s32 state;
    f32 angle;
    f32 f44;
    f32 f48;
    f32 f4c;
    f32 f50;
    f32 f54;
} Rel49540Sub;

extern u8 * lbl_80f65bac;
extern const f32 lbl_80cf17b8[];

f32 reviseAngle(f32 angle);

void func_80c8ee3c(Rel49540Sub * sub);

void func_80c8ee3c(Rel49540Sub * sub) {
    switch (sub->mode) {
        default:
            sub->angle = lbl_80cf17b8[0];
            break;

        case 1:
        case 3:
            if (sub->mode == 1) {
            switch (sub->state) {
                case 0:
                    sub->f44 = lbl_80cf17b8[0x30 / 4];
                    if (lbl_80cf17b8[0] == sub->angle) {
                        sub->state = 0;
                        break;
                    }
                    sub->state = 1;
                    sub->f48 = lbl_80cf17b8[0];
                    sub->f4c = lbl_80cf17b8[0];
                    sub->f50 = lbl_80cf17b8[0];
                    sub->f54 = lbl_80cf17b8[0xec / 4];
                case 1:
                    sub->f4c += *(f32 *)(lbl_80f65bac + 0x20);
                    if (sub->f4c < lbl_80cf17b8[0xf0 / 4]) {
                        sub->f48 = sub->f4c / lbl_80cf17b8[0xf0 / 4];
                    } else {
                        sub->state = 2;
                        sub->f4c = lbl_80cf17b8[0x30 / 4];
                        sub->f48 = lbl_80cf17b8[0x30 / 4];
                    }
                    break;
                case 2:
                    sub->f50 += *(f32 *)(lbl_80f65bac + 0x20);
                    if (sub->f50 >= sub->f54) {
                        sub->f50 = sub->f54;
                    }
                    sub->angle = reviseAngle(
                        lbl_80cf17b8[0xf4 / 4] + (lbl_80cf17b8[0xf8 / 4] * sub->f50) / sub->f54
                    );
                    if (sub->f50 >= sub->f54) {
                        sub->state = 3;
                        sub->angle = lbl_80cf17b8[0];
                    }
                    break;
                case 3:
                    sub->f50 += *(f32 *)(lbl_80f65bac + 0x20);
                    if (sub->f50 >= lbl_80cf17b8[0x50 / 4] + sub->f54) {
                        sub->state = 0;
                    } else {
                        sub->f44 = (sub->f54 - sub->f50) / lbl_80cf17b8[0x50 / 4];
                    }
                    break;
            }
            } else {
            switch (sub->state) {
                case 0:
                    if (lbl_80cf17b8[0xa8 / 4] == sub->angle) {
                        sub->state = 0;
                        break;
                    }
                    sub->state = 1;
                    sub->f48 = lbl_80cf17b8[0];
                    sub->f4c = lbl_80cf17b8[0];
                    sub->f50 = lbl_80cf17b8[0];
                    sub->f54 = lbl_80cf17b8[0xec / 4];
                case 1:
                    sub->f4c += *(f32 *)(lbl_80f65bac + 0x20);
                    if (sub->f4c < lbl_80cf17b8[0xf0 / 4]) {
                        sub->f48 = sub->f4c / lbl_80cf17b8[0xf0 / 4];
                    } else {
                        sub->state = 2;
                        sub->f4c = lbl_80cf17b8[0x30 / 4];
                        sub->f48 = lbl_80cf17b8[0x30 / 4];
                    }
                    break;
                case 2:
                    sub->f50 += *(f32 *)(lbl_80f65bac + 0x20);
                    if (sub->f50 >= sub->f54) {
                        sub->f50 = sub->f54;
                    }
                    sub->angle = reviseAngle(
                        -((lbl_80cf17b8[0xf8 / 4] * sub->f50) / sub->f54)
                    );
                    if (sub->f50 >= sub->f54) {
                        sub->state = 3;
                        sub->angle = lbl_80cf17b8[0xa8 / 4];
                    }
                    break;
                case 3:
                    sub->f50 += *(f32 *)(lbl_80f65bac + 0x20);
                    if (sub->f50 >= lbl_80cf17b8[0x50 / 4] + sub->f54) {
                        sub->state = 0;
                    } else {
                        sub->f44 = (sub->f54 - sub->f50) / lbl_80cf17b8[0x50 / 4];
                    }
                    break;
            }
            }
            break;
    }
}

}
