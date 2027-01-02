#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

typedef struct Names4 {
    const char * a[4];
} Names4;

typedef struct Vals4 {
    s32 a[4];
} Vals4;

extern Names4 lbl_80cd2028;
extern Vals4 lbl_80cd2038;

void * mobjNameToPtr(const char * name);

s32 func_80c67510(EvtEntry * entry);

s32 func_80c67510(EvtEntry * entry) {
    EvtScriptCode * args = entry->pCurData;
    Names4 names = lbl_80cd2028;
    Vals4 vals = lbl_80cd2038;
    s32 i;

    for (i = 0; i < 4; i++) {
        u8 * mobj = (u8 *)mobjNameToPtr(names.a[i]);
        if (*(s32 *)(mobj + 0x230) != vals.a[i]) {
            evtSetValue(entry, args[0], 0);
            return 2;
        }
    }

    evtSetValue(entry, args[0], 1);
    return 2;
}

}
