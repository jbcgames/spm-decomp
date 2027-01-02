#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad00[0x20];
    Vec3 pos;
} NpcPart801ec770;

typedef struct {
    void *npc;
    u8 pad04[0x8];
    f32 timer;
    u8 pad10[0x8];
    s32 done;
} BossState801ec770;

typedef struct {
    u8 pad00[0x408];
    f32 f408;
    f32 f40c;
    f32 f410;
    f32 f414;
    f32 f418;
    f32 f41c;
    f32 f420;
} BossWork801ec770;

extern "C" {
extern BossWork801ec770 *lbl_805ae9f8;

NpcPart801ec770 *npcGetPartById(void *npc, s32 id);
f32 intplGetValue(s32 mode, s32 step, s32 maxStep, f32 start, f32 end);
f32 reviseAngle(f32 angle);
f64 sin(f64 x);
f64 cos(f64 x);

void func_801ec770(BossState801ec770 *st);
}

void func_801ec770(BossState801ec770 *st) {
    void *npc = st->npc;
    NpcPart801ec770 *part6 = npcGetPartById(npc, 6);
    NpcPart801ec770 *part1 = npcGetPartById(npc, 1);
    npcGetPartById(npc, 9);
    npcGetPartById(npc, 10);
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);

    f32 t = st->timer;
    f32 s1, work;
    if (t < 0.35f) {
        part1->pos.y = intplGetValue(6, (s32)(1024.0f * t), 0x166, 175.0f, 75.0f);
        part6->pos.y = intplGetValue(6, (s32)(1024.0f * t), 0x166, 240.0f, 140.0f);
    } else if (t < 3.35f) {
        work = t - 0.35f;
        part1->pos.y = 75.0f - 10.0f * (f32)sin(0.0174532924f * (3.0f * ((360.0f * work) / 3.0f)));
        part6->pos.y = 140.0f - 10.0f * (f32)sin(0.0174532924f * (3.0f * ((360.0f * work) / 3.0f)));
    } else if (t < (3.35f + 0.35f)) {
        t -= 3.35f;
        part1->pos.y = intplGetValue(12, (s32)(1024.0f * t), 0x166, 75.0f, 130.0f);
        part6->pos.x = intplGetValue(11, (s32)(1024.0f * t), 0x166, 0.0f, 150.0f);
        work = (f32)sin(0.0174532924f * ((180.0f * t) / 0.35f));
        s1 = (f32)sin(0.0174532924f * ((180.0f * t) / 0.35f));
        part6->pos.y = intplGetValue(11, (s32)(1024.0f * t), 0x166, 140.0f, 175.0f) + (30.0f * s1) * work;
    } else {
        part1->pos.y = 130.0f;
        part6->pos.y = 175.0f;
        BossWork801ec770 *wp = lbl_805ae9f8;
        wp->f40c = wp->f408 / 2.0f;
        wp->f410 = wp->f41c * -(f32)cos(0.0174532924f * reviseAngle((360.0f * wp->f40c) / wp->f408));
        f32 c = -(f32)cos(0.0174532924f * reviseAngle((720.0f * wp->f40c) / wp->f408));
        wp->f414 = (175.0f + wp->f420) + wp->f420 * c;
        wp->f418 = 0.0f;
        st->done = 1;
    }

    part1 = npcGetPartById(npc, 1);
    NpcPart801ec770 *part;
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
