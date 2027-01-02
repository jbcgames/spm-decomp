#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad00[0x20];
    Vec3 pos;
    u8 pad2c[0x10];
    Vec3 scale;
    u8 pad48[0xd4];
    s32 animId;
    u8 pad120[0x258];
    s32 unk378;
} NpcPart801ebc90;

typedef struct {
    void *npc;
    u8 pad04[0x8];
    f32 t;
    s32 state;
    u8 pad14[0x4];
    s32 done;
    u8 pad1c[0xc];
    Vec3 saved1;
    u8 pad34[0x30];
    Vec3 saved6;
    u8 pad70[0x18];
    Vec3 saved9;
    Vec3 saved10;
} Work801ebc90;

extern "C" {
NpcPart801ebc90 *npcGetPartById(void *npc, s32 id);
f32 intplGetValue(s32 mode, f32 start, f32 end, s32 step, s32 maxStep);
void func_801c018c(NpcPart801ebc90 *part, s32 a, s32 b);
f64 sin(f64 x);

void func_801ebc90(Work801ebc90 *wp);
}

extern "C" const u8 _rodata_pad_801ebc90[0x284] = {0};

static inline f32 sin_f(f32 x) {
    return (f32)sin(x);
}

void func_801ebc90(Work801ebc90 *wp) {
    void *npc = wp->npc;
    NpcPart801ebc90 *p6 = npcGetPartById(npc, 6);
    NpcPart801ebc90 *p1 = npcGetPartById(npc, 1);
    NpcPart801ebc90 *p9 = npcGetPartById(npc, 9);
    NpcPart801ebc90 *p10 = npcGetPartById(npc, 10);
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);

    s32 init = 0;
    if (wp->state <= 0) {
        wp->state = 1;
        init = 1;
    }

    if (init != 0) {
        func_801c018c(p6, 0, 0);
        wp->saved6.x = p6->pos.x;
        wp->saved6.y = p6->pos.y;
        wp->saved6.z = p6->pos.z;
        wp->saved1.x = p1->pos.x;
        wp->saved1.y = p1->pos.y;
        wp->saved1.z = p1->pos.z;
        wp->saved9.x = p9->pos.x;
        wp->saved9.y = p9->pos.y;
        wp->saved9.z = p9->pos.z;
        wp->saved10.x = p10->pos.x;
        wp->saved10.y = p10->pos.y;
        wp->saved10.z = p10->pos.z;

        switch (p9->animId) {
            case 0x27:
            case 0x28:
            case 0x29:
            case 0x2a:
                func_801c018c(p9, 0x2b, 0);
                {
                    Vec3 v = {45.0f, 45.0f, 45.0f};
                    p9->scale.x = v.x;
                    p9->scale.y = v.y;
                    p9->scale.z = v.z;
                }
                {
                    Vec3 v = {45.0f, 45.0f, 45.0f};
                    p10->scale.x = v.x;
                    p10->scale.y = v.y;
                    p10->scale.z = v.z;
                }
                p10->unk378 = 2;
                p9->unk378 = 2;
                break;
        }

        switch (p10->animId) {
            case 0x27:
            case 0x28:
            case 0x29:
            case 0x2a:
                func_801c018c(p10, 0x2b, 0);
                {
                    Vec3 v = {45.0f, 45.0f, 45.0f};
                    p9->scale.x = v.x;
                    p9->scale.y = v.y;
                    p9->scale.z = v.z;
                }
                {
                    Vec3 v = {45.0f, 45.0f, 45.0f};
                    p10->scale.x = v.x;
                    p10->scale.y = v.y;
                    p10->scale.z = v.z;
                }
                p10->unk378 = 2;
                p9->unk378 = 2;
                break;
        }
    }

    f32 t = wp->t;
    if (t < 0.5f) {
        p6->pos.x = intplGetValue(11, wp->saved6.x, 0.0f, (s32)(1024.0f * t), 512);
        f32 s1 = sin_f(0.017453292f * (180.0f * t / 0.5f));
        f32 s2 = sin_f(0.017453292f * (180.0f * t / 0.5f));
        p6->pos.y = 30.0f * s2 * s1 + intplGetValue(11, wp->saved6.y, 145.0f, (s32)(1024.0f * t), 512);
    } else {
        Vec3 v = {0.0f, 145.0f, 0.0f};
        p6->pos.x = v.x;
        p6->pos.y = v.y;
        p6->pos.z = v.z;
    }

    if (wp->t < 0.5f) {
        p1->pos.x = intplGetValue(11, wp->saved1.x, 0.0f, (s32)(1024.0f * t), 512);
        p1->pos.y = intplGetValue(11, wp->saved1.y, 80.0f, (s32)(1024.0f * t), 512);
    } else {
        Vec3 v = {0.0f, 80.0f, 0.0f};
        p1->pos.x = v.x;
        p1->pos.y = v.y;
        p1->pos.z = v.z;
        wp->done = 1;
    }

    if (wp->t < 0.5f) {
        p9->pos.x = intplGetValue(11, wp->saved9.x, 50.0f, (s32)(1024.0f * t), 512);
        f32 s1 = sin_f(0.017453292f * (180.0f * t / 0.5f));
        p9->pos.y = 30.0f * s1 + intplGetValue(11, wp->saved9.y, 30.0f, (s32)(1024.0f * t), 512);
        p9->pos.z = intplGetValue(11, wp->saved9.z, -50.0f, (s32)(1024.0f * t), 512);
    } else {
        Vec3 v = {50.0f, 30.0f, -50.0f};
        p9->pos.x = v.x;
        p9->pos.y = v.y;
        p9->pos.z = v.z;
    }

    if (wp->t < 0.5f) {
        p10->pos.x = intplGetValue(11, wp->saved10.x, -60.0f, (s32)(1024.0f * t), 512);
        f32 s1 = sin_f(0.017453292f * (180.0f * t / 0.5f));
        p10->pos.y = 30.0f * s1 + intplGetValue(11, wp->saved10.y, 30.0f, (s32)(1024.0f * t), 512);
        p10->pos.z = intplGetValue(11, wp->saved10.z, 50.0f, (s32)(1024.0f * t), 512);
    } else {
        Vec3 v = {-60.0f, 30.0f, 50.0f};
        p10->pos.x = v.x;
        p10->pos.y = v.y;
        p10->pos.z = v.z;
    }

    {
        NpcPart801ebc90 *base = npcGetPartById(npc, 1);
        NpcPart801ebc90 *p2 = npcGetPartById(npc, 2);
        p2->pos.x = base->pos.x;
        p2->pos.y = base->pos.y;
        p2->pos.z = base->pos.z;
        p2->pos.y += 40.0f;

        NpcPart801ebc90 *p3 = npcGetPartById(npc, 3);
        p3->pos.x = base->pos.x;
        p3->pos.y = base->pos.y;
        p3->pos.z = base->pos.z;
        p3->pos.y += 20.0f;

        NpcPart801ebc90 *p4 = npcGetPartById(npc, 4);
        p4->pos.x = base->pos.x;
        p4->pos.y = base->pos.y;
        p4->pos.z = base->pos.z;

        NpcPart801ebc90 *p5 = npcGetPartById(npc, 5);
        p5->pos.x = base->pos.x;
        p5->pos.y = base->pos.y;
        p5->pos.z = base->pos.z;
        p5->pos.y += -20.0f;
    }
}
