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
} NpcPart801ecb6c;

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
    Vec3 saved11;
    Vec3 saved12;
} Work801ecb6c;

extern "C" {
NpcPart801ecb6c *npcGetPartById(void *npc, s32 id);
void func_801e8f30(s32 arg);
f32 intplGetValue(s32 mode, f32 start, f32 end, s32 step, s32 maxStep);
void func_801c018c(NpcPart801ecb6c *part, s32 a, s32 b);
f64 sin(f64 x);

void func_801ecb6c(Work801ecb6c *wp);
}

extern "C" const u8 _rodata_pad_801ecb6c[0x2e4] = {0};

static inline f32 sin_f(f32 x) {
    return (f32)sin(x);
}

void func_801ecb6c(Work801ecb6c *wp) {
    void *npc = wp->npc;
    NpcPart801ecb6c *p6 = npcGetPartById(npc, 6);
    NpcPart801ecb6c *p1 = npcGetPartById(npc, 1);
    NpcPart801ecb6c *p9 = npcGetPartById(npc, 9);
    NpcPart801ecb6c *p10 = npcGetPartById(npc, 10);
    NpcPart801ecb6c *p11 = npcGetPartById(npc, 11);
    NpcPart801ecb6c *p12 = npcGetPartById(npc, 12);

    if (wp->state <= 0) {
        wp->state = 1;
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
        wp->saved11.x = p11->pos.x;
        wp->saved11.y = p11->pos.y;
        wp->saved11.z = p11->pos.z;
        wp->saved12.x = p12->pos.x;
        wp->saved12.y = p12->pos.y;
        wp->saved12.z = p12->pos.z;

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
                break;
        }

        func_801c018c(p6, 0x19, 0);
        func_801c018c(p1, 0x2c, 0);
        func_801e8f30(0x2c);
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
        p10->unk378 = 2;
        func_801c018c(p6, 0, 0);
    }

    f32 t = wp->t;
    if (t < 2.0f) {
        p1->pos.x = intplGetValue(11, wp->saved1.x, 0.0f, (s32)(1024.0f * t), 2048);
        p1->pos.y = intplGetValue(11, wp->saved1.y, 30.0f, (s32)(1024.0f * t), 2048);
        p6->pos.x = intplGetValue(11, wp->saved6.x, 0.0f, (s32)(1024.0f * t), 2048);
        f32 s1 = sin_f(0.017453292f * (180.0f * t / 2.0f));
        f32 s2 = sin_f(0.017453292f * (180.0f * t / 2.0f));
        p6->pos.y = 30.0f * s2 * s1 + intplGetValue(11, wp->saved6.y, 95.0f, (s32)(1024.0f * t), 2048);
        p9->pos.x = intplGetValue(11, wp->saved9.x, 0.0f, (s32)(1024.0f * t), 2048);
        p9->pos.z = intplGetValue(11, wp->saved9.z, 0.0f, (s32)(1024.0f * t), 2048);
        p10->pos.x = intplGetValue(11, wp->saved10.x, 0.0f, (s32)(1024.0f * t), 2048);
        p10->pos.z = intplGetValue(11, wp->saved10.z, 0.0f, (s32)(1024.0f * t), 2048);
        p11->pos.x = intplGetValue(11, wp->saved11.x, 0.0f, (s32)(1024.0f * t), 2048);
        p11->pos.z = intplGetValue(11, wp->saved11.z, 0.0f, (s32)(1024.0f * t), 2048);
        p12->pos.x = intplGetValue(11, wp->saved12.x, 0.0f, (s32)(1024.0f * t), 2048);
        p12->pos.z = intplGetValue(11, wp->saved12.z, 0.0f, (s32)(1024.0f * t), 2048);
    } else {
        p1->pos.x = 0.0f;
        p1->pos.y = 30.0f;
        p6->pos.x = 0.0f;
        p6->pos.y = 95.0f;
        wp->done = 1;
    }

    {
        NpcPart801ecb6c *base = npcGetPartById(npc, 1);
        NpcPart801ecb6c *p2 = npcGetPartById(npc, 2);
        p2->pos.x = base->pos.x;
        p2->pos.y = base->pos.y;
        p2->pos.z = base->pos.z;
        p2->pos.y += 40.0f;

        NpcPart801ecb6c *p3 = npcGetPartById(npc, 3);
        p3->pos.x = base->pos.x;
        p3->pos.y = base->pos.y;
        p3->pos.z = base->pos.z;
        p3->pos.y += 20.0f;

        NpcPart801ecb6c *p4 = npcGetPartById(npc, 4);
        p4->pos.x = base->pos.x;
        p4->pos.y = base->pos.y;
        p4->pos.z = base->pos.z;

        NpcPart801ecb6c *p5 = npcGetPartById(npc, 5);
        p5->pos.x = base->pos.x;
        p5->pos.y = base->pos.y;
        p5->pos.z = base->pos.z;
        p5->pos.y += -20.0f;
    }
}
