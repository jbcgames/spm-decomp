#include <common.h>
#include <spm/evtmgr.h>
#include <spm/system.h>

typedef struct {
    s32 f0;          // 0x00
    s32 f4;          // 0x04
    s32 f8;          // 0x08
    s32 dir;         // 0x0C
    f32 savedAngle;  // 0x10
    f32 f14;         // 0x14
    f32 f18;         // 0x18
    u8 pad_1c[0x40];
    f32 rate;        // 0x5C
    f32 f60;         // 0x60
    f32 f64;         // 0x64
    f32 f68;         // 0x68
    u8 pad_6c[0x10];
    s32 f7c;         // 0x7C
    s32 f80;         // 0x80
} Work80219118;

typedef struct {
    u8 pad_00[0x08];
    u32 flag8;           // 0x08
    u8 pad_0c[0x38];
    s32 poseId;          // 0x44
    u8 pad_48[0x40];
    u32 flag88;          // 0x88
    u8 pad_8c[0x28];
    f32 rotX;            // 0xB4
    f32 rotY;            // 0xB8
    f32 rotZ;            // 0xBC
    u8 pad_c0[0x18];
    f32 unk_d8;          // 0xD8
    f32 unk_dc;          // 0xDC
    f32 unk_e0;          // 0xE0
    u8 pad_e4[0x2C];
    u8 unk_110;          // 0x110
    u8 pad_111[0x18F];
    f32 pos2a0_x;        // 0x2A0
    f32 pos2a0_y;        // 0x2A4
    u8 pad_2a8[0x44];
    s32 unk_2ec;         // 0x2EC
    u8 pad_2f0[0x138];
    s32 unk_428;         // 0x428
    s32 unk_42c;         // 0x42C
    u8 pad_430[0x10];
    f32 unk_440;         // 0x440
    u8 pad_444[0xC4];
    s32 unk_508;         // 0x508
    u8 pad_50c[0x04];
    Work80219118 * work; // 0x510
    s32 unk_514;         // 0x514
    u8 pad_518[0x100];
    f32 unk_618;         // 0x618
} Npc80219118;

extern "C" {
void animPoseSetLocalTimeRate(s32 id, f32 rate);
void func_8021c514(void * npc);
s32 func_80219118(EvtEntry * evt, bool isFirstCall);
}

static inline void set_angle_80219118(Npc80219118 * npc, f32 angle) {
    Work80219118 * w = npc->work;
    if (npc->unk_2ec == 0) {
        npc->unk_110 = 3;
        npc->rotZ = reviseAngle(angle);
    } else {
        npc->unk_110 = 2;
        npc->rotZ = w->savedAngle;
        npc->rotX = reviseAngle(-angle);
    }
}

s32 func_80219118(EvtEntry * evt, bool isFirstCall) {
    (void)isFirstCall;
    Npc80219118 * npc = (Npc80219118 *)evt->ownerNPC;
    Work80219118 * work = npc->work;

    if ((u32)work->dir != 1000U) {
        switch (work->dir) {
            case 0:
                set_angle_80219118(npc, 0.0f);
                break;
            case 1:
                set_angle_80219118(npc, 180.0f);
                break;
            case 2:
                set_angle_80219118(npc, 270.0f);
                break;
            case 3:
                set_angle_80219118(npc, 90.0f);
                break;
            case 4:
            case 1000:
                break;
        }
        return 2;
    }

    work->savedAngle = npc->unk_618;
    npc->unk_618 = 0.0f;
    npc->flag88 |= 0x00100000;

    if (90.0f == work->savedAngle) {
        npc->pos2a0_x -= work->f14 / 2.0f;
        npc->pos2a0_y -= work->f18 / 2.0f;
    } else if (180.0f == work->savedAngle) {
        npc->pos2a0_y -= work->f18;
    } else if (270.0f == work->savedAngle) {
        npc->pos2a0_x += work->f14 / 2.0f;
        npc->pos2a0_y -= work->f18 / 2.0f;
    }

    npc->unk_42c = 0;
    npc->unk_428 = 0;
    npc->unk_440 = 0.0f;
    npc->flag8 &= ~0x8;
    npc->unk_d8 = 0.0f;
    npc->unk_dc = work->f14 / 2.0f;
    npc->unk_e0 = 0.0f;

    work->f0 = 0;
    work->f4 = 0;
    work->f8 = 0;
    work->rate = 0.0f;
    work->f80 = 1;
    work->f7c = 0;

    switch (npc->unk_514) {
        case 0:
            work->rate = 1.5f;
            break;
        case 1:
            work->rate = 0.75f;
            break;
        case 2:
            work->rate = 1.5f;
            break;
        case 3:
            work->rate = 3.0f;
            break;
    }

    work->f60 = work->f64 = 40.0f * work->rate;
    animPoseSetLocalTimeRate(npc->poseId, work->rate);
    func_8021c514(npc);

    if (npc->unk_508 == -1) {
        switch (work->dir) {
            case 1000:
                work->f68 = 270.0f;
                work->f0 = 1;
                work->f4 = 0;
                break;
            case 0:
                set_angle_80219118(npc, 0.0f);
                work->f68 = 270.0f;
                work->f0 = 0;
                work->f4 = 0;
                break;
            case 1:
                set_angle_80219118(npc, 180.0f);
                work->f68 = 90.0f;
                work->f4 = 100;
                break;
            case 2:
                set_angle_80219118(npc, 270.0f);
                work->f68 = 0.0f;
                work->f0 = 0;
                work->f4 = 200;
                break;
            case 3:
                set_angle_80219118(npc, 90.0f);
                work->f68 = 180.0f;
                work->f0 = 0;
                work->f4 = 300;
                break;
        }
    } else {
        switch (work->dir) {
            case 1000:
                work->f68 = 270.0f;
                work->f0 = 1;
                work->f4 = 0;
                break;
            case 0:
                set_angle_80219118(npc, 0.0f);
                work->f68 = 90.0f;
                work->f0 = 0;
                work->f4 = 0;
                break;
            case 1:
                set_angle_80219118(npc, 180.0f);
                work->f68 = 270.0f;
                work->f0 = 0;
                work->f4 = 100;
                break;
            case 2:
                set_angle_80219118(npc, 270.0f);
                work->f68 = 180.0f;
                work->f0 = 0;
                work->f4 = 200;
                break;
            case 3:
                set_angle_80219118(npc, 90.0f);
                work->f68 = 0.0f;
                work->f0 = 0;
                work->f4 = 300;
                break;
        }
    }

    return 2;
}
