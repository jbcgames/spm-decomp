#include <common.h>

extern "C" {

typedef struct Vec3_5C4C {
    f32 x;
    f32 y;
    f32 z;
} Vec3_5C4C;

typedef struct Part801E5C4C {
    u8 pad_00[0x8];
    Vec3_5C4C pos; // 0x08
} Part801E5C4C;

typedef struct Setup801E5C4C {
    u8 pad_00[0x4];
    s32 unk_04;    // 0x04
    s32 unk_08;    // 0x08
    u8 pad_0c[0x8];
    s32 unk_14;    // 0x14
    u8 pad_18[0x38];
    s32 unk_50;    // 0x50
    s32 unk_54;    // 0x54
    u32 unk_58;    // 0x58
    f32 unk_5c;    // 0x5c
} Setup801E5C4C;

typedef struct Npc801E5C4C {
    s32 id;        // 0x00
    u8 pad_04[0x2e8];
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
    u8 pad_50c[0x18];
    s32 unk_524;   // 0x524
    s32 unk_528;   // 0x528
    s32 unk_52c;   // 0x52c
    s32 unk_530;   // 0x530
    u8 pad_534[0x8];
    s32 unk_53c;   // 0x53c
    u8 pad_540[0xd8];
    f32 unk_618;   // 0x618
} Npc801E5C4C;

typedef struct Evt801E5C4C {
    u8 pad_00[0x14];
    s32 * pCurData;    // 0x14
    u8 pad_18[0x5c];
    s32 unk_74;        // 0x74
    s32 unk_78;        // 0x78
    s32 unk_7c;        // 0x7c
    s32 unk_80;        // 0x80
    s32 unk_84;        // 0x84
    s32 unk_88;        // 0x88
    u8 pad_8c[0xcc];
    s32 id;            // 0x158
    u8 pad_15c[0xc];
    Npc801E5C4C * npc; // 0x168
} Evt801E5C4C;

extern const char lbl_8033d980[];

extern s32 evtGetValue(Evt801E5C4C * evt, s32 val);
extern Part801E5C4C * npcGetPartById(Npc801E5C4C * npc, s32 id);
extern Npc801E5C4C * evtNpcNameToPtr(Evt801E5C4C * evt, const char * name);
extern f32 func_801c38b4(Npc801E5C4C * npc);
extern void * memset(void * ptr, s32 value, u32 num);
extern Npc801E5C4C * npcEntryFromSetupEnemy(s32 a, Vec3_5C4C * pos, s32 enemyId, Setup801E5C4C * setup);
extern s32 marioCheck3d(void);
extern void npcFinishFlipInstant(Npc801E5C4C * npc);
extern void spsndSFXOn_3D(const char * name, Vec3_5C4C * pos);
extern Npc801E5C4C * npcIdToPtr(s32 id);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(Npc801E5C4C * npc, s32 id);
extern Evt801E5C4C * evtEntry(void * script, s32 a, s32 b);

s32 func_801e5c4c(Evt801E5C4C * evt, s32 isFirstCall);

s32 func_801e5c4c(Evt801E5C4C * evt, s32 isFirstCall) {
    s32 partId = evtGetValue(evt, evt->pCurData[0]);
    Npc801E5C4C * npc = evt->npc;
    Npc801E5C4C * child;
    Setup801E5C4C setup;
    Setup801E5C4C * pSetup = &setup;
    s32 count;

    switch (npc->unk_49c) {
        case 0x11f:
        case 0x122:
        case 0x125:
            count = 3;
            break;
        default:
            count = 1;
            if (npc->unk_53c > 0) {
                count = 3;
            }
            break;
    }

    if (isFirstCall != 0) {
        Vec3_5C4C pos;
        Part801E5C4C * part = npcGetPartById(npc, partId);
        evtNpcNameToPtr(evt, lbl_8033d980);
        pos.x = part->pos.x;
        pos.y = part->pos.y;
        pos.z = part->pos.z;
        pos.y += 30.0f + func_801c38b4(npc);
        memset(&setup, 0, sizeof(setup));
        setup.unk_04 = 4000;
        setup.unk_08 = 4000;
        setup.unk_50 = npc->dir;
        setup.unk_54 = npc->is3D;
        setup.unk_58 = 0xffffff;
        setup.unk_5c = npc->unk_618;

        npc->unk_524 = 0;
        npc->unk_528 = 0;
        npc->unk_52c = 0;
        evt->unk_74 = 0;
        evt->unk_78 = 0;
        evt->unk_7c = 0;
        evt->unk_80 = 0;
        evt->unk_84 = 0;
        evt->unk_88 = 0;

        for (s32 i = 0; i < count; i++) {
            if (count <= 1) {
                setup.unk_14 = 0;
            } else {
                setup.unk_14 = i + 1;
            }
            switch (npc->unk_49c) {
                case 0x121:
                case 0x122:
                    child = npcEntryFromSetupEnemy(0, &pos, 0x193, pSetup);
                    break;
                case 0x124:
                case 0x125:
                    child = npcEntryFromSetupEnemy(0, &pos, 0x194, pSetup);
                    break;
                default:
                    child = npcEntryFromSetupEnemy(0, &pos, 0x8f, pSetup);
                    break;
            }

            switch (i) {
                case 0:
                    evt->unk_74 = child->unk_390;
                    evt->unk_80 = child->id;
                    npc->unk_524 = child->id;
                    break;
                case 1:
                    evt->unk_78 = child->unk_390;
                    evt->unk_84 = child->id;
                    npc->unk_528 = child->id;
                    break;
                case 2:
                    evt->unk_7c = child->unk_390;
                    evt->unk_88 = child->id;
                    npc->unk_52c = child->id;
                    break;
            }

            if (marioCheck3d() == 0) {
                child->is3D = 0;
            } else {
                child->is3D = 1;
            }
            child->unk_530 = npc->id;
            npcFinishFlipInstant(child);
            spsndSFXOn_3D(lbl_8033d980 + 7, &pos);
        }
    }

    s32 i;
    s32 done = 1;
    for (i = 0; i < count; i++) {
        s32 * pEvtId;
        switch (i) {
            case 0:
                child = npcIdToPtr(evt->unk_80);
                pEvtId = &evt->unk_74;
                break;
            case 1:
                child = npcIdToPtr(evt->unk_84);
                pEvtId = &evt->unk_78;
                break;
            case 2:
                child = npcIdToPtr(evt->unk_88);
                pEvtId = &evt->unk_7c;
                break;
        }
        if (child != NULL && *pEvtId != 0) {
            if (evtCheckID(*pEvtId) != 0) {
                done = 0;
            } else {
                *pEvtId = 0;
                Evt801E5C4C * e = evtEntry(npcGetScript(child, 1), 0, 0x20);
                e->npc = child;
                child->unk_394 = e->id;
                child->unk_42c = 0;
                child->unk_428 = 0;
            }
        }
    }

    return done ? 2 : 0;
}

}
