#include <common.h>

extern "C" {

typedef struct Vec3_0F5C {
    f32 x;
    f32 y;
    f32 z;
} Vec3_0F5C;

typedef struct Setup80200F5C {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u8 pad_0c[0x44];
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
    s32 unk_5c;
} Setup80200F5C;

typedef struct Npc80200F5C {
    s32 id;          // 0x00
    u8 pad_04[0x4];
    u32 flags08;     // 0x08
    u8 pad_0c[0x18];
    u8 unk_24[0x27c];
    Vec3_0F5C pos;   // 0x2a0
    u8 pad_2ac[0x40];
    s32 is3D;        // 0x2ec
    u8 pad_2f0[0xa0];
    s32 unk_390;     // 0x390
    s32 unk_394;     // 0x394
    u8 pad_398[0x90];
    s32 unk_428;     // 0x428
    s32 unk_42c;     // 0x42c
    u8 pad_430[0x6c];
    s32 unk_49c;     // 0x49c
    u8 pad_4a0[0x68];
    s32 dir;         // 0x508
    u8 pad_50c[0x10];
    s32 unk_51c;     // 0x51c
    u8 pad_520[0xc];
    s32 unk_52c;     // 0x52c
    s32 unk_530;     // 0x530
} Npc80200F5C;

typedef struct Evt80200F5C {
    u8 pad_00[0x74];
    Npc80200F5C * child; // 0x74
    s32 unk_78;          // 0x78
    s32 childId;         // 0x7c
    u8 pad_80[0xd8];
    s32 id;              // 0x158
    u8 pad_15c[0xc];
    Npc80200F5C * npc;   // 0x168
} Evt80200F5C;

extern void * marioGetPtr(void);
extern void * memset(void * ptr, s32 val, u32 size);
extern Npc80200F5C * npcEntryFromSetupEnemy(const char * name, Vec3_0F5C * pos, s32 enemyId, Setup80200F5C * setup);
extern s32 func_800a9fa4(s32 a, f32 x, f32 y, f32 z);
extern void func_800aa12c(s32 a, s32 b, void * c);
extern Npc80200F5C * npcIdToPtr(s32 id);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(Npc80200F5C * npc, s32 idx);
extern Evt80200F5C * evtEntry(void * script, s32 a, s32 b);

s32 func_80200f5c(Evt80200F5C * evt, s32 isFirstCall);

s32 func_80200f5c(Evt80200F5C * evt, s32 isFirstCall) {
    Npc80200F5C * npc = evt->npc;
    Setup80200F5C setup;
    Setup80200F5C * pSetup = &setup;
    marioGetPtr();

    f32 offX[2] = { -10.0f, 18.0f };
    f32 offY[2] = { 30.0f, 42.0f };

    if (isFirstCall != 0) {
        Vec3_0F5C pos;
        pos.x = npc->pos.x;
        pos.y = npc->pos.y;
        pos.z = npc->pos.z;
        memset(pSetup, 0, sizeof(setup));
        setup.unk_04 = 4000;
        setup.unk_08 = 4000;
        setup.unk_50 = npc->dir;
        setup.unk_54 = npc->is3D;
        setup.unk_58 = 4;

        s32 enemyId;
        switch (npc->unk_49c) {
            case 0x3f:
            case 0x40:
                enemyId = 0x52;
                break;
            case 0x1d9:
            case 0x1da:
                enemyId = 0x13e;
                break;
            case 0x1dc:
            case 0x1dd:
                enemyId = 0x141;
                break;
            case 0x1df:
            case 0x1e0:
                enemyId = 0x144;
                break;
            case 0x42:
            case 0x43:
                enemyId = 0x15b;
                break;
        }

        s32 idx = 0;
        switch (npc->unk_49c) {
            case 0x40:
            case 0x43:
            case 0x1da:
            case 0x1dd:
            case 0x1e0:
                idx = 1;
                break;
        }

        Npc80200F5C * child = npcEntryFromSetupEnemy(NULL, &pos, enemyId, pSetup);
        evt->child = child;
        evt->unk_78 = child->unk_390;
        evt->childId = child->id;
        npc->unk_52c = child->id;
        child->unk_530 = npc->id;

        if (npc->is3D == 0) {
            child->pos.x += (f32)npc->dir * offX[idx];
            child->pos.z += 5.0f;
        } else {
            child->pos.z += (f32)npc->dir * offX[idx];
            child->pos.x -= 5.0f;
        }
        child->is3D = npc->is3D;
        child->pos.y += offY[idx];
        child->unk_51c = func_800a9fa4(0, child->pos.x, child->pos.y, child->pos.z);
        func_800aa12c(child->unk_51c, -1, child->unk_24);
    }

    Npc80200F5C * child = npcIdToPtr(evt->childId);
    if (child == NULL) {
        return 2;
    }
    if (child->flags08 & 0x80000000) {
        return 2;
    }
    if (evt->unk_78 != 0) {
        if (evtCheckID(evt->unk_78) != 0) {
            return 0;
        }
        evt->unk_78 = 0;
    }
    if (evt->unk_78 == 0) {
        Evt80200F5C * e = evtEntry(npcGetScript(child, 1), 0, 0x20);
        e->npc = child;
        child->unk_394 = e->id;
        child->unk_42c = 0;
        child->unk_428 = 0;
        return 2;
    }
    return 0;
}

}
