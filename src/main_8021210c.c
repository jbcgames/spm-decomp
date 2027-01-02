#include <common.h>

extern "C" {

typedef struct Vec3_210C {
    f32 x;
    f32 y;
    f32 z;
} Vec3_210C;

typedef struct Mario8021210C {
    u8 pad_00[0x5c];
    Vec3_210C pos; // 0x5c
} Mario8021210C;

typedef struct Out8021210C {
    s32 valid;     // 0x00
    Vec3_210C pos; // 0x04
} Out8021210C;

typedef struct Npc8021210C {
    u8 pad_00[0x2a0];
    Vec3_210C pos;      // 0x2a0
    u8 pad_2ac[0x40];
    s32 is3D;           // 0x2ec
    u8 pad_2f0[0x220];
    Out8021210C * arr;  // 0x510
} Npc8021210C;

typedef struct Evt8021210C {
    u8 pad_00[0x74];
    s32 state;          // 0x74
    s32 unk_78;         // 0x78
    s32 unk_7c;         // 0x7c
    u8 pad_80[0xe8];
    Npc8021210C * npc;  // 0x168
} Evt8021210C;

extern Mario8021210C * marioGetPtr(void);
extern void * memset(void * ptr, s32 value, u32 num);
extern s32 marioCheck3d(void);
extern s32 func_80211e50(Npc8021210C * npc, Out8021210C * arr, s32 idx, s32 is3D);
extern s32 irand(s32 max);

s32 func_8021210c(Evt8021210C * evt, s32 isFirstCall);

s32 func_8021210c(Evt8021210C * evt, s32 isFirstCall) {
    Npc8021210C * npc = evt->npc;
    Mario8021210C * m = marioGetPtr();
    Out8021210C * arr = npc->arr;

    if (isFirstCall != 0) {
        evt->state = 10;
    }

    if (evt->state == 0) {
        evt->state = 1;
        evt->unk_78 = 0;
    }

    if (evt->state == 1) {
        evt->unk_78++;
        if (evt->unk_78 == 4) {
            evt->state = 10;
        }
        return 0;
    } else if (evt->state == 10) {
        memset(arr, 0, 0x180);
        evt->state = 11;
        evt->unk_78 = 0;
        evt->unk_7c = marioCheck3d();
        return 0;
    } else if (evt->state == 11) {
        for (s32 i = 0; i < 2; i++) {
            s32 res = func_80211e50(npc, arr, evt->unk_78, evt->unk_7c);
            evt->unk_78++;
            if (res == 1) {
                evt->unk_78 = 12;
            }
            if (res == 2 || evt->unk_78 >= 24) {
                evt->state = 12;
                break;
            }
        }
        return 0;
    } else {
        s32 i;
        s32 found = 0;
        for (i = 0; i < 24; i++) {
            if (arr[i].valid != 0) {
                found = 1;
                break;
            }
        }
        if (found == 0) {
            evt->state = 0;
            return 0;
        }

        s32 picked = 0;
        s32 start = irand(24);
        s32 idx;
        for (i = 0; i < 24; i++) {
            idx = start + i;
            if (idx >= 24) {
                idx -= 24;
            }
            if (arr[idx].valid != 0) {
                f32 diff;
                if (evt->unk_7c == 0) {
                    diff = m->pos.x - arr[idx].pos.x;
                } else {
                    diff = m->pos.z - arr[idx].pos.z;
                }
                if (60.0f < __fabsf(diff)) {
                    picked = 1;
                    break;
                }
            }
        }

        if (picked == 0) {
            evt->state = 0;
            return 0;
        }

        if (evt->unk_7c == 0) {
            npc->is3D = 0;
        } else {
            npc->is3D = 1;
        }
        npc->pos.x = arr[idx].pos.x;
        npc->pos.y = arr[idx].pos.y;
        npc->pos.z = arr[idx].pos.z;
        return 2;
    }
}

}
