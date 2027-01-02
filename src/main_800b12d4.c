#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    u8 unknown_0x0[0x1c];
    f32 unk_1c;
} SpmGp800b12d4;

extern SpmGp800b12d4 *gp;
void func_800b156c(s32 camId, void *param);

typedef struct {
    s32 active;
    f32 timer;
    f32 unk_8;
} Eff800b12d4Part;

typedef struct {
    Vec3 pos;
    u8 pad_c[0x30];
    f32 unk_3c;
    u8 pad_40[4];
    Eff800b12d4Part parts[16];
    f32 unk_104;
    u8 pad_108[4];
    f32 unk_10c;
    f32 unk_110;
} Eff800b12d4Work;

void func_800b12d4(EffEntry *entry);

void func_800b12d4(EffEntry *entry) {
    s32 activeCount = 0;
    Eff800b12d4Work *wp = (Eff800b12d4Work *)entry->userWork;
    CamEntry *cam = camGetPtr(5);
    f32 dt = gp->unk_1c;
    s32 i;

    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    if (wp->pos.x < *(f32 *)((u8 *)cam + 0x168) - 300.0f) {
        wp->pos.x = *(f32 *)((u8 *)cam + 0x168) + 300.0f;
    } else if (wp->pos.x > *(f32 *)((u8 *)cam + 0x168) + 300.0f) {
        wp->pos.x = *(f32 *)((u8 *)cam + 0x168) - 300.0f;
    }

    if (wp->pos.y < *(f32 *)((u8 *)cam + 0x16c) - 300.0f) {
        wp->pos.y = *(f32 *)((u8 *)cam + 0x16c) + 300.0f;
    } else if (wp->pos.y > *(f32 *)((u8 *)cam + 0x16c) + 300.0f) {
        wp->pos.y = *(f32 *)((u8 *)cam + 0x16c) - 300.0f;
    }

    if (wp->unk_104 <= wp->unk_10c) {
        wp->unk_110 -= dt;
        if (wp->unk_110 <= 0.0f) {
            for (i = 0; i < 16; i++) {
                if (wp->parts[i].active == 0) {
                    wp->parts[i].active = 1;
                    wp->parts[i].timer = 0.0f;
                    wp->parts[i].unk_8 = wp->unk_104;
                    break;
                }
            }
            wp->unk_110 = 3.0f;
        }
    }

    for (i = 0; i < 16; i++) {
        if (wp->parts[i].active != 0) {
            if (wp->parts[i].timer > wp->unk_3c) {
                wp->parts[i].active = 0;
            } else {
                wp->parts[i].timer += dt;
                activeCount++;
            }
        }
    }

    wp->unk_104 += dt;
    wp->unk_104 += dt;

    if (wp->unk_104 > wp->unk_10c && activeCount == 0) {
        effDelete(entry);
        return;
    }

    ((void (*)(u8, s32, f32, DispCallback *, void *))dispEntry)(
        5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_800b156c, entry
    );
}

}
