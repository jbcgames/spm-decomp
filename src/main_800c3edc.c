#include <common.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <wii/mtx.h>

extern "C" {

extern const s8 *lbl_80409e28[];
extern const s8 *lbl_80409e84[];

void func_800c39bc(void *wp, s32 idx);
void func_800c4160(s32 camId, void *param);

typedef struct {
    s32 type;
    f32 x;
    f32 y;
    f32 z;
    u8 pad_10[0x14];
    f32 unk_24;
    u8 pad_28[8];
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    u8 pad_3c[4];
    s32 unk_40;
    s32 unk_44;
    u8 pad_48[4];
    s32 unk_4c;
    u8 pad_50[4];
    s32 unk_54;
} Eff800c3edcWork;

void func_800c3edc(EffEntry *entry);

void func_800c3edc(EffEntry *entry) {
    Vec3 pos;
    Eff800c3edcWork *wp = (Eff800c3edcWork *)entry->userWork;
    s32 type;
    s32 frame;

    pos.x = wp->x;
    pos.y = wp->y;
    pos.z = wp->z;

    type = wp->type;
    if (wp->unk_40 == 0) {
        frame = lbl_80409e28[type][wp->unk_34 / 2];
    } else {
        frame = lbl_80409e84[type][wp->unk_34 / 2];
    }
    wp->unk_34++;
    wp->unk_38 = frame;

    if (frame < 0) {
        if (frame == -1) {
            effDelete(entry);
            return;
        }
        wp->unk_34 = (-10 - frame) * 2;
        if (wp->unk_40 == 0) {
            frame = lbl_80409e28[type][wp->unk_34 / 2];
        } else {
            frame = lbl_80409e84[type][wp->unk_34 / 2];
        }
        wp->unk_34++;
        wp->unk_38 = frame;
    }

    if (type == 6) {
        switch (wp->unk_54) {
            case 0:
                wp->unk_24 += 22.5f;
                if (wp->unk_24 >= 0.0f) {
                    wp->unk_24 = 0.0f;
                    wp->unk_54++;
                }
                break;
            case 120:
                wp->unk_24 -= 9.0f;
                if (wp->unk_24 <= -90.0f) {
                    effDelete(entry);
                    return;
                }
                break;
            default:
                wp->unk_54++;
                break;
        }
    } else if (wp->unk_40 > 0) {
        if (wp->unk_30 < 10000) {
            wp->unk_30--;
        }
        if (wp->unk_30 < 0) {
            effDelete(entry);
            return;
        }
    }

    if (wp->unk_44 != 0) {
        func_800c39bc(wp, 1);
    }

    if (wp->type == 4) {
        ((void (*)(s32, s32, f32, DispCallback *, void *))dispEntry)(
            wp->unk_4c, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&pos), func_800c4160, entry
        );
    } else {
        ((void (*)(s32, s32, f32, DispCallback *, void *))dispEntry)(
            wp->unk_4c, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos), func_800c4160, entry
        );
    }
}

}
