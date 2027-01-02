#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {
extern u8 lbl_80d9a7e0[];
extern u8 itemDataTable[];
s32 func_8003bc78(void *, s32, s32);
s32 func_8003c8a8(s32);
void func_8003c90c(s32);
void spsndSFXOn(const char *);
void hudUnhideAlt(void);
void hudUnhide(void);
const char *msgSearch(const char *);
s32 func_80c5c004(EvtEntry *evt, bool isFirstCall);

s32 func_80c5c004(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 id;

    if (isFirstCall) {
        *(s32 *)((u8 *)evt + 0x74) = func_8003bc78(lbl_80d9a7e0, 0, 3);
        spsndSFXOn("SFX_SYS_MENU_OPEN1");
        hudUnhideAlt();
    }

    id = func_8003c8a8(*(s32 *)((u8 *)evt + 0x74));
    if (id == 0) {
        return 0;
    }

    func_8003c90c(*(s32 *)((u8 *)evt + 0x74));
    hudUnhide();

    if (id == -1) {
        evtSetValue(evt, args[0], -1);
        evtSetValue(evt, args[1], -1);
        evtSetValue(evt, args[2], -1);
        evtSetValue(evt, args[3], -1);
    } else {
        evtSetValue(evt, args[0], id);
        evtSetValue(evt, args[1], (s32)msgSearch(*(const char **)(itemDataTable + id * 0x2c + 0x10)));
        evtSetValue(evt, args[2], *(u16 *)(itemDataTable + id * 0x2c + 0x18));
        evtSetValue(evt, args[3], *(u16 *)(itemDataTable + id * 0x2c + 0x1a));
    }
    return 2;
}
}
