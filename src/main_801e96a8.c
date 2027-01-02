#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad00[0x20];
    Vec3 pos;
} NpcPart801e96a8;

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
} Work801e96a8;

extern "C" {
NpcPart801e96a8 *npcGetPartById(void *npc, s32 id);
void func_801e8f30(s32 arg);
f32 intplGetValue(s32 mode, f32 start, f32 end, s32 step, s32 maxStep);
void func_801c018c(NpcPart801e96a8 *part, s32 a, s32 b);

void func_801e96a8(Work801e96a8 *wp);
}

extern "C" const u8 _rodata_pad_801e96a8[0x158] = {0};

void func_801e96a8(Work801e96a8 *wp) {
    void *npc = wp->npc;
    NpcPart801e96a8 *p6 = npcGetPartById(npc, 6);
    NpcPart801e96a8 *p1 = npcGetPartById(npc, 1);
    NpcPart801e96a8 *p9 = npcGetPartById(npc, 9);
    NpcPart801e96a8 *p10 = npcGetPartById(npc, 10);
    NpcPart801e96a8 *p11 = npcGetPartById(npc, 11);
    NpcPart801e96a8 *p12 = npcGetPartById(npc, 12);

    if (wp->state <= 0) {
        wp->state = 1;
        func_801e8f30(0);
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
    }

    f32 t = wp->t;
    if (t < 0.5f) {
        p6->pos.x = intplGetValue(11, wp->saved6.x, 150.0f, (s32)(1024.0f * t), 512);
        p6->pos.y = intplGetValue(11, wp->saved6.y, 175.0f, (s32)(1024.0f * t), 512);
        p6->pos.z = intplGetValue(11, wp->saved6.z, 0.0f, (s32)(1024.0f * t), 512);
        p1->pos.x = intplGetValue(11, wp->saved1.x, 0.0f, (s32)(1024.0f * t), 512);
        p1->pos.y = intplGetValue(11, wp->saved1.y, 130.0f, (s32)(1024.0f * t), 512);
        p1->pos.z = intplGetValue(11, wp->saved1.z, 0.0f, (s32)(1024.0f * t), 512);
        p9->pos.x = intplGetValue(11, wp->saved9.x, 50.0f, (s32)(1024.0f * t), 512);
        p9->pos.y = intplGetValue(11, wp->saved9.y, 30.0f, (s32)(1024.0f * t), 512);
        p9->pos.z = intplGetValue(11, wp->saved9.z, -50.0f, (s32)(1024.0f * t), 512);
        p10->pos.x = intplGetValue(11, wp->saved10.x, -60.0f, (s32)(1024.0f * t), 512);
        p10->pos.y = intplGetValue(11, wp->saved10.y, 30.0f, (s32)(1024.0f * t), 512);
        p10->pos.z = intplGetValue(11, wp->saved10.z, 50.0f, (s32)(1024.0f * t), 512);
        p11->pos.x = intplGetValue(11, wp->saved11.x, -60.0f, (s32)(1024.0f * t), 512);
        p11->pos.y = intplGetValue(11, wp->saved11.y, 0.0f, (s32)(1024.0f * t), 512);
        p11->pos.z = intplGetValue(11, wp->saved11.z, -50.0f, (s32)(1024.0f * t), 512);
        p12->pos.x = intplGetValue(11, wp->saved12.x, 60.0f, (s32)(1024.0f * t), 512);
        p12->pos.y = intplGetValue(11, wp->saved12.y, 0.0f, (s32)(1024.0f * t), 512);
        p12->pos.z = intplGetValue(11, wp->saved12.z, 50.0f, (s32)(1024.0f * t), 512);
    } else {
        if (wp->state <= 1) {
            wp->state = 2;
            func_801c018c(p9, 0x2b, 0);
            func_801c018c(p10, 0x2b, 0);
        }
        {
            Vec3 v = {150.0f, 175.0f, 0.0f};
            p6->pos.x = v.x;
            p6->pos.y = v.y;
            p6->pos.z = v.z;
        }
        {
            Vec3 v = {0.0f, 130.0f, 0.0f};
            p1->pos.x = v.x;
            p1->pos.y = v.y;
            p1->pos.z = v.z;
        }
        {
            Vec3 v = {50.0f, 30.0f, -50.0f};
            p9->pos.x = v.x;
            p9->pos.y = v.y;
            p9->pos.z = v.z;
        }
        {
            Vec3 v = {-60.0f, 30.0f, 50.0f};
            p10->pos.x = v.x;
            p10->pos.y = v.y;
            p10->pos.z = v.z;
        }
        {
            Vec3 v = {-60.0f, 0.0f, -50.0f};
            p11->pos.x = v.x;
            p11->pos.y = v.y;
            p11->pos.z = v.z;
        }
        {
            Vec3 v = {60.0f, 0.0f, 50.0f};
            p12->pos.x = v.x;
            p12->pos.y = v.y;
            p12->pos.z = v.z;
        }
        func_801c018c(p9, 0x26, 1);
        func_801c018c(p10, 0x26, 1);
        wp->done = 1;
    }

    {
        NpcPart801e96a8 *base = npcGetPartById(npc, 1);
        NpcPart801e96a8 *p2 = npcGetPartById(npc, 2);
        p2->pos.x = base->pos.x;
        p2->pos.y = base->pos.y;
        p2->pos.z = base->pos.z;
        p2->pos.y += 40.0f;

        NpcPart801e96a8 *p3 = npcGetPartById(npc, 3);
        p3->pos.x = base->pos.x;
        p3->pos.y = base->pos.y;
        p3->pos.z = base->pos.z;
        p3->pos.y += 20.0f;

        NpcPart801e96a8 *p4 = npcGetPartById(npc, 4);
        p4->pos.x = base->pos.x;
        p4->pos.y = base->pos.y;
        p4->pos.z = base->pos.z;

        NpcPart801e96a8 *p5 = npcGetPartById(npc, 5);
        p5->pos.x = base->pos.x;
        p5->pos.y = base->pos.y;
        p5->pos.z = base->pos.z;
        p5->pos.y += -20.0f;
    }
}
