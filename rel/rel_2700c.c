#include <common.h>

extern "C" {

typedef struct {
    u8 pad00[0x2a];
    u16 sortKey;
} Rel2700cItemData; // size 0x2c

extern Rel2700cItemData itemDataTable[];

s32 func_80c6c908(const void *a, const void *b);

s32 func_80c6c908(const void *a, const void *b) {
    u16 kb = itemDataTable[((const s32 *)b)[1]].sortKey;
    u16 ka = itemDataTable[((const s32 *)a)[1]].sortKey;
    if (ka > kb) {
        return 1;
    }
    if (ka < kb) {
        return -1;
    }
    return 0;
}

}
