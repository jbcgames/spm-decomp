#include <common.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {
extern void func_80063290(void *);

typedef struct EffLuigiJumpSlot {
    /* 0x00 */ u16 active;
    /* 0x02 */ s16 timer;
    /* 0x04 */ Mtx34 mtx;
} EffLuigiJumpSlot;

typedef struct EffLuigiJumpWork {
    /* 0x00 */ s32 handle;
    /* 0x04 */ s16 type;
    /* 0x06 */ s16 spawnTimer;
    /* 0x08 */ s16 duration;
    /* 0x0A */ u8 pad_0a[2];
    /* 0x0C */ EffLuigiJumpSlot slots[8];
    /* 0x1AC */ u8 unk_1ac[0x1C];
} EffLuigiJumpWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);
extern const char *lbl_804e8c00[][2];
extern s32 lbl_804e8bf8[][2];

EffEntry *func_8024f9f8(s32 type);
void func_8024fb04(EffEntry *entry);
void func_8024fb10(EffEntry *entry);
void func_8024fb1c(EffEntry *entry);
void func_8024fe24(s32 cameraId, EffEntry *entry);

EffEntry *func_8024f9f8(s32 type) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "luigi_jump";
    EffLuigiJumpWork *wp = (EffLuigiJumpWork *)__memAlloc(4, sizeof(EffLuigiJumpWork));
    entry->userWork = wp;
    entry->mainFunc = func_8024fb1c;
    entry->flags |= 2;

    wp->type = (s16)type;
    wp->handle = func_8005fc64(lbl_804e8c00[type][0], lbl_804e8c00[type][1]);
    wp->duration = (s16)func_8005fe84(wp->handle);
    for (s32 i = 0; i < 8; i++) {
        wp->slots[i].active = 0;
    }
    wp->spawnTimer = (s16)(lbl_804e8bf8[wp->type][0] + irand(lbl_804e8bf8[wp->type][1]));
    ((void (*)(void *))func_80063198)(wp->unk_1ac);
    ((void (*)(void *))func_800631ac)(wp->unk_1ac);
    return entry;
}

void func_8024fb04(EffEntry *entry) {
    EffLuigiJumpWork *wp = (EffLuigiJumpWork *)entry->userWork;
    ((void (*)(void *))func_800631ac)(wp->unk_1ac);
}

void func_8024fb10(EffEntry *entry) {
    EffLuigiJumpWork *wp = (EffLuigiJumpWork *)entry->userWork;
    ((void (*)(void *))func_80063290)(wp->unk_1ac);
}

void func_8024fb1c(EffEntry *entry) {
    EffLuigiJumpWork *wp = (EffLuigiJumpWork *)entry->userWork;
    Vec3 pos = { 0.0f, 0.0f, 0.0f };
    s32 activeCount = 0;

    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    s32 i;
    wp->spawnTimer--;
    if (wp->spawnTimer <= 0) {
        s32 found = 0;
        for (i = 0; i < 8; i++) {
            if (wp->slots[i].active == 0) {
                found = 1;
                break;
            }
        }
        if (found != 0) {
            s32 idx = i;
            f32 ry = frand(1.0f);
            f32 rx = frand(1.0f) - 0.5f;
            if (((s32 (*)(void *, s32, Mtx34, Vec3 *, Vec3 *, f32, f32, f32, f32, f32, f32))func_800623f8)(
                    wp->unk_1ac, 0, wp->slots[idx].mtx, NULL, NULL, rx, ry, 0.5f, 1.0f, 1.0f, 1.0f) != 0) {
                wp->slots[idx].active = 1;
                wp->slots[idx].timer = 0;
            }
            wp->spawnTimer = (s16)(lbl_804e8bf8[wp->type][0] + irand(lbl_804e8bf8[wp->type][1]));
        }
    }

    for (i = 0; i < 8; i++) {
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
        dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos), (DispCallback *)func_8024fe24, entry);
    }
}

void func_8024fe24(s32 cameraId, EffEntry *entry) {
    (void)cameraId;
    EffLuigiJumpWork *wp = (EffLuigiJumpWork *)entry->userWork;
    for (s32 i = 0; i < 8; i++) {
        if (wp->slots[i].active != 0) {
            func_8005f82c(wp->handle, wp->slots[i].mtx, (f32)(wp->slots[i].timer - 1));
        }
    }
}

}
