#include <common.h>

extern "C" {

typedef struct Vec3_10FC {
    f32 x;
    f32 y;
    f32 z;
} Vec3_10FC;

typedef struct Setup802110FC {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u8 pad_0c[0x44];
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
    f32 unk_5c;
} Setup802110FC;

typedef struct Work802110FC {
    Vec3_10FC unk_00;
    f32 unk_0c;
    Vec3_10FC unk_10;
    f32 unk_1c;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
} Work802110FC;

typedef struct Part802110FC {
    u8 pad_00[0x8];
    Vec3_10FC pos;    // 0x08
    u8 pad_14[0x28];
    f32 unk_3c;       // 0x3c
    f32 unk_40;       // 0x40
    f32 unk_44;       // 0x44
} Part802110FC;

typedef struct Npc802110FC {
    s32 id;              // 0x00
    u8 pad_04[0x4];
    u32 flags08;         // 0x08
    u8 pad_0c[0x7c];
    u32 flags88;         // 0x88
    u8 pad_8c[0x260];
    s32 is3D;            // 0x2ec
    u8 pad_2f0[0xa0];
    s32 unk_390;         // 0x390
    s32 unk_394;         // 0x394
    u8 pad_398[0x90];
    s32 unk_428;         // 0x428
    s32 unk_42c;         // 0x42c
    u8 pad_430[0xd8];
    s32 dir;             // 0x508
    u8 pad_50c[0x4];
    s32 unk_510;         // 0x510
    u8 pad_514[0x14];
    Work802110FC * work; // 0x528
    u8 pad_52c[0xec];
    f32 unk_618;         // 0x618
} Npc802110FC;

typedef struct Evt802110FC {
    u8 pad_00[0x14];
    s32 * pCurData;      // 0x14
    u8 pad_18[0x5c];
    Npc802110FC * child; // 0x74
    s32 unk_78;          // 0x78
    u8 pad_7c[0xdc];
    s32 id;              // 0x158
    u8 pad_15c[0xc];
    Npc802110FC * npc;   // 0x168
} Evt802110FC;

extern s32 evtGetValue(Evt802110FC * evt, s32 expr);
extern void * marioGetPtr(void);
extern Part802110FC * npcGetPartById(Npc802110FC * npc, s32 id);
extern void * memset(void * ptr, s32 val, u32 size);
extern Npc802110FC * npcEntryFromSetupEnemy(const char * name, Vec3_10FC * pos, s32 enemyId, Setup802110FC * setup);
extern void * __memAlloc(s32 heap, u32 size);
extern void func_801ca2d8(Npc802110FC * npc);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(Npc802110FC * npc, s32 idx);
extern Evt802110FC * evtEntry(void * script, s32 a, s32 b);

s32 func_802110fc(Evt802110FC * evt, s32 isFirstCall);

s32 func_802110fc(Evt802110FC * evt, s32 isFirstCall) {
    Npc802110FC * child;
    s32 idx = evtGetValue(evt, evt->pCurData[0]);
    Npc802110FC * npc = evt->npc;
    Setup802110FC setup;
    Setup802110FC * pSetup = &setup;
    marioGetPtr();

    if (isFirstCall != 0) {
        Part802110FC * part = npcGetPartById(npc, 5);
        Vec3_10FC pos;
        pos.x = part->pos.x;
        pos.y = part->pos.y;
        pos.z = part->pos.z;
        pos.y += 20.0f;
        pos.x -= (15.0f * (f32)idx) * (f32)npc->dir;
        if (npc->is3D == 0) {
            pos.x -= (f32)(npc->dir * 50);
        }

        memset(&setup, 0, sizeof(setup));
        setup.unk_04 = 4000;
        setup.unk_08 = 4000;
        setup.unk_50 = npc->dir;
        setup.unk_54 = npc->is3D;
        setup.unk_58 = 4;
        setup.unk_5c = npc->unk_618;

        child = npcEntryFromSetupEnemy(NULL, &pos, 0x1b1, pSetup);
        evt->child = child;
        child->unk_510 = npc->id;

        Work802110FC * work = child->work;
        if (work == NULL) {
            work = (Work802110FC *)__memAlloc(1, sizeof(Work802110FC));
            child->work = work;
        }
        work->unk_00 = (Vec3_10FC){ 0.0f, 1.0f, 0.0f };
        work->unk_0c = 120.0f;
        work->unk_10 = (Vec3_10FC){ 0.0f, 200.0f, 0.0f };
        work->unk_1c = 400.0f;
        work->unk_20 = 800.0f;
        work->unk_24 = 0.15f;
        work->unk_28 = 0.5f;

        child->flags88 |= 0x40;
        child->dir = 1;
        func_801ca2d8(child);
        child->flags08 |= 0x20000000;

        Part802110FC * cpart = npcGetPartById(child, 1);
        cpart->unk_3c = 20.0f;
        cpart->unk_40 = 20.0f;
        cpart->unk_44 = 20.0f;

        evt->unk_78 = child->unk_390;
    }

    child = evt->child;
    if (evt->unk_78 != 0) {
        if (evtCheckID(evt->unk_78) != 0) {
            return 0;
        }
        evt->unk_78 = 0;
    }
    if (evt->unk_78 == 0) {
        Evt802110FC * e = evtEntry(npcGetScript(child, 1), 0, 0x20);
        e->npc = child;
        child->unk_394 = e->id;
        child->unk_42c = 0;
        child->unk_428 = 0;
        return 2;
    }
    return 0;
}

}
