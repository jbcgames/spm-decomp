#include <common.h>

extern "C" {

extern u8 * lbl_80f65bbc;
extern const f32 lbl_80cf2248[];
extern const char lbl_80cf1e34[];

void spsndSFXOn_3D(const char * name, void * pos);

void func_80c95f44(void);

static inline s32 checkAnimCross(u8 * w, s32 idx) {
    f32 fc = *(f32 *)(w + 0x340) - (f32)(s32)*(f32 *)(w + 0x340);
    f32 fp = *(f32 *)(w + 0x344) - (f32)(s32)*(f32 *)(w + 0x344);
    if (fc < fp) {
        fp -= lbl_80cf2248[0x08 / 4];
    }
    f32 thresh = lbl_80cf2248[idx];
    s32 res;
    if (fc >= thresh && fp < thresh) {
        res = 1;
    } else {
        res = 0;
    }
    return res;
}

void func_80c95f44(void) {
    u8 * w = lbl_80f65bbc;
    if (*(s32 *)(w + 0x40) < 0) {
        return;
    }
    if (*(f32 *)(w + 0x340) == *(f32 *)(w + 0x344)) {
        return;
    }

    const char * sfxL;
    const char * sfxR;
    switch (*(s32 *)(w + 0x3c)) {
        case 1:
            sfxL = lbl_80cf1e34 + 0x37c;
            sfxR = lbl_80cf1e34 + 0x38f;
            break;
        case 2:
            sfxL = lbl_80cf1e34 + 0x3a2;
            sfxR = lbl_80cf1e34 + 0x3b5;
            break;
        case 3:
            sfxL = lbl_80cf1e34 + 0x3c8;
            sfxR = lbl_80cf1e34 + 0x3db;
            break;
        default:
            sfxL = lbl_80cf1e34 + 0x3ee;
            sfxR = lbl_80cf1e34 + 0x401;
            break;
    }

    switch (*(s32 *)(w + 0x33c)) {
        case 0x1a:
            if (checkAnimCross(w, 0x34 / 4)) {
                spsndSFXOn_3D(sfxL, w + 0x4c);
            }
            if (checkAnimCross(lbl_80f65bbc, 0x38 / 4)) {
                spsndSFXOn_3D(sfxR, w + 0x4c);
            }
            break;
        case 0x1b:
            if (checkAnimCross(w, 0x34 / 4)) {
                spsndSFXOn_3D(sfxL, w + 0x4c);
            }
            if (checkAnimCross(lbl_80f65bbc, 0x38 / 4)) {
                spsndSFXOn_3D(sfxR, w + 0x4c);
            }
            break;
        case 0x1c:
            if (checkAnimCross(w, 0x34 / 4)) {
                spsndSFXOn_3D(sfxL, w + 0x4c);
            }
            if (checkAnimCross(lbl_80f65bbc, 0x38 / 4)) {
                spsndSFXOn_3D(sfxR, w + 0x4c);
            }
            break;
    }
}

}
