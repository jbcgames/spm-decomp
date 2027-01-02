#include <common.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {
extern void func_80063290(void *);

typedef struct EffAnnasearchKirakiraSlot {
    /* 0x00 */ u16 active;
    /* 0x02 */ s16 timer;
    /* 0x04 */ Mtx34 mtx;
} EffAnnasearchKirakiraSlot;

typedef struct EffAnnasearchKirakiraWork {
    /* 0x00 */ s32 handle;
    /* 0x04 */ s16 type;
    /* 0x06 */ s16 spawnTimer;
    /* 0x08 */ s16 duration;
    /* 0x0A */ u8 pad_0a[2];
    /* 0x0C */ EffAnnasearchKirakiraSlot slots[4];
    /* 0xDC */ u8 unk_dc[0x1C];
} EffAnnasearchKirakiraWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);
extern const char *lbl_804e8aa0[][2];
extern s32 lbl_804e8a70[][2];

EffEntry *func_8024da38(s32 type);
void func_8024db34(EffEntry *entry);
void func_8024db40(EffEntry *entry);
void func_8024ddcc(s32 cameraId, EffEntry *entry);

EffEntry *func_8024da38(s32 type) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "annasearch_kirakira";
    EffAnnasearchKirakiraWork *wp = (EffAnnasearchKirakiraWork *)__memAlloc(4, sizeof(EffAnnasearchKirakiraWork));
    entry->userWork = wp;
    entry->mainFunc = func_8024db40;
    entry->flags |= 2;

    wp->type = (s16)type;
    wp->handle = func_8005fc64(lbl_804e8aa0[type][0], lbl_804e8aa0[type][1]);
    wp->duration = (s16)func_8005fe84(wp->handle);
    for (s32 i = 0; i < 4; i++) {
        wp->slots[i].active = 0;
    }
    wp->spawnTimer = (s16)(lbl_804e8a70[wp->type][0] + irand(lbl_804e8a70[wp->type][1]));
    ((void (*)(void *))func_80063198)(wp->unk_dc);
    ((void (*)(void *))func_800631ac)(wp->unk_dc);
    return entry;
}

void func_8024db34(EffEntry *entry) {
    EffAnnasearchKirakiraWork *wp = (EffAnnasearchKirakiraWork *)entry->userWork;
    ((void (*)(void *))func_80063290)(wp->unk_dc);
}

void func_8024db40(EffEntry *entry) {
    EffAnnasearchKirakiraWork *wp = (EffAnnasearchKirakiraWork *)entry->userWork;
    Vec3 pos = { 0.0f, 0.0f, 0.0f };
    s32 activeCount = 0;

    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    wp->spawnTimer--;
    if (wp->spawnTimer <= 0) {
        s32 idx;
        s32 found = 0;
        for (idx = 0; idx < 4; idx++) {
            if (wp->slots[idx].active == 0) {
                found = 1;
                break;
            }
        }
        if (found != 0) {
            f32 ry = frand(1.0f);
            f32 rx = frand(1.0f) - 0.5f;
            if (((s32 (*)(void *, s32, Mtx34, Vec3 *, Vec3 *, f32, f32, f32, f32, f32, f32))func_800623f8)(wp->unk_dc, 0, wp->slots[idx].mtx, NULL, NULL, rx, ry, 0.5f, 1.0f, 1.0f, 1.0f) != 0) {
                wp->slots[idx].active = 1;
                wp->slots[idx].timer = 0;
            }
            wp->spawnTimer = (s16)(lbl_804e8a70[wp->type][0] + irand(lbl_804e8a70[wp->type][1]));
        }
    }

    for (s32 i = 0; i < 4; i++) {
        if (wp->slots[i].active != 0) {
            if (wp->slots[i].timer > wp->duration) {
                wp->slots[i].active = 0;
            } else {
                wp->slots[i].timer++;
                activeCount++;
            }
        }
    }

    if (activeCount != 0) {
        dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos), (DispCallback *)func_8024ddcc, entry);
    }
}

void func_8024ddcc(s32 cameraId, EffEntry *entry) {
    (void)cameraId;
    EffAnnasearchKirakiraWork *wp = (EffAnnasearchKirakiraWork *)entry->userWork;
    for (s32 i = 0; i < 4; i++) {
        if (wp->slots[i].active != 0) {
            func_8005f82c(wp->handle, wp->slots[i].mtx, (f32)(wp->slots[i].timer - 1));
        }
    }
}

}
