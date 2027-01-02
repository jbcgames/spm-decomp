#include <common.h>

extern "C" {

typedef struct Vec3_751C {
    f32 x;
    f32 y;
    f32 z;
} Vec3_751C;

typedef struct Npc8009751C {
    u8 pad_00[0x49c];
    s32 unk_49c; // 0x49c
    u8 pad_4a0[0x178];
    f32 unk_618; // 0x618
} Npc8009751C;

typedef struct EffData8009751C {
    s32 type;          // 0x00
    Vec3_751C pos;     // 0x04
    f32 scaleX;        // 0x10
    f32 scaleY;        // 0x14
    f32 rotY;          // 0x18
    f32 unk_1c;        // 0x1c
    u8 pad_20[0x8];
    s32 timer;         // 0x28
    s32 maxTime;       // 0x2c
    u8 pad_30[0x4];
    s32 unk_34;        // 0x34
    u8 pad_38[0x4];
    Npc8009751C * npc; // 0x3c
    u8 pad_40[0x10];
    u8 unk_50;         // 0x50
    u8 unk_51;         // 0x51
} EffData8009751C;

typedef struct Eff8009751C {
    u16 flags;             // 0x00
    u8 pad_02[0xa];
    EffData8009751C * data; // 0x0c
} Eff8009751C;

extern void effDelete(Eff8009751C * eff);
extern s32 func_80061eb8(s32 * a, s32 b, f32 * x, f32 * y, f32 * z, f32 * unk1c, f32 * sx, f32 * sy, f32 f1, f32 f2, s32 zero, f32 * outAng, f32 * rotY);
extern f32 func_801c38b4(Npc8009751C * npc);
extern s32 camCheck3d(s32 camId);
extern void func_8009779c(s32 camId, void * param);
extern void func_800978e4(s32 camId, void * param);
extern f32 dispCalcZ(Vec3_751C * pos);
extern void dispEntry(s32 camId, s32 mode, void (*cb)(s32, void *), void * param, f32 z);

void func_8009751c(Eff8009751C * eff);

void func_8009751c(Eff8009751C * eff) {
    EffData8009751C * data = eff->data;
    if (eff->flags & 4) {
        eff->flags &= ~4;
        effDelete(eff);
        return;
    }

    if (data->timer > data->maxTime) {
        effDelete(eff);
        return;
    }

    data->timer++;
    data->unk_51 = 0;
    if (data->unk_50 != 0) {
        data->unk_51 = (u8)((data->unk_51 ^ 1) != 0);
    }

    f32 ang;
    if (func_80061eb8(&data->unk_34, 1, &data->pos.x, &data->pos.y, &data->pos.z, &data->unk_1c, &data->scaleX, &data->scaleY, 0.5f, 1.0f, 0, &ang, &data->rotY) != 0) {
        if (data->unk_34 == 2 && data->npc != NULL) {
            switch (data->npc->unk_49c) {
                case 0x52:
                    data->scaleY = 0.75f;
                    data->scaleX = 0.75f;
                    break;
                case 0xb6:
                case 0xb8:
                case 0xba:
                    data->scaleY = 0.9f;
                    data->scaleX = 0.9f;
                    break;
                case 0xc8:
                case 0xc9:
                case 0xca:
                    if (data->npc->unk_618 == 180.0f) {
                        data->pos.y += func_801c38b4(data->npc);
                    }
                    break;
            }
        }

        if (data->scaleX > data->scaleY) {
            data->scaleX = data->scaleY;
        } else {
            data->scaleY = data->scaleX;
        }

        if (ang > 90.0f || ang < -90.0f) {
            data->unk_51 = (u8)((data->unk_51 ^ 1) != 0);
        }

        if ((data->rotY == -90.0f || data->rotY == 180.0f) && camCheck3d(5) == 0) {
            data->unk_51 = (u8)((data->unk_51 ^ 1) != 0);
        }
    }

    Vec3_751C zpos;
    Vec3_751C pos;
    pos.x = data->pos.x;
    pos.y = data->pos.y;
    pos.z = data->pos.z;
    zpos.x = pos.x;
    zpos.y = pos.y;
    zpos.z = pos.z;
    void (*cb)(s32, void *) = func_800978e4;
    if (data->type == 0) {
        cb = func_8009779c;
    }
    dispEntry(5, 0xd, cb, eff, dispCalcZ(&zpos));
}

}
