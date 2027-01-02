#include <common.h>

extern "C" {

typedef struct EvtEntry {
    u8 pad_00[0x14];
    s32 * pCurData;
} EvtEntry;

typedef struct SelWork {
    u8 pad_00[0x54];
    u32 flags;
} SelWork;

typedef struct DefEntry {
    u8 type;
    s8 defense;
    u16 pad;
} DefEntry;

typedef struct DefTbl {
    DefEntry entries[14];
} DefTbl;

extern SelWork * lbl_80f65660;
extern const DefTbl lbl_80cddf20;
extern const DefTbl lbl_80cddf58;
extern const DefTbl lbl_80cddf90;

extern s32 evtGetValue(EvtEntry * evt, s32 arg);
extern void evtSetValue(EvtEntry * evt, s32 arg, s32 val);
extern s32 marioCalcDamageToEnemy(s32 type, s32 enemyId);

s32 func_80c6f2a8(EvtEntry * evt, s32 isFirstCall);

static inline s32 getDefense(s32 enemyIdx, s32 attackType) {
    DefTbl t0 = lbl_80cddf20;
    DefTbl t1 = lbl_80cddf58;
    DefTbl t2 = lbl_80cddf90;
    DefEntry * tbls[3];
    tbls[0] = t0.entries;
    tbls[1] = t1.entries;
    tbls[2] = t2.entries;
    DefEntry * p = tbls[enemyIdx];
    while (p->type != 0) {
        if (p->type == attackType) {
            break;
        }
        p++;
    }
    return p->defense;
}

s32 func_80c6f2a8(EvtEntry * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    s32 enemyIdx = evtGetValue(evt, args[0]);
    s32 attack = evtGetValue(evt, args[1]);
    s32 enemyType = enemyIdx + 0x144;
    s32 dmg;

    switch (attack) {
        case 0:
        case 4:
        case 15: {
            s32 atk = marioCalcDamageToEnemy(attack, enemyType);
            if (lbl_80f65660->flags & 0x100) {
                atk *= 2;
            }
            dmg = atk - getDefense(enemyIdx, 2);
            break;
        }

        case 20: {
            s32 atk = marioCalcDamageToEnemy(20, enemyType) * 2;
            if (lbl_80f65660->flags & 0x100) {
                atk *= 2;
            }
            dmg = atk - getDefense(enemyIdx, 0x11);
            break;
        }

        case 1: {
            s32 atk = marioCalcDamageToEnemy(attack, enemyType);
            if (lbl_80f65660->flags & 0x100) {
                atk *= 2;
            }
            dmg = atk - getDefense(enemyIdx, 1);
            break;
        }

        case 13: {
            s32 atk = marioCalcDamageToEnemy(attack, enemyType) * 2;
            if (lbl_80f65660->flags & 0x100) {
                atk *= 2;
            }
            dmg = atk - getDefense(enemyIdx, 5);
            break;
        }

        case 100:
            dmg = 5 - getDefense(enemyIdx, 0xb);
            break;

        case 101:
            dmg = 8 - getDefense(enemyIdx, 0xc);
            break;

        case 105:
            dmg = 6 - getDefense(enemyIdx, 0xc);
            break;

        case 106:
            dmg = 8 - getDefense(enemyIdx, 0xc);
            break;

        case 102:
            dmg = 12 - getDefense(enemyIdx, 0xd);
            break;

        case 103:
        case 107:
            dmg = 20 - getDefense(enemyIdx, 0xe);
            break;

        case 104:
            dmg = 15 - getDefense(enemyIdx, 7);
            break;

        case 108: {
            s32 atk = marioCalcDamageToEnemy(attack, enemyType) / 2;
            if (lbl_80f65660->flags & 0x100) {
                atk *= 2;
            }
            dmg = atk - getDefense(enemyIdx, 2);
            break;
        }
    }

    if (dmg < 0) {
        dmg = 0;
    }
    evtSetValue(evt, args[2], dmg);
    return 2;
}

}
