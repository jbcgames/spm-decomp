#include <common.h>

extern "C" {

typedef struct Npc80232D80 Npc80232D80;

typedef struct Part80232D80 {
    u16 id;                   // 0x00
    u8 pad_02[0x2];
    s32 prio;                 // 0x04
    u8 pad_08[0x380];
    Npc80232D80 * npc;        // 0x388
    u8 pad_38c[0x4];
    struct Part80232D80 * next; // 0x390
} Part80232D80;

struct Npc80232D80 {
    u8 pad_00[0x8];
    u32 flags08;         // 0x08
    u8 pad_0c[0x2ec];
    s32 unk_2f8;         // 0x2f8
    u8 pad_2fc[0x1a0];
    s32 unk_49c;         // 0x49c
    u8 pad_4a0[0x274];
    Part80232D80 * parts; // 0x714
    u8 pad_718[0x30];
}; // size 0x748

typedef struct NpcWork80232D80 {
    u8 pad_00[0x4];
    s32 num;            // 0x04
    Npc80232D80 * npcs; // 0x08
} NpcWork80232D80;

typedef struct Evt80232D80 {
    u8 pad_00[0x14];
    s32 * pCurData;     // 0x14
    u8 pad_18[0x150];
    Npc80232D80 * npc;  // 0x168
} Evt80232D80;

extern s32 evtGetValue(Evt80232D80 * evt, s32 expr);
extern void evtSetValue(Evt80232D80 * evt, s32 expr, s32 val);
extern Part80232D80 * npcGetPartById(Npc80232D80 * npc, s32 id);
extern NpcWork80232D80 * npcGetWorkPtr(void);
extern s32 func_801b0ed4(s32 flag, Part80232D80 * a, Part80232D80 * b);
extern void func_801c65e8(Npc80232D80 * npc, Part80232D80 * part, s32 a, s32 b, s32 c, s32 d);

s32 func_80232d80(Evt80232D80 * evt);

s32 func_80232d80(Evt80232D80 * evt) {
    s32 * args = evt->pCurData;
    s32 mode = evtGetValue(evt, args[0]);
    s32 flag = evtGetValue(evt, args[1]);
    s32 outVar = args[2];
    Npc80232D80 * self = evt->npc;
    Part80232D80 * selfPart = npcGetPartById(self, 1);
    NpcWork80232D80 * wp = npcGetWorkPtr();

    Npc80232D80 * npc = wp->npcs;
    s32 i;
    Part80232D80 * bestPart = NULL;
    s32 bestPrio = -1;
    s32 hit5 = 0;

    for (i = 0; i < wp->num; i++, npc++) {
        if ((npc->flags08 & 1) && npc->unk_49c == 0x147 && npc->unk_2f8 == 1) {
            Part80232D80 * p;
            s32 f = 0;
            if (flag == 1) {
                f = 1;
            }
            for (p = npc->parts; p != NULL; p = p->next) {
                if (func_801b0ed4(f, selfPart, p) != 0) {
                    if (p->id == 5) {
                        hit5 = 1;
                    }
                    if (p->prio > bestPrio) {
                        bestPrio = p->prio;
                        bestPart = p;
                    }
                }
            }
            if (bestPart != NULL) {
                if (mode == 0) {
                    switch (bestPart->id) {
                        case 2:
                        case 3:
                        case 4:
                            func_801c65e8(self, npcGetPartById(bestPart->npc, 2), 0, 4, 0x04000000, 0);
                            break;
                    }
                    evtSetValue(evt, outVar, 1);
                    return 2;
                } else if (hit5 != 0) {
                    evtSetValue(evt, outVar, 1);
                    return 2;
                }
            }
        }
    }

    npc = wp->npcs;
    bestPrio = -1;
    bestPart = NULL;
    for (i = 0; i < wp->num; i++, npc++) {
        if ((npc->flags08 & 1) && npc->unk_49c == 0x148 && npc->unk_2f8 == 1) {
            s32 f = 0;
            if (flag == 1) {
                f = 1;
            }
            for (Part80232D80 * p = npc->parts; p != NULL; p = p->next) {
                if (func_801b0ed4(f, selfPart, p) != 0) {
                    if (p->prio > bestPrio) {
                        bestPrio = p->prio;
                        bestPart = p;
                    }
                }
            }
            if (bestPart != NULL) {
                evtSetValue(evt, outVar, 2);
                return 2;
            }
        }
    }

    evtSetValue(evt, outVar, 0);
    return 2;
}

}
