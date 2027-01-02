#include <common.h>

extern "C" {

typedef struct Npc80228A20 {
    u8 pad_00[0x49c];
    s32 unk_49c; // 0x49c
    u8 pad_4a0[0x70];
    s32 unk_510; // 0x510
} Npc80228A20;

typedef struct Part80228A20 {
    u16 id;            // 0x00
    u8 pad_02[0x386];
    Npc80228A20 * npc; // 0x388
} Part80228A20;

typedef struct Entry80228A20 {
    u16 flags;             // 0x00 (0x2e4)
    u8 pad_02[0x2];
    s32 state;             // 0x04 (0x2e8)
    u8 pad_08[0xd4];
    Part80228A20 * parts[15]; // 0xdc
    u32 sfx;               // 0x118
    u8 pad_11c[0x4];
} Entry80228A20; // size 0x120

typedef struct Work80228A20 {
    u16 flags;                // 0x00
    u8 pad_02[0x2e2];
    Entry80228A20 entries[3]; // 0x2e4
} Work80228A20;

typedef struct Evt80228A20 {
    u8 pad_00[0x14];
    s32 * pCurData; // 0x14
} Evt80228A20;

extern Work80228A20 * lbl_805aea10;

extern s32 evtGetValue(Evt80228A20 * evt, s32 expr);
extern Npc80228A20 * evtNpcNameToPtr_NoAssert(Evt80228A20 * evt, const char * name);
extern Npc80228A20 * npcIdToPtr(s32 id);
extern void func_801c23b0(Npc80228A20 * npc, s32 partId);
extern void spsndSFXOff(u32 sfx);

s32 func_80228a20(Evt80228A20 * evt);

s32 func_80228a20(Evt80228A20 * evt) {
    s32 * args = evt->pCurData;
    const char * name = (const char *)evtGetValue(evt, args[0]);
    s32 mode = evtGetValue(evt, args[1]);
    Npc80228A20 * target = evtNpcNameToPtr_NoAssert(evt, name);
    s32 i;

    if ((lbl_805aea10->flags & 0x10) == 0) {
        return 2;
    }

    for (i = 0; i < 3; i++) {
        if (lbl_805aea10->entries[i].state > 0 && lbl_805aea10->entries[i].state < 3) {
            lbl_805aea10->entries[i].state = 3;
        }
    }

    if (mode == 0) {
        if ((target == NULL) ? true : (target->unk_49c != 0x13f)) {
            for (i = 0; i < 3; i++) {
                Npc80228A20 * n = npcIdToPtr((i + 10) | 0x10000000);
                if (n != NULL && n == target) {
                    s32 j;
                    Entry80228A20 * e = &lbl_805aea10->entries[i];
                    e->state = 0;
                    target->unk_510 = 0;
                    for (j = 0; j < 15; j++) {
                        if (e->parts[j] != NULL) {
                            func_801c23b0(e->parts[j]->npc, e->parts[j]->id);
                            e->parts[j] = NULL;
                        }
                    }
                    if (e->sfx != 0xffffffff) {
                        spsndSFXOff(e->sfx);
                        e->sfx = 0xffffffff;
                    }
                }
            }
        }
    } else {
        if ((target == NULL) ? true : (target->unk_49c != 0x13f)) {
            for (i = 0; i < 3; i++) {
                Npc80228A20 * n = npcIdToPtr((i + 10) | 0x10000000);
                if (n != NULL) {
                    s32 j;
                    Entry80228A20 * e = &lbl_805aea10->entries[i];
                    if (n == target) {
                        e->state = 0;
                        target->unk_510 = 0;
                        for (j = 0; j < 15; j++) {
                            if (e->parts[j] != NULL) {
                                func_801c23b0(e->parts[j]->npc, e->parts[j]->id);
                                e->parts[j] = NULL;
                            }
                        }
                        if (e->sfx != 0xffffffff) {
                            spsndSFXOff(e->sfx);
                            e->sfx = 0xffffffff;
                        }
                        e->flags |= 2;
                    } else if (e->state == 2 || e->state == 3) {
                        e->state = 4;
                    }
                }
            }
        }
    }

    return 2;
}

}
