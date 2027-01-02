#include <common.h>

extern "C" {

typedef struct Vec3_A63C {
    f32 x;
    f32 y;
    f32 z;
} Vec3_A63C;

typedef struct Part801EA63C {
    u8 pad_00[0x20];
    Vec3_A63C pos; // 0x20
} Part801EA63C;

typedef struct Work801EA63C {
    void * npc;  // 0x00
    u8 pad_04[0x14];
    s32 unk_18;  // 0x18
} Work801EA63C;

typedef struct Global801EA63C {
    u8 pad_00[0x408];
    f32 unk_408; // 0x408
    f32 unk_40c; // 0x40c
    f32 unk_410; // 0x410
    f32 unk_414; // 0x414
    f32 unk_418; // 0x418
    f32 unk_41c; // 0x41c
    f32 unk_420; // 0x420
} Global801EA63C;

extern const u8 _pad_rodata_801ea63c[0x1f4] = { 0 };

extern Global801EA63C * lbl_805ae9f8;

extern Part801EA63C * npcGetPartById(void * npc, s32 id);
extern void func_801c018c(Part801EA63C * part, s32 a, s32 b);
extern f32 reviseAngle(f32 angle);
extern f64 cos(f64 x);

void func_801ea63c(Work801EA63C * w);

void func_801ea63c(Work801EA63C * w) {
    void * npc = w->npc;
    Part801EA63C * p6 = npcGetPartById(npc, 6);
    Part801EA63C * p1 = npcGetPartById(npc, 1);
    Part801EA63C * p9 = npcGetPartById(npc, 9);
    Part801EA63C * p10 = npcGetPartById(npc, 10);
    Part801EA63C * p11 = npcGetPartById(npc, 11);
    Part801EA63C * p12 = npcGetPartById(npc, 12);

    Vec3_A63C v6 = { 150.0f, 175.0f, 0.0f };
    p6->pos.x = v6.x;
    p6->pos.y = v6.y;
    p6->pos.z = v6.z;

    Vec3_A63C v1 = { 0.0f, 130.0f, 0.0f };
    p1->pos.x = v1.x;
    p1->pos.y = v1.y;
    p1->pos.z = v1.z;

    Vec3_A63C v9 = { 50.0f, 30.0f, -50.0f };
    p9->pos.x = v9.x;
    p9->pos.y = v9.y;
    p9->pos.z = v9.z;

    Vec3_A63C v10 = { -60.0f, 30.0f, 50.0f };
    p10->pos.x = v10.x;
    p10->pos.y = v10.y;
    p10->pos.z = v10.z;

    Vec3_A63C v11 = { -60.0f, 0.0f, -50.0f };
    p11->pos.x = v11.x;
    p11->pos.y = v11.y;
    p11->pos.z = v11.z;

    Vec3_A63C v12 = { 60.0f, 0.0f, 50.0f };
    p12->pos.x = v12.x;
    p12->pos.y = v12.y;
    p12->pos.z = v12.z;

    func_801c018c(p9, 0x26, 1);
    func_801c018c(p10, 0x26, 1);

    Global801EA63C * g = lbl_805ae9f8;
    g->unk_40c = g->unk_408 / 2.0f;
    g->unk_410 = g->unk_41c * -(f32)cos(0.017453292f * reviseAngle(360.0f * g->unk_40c / g->unk_408));
    f32 c2 = -(f32)cos(0.017453292f * reviseAngle(720.0f * g->unk_40c / g->unk_408));
    g->unk_414 = g->unk_420 * c2 + (175.0f + g->unk_420);
    g->unk_418 = 0.0f;

    w->unk_18 = 1;

    Part801EA63C * base = npcGetPartById(npc, 1);
    Part801EA63C * p;

    p = npcGetPartById(npc, 2);
    p->pos.x = base->pos.x;
    p->pos.y = base->pos.y;
    p->pos.z = base->pos.z;
    p->pos.y += 40.0f;

    p = npcGetPartById(npc, 3);
    p->pos.x = base->pos.x;
    p->pos.y = base->pos.y;
    p->pos.z = base->pos.z;
    p->pos.y += 20.0f;

    p = npcGetPartById(npc, 4);
    p->pos.x = base->pos.x;
    p->pos.y = base->pos.y;
    p->pos.z = base->pos.z;

    p = npcGetPartById(npc, 5);
    p->pos.x = base->pos.x;
    p->pos.y = base->pos.y;
    p->pos.z = base->pos.z;
    p->pos.y += -20.0f;
}

}
