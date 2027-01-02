#include <common.h>

extern "C" {

typedef struct Vec3_E8AC {
    f32 x;
    f32 y;
    f32 z;
} Vec3_E8AC;

typedef struct Mario8021E8AC {
    u8 pad_00[0x5c];
    Vec3_E8AC pos; // 0x5c
} Mario8021E8AC;

typedef struct Setup8021E8AC {
    u8 pad_00[0x4];
    s32 unk_04; // 0x04
    s32 unk_08; // 0x08
    u8 pad_0c[0x44];
    s32 unk_50; // 0x50
    s32 unk_54; // 0x54
    s32 unk_58; // 0x58
    u8 pad_5c[0x4];
} Setup8021E8AC;

typedef struct Npc8021E8AC {
    u8 pad_00[0x2a0];
    Vec3_E8AC pos; // 0x2a0
    u8 pad_2ac[0x40];
    s32 is3D;      // 0x2ec
    u8 pad_2f0[0xa0];
    s32 unk_390;   // 0x390
    s32 unk_394;   // 0x394
    u8 pad_398[0x90];
    s32 unk_428;   // 0x428
    s32 unk_42c;   // 0x42c
    u8 pad_430[0x6c];
    s32 unk_49c;   // 0x49c
    u8 pad_4a0[0x68];
    s32 dir;       // 0x508
    u8 pad_50c[0x4];
    s32 unk_510;   // 0x510
    s32 unk_514;   // 0x514
} Npc8021E8AC;

typedef struct Evt8021E8AC {
    u8 pad_00[0x74];
    Npc8021E8AC * child; // 0x74
    s32 unk_78;          // 0x78
    u8 pad_7c[0xdc];
    s32 id;              // 0x158
    u8 pad_15c[0xc];
    Npc8021E8AC * npc;   // 0x168
} Evt8021E8AC;

extern Mario8021E8AC * marioGetPtr(void);
extern void * memset(void * ptr, s32 val, u32 size);
extern Npc8021E8AC * npcEntryFromSetupEnemy(s32 a, Vec3_E8AC * pos, s32 enemyId, Setup8021E8AC * setup);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void func_801e4540(Vec3_E8AC * a, Vec3_E8AC * b, f32 * out1, f32 * out2);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(Npc8021E8AC * npc, s32 idx);
extern Evt8021E8AC * evtEntry(void * script, s32 a, s32 b);

s32 func_8021e8ac(Evt8021E8AC * evt, s32 isFirstCall);

s32 func_8021e8ac(Evt8021E8AC * evt, s32 isFirstCall) {
    Npc8021E8AC * child;
    Npc8021E8AC * npc = evt->npc;
    Setup8021E8AC setup;
    Setup8021E8AC * pSetup = &setup;
    Mario8021E8AC * m = marioGetPtr();

    if (isFirstCall != 0) {
        Vec3_E8AC pos;
        pos.x = npc->pos.x;
        pos.y = npc->pos.y;
        pos.z = npc->pos.z;
        pos.y += 10.0f;

        memset(pSetup, 0, sizeof(setup));
        setup.unk_04 = 4000;
        setup.unk_08 = 4000;
        setup.unk_50 = npc->dir;
        setup.unk_54 = npc->is3D;
        setup.unk_58 = 0x00ffffff;

        s32 enemyId;
        switch (npc->unk_49c) {
            case 0xd3: enemyId = 0xc0; break;
            case 0xd6: enemyId = 0x104; break;
            case 0xd9: enemyId = 0x107; break;
            default: enemyId = 0x185; break;
        }

        child = npcEntryFromSetupEnemy(0, &pos, enemyId, pSetup);
        evt->child = child;
        if (npc->is3D == 0) {
            child->unk_510 = (s32)angleABf(npc->pos.x, npc->pos.y, m->pos.x, m->pos.y);
        } else {
            f32 ang2;
            f32 ang1;
            func_801e4540(&npc->pos, &m->pos, &ang1, &ang2);
            child->unk_510 = (s32)ang2;
            child->unk_514 = (s32)ang1;
        }
        evt->unk_78 = child->unk_390;
    }

    {
        child = evt->child;
        if (evt->unk_78 != 0) {
            if (evtCheckID(evt->unk_78) != 0) {
                return 0;
            }
            evt->unk_78 = 0;
        }

        if (evt->unk_78 == 0) {
            Evt8021E8AC * e = evtEntry(npcGetScript(child, 1), 0, 0x20);
            e->npc = child;
            child->unk_394 = e->id;
            child->unk_42c = 0;
            child->unk_428 = 0;
            return 2;
        }
    }

    return 0;
}

}
