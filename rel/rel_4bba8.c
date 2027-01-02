#define PSMTXConcat _unused_PSMTXConcat
#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#undef PSMTXConcat

extern "C" {

void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void iconDispGxCol(Mtx34 mtx, u32 flags, s32 iconId, GXColor col);
void *wpadGetWork(void);
void mapObjRotate(const char *name, f32 x, f32 y, f32 z);

extern u8 *lbl_80f65bbc;
extern const f32 lbl_80cf2248[];
extern const char lbl_80cf1e34[];
extern GXColor lbl_80cf1c60;
extern Vec3 lbl_80cf1c64;
extern GXColor lbl_80cf1c70;
extern GXColor lbl_80cf1c74;

void func_80c914a4(s32 camId, void *param);
void func_80c9182c(void);

void func_80c914a4(s32 camId, void *param) {
    Mtx34 mTrans;
    Mtx34 mScale;
    (void)camId;
    (void)param;

    if (lbl_80f65bbc != NULL) {
        GXColor col = lbl_80cf1c60;
        u32 baseFlags = 0x10;
        if (*(s32 *)(lbl_80f65bbc + 0x722c) != 0) {
            baseFlags |= 0x800;
        }

        Vec3 pos;
        {
            Vec3 tmp = lbl_80cf1c64;
            pos.x = tmp.x;
            pos.y = tmp.y;
            pos.z = tmp.z;
        }
        s32 i;

        for (i = 0; i < *(s32 *)(lbl_80f65bbc + 0x7188); i++) {
            PSMTXTrans(mTrans, pos.x + (f32)((i % 5) * 30), pos.y + (f32)((i / 5) * 30), pos.z);
            PSMTXScale(mScale, lbl_80cf2248[0], lbl_80cf2248[0], lbl_80cf2248[0]);
            PSMTXConcat(mTrans, mScale, mTrans);
            iconDispGxCol(mTrans, 0x10, 0x196, lbl_80cf1c70);
            iconDispGxCol(mTrans, 0x10, 0x197, lbl_80cf1c74);
        }

        for (i = 0; i < *(s32 *)(lbl_80f65bbc + 0x7184); i++) {
            u8 *p = lbl_80f65bbc + i * 4;
            u32 flags = baseFlags;
            s32 iconId;

            if (*(f32 *)(p + 0x71dc) > lbl_80cf2248[0x0c / 4]) {
                flags |= 0x800;
            }

            switch (*(s32 *)(p + 0x718c)) {
                case 4:
                    iconId = 0xd6;
                    break;
                case 5:
                    iconId = 0x13f;
                    break;
                case 6:
                default:
                    iconId = 0xf9;
                    break;
            }

            PSMTXTrans(
                mTrans,
                (pos.x + (f32)((i % 5) * 30)) - lbl_80cf2248[0x08 / 4],
                ((lbl_80cf2248[0x70 / 4] + pos.y) + (f32)((i / 5) * 30)) - lbl_80cf2248[0x08 / 4],
                pos.z
            );
            PSMTXScale(mScale, lbl_80cf2248[0x38 / 4], lbl_80cf2248[0x38 / 4], lbl_80cf2248[0x38 / 4]);
            PSMTXConcat(mTrans, mScale, mTrans);
            iconDispGxCol(mTrans, flags, iconId, col);
        }
    }
}

void func_80c9182c(void) {
    u8 *wp = (u8 *)wpadGetWork();
    u8 *w = lbl_80f65bbc;
    f32 step;
    f32 tilt;

    if (*(u32 *)(w + 0x0) <= 0x04000000u) {
        step = lbl_80cf2248[0x74 / 4] * *(f32 *)(w + 0x30);
    } else {
        step = lbl_80cf2248[0x78 / 4] * (lbl_80cf2248[0x40 / 4] * *(f32 *)(w + 0x30));
    }

    tilt = -*(f32 *)(wp + 0xc4);
    if (tilt > lbl_80cf2248[0x24 / 4]) {
        tilt = lbl_80cf2248[0x24 / 4];
    }
    if (tilt < lbl_80cf2248[0x28 / 4]) {
        tilt = lbl_80cf2248[0x28 / 4];
    }

    tilt *= lbl_80cf2248[0x2c / 4];
    *(f32 *)(w + 0x38) = lbl_80cf2248[0x04 / 4] * tilt;

    if (__fabsf(*(f32 *)(lbl_80f65bbc + 0x38) - *(f32 *)(lbl_80f65bbc + 0x34)) < step) {
        *(f32 *)(lbl_80f65bbc + 0x34) = *(f32 *)(lbl_80f65bbc + 0x38);
    } else if (*(f32 *)(lbl_80f65bbc + 0x38) - *(f32 *)(lbl_80f65bbc + 0x34) >= lbl_80cf2248[0x0c / 4]) {
        *(f32 *)(lbl_80f65bbc + 0x34) += step;
    } else {
        *(f32 *)(lbl_80f65bbc + 0x34) -= step;
    }

    mapObjRotate(lbl_80cf1e34 + 0x59, lbl_80cf2248[0x0c / 4], lbl_80cf2248[0x0c / 4], *(f32 *)(lbl_80f65bbc + 0x34));
}

}
