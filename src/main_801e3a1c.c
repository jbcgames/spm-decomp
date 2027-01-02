#include <common.h>

extern "C" {

typedef struct Vec3_3A1C {
    f32 x;
    f32 y;
    f32 z;
} Vec3_3A1C;

typedef struct Mario801E3A1C {
    u8 pad_00[0x4];
    u32 unk_04;    // 0x04
    u8 pad_08[0x8];
    u32 unk_10;    // 0x10
} Mario801E3A1C;

typedef struct Item801E3A1C {
    u32 flags00;   // 0x00
} Item801E3A1C;

typedef struct Npc801E3A1C {
    u8 pad_00[0x2a0];
    Vec3_3A1C pos; // 0x2a0
    u8 pad_2ac[0x40];
    s32 is3D;      // 0x2ec
    u8 pad_2f0[0x17c];
    u32 flags46c;  // 0x46c
    u8 pad_470[0x2c];
    s32 unk_49c;   // 0x49c
    u8 pad_4a0[0xd4];
    s32 unk_574;   // 0x574
} Npc801E3A1C;

extern Mario801E3A1C * marioGetPtr(void);
extern s32 itemCheckForId(s32 id);
extern s32 pouchCheckHaveItem(s32 id);
extern void PSVECNormalize(const Vec3_3A1C * src, Vec3_3A1C * unit);
extern void PSVECScale(const Vec3_3A1C * src, Vec3_3A1C * dst, f32 scale);
extern Item801E3A1C * itemEntry(const char * name, s32 id, s32 mode, f32 x, f32 y, f32 z, s32 a, s32 b);
extern void effSmallStar(s32 a, s32 b, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz);
extern void effSpmConfetti(s32 a, s32 b, f32 x, f32 y, f32 z);
extern s32 marioGetGravity(void);

void func_801e3a1c(Npc801E3A1C * npc, s32 itemId, s32 coinCount);

void func_801e3a1c(Npc801E3A1C * npc, s32 itemId, s32 coinCount) {
    Mario801E3A1C * m = marioGetPtr();
    s32 i;
    s32 mode;
    Item801E3A1C * item;
    if (itemId != 0) {
        npc->unk_574 = 0;
        if (m->unk_04 & 0x400000) {
            if (npc->is3D == 0) {
                mode = 0xf;
            } else {
                mode = 0x10;
            }
        } else {
            mode = (npc->is3D == 0) ? 0xa : 0xb;
        }

        if (itemId == 0x30 || itemId == 0x2c) {
            mode = 1;
            if (itemCheckForId(itemId) != 0) {
                return;
            }
            if (pouchCheckHaveItem(itemId) != 0) {
                return;
            }
        }

        if (itemId == 0x30 || itemId == 0x2c) {
            Vec3_3A1C pos;
            if (npc->flags46c & 0x80) {
                Vec3_3A1C dir = npc->pos;
                dir.y = 0.0f;
                PSVECNormalize(&dir, &dir);
                PSVECScale(&dir, &dir, 30.0f);
                pos.x = npc->pos.x - dir.x;
                pos.y = npc->pos.y;
                pos.z = npc->pos.z - dir.z;
                switch (npc->unk_49c) {
                    case 0x9f:
                    case 0xa0:
                    case 0xa1:
                    case 0xa2:
                        if (pos.y < 0.0f) {
                            pos.y = 1.0f;
                        }
                        break;
                }
                item = itemEntry(NULL, itemId, mode, pos.x, pos.y, pos.z, 0, 0);
            } else {
                pos.x = npc->pos.x;
                pos.y = npc->pos.y;
                pos.z = npc->pos.z;
                switch (npc->unk_49c) {
                    case 0x9f:
                    case 0xa0:
                    case 0xa1:
                    case 0xa2:
                        if (pos.y < 0.0f) {
                            pos.y = 1.0f;
                        }
                        break;
                }
                item = itemEntry(NULL, itemId, mode, pos.x, pos.y, pos.z, 0, 0);
            }
            effSmallStar(4, 8, npc->pos.x, npc->pos.y, npc->pos.z, 0.0f, -1.0f, 0.0f);
            effSpmConfetti(1, 0, npc->pos.x, npc->pos.y, npc->pos.z);
        } else {
            Vec3_3A1C pos;
            pos.x = npc->pos.x;
            pos.y = npc->pos.y;
            pos.z = npc->pos.z;
            item = itemEntry(NULL, itemId, mode, pos.x, pos.y, pos.z, 0, 0);
        }

        switch (marioGetGravity()) {
            case 0:
                item->flags00 |= 0x10000000;
                break;
            case 1:
                item->flags00 |= 0x20000000;
                break;
            case 2:
                item->flags00 |= 0x40000000;
                break;
            case 3:
                item->flags00 |= 0x80000000;
                break;
        }
    } else if (coinCount > 0) {
        itemId = ((m->unk_10 & 0xc00) != 0) ? 2 : 1;
        if (m->unk_04 & 0x400000) {
            if (npc->is3D == 0) {
                mode = 0x11;
            } else {
                mode = 0x12;
            }
        } else {
            mode = (npc->is3D == 0) ? 0xd : 0xe;
        }

        for (i = 0; i < coinCount; i++) {
            item = itemEntry(NULL, itemId, mode, npc->pos.x, npc->pos.y, npc->pos.z, 0, 0);
            switch (marioGetGravity()) {
                case 0:
                    item->flags00 |= 0x10000000;
                    break;
                case 1:
                    item->flags00 |= 0x20000000;
                    break;
                case 2:
                    item->flags00 |= 0x40000000;
                    break;
                case 3:
                    item->flags00 |= 0x80000000;
                    break;
            }
        }
    }
}

}
