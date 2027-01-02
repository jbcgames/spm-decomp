#include <common.h>
#include <spm/item_data.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/msgdrv.h>
#include <spm/system.h>

extern "C" {

typedef struct {
    const char *name; // 0x00
    s32 id;           // 0x04
} Rel27050Entry;      // size 0x08

typedef struct {
    s32 f00; // 0x00
    s32 f04; // 0x04
    s32 f08; // 0x08
    s32 f0c; // 0x0c
    s32 f10; // 0x10
    s32 f14; // 0x14
} Rel27050Slot; // size 0x18

typedef struct {
    u8 f00;                // 0x00
    u8 pad01[3];           // 0x01
    u32 count;             // 0x04
    void *entries;         // 0x08
    Rel27050Slot slots[3]; // 0x0c
    u8 pad54[0x44];        // 0x54
} Rel27050Work;            // size 0x98

extern Rel27050Work *lbl_80f65660;
extern const char lbl_80cdf43c[];
extern const char *lbl_80def2c8[];

s32 func_80c6c908(const void *, const void *);

s32 func_80c6c94c(s32 mode, Rel27050Entry *out);

s32 func_80c6c94c(s32 mode, Rel27050Entry *out) {
    s32 count = 0;
    s32 i;
    MarioWork *mp = marioGetPtr();

    switch (mode) {
        case 0:
            out[count].name = msgSearch(lbl_80cdf43c);
            out[count++].id = 0;
            out[count].name = msgSearch(lbl_80cdf43c + 0xb);
            out[count++].id = 1;
            out[count].name = msgSearch(lbl_80cdf43c + 0x16);
            out[count++].id = 2;
            out[count].name = msgSearch(lbl_80cdf43c + 0x21);
            out[count++].id = 3;
            out[count].name = msgSearch(lbl_80cdf43c + 0x2c);
            out[count++].id = 4;
            out[count].name = msgSearch(lbl_80cdf43c + 0x37);
            out[count++].id = 5;
            out[count].name = NULL;
            break;

        case 1:
            if (!(lbl_80f65660->slots[0].f00 & 0x8000)) {
                out[count].name = msgSearch(lbl_80cdf43c + 0x42);
                out[count++].id = 0;
            }
            if (!(lbl_80f65660->slots[1].f00 & 0x8000)) {
                const char *msg = msgSearch(lbl_80cdf43c + 0x4e);
                out[count].name = msg;
                out[count++].id = 1;
            }
            if (!(lbl_80f65660->slots[2].f00 & 0x8000)) {
                const char *msg = msgSearch(lbl_80cdf43c + 0x5a);
                out[count].name = msg;
                out[count++].id = 2;
            }
            out[count].name = NULL;
            break;

        case 2:
            out[count].name = msgSearch(lbl_80def2c8[mp->character]);
            out[count++].id = mp->character;
            out[count].name = NULL;
            break;

        case 3:
            for (i = 0; i < 16; i++) {
                PouchCharOrPixlInfo *info = pouchGetPixlInfo(i);
                if (info->selectable != 0) {
                    out[count].name = msgSearch(itemDataTable[info->itemType].nameMsg);
                    out[count++].id = info->itemType;
                }
            }
            qqsort((char *)out, (u32)count, sizeof(Rel27050Entry), (void *)func_80c6c908);
            out[count].name = NULL;
            break;

        case 4:
            for (i = 0; i < 10; i++) {
                if (pouchGetPtr()->useItem[i] != 0) {
                    out[count].name = msgSearch(itemDataTable[pouchGetPtr()->useItem[i]].nameMsg);
                    out[count++].id = pouchGetPtr()->useItem[i];
                }
            }
            out[count].name = NULL;
            break;

        case 5:
            for (i = 0; i < 4; i++) {
                PouchCharOrPixlInfo *info = pouchGetCharInfo(i);
                if (info->selectable != 0 && mp->character != i) {
                    out[count].name = msgSearch(itemDataTable[info->itemType].nameMsg);
                    out[count++].id = i;
                }
            }
            out[count].name = NULL;
            break;
    }

    return count;
}

}
