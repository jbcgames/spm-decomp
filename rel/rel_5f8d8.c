#include <common.h>

extern "C" {

typedef struct ScoreEntry {
    s32 f00;
    s32 score;
    u64 f08;
    u8 f10;
} ScoreEntry;

typedef struct PouchScoreWork {
    u8 pad_00[0x368];
    ScoreEntry scores[4][5];
} PouchScoreWork;

PouchScoreWork * pouchGetPtr(void);
void func_80ca51d4(s32 gameId, s32 param2, s32 score);

void func_80ca51d4(s32 gameId, s32 param2, s32 score) {
    PouchScoreWork * pouch = pouchGetPtr();
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        if (pouch->scores[gameId][i].score <= score) {
            break;
        }
    }

    if (i < 5) {
        for (j = 4; j > i; j--) {
            pouch->scores[gameId][j] = pouch->scores[gameId][j - 1];
        }
        pouch->scores[gameId][i].f00 = param2;
        pouch->scores[gameId][i].score = score;
        pouch->scores[gameId][i].f08 = 0;
        pouch->scores[gameId][i].f10 = 0;
    }
}

}
