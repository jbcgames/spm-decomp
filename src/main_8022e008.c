#include <common.h>

extern "C" {

typedef struct Vec3_E008 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_E008;

typedef struct Setup8022E008 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u8 pad_0c[0x44];
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
    s32 unk_5c;
} Setup8022E008;

typedef struct Part8022E008 {
    u8 pad_00[0x24];
    f32 unk_24; // 0x24
    u8 pad_28[0x18];
    f32 unk_40; // 0x40
} Part8022E008;

typedef struct Npc8022E008 {
    s32 id;        // 0x00
    u8 pad_04[0x4];
    u32 flags08;   // 0x08
    u8 pad_0c[0x80];
    void * unk_8c; // 0x8c
    u8 pad_90[0x210];
    Vec3_E008 pos; // 0x2a0
    u8 pad_2ac[0x40];
    s32 is3D;      // 0x2ec
    u8 pad_2f0[0xa0];
    s32 unk_390;   // 0x390
    s32 unk_394;   // 0x394
    u8 pad_398[0x2c];
    f32 unk_3c4;   // 0x3c4
    u8 pad_3c8[0x60];
    s32 unk_428;   // 0x428
    s32 unk_42c;   // 0x42c
    u8 pad_430[0x70];
    s32 unk_4a0;   // 0x4a0
    u8 pad_4a4[0x64];
    s32 dir;       // 0x508
    u8 pad_50c[0x4];
    s32 unk_510;   // 0x510
    s32 unk_514;   // 0x514
    u8 pad_518[0x4];
    s32 unk_51c;   // 0x51c
} Npc8022E008;

typedef struct Evt8022E008 {
    u8 pad_00[0x74];
    Npc8022E008 * child; // 0x74
    s32 unk_78;          // 0x78
    u8 pad_7c[0xdc];
    s32 id;              // 0x158
    u8 pad_15c[0xc];
    Npc8022E008 * npc;   // 0x168
} Evt8022E008;

extern u8 lbl_804cbf58[];

extern Part8022E008 * npcGetPartById(Npc8022E008 * npc, s32 id);
extern void * memset(void * ptr, s32 val, u32 size);
extern Npc8022E008 * npcEntryFromSetupEnemy(const char * name, Vec3_E008 * pos, s32 enemyId, Setup8022E008 * setup);
extern void func_801c23b0(Npc8022E008 * npc, s32 id);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(Npc8022E008 * npc, s32 idx);
extern Evt8022E008 * evtEntry(void * script, s32 a, s32 b);

s32 func_8022e008(Evt8022E008 * evt, s32 isFirstCall);

s32 func_8022e008(Evt8022E008 * evt, s32 isFirstCall) {
    u8 * tbl = lbl_804cbf58;
    Npc8022E008 * npc = evt->npc;
    Setup8022E008 setup;
    Setup8022E008 * pSetup = &setup;
    Part8022E008 * part = npcGetPartById(npc, 1);

    if (isFirstCall != 0) {
        if (npc->unk_514 != 0) {
            return 2;
        }
        if (npc->unk_510 == 0) {
            return 2;
        }

        Vec3_E008 pos;
        pos.x = npc->pos.x;
        pos.y = npc->pos.y;
        pos.z = npc->pos.z;
        pos.y += part->unk_24 - 0.25f * part->unk_40;

        memset(pSetup, 0, sizeof(setup));
        setup.unk_04 = 4000;
        setup.unk_08 = 4000;
        setup.unk_50 = npc->dir;
        setup.unk_54 = npc->is3D;
        setup.unk_58 = 4;

        s32 enemyId;
        if (npc->unk_4a0 == 0x66) {
            enemyId = 0xcc;
        } else if (npc->unk_4a0 == 0x68) {
            enemyId = 0xcd;
        } else {
            enemyId = 0x164;
        }

        Npc8022E008 * child = npcEntryFromSetupEnemy(NULL, &pos, enemyId, pSetup);
        child->unk_510 = 0;
        child->unk_51c = npc->unk_51c;
        evt->child = child;
        npc->unk_514 = child->id;
        child->flags08 |= 0x4000000;
        if (npc->is3D == 1) {
            child->unk_3c4 = 270.0f;
        }

        npc->unk_510--;
        switch (npc->unk_510) {
            case 2:
                npc->unk_8c = tbl + 0x70;
                part->unk_24 -= npcGetPartById(npc, 2)->unk_40;
                func_801c23b0(npc, 2);
                break;
            case 1:
                npc->unk_8c = tbl + 0xf0;
                part->unk_24 -= npcGetPartById(npc, 3)->unk_40;
                func_801c23b0(npc, 3);
                break;
            case 0:
                npc->unk_8c = tbl + 0x170;
                part->unk_24 -= npcGetPartById(npc, 4)->unk_40;
                func_801c23b0(npc, 4);
                break;
        }

        evt->unk_78 = child->unk_390;
    }

    Npc8022E008 * child = evt->child;
    if (evt->unk_78 != 0) {
        if (evtCheckID(evt->unk_78) != 0) {
            return 0;
        }
        evt->unk_78 = 0;
    }
    if (evt->unk_78 == 0) {
        Evt8022E008 * e = evtEntry(npcGetScript(child, 1), 0, 0x20);
        e->npc = child;
        child->unk_394 = e->id;
        child->unk_42c = 0;
        child->unk_428 = 0;
        return 2;
    }
    return 0;
}

}
