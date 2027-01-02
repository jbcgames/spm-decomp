#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad00[0x20];
    Vec3 pos;
} NpcPart801ed204;

typedef struct {
    void *npc;
    u8 pad04[0x8];
    f32 timer;
    s32 step;
    u8 pad14[0x4];
    s32 done;
} BossState801ed204;

extern "C" {
NpcPart801ed204 *npcGetPartById(void *npc, s32 id);
f32 intplGetValue(s32 mode, s32 step, s32 maxStep, f32 start, f32 end);
void func_801c018c(NpcPart801ed204 *part, s32 id, s32 arg2);
void func_801e8f30(s32 id);
f64 sin(f64 x);

void func_801ed204(BossState801ed204 *st);
}

void func_801ed204(BossState801ed204 *st) {
    void *npc = st->npc;
    NpcPart801ed204 *part6 = npcGetPartById(npc, 6);
    NpcPart801ed204 *part1 = npcGetPartById(npc, 1);
    NpcPart801ed204 *part9 = npcGetPartById(npc, 9);
    NpcPart801ed204 *part10 = npcGetPartById(npc, 10);
    NpcPart801ed204 *part11 = npcGetPartById(npc, 11);
    NpcPart801ed204 *part12 = npcGetPartById(npc, 12);

    if (st->step <= 0) {
        st->step = 1;
        func_801c018c(part1, 0x2e, 0);
        func_801e8f30(0x2e);
    }

    f32 t = st->timer;
    if (t < 1.0f) {
    } else if (t < 2.0f) {
            f32 dt = t - 1.0f;
            part1->pos.y = intplGetValue(11, (s32)(1024.0f * dt), 0x400, 30.0f, 130.0f);
            part6->pos.x = intplGetValue(11, (s32)(1024.0f * dt), 0x400, 0.0f, 150.0f);
            f32 s1 = (f32)sin(0.0174532924f * (180.0f * dt));
            f32 s2 = (f32)sin(0.0174532924f * (180.0f * dt));
            part6->pos.y = intplGetValue(11, (s32)(1024.0f * dt), 0x400, 95.0f, 175.0f) + (30.0f * s2) * s1;
            part9->pos.x = intplGetValue(11, (s32)(1024.0f * dt), 0x400, 0.0f, 50.0f);
            part9->pos.z = intplGetValue(11, (s32)(1024.0f * dt), 0x400, 0.0f, -50.0f);
            part10->pos.x = intplGetValue(11, (s32)(1024.0f * dt), 0x400, 0.0f, -60.0f);
            part10->pos.z = intplGetValue(11, (s32)(1024.0f * dt), 0x400, 0.0f, 50.0f);
            part11->pos.x = intplGetValue(11, (s32)(1024.0f * dt), 0x400, 0.0f, -60.0f);
            part11->pos.z = intplGetValue(11, (s32)(1024.0f * dt), 0x400, 0.0f, -50.0f);
            part12->pos.x = intplGetValue(11, (s32)(1024.0f * dt), 0x400, 0.0f, 60.0f);
            part12->pos.z = intplGetValue(11, (s32)(1024.0f * dt), 0x400, 0.0f, 50.0f);
        } else {
            part1->pos.x = 0.0f;
            part1->pos.y = 130.0f;
            part6->pos.x = 150.0f;
            part6->pos.y = 175.0f;
            if (st->step == 1) {
                st->step = 2;
                func_801c018c(part6, 0, 0);
            }
            st->done = 1;
    }

    part1 = npcGetPartById(npc, 1);
    NpcPart801ed204 *part;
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
