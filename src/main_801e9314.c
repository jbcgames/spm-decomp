#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

typedef struct PartTiming {
    f32 time;
    s32 partId;
} PartTiming;

extern PartTiming lbl_8045d1d8[];

extern u8 *npcGetPartById(u8 *, s32);
extern void func_801e8f30(s32);
extern void func_801c018c(u8 *, s32, s32);

void func_801e9314(u8 *work);

void func_801e9314(u8 *work) {
    u8 *npc = *(u8 **)work;
    u8 *p6 = npcGetPartById(npc, 6);
    u8 *p1 = npcGetPartById(npc, 1);
    u8 *p9 = npcGetPartById(npc, 9);
    u8 *p10 = npcGetPartById(npc, 10);
    u8 *p11 = npcGetPartById(npc, 11);
    u8 *p12 = npcGetPartById(npc, 12);
    f32 t = *(f32 *)(work + 0xc);

    if (*(s32 *)(work + 0x10) <= 0) {
        u8 *p1b;
        u8 *p;
        s32 i;
        Vec v6 = {0.0f, 195.0f, 0.0f};
        Vec v1 = {0.0f, 130.0f, 0.0f};
        Vec v9 = {50.0f, 90.0f, -50.0f};
        Vec v10 = {-60.0f, 90.0f, 50.0f};
        Vec v11 = {-60.0f, 0.0f, -50.0f};
        Vec v12 = {60.0f, 0.0f, 50.0f};

        *(s32 *)(work + 0x10) = 1;
        *(Vec *)(p6 + 0x20) = v6;
        *(Vec *)(p1 + 0x20) = v1;
        *(Vec *)(p9 + 0x20) = v9;
        *(Vec *)(p10 + 0x20) = v10;
        *(Vec *)(p11 + 0x20) = v11;
        *(Vec *)(p12 + 0x20) = v12;

        p1b = npcGetPartById(npc, 1);
        p = npcGetPartById(npc, 2);
        *(f32 *)(p + 0x20) = *(f32 *)(p1b + 0x20);
        *(f32 *)(p + 0x24) = *(f32 *)(p1b + 0x24) + 40.0f;
        *(f32 *)(p + 0x28) = *(f32 *)(p1b + 0x28);

        p = npcGetPartById(npc, 3);
        *(f32 *)(p + 0x20) = *(f32 *)(p1b + 0x20);
        *(f32 *)(p + 0x24) = *(f32 *)(p1b + 0x24) + 20.0f;
        *(f32 *)(p + 0x28) = *(f32 *)(p1b + 0x28);

        p = npcGetPartById(npc, 4);
        *(f32 *)(p + 0x20) = *(f32 *)(p1b + 0x20);
        *(f32 *)(p + 0x24) = *(f32 *)(p1b + 0x24);
        *(f32 *)(p + 0x28) = *(f32 *)(p1b + 0x28);

        p = npcGetPartById(npc, 5);
        *(f32 *)(p + 0x20) = *(f32 *)(p1b + 0x20);
        *(f32 *)(p + 0x24) = *(f32 *)(p1b + 0x24) - 20.0f;
        *(f32 *)(p + 0x28) = *(f32 *)(p1b + 0x28);

        func_801e8f30(0);

        for (i = 1; i <= 40; i++) {
            u8 *pi = npcGetPartById(npc, i);
            func_801c018c(npcGetPartById(npc, i), 0, 1);
            *(u32 *)(pi + 0x98) |= 0x80;
        }
    }

    if (*(s32 *)(work + 0x10) == 1) {
        s32 done = 1;
        PartTiming *e = lbl_8045d1d8;
        while (e->partId != 0) {
            u8 *p = npcGetPartById(npc, e->partId);
            if (*(u32 *)(p + 0x98) & 0x80) {
                done = 0;
                if (t >= e->time) {
                    func_801c018c(p, 0x2f, 1);
                    *(u32 *)(p + 0x98) &= ~0x80;
                }
            }
            e++;
        }
        if (done) {
            *(s32 *)(work + 0x10) = 2;
        }
    } else {
        *(s32 *)(work + 0x18) = 1;
    }
}

}
