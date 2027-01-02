#include <common.h>
#include <wii/mtx.h>

typedef struct {
    u8 pad_00[0x5C];
    Vec3 pos; // 0x5C
} Mario801FE7A0;

typedef struct {
    u8 pad_00[0x36C0];
    f32 unk_36c0; // 0x36C0
    u8 pad_36c4[0x1C];
    u8 unk_36e0; // 0x36E0
} Work801FE7A0;

typedef struct {
    u8 pad_00[0x2E0];
    Vec3 pos2e0; // 0x2E0
    s32 unk_2ec; // 0x2EC
    u8 pad_2f0[0x220];
    s32 unk_510; // 0x510
    s32 unk_514; // 0x514
    Work801FE7A0 * work; // 0x518
} Npc801FE7A0;

extern "C" {
Mario801FE7A0 * marioGetPtr(void);
s32 func_801fe7a0(Npc801FE7A0 * npc);
}

s32 func_801fe7a0(Npc801FE7A0 * npc) {
    Work801FE7A0 * work = npc->work;
    Mario801FE7A0 * mario = marioGetPtr();
    f32 dy;
    f32 dx;
    f32 rangeX;
    f32 rangeY;
    Vec3 marioPos;
    Vec3 npcPos;

    if (work->unk_36e0 != 0xFF) {
        return 0;
    }

    if (npc->unk_514 == 3) {
        work->unk_36c0 = 200.0f;
        rangeX = 250.0f;
        rangeY = 300.0f;
    } else {
        work->unk_36c0 = 150.0f;
        rangeX = 180.0f;
        rangeY = 220.0f;
    }

    marioPos = mario->pos;
    npcPos = npc->pos2e0;

    switch (npc->unk_510) {
        case 0: {
            dy = marioPos.y - npcPos.y;
            if (0.0f > dy) {
                return 0;
            }
            if (rangeY < dy) {
                return 0;
            }
            if (npc->unk_2ec == 0) {
                dx = marioPos.x - npcPos.x;
                if (rangeX < dx) {
                    return 0;
                }
                if (-rangeX > dx) {
                    return 0;
                }
            } else {
                dx = marioPos.z - npcPos.z;
                if (rangeX < dx) {
                    return 0;
                }
                if (-rangeX > dx) {
                    return 0;
                }
                dx = marioPos.x - npcPos.x;
                if (20.0f < dx) {
                    return 0;
                }
                if (-20.0f > dx) {
                    return 0;
                }
            }
            break;
        }
        case 1: {
            dy = marioPos.y - npcPos.y;
            if (-rangeY > dy) {
                return 0;
            }
            if (0.0f < dy) {
                return 0;
            }
            if (npc->unk_2ec == 0) {
                dx = marioPos.x - npcPos.x;
                if (rangeX < dx) {
                    return 0;
                }
                if (-rangeX > dx) {
                    return 0;
                }
            } else {
                dx = marioPos.z - npcPos.z;
                if (rangeX < dx) {
                    return 0;
                }
                if (-rangeX > dx) {
                    return 0;
                }
                dx = marioPos.x - npcPos.x;
                if (20.0f < dx) {
                    return 0;
                }
                if (-20.0f > dx) {
                    return 0;
                }
            }
            break;
        }
        case 2: {
            dy = marioPos.y - npcPos.y;
            if (rangeY < dy) {
                return 0;
            }
            if (-rangeY > dy) {
                return 0;
            }
            if (npc->unk_2ec == 0) {
                dx = marioPos.x - npcPos.x;
                if (0.0f > dx) {
                    return 0;
                }
                if (rangeX < dx) {
                    return 0;
                }
            } else {
                dx = marioPos.z - npcPos.z;
                if (0.0f > dx) {
                    return 0;
                }
                if (rangeX < dx) {
                    return 0;
                }
                dx = marioPos.x - npcPos.x;
                if (20.0f < dx) {
                    return 0;
                }
                if (-20.0f > dx) {
                    return 0;
                }
            }
            break;
        }
        case 3: {
            dy = marioPos.y - npcPos.y;
            if (rangeY < dy) {
                return 0;
            }
            if (-rangeY > dy) {
                return 0;
            }
            if (npc->unk_2ec == 0) {
                dx = marioPos.x - npcPos.x;
                if (0.0f < dx) {
                    return 0;
                }
                if (-rangeX > dx) {
                    return 0;
                }
            } else {
                dx = marioPos.z - npcPos.z;
                if (0.0f < dx) {
                    return 0;
                }
                if (-rangeX > dx) {
                    return 0;
                }
                dx = marioPos.x - npcPos.x;
                if (20.0f < dx) {
                    return 0;
                }
                if (-20.0f > dx) {
                    return 0;
                }
            }
            break;
        }
    }

    return 1;
}
