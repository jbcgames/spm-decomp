#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

typedef struct Rel2d004Entry {
    u8 pad_00[0xc];
    u32 flags;
    s32 timer;
    u32 unk_14;
} Rel2d004Entry;

extern Rel2d004Entry * lbl_80f65660;
extern char lbl_80cdf43c[];

s32 func_80c72900(EvtEntry * entry);

s32 func_80c72900(EvtEntry * entry) {
    EvtScriptCode * args = entry->pCurData;
    s32 idx = evtGetValue(entry, args[0]);

    if (lbl_80f65660[idx].flags & 0x8000) {
        evtSetValue(entry, args[1], 0);
        return 2;
    }

    if (lbl_80f65660[idx].timer == 0) {
        evtSetValue(entry, args[1], 0);
        return 2;
    }

    lbl_80f65660[idx].timer--;
    if (lbl_80f65660[idx].timer > 0) {
        evtSetValue(entry, args[1], 0);
        return 2;
    }

    if (lbl_80f65660[idx].flags & 3) {
        lbl_80f65660[idx].flags &= ~1;
        lbl_80f65660[idx].flags &= ~2;
        evtSetValue(entry, args[1], (s32)(lbl_80cdf43c + 0x1a2));
        return 2;
    }

    if (lbl_80f65660[idx].flags & 4) {
        lbl_80f65660[idx].flags &= ~4;
        evtSetValue(entry, args[1], (s32)(lbl_80cdf43c + 0x1b3));
        return 2;
    }

    evtSetValue(entry, args[1], 0);
    return 2;
}

}
