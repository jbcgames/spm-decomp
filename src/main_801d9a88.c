#include <common.h>

extern "C" {

typedef struct Vec3_9A88 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_9A88;

typedef f32 Mtx34_9A88[3][4];

typedef struct Setup801D9A88 {
    u8 pad_00[0x4];
    s32 unk_04; // 0x04
    s32 unk_08; // 0x08
    u8 pad_0c[0x44];
    s32 unk_50; // 0x50
    s32 unk_54; // 0x54
    s32 unk_58; // 0x58
    u8 pad_5c[0x4];
} Setup801D9A88;

typedef struct Npc801D9A88 {
    s32 id;         // 0x00
    u8 pad_04[0x29c];
    Vec3_9A88 pos;  // 0x2a0
    u8 pad_2ac[0x40];
    s32 is3D;       // 0x2ec
    u8 pad_2f0[0xa0];
    s32 unk_390;    // 0x390
    s32 unk_394;    // 0x394
    u8 pad_398[0x90];
    s32 unk_428;    // 0x428
    s32 unk_42c;    // 0x42c
    u8 pad_430[0x6c];
    s32 unk_49c;    // 0x49c
    u8 pad_4a0[0x68];
    s32 dir;        // 0x508
    u8 pad_50c[0x4];
    union {
        struct {
            s32 unk_510;
            f32 unk_514;
        };
        s32 unk_510_arr[6];
    };
    u8 pad_528[0xf0];
    f32 unk_618;    // 0x618
} Npc801D9A88;

typedef struct Evt801D9A88 {
    u8 pad_00[0x14];
    s32 * pCurData;      // 0x14
    u8 pad_18[0x5c];
    Npc801D9A88 * child; // 0x74
    s32 unk_78;          // 0x78
    u8 pad_7c[0xdc];
    s32 id;              // 0x158
    u8 pad_15c[0xc];
    Npc801D9A88 * npc;   // 0x168
} Evt801D9A88;

extern s32 evtGetValue(Evt801D9A88 * evt, s32 expr);
extern void PSMTXRotRad(Mtx34_9A88 mtx, char axis, f32 rad);
extern void PSMTXMultVecSR(Mtx34_9A88 mtx, const Vec3_9A88 * src, Vec3_9A88 * dst);
extern void * memset(void * ptr, s32 value, u32 num);
extern Npc801D9A88 * npcEntryFromSetupEnemy(s32 a, Vec3_9A88 * pos, s32 enemyId, Setup801D9A88 * setup);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(Npc801D9A88 * npc, s32 idx);
extern Evt801D9A88 * evtEntry(void * script, s32 a, s32 b);

s32 func_801d9a88(Evt801D9A88 * evt, s32 isFirstCall);

s32 func_801d9a88(Evt801D9A88 * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    Npc801D9A88 * npc = evt->npc;
    s32 slot = evtGetValue(evt, args[0]);
    s32 angle = evtGetValue(evt, args[1]);
    Setup801D9A88 setup;
    Setup801D9A88 * pSetup = &setup;
    Mtx34_9A88 mtx;

    PSMTXRotRad(mtx, 'z', 0.017453292f * npc->unk_618);

    if (isFirstCall != 0) {
        Vec3_9A88 pos;
        Vec3_9A88 off;
        if (npc->is3D == 0) {
            off.x = (f32)(npc->dir * 10);
            off.z = 3.0f;
        } else {
            off.z = (f32)(npc->dir * 10);
            off.x = 3.0f;
        }
        off.y = 30.0f;
        PSMTXMultVecSR(mtx, &off, &off);

        pos = npc->pos;
        pos.x += off.x;
        pos.y += off.y;
        pos.z += off.z;

        memset(&setup, 0, sizeof(setup));
        setup.unk_04 = 4000;
        setup.unk_08 = 4000;
        setup.unk_50 = -1;
        setup.unk_54 = npc->is3D;
        setup.unk_58 = 4;

        s32 enemyId;
        if (npc->unk_49c == 0x8e) {
            enemyId = 0x9e;
        } else if (npc->unk_49c == 0x90) {
            enemyId = 0x113;
        } else if (npc->unk_49c == 0x1f8) {
            enemyId = 0x115;
        } else if (npc->unk_49c == 0x94) {
            enemyId = 0x176;
        } else {
            enemyId = 0x127;
        }

        Npc801D9A88 * child = npcEntryFromSetupEnemy(0, &pos, enemyId, pSetup);
        evt->child = child;
        child->unk_510 = angle;
        s32 idx = slot + 2;
        npc->unk_510_arr[idx] = child->id;
        child->unk_514 = (f32)(angle - 90);
        evt->unk_78 = child->unk_390;
    }

    Npc801D9A88 * child = evt->child;
    if (evt->unk_78 != 0) {
        if (evtCheckID(evt->unk_78) != 0) {
            return 0;
        }
        evt->unk_78 = 0;
    }

    if (evt->unk_78 == 0) {
        Evt801D9A88 * e = evtEntry(npcGetScript(child, 1), 0, 0x20);
        e->npc = child;
        child->unk_394 = e->id;
        child->unk_42c = 0;
        child->unk_428 = 0;
        return 2;
    }
    return 0;
}

}
