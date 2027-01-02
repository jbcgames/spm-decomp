#include <common.h>

extern "C" {

typedef struct Vec3_2D64 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_2D64;

typedef struct Setup801E2D64 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u8 pad_0c[0x44];
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
    f32 unk_5c;
} Setup801E2D64;

typedef struct Npc801E2D64 {
    s32 id;          // 0x00
    u8 pad_04[0x29c];
    Vec3_2D64 pos;   // 0x2a0
    u8 pad_2ac[0x40];
    s32 is3D;        // 0x2ec
    u8 pad_2f0[0xa0];
    s32 unk_390;     // 0x390
    s32 unk_394;     // 0x394
    u8 pad_398[0x90];
    s32 unk_428;     // 0x428
    s32 unk_42c;     // 0x42c
    u8 pad_430[0xd8];
    s32 dir;         // 0x508
    u8 pad_50c[0x8];
    s32 unk_514;     // 0x514
    s32 unk_518;     // 0x518
    s32 unk_51c;     // 0x51c
    u8 pad_520[0xf8];
    f32 unk_618;     // 0x618
} Npc801E2D64;

typedef struct Evt801E2D64 {
    u8 pad_00[0x74];
    s32 childId1;        // 0x74
    s32 childId2;        // 0x78
    s32 evtId1;          // 0x7c
    s32 evtId2;          // 0x80
    u8 pad_84[0xd4];
    s32 id;              // 0x158
    u8 pad_15c[0xc];
    Npc801E2D64 * npc;   // 0x168
} Evt801E2D64;

extern void * memset(void * ptr, s32 val, u32 size);
extern Npc801E2D64 * npcEntryFromSetupEnemy(const char * name, Vec3_2D64 * pos, s32 enemyId, Setup801E2D64 * setup);
extern Npc801E2D64 * func_801ca150(s32 id);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(Npc801E2D64 * npc, s32 idx);
extern Evt801E2D64 * evtEntry(void * script, s32 a, s32 b);

s32 func_801e2d64(Evt801E2D64 * evt, s32 isFirstCall);

s32 func_801e2d64(Evt801E2D64 * evt, s32 isFirstCall) {
    Npc801E2D64 * npc = evt->npc;
    Setup801E2D64 setup;
    Setup801E2D64 * pSetup = &setup;

    if (isFirstCall != 0) {
        Vec3_2D64 pos;
        Vec3_2D64 off;
        pos.x = npc->pos.x;
        pos.y = npc->pos.y;
        pos.z = npc->pos.z;
        memset(pSetup, 0, sizeof(setup));
        setup.unk_04 = 4000;
        setup.unk_08 = 4000;
        setup.unk_50 = npc->dir;
        setup.unk_54 = npc->is3D;
        setup.unk_58 = 0xffffff;
        setup.unk_5c = npc->unk_618;

        if (npc->is3D == 0) {
            off = (Vec3_2D64){ 75.0f, 0.0f, 0.0f };
        } else {
            off = (Vec3_2D64){ 0.0f, 0.0f, 75.0f };
        }

        Npc801E2D64 * c1 = npcEntryFromSetupEnemy(NULL, &pos, 0x75, pSetup);
        evt->childId1 = c1->id;
        c1->unk_518 = (s32)(pos.x - off.x);
        c1->unk_51c = (s32)(pos.z - off.z);
        c1->unk_514 = 1;

        Npc801E2D64 * c2 = npcEntryFromSetupEnemy(NULL, &pos, 0x75, pSetup);
        evt->childId2 = c2->id;
        c2->unk_518 = (s32)(pos.x + off.x);
        c2->unk_51c = (s32)(pos.z + off.z);
        c2->unk_514 = 1;

        evt->evtId1 = c1->unk_390;
        evt->evtId2 = c2->unk_390;
    }

    Npc801E2D64 * c1 = func_801ca150(evt->childId1);
    Npc801E2D64 * c2 = func_801ca150(evt->childId2);

    if (evt->evtId1 != 0) {
        if (evtCheckID(evt->evtId1) != 0) {
            return 0;
        }
        evt->evtId1 = 0;
    }
    if (evt->evtId2 != 0) {
        if (evtCheckID(evt->evtId2) != 0) {
            return 0;
        }
        evt->evtId2 = 0;
    }
    if (evt->evtId1 == 0 && evt->evtId2 == 0) {
        Evt801E2D64 * e1 = evtEntry(npcGetScript(c1, 1), 0, 0x20);
        e1->npc = c1;
        c1->unk_394 = e1->id;
        c1->unk_42c = 0;
        c1->unk_428 = 0;

        Evt801E2D64 * e2 = evtEntry(npcGetScript(c2, 1), 0, 0x20);
        e2->npc = c2;
        c2->unk_394 = e2->id;
        c2->unk_42c = 0;
        c2->unk_428 = 0;
        return 2;
    }
    return 0;
}

}
