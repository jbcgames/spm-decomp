#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad00[0x20];
    Vec3 pos;
    u8 pad2c[0x10];
    Vec3 v3c;
    u8 pad48[0x330];
    s32 i378;
} NpcPart801eb514;

typedef struct {
    void *npc;
    u8 pad04[0x8];
    f32 timer;
    s32 step;
    u8 pad14[0x4];
    s32 done;
} BossState801eb514;

typedef struct {
    u8 pad000[0x444];
    f32 f444;
    u8 pad448[0xf4];
    s32 i53c;
} Npc801eb514;

typedef struct {
    Npc801eb514 *npc;
    u8 pad004[0x404];
    f32 f408;
    f32 f40c;
    Vec3 v410;
    f32 f41c;
    f32 f420;
} BossWork801eb514;

extern "C" {
extern BossWork801eb514 *lbl_805ae9f8;

NpcPart801eb514 *npcGetPartById(void *npc, s32 id);
f32 intplGetValue(s32 mode, s32 step, s32 maxStep, f32 start, f32 end);
void func_801c018c(NpcPart801eb514 *part, s32 id, s32 arg2);
f32 reviseAngle(f32 angle);
f64 cos(f64 x);

void func_801eb514(BossState801eb514 *st);
}

void func_801eb514(BossState801eb514 *st) {
    void *npc = st->npc;
    NpcPart801eb514 *part6 = npcGetPartById(npc, 6);
    NpcPart801eb514 *part1 = npcGetPartById(npc, 1);
    NpcPart801eb514 *part9 = npcGetPartById(npc, 9);
    NpcPart801eb514 *part10 = npcGetPartById(npc, 10);
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);

    BossWork801eb514 *wp = lbl_805ae9f8;
    f32 dt = wp->npc->f444;
    if (wp->npc->i53c != 0) {
        dt = 0.0f;
    }
    wp->f40c += dt;
    wp->v410.x = wp->f41c * -(f32)cos(0.0174532924f * reviseAngle((360.0f * wp->f40c) / wp->f408));
    f32 c = -(f32)cos(0.0174532924f * reviseAngle((720.0f * wp->f40c) / wp->f408));
    wp->v410.y = (175.0f + wp->f420) + wp->f420 * c;
    wp->v410.z = 0.0f;

    f32 t = st->timer;
    if (t < 0.25f) {
        part1->pos.y = intplGetValue(11, (s32)(1024.0f * t), 0x100, 130.0f, 100.0f);
        part6->pos = lbl_805ae9f8->v410;
        part6->pos.y += intplGetValue(11, (s32)(1024.0f * t), 0x100, 0.0f, -30.0f);
        Vec3 v1 = {45.0f, 45.0f, 45.0f};
        part9->v3c = v1;
        Vec3 v2 = {45.0f, 45.0f, 45.0f};
        part10->v3c = v2;
        part10->i378 = 2;
        part9->i378 = 2;
        func_801c018c(part6, 0, 0);
    } else if (t < 0.35f) {
        st->step = 1;
        part1->pos.y = 100.0f;
        part6->pos = lbl_805ae9f8->v410;
        part6->pos.y += -30.0f;
    } else if (t < (0.35f + 0.1f)) {
        t -= 0.35f;
        if (t < 0.05f) {
            st->step = 2;
        } else {
            st->step = 3;
        }
        part1->pos.y = intplGetValue(5, (s32)(1024.0f * t), 0x166, 100.0f, 130.0f);
        part6->pos = lbl_805ae9f8->v410;
        part6->pos.y += intplGetValue(5, (s32)(1024.0f * t), 0x166, -30.0f, 0.0f);
    } else {
        st->step = 4;
        st->done = 1;
        part6->pos = lbl_805ae9f8->v410;
    }

    part1 = npcGetPartById(npc, 1);
    NpcPart801eb514 *part;
    part = npcGetPartById(npc, 2);
    part->pos = part1->pos;
    part->pos.y += 40.0f;

    part = npcGetPartById(npc, 3);
    part->pos = part1->pos;
    part->pos.y += 20.0f;

    part = npcGetPartById(npc, 4);
    part->pos = part1->pos;

    part = npcGetPartById(npc, 5);
    part->pos = part1->pos;
    part->pos.y += -20.0f;
}
