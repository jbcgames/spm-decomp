#include <common.h>
#include <msl/math.h>
#include <wii/mtx.h>

extern "C" {
void * npcGetPartById(void * npc, s32 id);
void * marioGetPtr(void);
f32 reviseAngle(f32 angle);
void func_801c018c(void * part, s32 a, s32 b);
f32 intplGetValue(s32 mode, f32 min, f32 max, s32 cur, s32 total);
void spsndSFXOn_3D(const char * name, Vec3 * pos);
s32 func_80176a10(void);
void func_801b4fcc(void * part, Vec3 * outPos);
void func_800c7944(s32 a, f32 x, f32 y, f32 z, f32 scale);
void func_80058700(s32 a, f32 b, f32 c, s32 d, f32 e);
void func_801ea988(void * work);

extern u8 * lbl_805ae9f8;
extern u8 lbl_80439b88[];
extern u8 lbl_8045ba00[];
}

typedef struct {
    u8 pad0[0x8];
    Vec3 pos;         // 0x08
    u8 pad14[0xc];
    Vec3 offset;      // 0x20
    u8 pad2c[0x4];
    u32 flags30;      // 0x30
    u8 pad34[0x8];
    Vec3 size;        // 0x3c
    u8 pad48[0x4];
    void * ptr4c;     // 0x4c
    u8 pad50[0x328];
    s32 state378;     // 0x378
} BossPart;

typedef struct {
    void * npc;       // 0x00
    u8 pad04[0x8];
    f32 timer;        // 0x0c
    s32 step;         // 0x10
    s32 handPartId;   // 0x14
    s32 done;         // 0x18
    u8 pad1c[0x1ec];
    Vec3 savedPos[16]; // 0x208
} BossAttackWork;

static inline f32 getBossDelta(u8 * bw) {
    u8 * npc = *(u8 **)bw;
    f32 delta = *(f32 *)(npc + 0x444);
    if (*(s32 *)(npc + 0x53c) != 0) {
        delta = 0.0f;
    }
    return delta;
}

void func_801ea988(void * workArg) {
    BossAttackWork * work = (BossAttackWork *)workArg;
    u8 * npc = (u8 *)work->npc;
    BossPart * part6 = (BossPart *)npcGetPartById(npc, 6);
    BossPart * part1 = (BossPart *)npcGetPartById(npc, 1);
    BossPart * part9 = (BossPart *)npcGetPartById(npc, 9);
    BossPart * part10 = (BossPart *)npcGetPartById(npc, 10);
    BossPart * part11 = (BossPart *)npcGetPartById(npc, 11);
    BossPart * part12 = (BossPart *)npcGetPartById(npc, 12);
    u8 * mario = (u8 *)marioGetPtr();
    u8 * bw = lbl_805ae9f8;
    BossPart * hand;
    f32 dt2;
    f32 dt;

    (void)part1;
    (void)part11;
    (void)part12;

    {
        f32 delta = getBossDelta(bw);
        f32 t = *(f32 *)(bw + 0x40c) + delta;
        *(f32 *)(bw + 0x40c) = t;
        {
            f32 ang1 = reviseAngle(360.0f * t / *(f32 *)(bw + 0x408));
            f32 c1 = (f32)cos((f32)(0.017453292f * ang1));
            *(f32 *)(bw + 0x410) = *(f32 *)(bw + 0x41c) * -c1;
        }
        {
            f32 ang2 = reviseAngle(720.0f * *(f32 *)(bw + 0x40c) / *(f32 *)(bw + 0x408));
            f32 c2 = (f32)cos((f32)(0.017453292f * ang2));
            *(f32 *)(bw + 0x414) = (175.0f + *(f32 *)(bw + 0x420)) + *(f32 *)(bw + 0x420) * -c2;
            *(f32 *)(bw + 0x418) = 0.0f;
        }
    }

    {
        u8 * bw2 = lbl_805ae9f8;
        part6->offset.x = *(f32 *)(bw2 + 0x410);
        part6->offset.y = *(f32 *)(bw2 + 0x414);
        part6->offset.z = *(f32 *)(bw2 + 0x418);
    }

    if (work->step == 0) {
        if (*(f32 *)(mario + 0x5c) > *(f32 *)(npc + 0x2a0)) {
            work->handPartId = 10;
        } else {
            work->handPartId = 9;
        }
    }

    hand = (BossPart *)npcGetPartById(npc, work->handPartId);

    if (work->timer < (8.0f / 60.0f)) {
        if (work->step < 1) {
            work->step = 1;
            func_801c018c(hand, 0x27, 0);
            {
                Vec3 s1 = { 45.0f, 45.0f, 45.0f };
                part9->size.x = s1.x;
                part9->size.y = s1.y;
                part9->size.z = s1.z;
            }
            {
                Vec3 s2 = { 45.0f, 45.0f, 45.0f };
                part10->size.x = s2.x;
                part10->size.y = s2.y;
                part10->size.z = s2.z;
            }
            part10->state378 = 2;
            part9->state378 = 2;
            func_801c018c(part6, 0, 0);
        }
    } else if (work->timer < (56.0f / 60.0f)) {
        dt = work->timer - (8.0f / 60.0f);
        if (work->handPartId == 9) {
            hand->offset.x = intplGetValue(0, 50.0f, 120.0f, (s32)(1024.0f * dt), 0x333);
            hand->offset.y = intplGetValue(2, 30.0f, 170.0f, (s32)(1024.0f * dt), 0x333);
        } else {
            hand->offset.x = intplGetValue(0, -60.0f, -130.0f, (s32)(1024.0f * dt), 0x333);
            hand->offset.y = intplGetValue(2, 30.0f, 170.0f, (s32)(1024.0f * dt), 0x333);
        }
    } else if (work->timer < (128.0f / 60.0f)) {
        if (work->step < 2) {
            work->step = 2;
            func_801c018c(hand, 0x28, 0);
            spsndSFXOn_3D("SFX_BS_DMNL_BIG_HAND1", &hand->pos);
            hand->state378 = 3;
        }
        if (work->handPartId == 9) {
            hand->offset.x = 120.0f;
            hand->offset.y = 170.0f;
        } else {
            hand->offset.x = -130.0f;
            hand->offset.y = 170.0f;
        }
    } else if (work->timer < (158.0f / 60.0f)) {
        {
            Vec3 s3 = { 90.0f, 90.0f, 90.0f };
            hand->size.x = s3.x;
            hand->size.y = s3.y;
            hand->size.z = s3.z;
        }
        if (work->step < 3) {
            work->step = 3;
            func_801c018c(hand, 0x29, 0);
            {
                Vec3 * dst = &work->savedPos[work->handPartId];
                dst->x = hand->offset.x;
                dst->y = hand->offset.y;
                dst->z = hand->offset.z;
            }
            if (work->handPartId == 9) {
                work->savedPos[work->handPartId].x = 180.0f;
                work->savedPos[work->handPartId].y = 30.0f;
            } else {
                work->savedPos[work->handPartId].x = -190.0f;
                work->savedPos[work->handPartId].y = 30.0f;
            }
            if (func_80176a10() == 0) {
                f32 dir = (f32)*(s32 *)(npc + 0x508);
                f32 bx = part9->offset.x * dir + *(f32 *)(npc + 0x2a0);
                f32 bz = part9->offset.z * (f32)*(s32 *)(npc + 0x508) + *(f32 *)(npc + 0x2a8);
                f32 dx = (f32)*(s32 *)(npc + 0x508) * (*(f32 *)(mario + 0x5c) - bx);
                f32 dz;
                if (dx > 80.0f) {
                    dx = 80.0f;
                }
                if (dx < -80.0f) {
                    dx = -80.0f;
                }
                work->savedPos[work->handPartId].x += dx;
                dz = (f32)*(s32 *)(npc + 0x508) * (*(f32 *)(mario + 0x64) - bz);
                if (dz > 50.0f) {
                    dz = 80.0f;
                }
                if (dz < -50.0f) {
                    dz = -80.0f;
                }
                work->savedPos[work->handPartId].z += dz;
            }
        }
        {
            dt = work->timer - (128.0f / 60.0f);
            if (work->handPartId == 9) {
                hand->offset.x = intplGetValue(0, 120.0f, work->savedPos[work->handPartId].x, (s32)(1024.0f * dt), 0x200);
                hand->offset.y = intplGetValue(2, 170.0f, work->savedPos[work->handPartId].y, (s32)(1024.0f * dt), 0x200);
                hand->offset.z = intplGetValue(0, -50.0f, work->savedPos[work->handPartId].z, (s32)(1024.0f * dt), 0x200);
            } else {
                hand->offset.x = intplGetValue(0, -130.0f, work->savedPos[work->handPartId].x, (s32)(1024.0f * dt), 0x200);
                hand->offset.y = intplGetValue(2, 170.0f, work->savedPos[work->handPartId].y, (s32)(1024.0f * dt), 0x200);
                hand->offset.z = intplGetValue(0, 50.0f, work->savedPos[work->handPartId].z, (s32)(1024.0f * dt), 0x200);
            }
        }
    } else if (work->timer < (218.0f / 60.0f)) {
        if (work->step < 4) {
            Vec3 hitPos;
            work->step = 4;
            func_801b4fcc(hand, &hitPos);
            hitPos.y = 0.0f;
            func_800c7944(12, hitPos.x, 0.0f, hitPos.z, 1.0f);
            func_80058700(5, 1.0f, 1.0f, 1000, 0.0f);
            spsndSFXOn_3D("SFX_BS_DMNL_BIG_HAND_LANDING1", &hitPos);
        }
        hand->offset.x = work->savedPos[work->handPartId].x;
        hand->offset.y = work->savedPos[work->handPartId].y;
    } else if (work->timer < (242.0f / 60.0f)) {
        if (work->step < 5) {
            work->step = 5;
            func_801c018c(hand, 0x2a, 0);
            spsndSFXOn_3D("SFX_BS_DMNL_NORMAL_HAND1", &hand->pos);
            {
                Vec3 s4 = { 45.0f, 45.0f, 45.0f };
                hand->size.x = s4.x;
                hand->size.y = s4.y;
                hand->size.z = s4.z;
            }
            hand->state378 = 2;
        }
        hand->offset.x = work->savedPos[work->handPartId].x;
        hand->offset.y = work->savedPos[work->handPartId].y;
    } else if (work->timer < (272.0f / 60.0f)) {
        if (*(s32 *)(npc + 0x510) != 0) {
            hand->ptr4c = lbl_80439b88;
        }
        hand->flags30 |= 0x80000000;
        dt2 = work->timer - (242.0f / 60.0f);
        if (work->handPartId == 9) {
            hand->offset.x = intplGetValue(11, work->savedPos[work->handPartId].x, 50.0f, (s32)(1024.0f * dt2), 0x200);
            dt = (f32)sin((f32)(0.017453292f * (180.0f * dt2 / 0.5f)));
            hand->offset.y = 30.0f * dt + intplGetValue(11, work->savedPos[work->handPartId].y, 30.0f, (s32)(1024.0f * dt2), 0x200);
            hand->offset.z = intplGetValue(11, work->savedPos[work->handPartId].z, -50.0f, (s32)(1024.0f * dt2), 0x200);
        } else {
            hand->offset.x = intplGetValue(11, work->savedPos[work->handPartId].x, -60.0f, (s32)(1024.0f * dt2), 0x200);
            dt = (f32)sin((f32)(0.017453292f * (180.0f * dt2 / 0.5f)));
            hand->offset.y = 30.0f * dt + intplGetValue(11, work->savedPos[work->handPartId].y, 30.0f, (s32)(1024.0f * dt2), 0x200);
            hand->offset.z = intplGetValue(11, work->savedPos[work->handPartId].z, 50.0f, (s32)(1024.0f * dt2), 0x200);
        }
    } else if (work->timer < (280.0f / 60.0f)) {
        if (work->step < 6) {
            work->step = 6;
            func_801c018c(hand, 0x2b, 0);
            if (*(s32 *)(npc + 0x510) != 0) {
                hand->ptr4c = lbl_8045ba00;
            }
            hand->flags30 &= ~0x80000000;
        }
    } else {
        if (work->handPartId == 9) {
            hand->offset.x = 50.0f;
            hand->offset.y = 30.0f;
            hand->offset.z = -50.0f;
        } else {
            hand->offset.x = -60.0f;
            hand->offset.y = 30.0f;
            hand->offset.z = 50.0f;
        }
        work->done = 1;
    }

    {
        BossPart * p1 = (BossPart *)npcGetPartById(npc, 1);
        BossPart * p;
        p = (BossPart *)npcGetPartById(npc, 2);
        p->offset.x = p1->offset.x;
        p->offset.y = p1->offset.y;
        p->offset.z = p1->offset.z;
        p->offset.y += 40.0f;
        p = (BossPart *)npcGetPartById(npc, 3);
        p->offset.x = p1->offset.x;
        p->offset.y = p1->offset.y;
        p->offset.z = p1->offset.z;
        p->offset.y += 20.0f;
        p = (BossPart *)npcGetPartById(npc, 4);
        p->offset.x = p1->offset.x;
        p->offset.y = p1->offset.y;
        p->offset.z = p1->offset.z;
        p = (BossPart *)npcGetPartById(npc, 5);
        p->offset.x = p1->offset.x;
        p->offset.y = p1->offset.y;
        p->offset.z = p1->offset.z;
        p->offset.y += -20.0f;
    }
}
