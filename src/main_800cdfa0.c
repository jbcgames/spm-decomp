#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/mario.h>
#include <spm/system.h>
#include <wii/mtx.h>

typedef struct {
    const char * volatile group;
    const char * anim1;
    const char * anim2;
} Eff800cdfa0AnimEntry;

typedef struct {
    s32 active;   // 0x00
    f32 r;        // 0x04
    f32 scale;    // 0x08
    s32 delay;    // 0x0C
} Eff800cdfa0Ring; // size 0x10

typedef struct {
    s32 active;    // 0x00 (0x50)
    Vec3 pos;      // 0x04 (0x54)
    Vec3 basePos;  // 0x10 (0x60)
    f32 unk_1c;    // 0x1C (0x6C)
    u8 pad_20[0xC];
    s32 timer;     // 0x2C (0x7C)
    s32 substate;  // 0x30 (0x80)
    s32 delay;     // 0x34 (0x84)
    s32 unk_38;    // 0x38 (0x88)
    s32 unk_3c;    // 0x3C (0x8C)
    f32 unk_40;    // 0x40 (0x90)
    f32 unk_44;    // 0x44 (0x94)
} Eff800cdfa0Part; // size 0x48

typedef struct {
    s32 type;                   // 0x00
    Vec3 pos;                   // 0x04
    s32 state;                  // 0x10
    s32 unk_14;                 // 0x14
    s32 pose1;                  // 0x18
    s32 pose2;                  // 0x1C
    Eff800cdfa0Ring rings[3];   // 0x20..0x4F
    Eff800cdfa0Part parts[24];  // 0x50..0x70F
} Eff800cdfa0Work;

extern "C" {
extern Vec3 lbl_8040a598[24];
extern const Eff800cdfa0AnimEntry lbl_8040a6b8[];

s32 animGroupBaseAsync(const char * name, s32 p2, void * p3);
s32 animPoseEntry(const char * name, s32 p2);
void animPoseSetAnim(s32 id, const char * anim, bool forceReset);
void animPoseMain(s32 id);
void animPoseRelease(s32 id);
void func_800ce650(s32 camId, void * param);

void func_800cdfa0(EffEntry * eff);
}

void func_800cdfa0(EffEntry * eff) {
    Eff800cdfa0Work * wp = (Eff800cdfa0Work *)eff->userWork;
    Vec3 dummy;
    dummy.x = wp->pos.x;
    dummy.y = wp->pos.y;
    dummy.z = wp->pos.z;
    s32 type = wp->type;
    (void)&dummy;
    u32 i;
    s32 idx = *(s8 *)((u8 *)marioGetPtr() + 0x38);
    if (type == 1) {
        idx = 4;
    }

    if (eff->flags & 4) {
        eff->flags &= ~4;
        if (wp->pose1 != -1) {
            animPoseRelease(wp->pose1);
        }
        if (wp->pose2 != -1) {
            animPoseRelease(wp->pose2);
        }
        effDelete(eff);
        return;
    }

    switch (wp->state) {
        case 0:
            if (animGroupBaseAsync(lbl_8040a6b8[idx].group, 0, 0)) {
                wp->pose1 = animPoseEntry(lbl_8040a6b8[idx].group, 0);
                animPoseSetAnim(wp->pose1, lbl_8040a6b8[idx].anim1, true);
                wp->pose2 = animPoseEntry(lbl_8040a6b8[idx].group, 0);
                animPoseSetAnim(wp->pose2, lbl_8040a6b8[idx].anim2, true);
                wp->state++;
            }
            break;

        case 1: {
            for (i = 0; i < 3; i++) {
                wp->rings[i].active = 1;
                wp->rings[i].r = 0.0f;
                wp->rings[i].scale = (i == 2) ? 1.0f : 0.5f;
                wp->rings[i].delay = (s32)(i * 40);
            }
            wp->state++;
            break;
        }

        case 2: {
            for (i = 0; i < 3; i++) {
                if (wp->rings[i].delay > 0) {
                    wp->rings[i].delay--;
                } else {
                    wp->rings[i].r += 15.0f;
                }
            }
            if (wp->rings[2].r > 600.0f) {
                wp->state++;
            }
            break;
        }

        case 3: {
            for (i = 0; i < 24; i++) {
                wp->parts[i].active = 1;
                wp->parts[i].basePos.x = lbl_8040a598[i].x * (((*(u32 *)camGetPtr(0xb) & 0x10000000) == 0) ? 1.0f : 1.3f);
                wp->parts[i].basePos.y = lbl_8040a598[i].y;
                wp->parts[i].basePos.z = 0.0f;
                wp->parts[i].pos.x = wp->parts[i].basePos.x - 800.0f;
                wp->parts[i].pos.y = wp->parts[i].basePos.y;
                wp->parts[i].pos.z = 0.0f;
                wp->parts[i].unk_1c = lbl_8040a598[i].z;
                wp->parts[i].delay = 0;
                wp->parts[i].timer = 0;
                wp->parts[i].substate = 0;
                wp->parts[i].unk_38 = 1;
            }
            for (i = 0; i < 24; i++) {
                if (i < 12) {
                    wp->parts[i].delay = (s32)i;
                    wp->parts[i].timer = 0;
                    wp->parts[i].substate = 0;
                } else {
                    wp->parts[i].substate = -1;
                }
            }
            wp->state++;
            break;
        }

        case 4: {
            for (i = 0; i < 24; i++) {
                if (wp->parts[i].delay > 0) {
                    wp->parts[i].delay--;
                    continue;
                }
                switch (wp->parts[i].substate) {
                    case 0:
                        wp->parts[i].pos.x = wp->parts[i].basePos.x + intplGetValue(1, -800.0f, 0.0f, wp->parts[i].timer, 90);
                        if (++wp->parts[i].timer > 90) {
                            wp->parts[i].unk_38 = 0;
                            wp->parts[i].timer = 0;
                            wp->parts[i].substate++;
                        }
                        break;

                    case 1:
                        if (++wp->parts[i].timer > 30) {
                            wp->parts[i].unk_38 = 1;
                            wp->parts[i].timer = 0;
                            wp->parts[i].substate++;
                        }
                        break;

                    case 2:
                        if (++wp->parts[i].timer > 30) {
                            wp->parts[i].timer = 0;
                            wp->parts[i].substate++;
                            wp->parts[i].unk_3c = 1;
                            wp->parts[i].unk_40 = wp->parts[i].pos.x;
                            wp->parts[i].unk_44 = wp->parts[i].pos.y;
                        }
                        for (u32 j = 0; j < 24; j++) {
                            if (wp->parts[j].substate < 0) {
                                wp->parts[j].substate = 10;
                                wp->parts[j].delay = (s32)(25 + i * 5);
                                wp->parts[j].unk_3c = 1;
                                wp->parts[j].unk_40 = wp->parts[j].pos.x;
                                wp->parts[j].unk_44 = wp->parts[j].pos.y;
                            }
                        }
                        break;

                    case 3:
                        wp->parts[i].pos.x = wp->parts[i].basePos.x + intplGetValue(1, 0.0f, 900.0f, wp->parts[i].timer, 40);
                        if (++wp->parts[i].timer > 40) {
                            wp->parts[i].timer = 0;
                            wp->parts[i].substate = 100;
                        }
                        break;

                    case 10:
                        wp->parts[i].pos.x = wp->parts[i].basePos.x + intplGetValue(1, -800.0f, 900.0f, wp->parts[i].timer, 80);
                        if (++wp->parts[i].timer > 80) {
                            wp->parts[i].timer = 0;
                            wp->parts[i].substate = 100;
                        }
                        break;

                    case 100:
                        break;
                }
            }
            break;
        }
    }

    if (wp->pose1 != -1) {
        animPoseMain(wp->pose1);
    }
    if (wp->pose2 != -1) {
        animPoseMain(wp->pose2);
    }
    dispEntry(0xb, 4, 1000.0f, func_800ce650, eff);
}
