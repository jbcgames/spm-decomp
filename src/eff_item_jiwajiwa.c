#include <common.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>

extern "C" {

extern void func_80091be0(void * wp, f32);
extern f32 lbl_8032a140[];

typedef struct {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ s32 timer;
    /* 0x20 */ s32 idx;
} EffItemJiwajiwaWork;

EffEntry * func_800a8118(void);
void func_800a81a0(EffEntry * entry);

EffEntry * func_800a8118(void) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "item_jiwajiwa";
    EffItemJiwajiwaWork * wp = (EffItemJiwajiwaWork *)__memAlloc(HEAP_EFFECT, sizeof(EffItemJiwajiwaWork));
    entry->userWork = wp;
    entry->mainFunc = func_800a81a0;
    entry->flags |= 2;
    wp->timer = 0;
    wp->idx = 0;
    ((void (*)(void *))func_80063198)(wp);
    ((void (*)(void *))func_800631ac)(wp);
    return entry;
}

void func_800a81a0(EffEntry * entry) {
    EffItemJiwajiwaWork * wp = (EffItemJiwajiwaWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (marioKeyOffChk() != 0) {
        return;
    }
    if (marioCtrlOffChk() != 0) {
        return;
    }
    if (*(u16 *)((u8 *)marioGetPtr() + 0x2C) == 0x19) {
        return;
    }
    f32 v30, v2c, v28, v24, v20, v1c, v18;
    if (((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, f32, f32, s32, f32 *, f32 *))func_80061eb8)(wp, 1, &v28, &v2c, &v30, 0, &v24, &v20, 0.0f, 0.5f, 0, &v1c, &v18) == 0) {
        return;
    }
    if (wp->timer > 0) {
        wp->timer--;
        return;
    }
    func_80091be0(wp, 0.5f * lbl_8032a140[wp->idx]);
    wp->idx++;
    if (wp->idx >= 5) {
        wp->idx = 0;
    }
    wp->timer = 18;
}

}
