#include <common.h>
#include <msl/string.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

typedef struct ScoreEntry {
    s32 f00;
    s32 score;
    s64 f08;
    bool f10;
} ScoreEntry;

typedef struct PouchScoreWork {
    u8 pad_00[0x368];
    ScoreEntry scores[4][5];
} PouchScoreWork;

typedef struct DispScoreEntry {
    s32 f00;
    s32 score;
    s64 f08;
    bool f10;
    u8 pad_11[3];
    s32 delay;
    f32 t;
    u32 pad_1c;
} DispScoreEntry;

typedef struct ScoreWork {
    s32 state;
    s32 gameId;
    void * file;
    u32 pad_0c;
    DispScoreEntry entries[5];
    s32 newRank;
    f32 t;
} ScoreWork;

typedef struct SpMarioScore {
    u32 f00;
    s32 f04;
    u8 pad_08[0x3c];
    char mapName[0x20];
} SpMarioScore;

extern ScoreWork * lbl_80f65be8;
extern SpMarioScore * gp;
extern const s32 lbl_80cf4808[];
extern char lbl_80cf48d4[];
extern const f32 lbl_80cf49c0[];

void * __memAlloc(s32 heap, u32 size);
void __memFree(s32 heap, void * ptr);
PouchScoreWork * pouchGetPtr(void);
void func_80ca51d4(s32 gameId, s32 param2, s32 score);
const char * getSpmarioDVDRoot(void);
s32 fileAsyncf(s32 heap, s32 flags, const char * fmt, ...);
void * fileAllocf(s32 heap, const char * fmt, ...);
void fileFree(void * file);
u32 spsndSFXOn(const char * name);
void dispEntry(s32 camId, s32 renderMode, f32 order, void * cb, void * param);
void func_80ca4720(s32 camId, void * param);
u32 wpadGetButtonsPressed(s32 chan);

s32 func_80ca53a0(EvtEntry * entry, s32 firstCall);

s32 func_80ca53a0(EvtEntry * entry, s32 firstCall) {
    EvtScriptCode * args = entry->pCurData;
    s32 gameId = evtGetValue(entry, args[0]);
    s32 charId = evtGetValue(entry, args[1]);
    s32 score = evtGetValue(entry, args[2]);
    s32 isNew = evtGetValue(entry, args[3]);
    f32 dt = (f32)gp->f04 / lbl_80cf49c0[0x48 / 4];

    if (score > 9999999) {
        score = 9999999;
    }

    if (firstCall) {
        s32 i;
        lbl_80f65be8 = (ScoreWork *)__memAlloc(1, sizeof(ScoreWork));
        memset(lbl_80f65be8, 0, sizeof(ScoreWork));

        for (i = 0; i < 8; i++) {
            if (evtGetValue(NULL, (s32)0xf5de0180) >= lbl_80cf4808[i] &&
                evtGetValue(NULL, (s32)0xf8405d27 + i) == 0) {
                switch (i) {
                    case 0:
                        func_80ca51d4(0, 4, 500000);
                        func_80ca51d4(0, 5, 100000);
                        func_80ca51d4(0, 6, 300000);
                        func_80ca51d4(0, 9, 200000);
                        func_80ca51d4(0, 10, 400000);
                        func_80ca51d4(1, 4, 500000);
                        func_80ca51d4(1, 5, 100000);
                        func_80ca51d4(1, 7, 300000);
                        func_80ca51d4(1, 8, 400000);
                        func_80ca51d4(1, 10, 200000);
                        func_80ca51d4(2, 4, 500000);
                        func_80ca51d4(2, 5, 100000);
                        func_80ca51d4(2, 6, 400000);
                        func_80ca51d4(2, 8, 200000);
                        func_80ca51d4(2, 9, 300000);
                        func_80ca51d4(3, 4, 700000);
                        func_80ca51d4(3, 5, 100000);
                        func_80ca51d4(3, 6, 500000);
                        func_80ca51d4(3, 8, 300000);
                        func_80ca51d4(3, 11, 1000000);
                        break;
                    case 3:
                        func_80ca51d4(1, 11, 550000);
                        break;
                    case 4:
                        func_80ca51d4(0, 4, 700000);
                        func_80ca51d4(1, 4, 700000);
                        func_80ca51d4(2, 4, 700000);
                        break;
                    case 6:
                        func_80ca51d4(1, 11, 800000);
                        break;
                    case 7:
                        func_80ca51d4(0, 5, 900000);
                        func_80ca51d4(0, 6, 600000);
                        func_80ca51d4(1, 5, 900000);
                        func_80ca51d4(1, 6, 600000);
                        func_80ca51d4(2, 5, 900000);
                        func_80ca51d4(2, 6, 600000);
                        func_80ca51d4(3, 5, 1900000);
                        func_80ca51d4(3, 6, 1500000);
                        break;
                }
                evtSetValue(NULL, (s32)0xf8405d27 + i, 1);
            }
        }

        if (strcmp(gp->mapName, lbl_80cf48d4 + 0x11) != 0 &&
            score < pouchGetPtr()->scores[gameId][4].score) {
            __memFree(1, lbl_80f65be8);
            return 2;
        }
    }

    switch (lbl_80f65be8->state) {
        case 0:
            if (fileAsyncf(4, 0, lbl_80cf48d4 + 0x18, getSpmarioDVDRoot()) != 0) {
                PouchScoreWork * pouch;
                s32 i;

                lbl_80f65be8->file = fileAllocf(4, lbl_80cf48d4 + 0x18, getSpmarioDVDRoot());
                lbl_80f65be8->gameId = gameId;
                lbl_80f65be8->newRank = -1;

                pouch = pouchGetPtr();
                for (i = 0; i < 5; i++) {
                    lbl_80f65be8->entries[i].f00 = pouch->scores[gameId][i].f00;
                    lbl_80f65be8->entries[i].score = pouch->scores[gameId][i].score;
                    lbl_80f65be8->entries[i].f08 = pouch->scores[gameId][i].f08;
                    lbl_80f65be8->entries[i].f10 = pouch->scores[gameId][i].f10;
                }

                for (i = 0; i < 5; i++) {
                    if (lbl_80f65be8->entries[i].score <= score) {
                        break;
                    }
                }

                if (i < 5) {
                    lbl_80f65be8->newRank = i;
                    for (i = 4; i > lbl_80f65be8->newRank; i--) {
                        lbl_80f65be8->entries[i].f00 = lbl_80f65be8->entries[i - 1].f00;
                        lbl_80f65be8->entries[i].score = lbl_80f65be8->entries[i - 1].score;
                        lbl_80f65be8->entries[i].f08 = lbl_80f65be8->entries[i - 1].f08;
                        lbl_80f65be8->entries[i].f10 = lbl_80f65be8->entries[i - 1].f10;
                    }
                    lbl_80f65be8->entries[lbl_80f65be8->newRank].f00 = charId;
                    lbl_80f65be8->entries[lbl_80f65be8->newRank].score = score;
                    lbl_80f65be8->entries[lbl_80f65be8->newRank].f08 = OSGetTime();
                    lbl_80f65be8->entries[lbl_80f65be8->newRank].f10 = (isNew != 0);

                    for (i = 0; i < 5; i++) {
                        pouch->scores[gameId][i].f00 = lbl_80f65be8->entries[i].f00;
                        pouch->scores[gameId][i].score = lbl_80f65be8->entries[i].score;
                        pouch->scores[gameId][i].f08 = lbl_80f65be8->entries[i].f08;
                        pouch->scores[gameId][i].f10 = lbl_80f65be8->entries[i].f10;
                    }
                }

                lbl_80f65be8->entries[0].delay = 0;
                lbl_80f65be8->entries[0].t = lbl_80cf49c0[0x04 / 4];
                lbl_80f65be8->entries[1].delay = 10;
                lbl_80f65be8->entries[1].t = lbl_80cf49c0[0x04 / 4];
                lbl_80f65be8->entries[2].delay = 20;
                lbl_80f65be8->entries[2].t = lbl_80cf49c0[0x04 / 4];
                lbl_80f65be8->entries[3].delay = 30;
                lbl_80f65be8->entries[3].t = lbl_80cf49c0[0x04 / 4];
                lbl_80f65be8->entries[4].delay = 40;
                lbl_80f65be8->entries[4].t = lbl_80cf49c0[0x04 / 4];
                lbl_80f65be8->state++;
            }
            break;

        case 1: {
            s32 i;
            for (i = 0; i < 5; i++) {
                if (lbl_80f65be8->entries[i].delay != 0) {
                    lbl_80f65be8->entries[i].delay--;
                } else {
                    lbl_80f65be8->entries[i].t += lbl_80cf49c0[0xb8 / 4] * dt;
                    if (lbl_80f65be8->entries[i].t > lbl_80cf49c0[0x24 / 4]) {
                        lbl_80f65be8->entries[i].t = lbl_80cf49c0[0x24 / 4];
                    }
                }
            }
            lbl_80f65be8->t += lbl_80cf49c0[0xb8 / 4] * dt;
            if (lbl_80f65be8->t > lbl_80cf49c0[0x24 / 4]) {
                lbl_80f65be8->t = lbl_80cf49c0[0x24 / 4];
            }
            if (lbl_80cf49c0[0x24 / 4] == lbl_80f65be8->entries[4].t) {
                lbl_80f65be8->state++;
                if (lbl_80f65be8->newRank == 0) {
                    spsndSFXOn(lbl_80cf48d4 + 0x28);
                }
            }
            dispEntry(0xb, 4, lbl_80cf49c0[0x04 / 4], (void *)func_80ca4720, NULL);
            break;
        }

        case 2:
            if (wpadGetButtonsPressed(0) & 0xb00) {
                lbl_80f65be8->entries[0].delay = 0;
                lbl_80f65be8->entries[1].delay = 10;
                lbl_80f65be8->entries[2].delay = 20;
                lbl_80f65be8->entries[3].delay = 30;
                lbl_80f65be8->entries[4].delay = 40;
                lbl_80f65be8->state++;
            }
            dispEntry(0xb, 4, lbl_80cf49c0[0x04 / 4], (void *)func_80ca4720, NULL);
            break;

        case 3: {
            s32 i;
            for (i = 0; i < 5; i++) {
                if (lbl_80f65be8->entries[i].delay != 0) {
                    lbl_80f65be8->entries[i].delay--;
                } else {
                    lbl_80f65be8->entries[i].t += lbl_80cf49c0[0xb8 / 4] * dt;
                    if (lbl_80f65be8->entries[i].t > lbl_80cf49c0[0x70 / 4]) {
                        lbl_80f65be8->entries[i].t = lbl_80cf49c0[0x70 / 4];
                    }
                }
            }
            lbl_80f65be8->t += lbl_80cf49c0[0xb8 / 4] * dt;
            if (lbl_80f65be8->t > lbl_80cf49c0[0x70 / 4]) {
                lbl_80f65be8->t = lbl_80cf49c0[0x70 / 4];
            }
            if (lbl_80cf49c0[0x70 / 4] == lbl_80f65be8->entries[4].t) {
                fileFree(lbl_80f65be8->file);
                __memFree(1, lbl_80f65be8);
                return 2;
            }
            dispEntry(0xb, 4, lbl_80cf49c0[0x04 / 4], (void *)func_80ca4720, NULL);
            break;
        }
    }

    return 0;
}

}
