#include <common.h>

extern "C" {

typedef struct Rel59118Evt {
    u8 pad_00[0x14];
    s32 * lwData;
} Rel59118Evt;

typedef struct Rel59118Gp {
    u8 pad_00[0xf8];
    s64 time;
} Rel59118Gp;

typedef struct Rel59118NpcEntry {
    u8 pad_00[0x08];
    u32 flag08;
    u32 flag0c;
    u8 pad_10[0x34];
    s32 f44;
    u8 pad_48[0x700];
} Rel59118NpcEntry;

typedef struct Rel59118NpcWork {
    u32 flags;
    s32 count;
    Rel59118NpcEntry * entries;
} Rel59118NpcWork;

extern Rel59118Gp * gp;
extern u8 * lbl_80f65bd0;
extern s32 lbl_80f65bd4;
extern s32 lbl_80f65bd8;
extern const f32 lbl_80cf30a8[];

s32 evtGetValue(Rel59118Evt * evt, s32 var);
Rel59118NpcWork * npcGetWorkPtr(void);
s32 func_80ca70ac(void * p1, f32 * p2);
void evtStopID(s32 id);
void evtStartID(s32 id);
void func_80043b90(s32 id);
void func_80043ca4(s32 id);
void func_80ca3a08(void * p1, f32 dt);
void func_80ca3c50(void * p1, f32 dt);
void func_801c8d54(void * p1);
void dispEntry(s32 camId, s32 renderMode, f32 order, void * cb, void * param);
void func_80ca435c(s32 camId, void * param);
void func_80ca69e4(void * p1, f32 dt);
u8 * marioGetPtr(void);
void func_80ca6c14(void * p1);
void func_80ca8080(void * p1);
void __memFree(s32 heap, void * ptr);
s32 irand(s32 max);
void * npcGetPartById(void * npc, s32 id);

s32 func_80c9ea14(Rel59118Evt * evt, s32 isFirstCall);
s32 func_80c9edb8(Rel59118Evt * evt, s32 isFirstCall);
void func_80c9ee4c(s32 mode, s32 * out, s32 count);
s32 func_80c9f368(u8 * a, u8 * b);

s32 func_80c9ea14(Rel59118Evt * evt, s32 isFirstCall) {
    s32 evtId = evtGetValue(evt, evt->lwData[0]);
    if (lbl_80f65bd0 == NULL) {
        return 2;
    }

    if (isFirstCall) {
        lbl_80f65bd8 = 0;
    }

    (*(s32 *)(lbl_80f65bd0 + 0x14))++;
    {
        u8 * w = lbl_80f65bd0;
        s64 diff = gp->time - *(s64 *)(w + 0x20);
        *(s64 *)(w + 0x18) = diff;
        *(s64 *)(w + 0x20) = gp->time;
        *(f32 *)(w + 0x28) = lbl_80cf30a8[0x18 / 4] *
            (f32)((diff * 8000) / (((*(u32 *)0x800000f8) / 4) / 125000));
    }
    *(f32 *)(lbl_80f65bd0 + 0x28) *= lbl_80cf30a8[0x1c / 4];

    {
        Rel59118NpcWork * npcWork = npcGetWorkPtr();
        s32 prevState = *(s32 *)(lbl_80f65bd0 + 0xc40);

        if (func_80ca70ac(lbl_80f65bd0 + 0xc3c, (f32 *)(lbl_80f65bd0 + 0x28))) {
            lbl_80f65bd8 = 1;
        }

        if (prevState != *(s32 *)(lbl_80f65bd0 + 0xc40)) {
            if (*(s32 *)(lbl_80f65bd0 + 0xc40) != 0) {
                Rel59118NpcEntry * ent;
                s32 i;
                evtStopID(evtId);
                npcGetWorkPtr()->flags |= 1;
                for (i = 0, ent = npcWork->entries; i < npcWork->count; i++, ent++) {
                    if (ent->flag08 & 1) {
                        ent->flag0c |= 0x40;
                        func_80043b90(ent->f44);
                    }
                }
            } else {
                Rel59118NpcEntry * ent;
                s32 i;
                npcGetWorkPtr()->flags &= ~1;
                evtStartID(evtId);
                for (i = 0, ent = npcWork->entries; i < npcWork->count; i++, ent++) {
                    if (ent->flag08 & 1) {
                        ent->flag0c &= ~0x40;
                        func_80043ca4(ent->f44);
                    }
                }
            }
        }
    }

    func_80ca3a08(lbl_80f65bd0 + 0xcc, *(f32 *)(lbl_80f65bd0 + 0x28));
    func_80ca3c50(lbl_80f65bd0 + 0x2f0, *(f32 *)(lbl_80f65bd0 + 0x28));

    {
        s32 idx = *(s32 *)(lbl_80f65bd0 + 0xc0);
        if (*(u8 **)(lbl_80f65bd0 + 0xb8 + idx * 4) != NULL) {
            s32 i;
            for (i = 0; i < *(s32 *)(lbl_80f65bd0 + 0xb4); i++) {
                u8 * npc = *(u8 **)(lbl_80f65bd0 + 0x3c + i * 4);
                if (npc != NULL) {
                    if (*(f32 *)(npc + 0x2a0) < *(f32 *)(*(u8 **)(lbl_80f65bd0 + 0xb8 + idx * 4) + 0x2a0) - lbl_80cf30a8[0x20 / 4] ||
                        *(s32 *)(npc + 0x408) != 0) {
                        *(f32 *)(npc + 0x2a0) = *(f32 *)(*(u8 **)(lbl_80f65bd0 + 0xb8 + idx * 4) + 0x2a0) - lbl_80cf30a8[0x20 / 4];
                        *(f32 *)(*(u8 **)(lbl_80f65bd0 + 0x3c + i * 4) + 0x2a4) = lbl_80cf30a8[0x24 / 4];
                        func_801c8d54(*(u8 **)(lbl_80f65bd0 + 0x3c + i * 4));
                        *(f32 *)(*(u8 **)(lbl_80f65bd0 + 0x3c + i * 4) + 0x3b8) = lbl_80cf30a8[0x04 / 4];
                        *(f32 *)(*(u8 **)(lbl_80f65bd0 + 0x3c + i * 4) + 0x3bc) = lbl_80cf30a8[0x04 / 4];
                    }
                }
            }
        }
    }

    *(s32 *)(lbl_80f65bd0 + 0xc84) = *(s32 *)(lbl_80f65bd0 + 0x30);
    dispEntry(0xb, 4, lbl_80cf30a8[0x04 / 4], (void *)func_80ca435c, lbl_80f65bd0 + 0xc78);
    func_80ca69e4(lbl_80f65bd0 + 0x46c, *(f32 *)(lbl_80f65bd0 + 0x28));
    return 0;
}

s32 func_80c9edb8(Rel59118Evt * evt, s32 isFirstCall) {
    u8 * mario;
    (void)evt;
    mario = marioGetPtr();
    if (isFirstCall) {
        return 0;
    }

    lbl_80f65bd4 = *(s32 *)(lbl_80f65bd0 + 0x2f0);
    func_80ca6c14(lbl_80f65bd0 + 0x46c);
    func_80ca8080(lbl_80f65bd0 + 0xc3c);
    __memFree(1, lbl_80f65bd0);
    lbl_80f65bd0 = NULL;
    *(u32 *)(mario + 0x08) &= ~1;
    return 2;
}

void func_80c9ee4c(s32 mode, s32 * out, s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        out[i] = 0;
    }

    switch (mode) {
        case 2:
            irand(1);
            out[1] = irand(1) + 1;
            break;
        case 3:
            switch (irand(3)) {
                case 0: out[1] = 1; out[2] = 2; break;
                case 1: out[1] = 1; out[2] = 3; break;
                case 2: out[1] = 2; out[2] = 3; break;
                case 3: out[1] = 2; out[2] = 4; break;
            }
            break;
        case 4:
            switch (irand(6)) {
                case 0: out[1] = 1; out[2] = 2; out[3] = 3; break;
                case 1: out[1] = 1; out[2] = 2; out[3] = 5; break;
                case 2: out[1] = 1; out[2] = 3; out[3] = 4; break;
                case 3: out[1] = 1; out[2] = 3; out[3] = 5; break;
                case 4: out[1] = 2; out[2] = 3; out[3] = 4; break;
                case 5: out[1] = 2; out[2] = 4; out[3] = 5; break;
                case 6: out[1] = 2; out[2] = 4; out[3] = 6; break;
            }
            break;
        case 5:
            switch (irand(11)) {
                case 0:  out[1] = 1; out[2] = 2; out[3] = 3; out[4] = 4; break;
                case 1:  out[1] = 1; out[2] = 2; out[3] = 3; out[4] = 5; break;
                case 2:  out[1] = 1; out[2] = 2; out[3] = 4; out[4] = 5; break;
                case 3:  out[1] = 1; out[2] = 2; out[3] = 4; out[4] = 6; break;
                case 4:  out[1] = 1; out[2] = 3; out[3] = 4; out[4] = 5; break;
                case 5:  out[1] = 1; out[2] = 3; out[3] = 5; out[4] = 6; break;
                case 6:  out[1] = 2; out[2] = 3; out[3] = 4; out[4] = 5; break;
                case 7:  out[1] = 2; out[2] = 3; out[3] = 4; out[4] = 6; break;
                case 8:  out[1] = 2; out[2] = 3; out[3] = 5; out[4] = 6; break;
                case 9:  out[1] = 2; out[2] = 4; out[3] = 5; out[4] = 6; break;
                case 10: out[1] = 2; out[2] = 4; out[3] = 6; out[4] = 7; break;
                case 11: out[1] = 2; out[2] = 4; out[3] = 6; out[4] = 8; break;
            }
            break;
        default:
            for (i = 0; i < count; i++) {
                out[i] = i;
            }
            break;
    }
}

s32 func_80c9f368(u8 * a, u8 * b) {
    f32 f31 = lbl_80cf30a8[0x04 / 4];
    f32 f30 = lbl_80cf30a8[0x28 / 4] + f31;
    s32 rank;

    if (*(f32 *)(b + 0x2a0) < *(f32 *)(a + 0x2a0) + f31) {
        return -1;
    }
    if (*(f32 *)(b + 0x2a0) >= *(f32 *)(a + 0x2a0) + f30) {
        return 0;
    }

    npcGetPartById(a, 2);
    if (*(s32 *)(a + 0x10c) != 0x13) {
        return 0;
    }

    rank = 5 - (s32)((*(f32 *)(b + 0x2a0) - (*(f32 *)(a + 0x2a0) + f31)) / ((f30 - f31) / lbl_80cf30a8[0x2c / 4]));
    if (rank <= 0) {
        rank = 1;
    }
    *(s32 *)(lbl_80f65bd0 + 0xc8c) = rank;
    return rank;
}

}
