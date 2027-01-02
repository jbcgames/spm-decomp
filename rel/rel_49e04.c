#include <common.h>
#include <msl/string.h>
#include <spm/evtmgr.h>
#include <spm/mario.h>
#include <spm/memory.h>

extern "C" {

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    u8 pad0c[0x40];
} Rel49e04Item; // size 0x4c

extern s32 lbl_80f65bb8;
extern u8 *lbl_80f65bbc;
extern const f32 lbl_80cf2248[];
extern const char lbl_80cf1e34[];
extern Vec3 lbl_80cf1c34;
extern Vec3 lbl_80cf1bf8;
extern Vec3 lbl_80cf1c04;
extern Vec3 lbl_80cf1c10;
extern Vec3 lbl_80cf1c1c;
extern Vec3 lbl_80cf1c28;
extern u8 lbl_80e582c0[];
extern u8 lbl_80e58318[];
extern u8 lbl_80e58268[];
extern u8 lbl_80e58200[];
extern u8 lbl_80e58258[];

void func_80ca31f4(void *, s32, s32, s32, s32, Vec3 *);
void func_80ca3bd0(void *, s32);
void func_80ca6134(void *);

s32 func_80c8f700(EvtEntry *evt, s32 isFirstCall);

s32 func_80c8f700(EvtEntry *evt, s32 isFirstCall) {
    f32 scale = lbl_80cf2248[0];
    u8 *w;
    s32 i;
    Vec3 v2;
    Vec3 v1;
    (void)evt;
    (void)isFirstCall;

    lbl_80f65bb8 = 0;
    lbl_80f65bbc = (u8 *)__memAlloc(1, 0x7238);
    memset(lbl_80f65bbc, 0, 0x7238);

    *(s32 *)(lbl_80f65bbc + 0x0) = 0;
    *(s32 *)(lbl_80f65bbc + 0x5c60) = 1;
    *(f32 *)(lbl_80f65bbc + 0x10) = lbl_80cf2248[0x04 / 4];
    *(f32 *)(lbl_80f65bbc + 0x18) = lbl_80cf2248[0x08 / 4];

    w = lbl_80f65bbc;
    *(s32 *)(w + 0x40) = -1;
    *(s32 *)(w + 0x44) = -1;
    *(s32 *)(w + 0x33c) = -1;
    *(f32 *)(w + 0x340) = lbl_80cf2248[0x0c / 4];
    *(f32 *)(w + 0x344) = lbl_80cf2248[0x0c / 4];
    *(f32 *)(w + 0x64) = lbl_80cf2248[0x0c / 4];
    *(f32 *)(w + 0x68) = lbl_80cf2248[0x10 / 4];
    *(s32 *)(w + 0x334) = -1;
    *(s32 *)(w + 0x338) = 0;

    v1 = lbl_80cf1c34;
    func_80ca31f4(w + 0xc4, 0, 0, 6, 3, &v1);

    *(const char **)(w + 0x2e4) = lbl_80cf1e34;
    v2 = lbl_80cf1bf8;
    *(Vec3 *)(w + 0x58) = v2;

    func_80ca3bd0(lbl_80f65bbc + 0x6864, 1);
    *(f32 *)(lbl_80f65bbc + 0x6870) += lbl_80cf2248[0x14 / 4];
    func_80ca6134(lbl_80f65bbc + 0x6880);

    *(s32 *)(w + 0x3c) = *(s8 *)((u8 *)marioGetPtr() + 0x38);
    switch (*(s32 *)(w + 0x3c)) {
        case 1: {
            Vec3 s = lbl_80cf1c04;
            *(const char **)(w + 0xa8) = lbl_80cf1e34 + 0x1b;
            *(const char **)(w + 0xac) = lbl_80cf1e34 + 0x1b;
            *(void **)(w + 0xb0) = lbl_80e582c0;
            *(void **)(w + 0xb4) = lbl_80e582c0;
            s.x = lbl_80cf2248[0x18 / 4] * scale;
            s.y = lbl_80cf2248[0x1c / 4] * scale;
            *(Vec3 *)(w + 0xb8) = s;
            break;
        }
        case 2: {
            Vec3 s = lbl_80cf1c10;
            *(const char **)(w + 0xa8) = lbl_80cf1e34 + 0x27;
            *(const char **)(w + 0xac) = lbl_80cf1e34 + 0x27;
            *(void **)(w + 0xb0) = lbl_80e58318;
            *(void **)(w + 0xb4) = lbl_80e58318;
            s.x = lbl_80cf2248[0x20 / 4] * scale;
            s.y = lbl_80cf2248[0x20 / 4] * scale;
            *(Vec3 *)(w + 0xb8) = s;
            break;
        }
        case 3: {
            Vec3 s = lbl_80cf1c1c;
            *(const char **)(w + 0xa8) = lbl_80cf1e34 + 0x33;
            *(const char **)(w + 0xac) = lbl_80cf1e34 + 0x33;
            *(void **)(w + 0xb0) = lbl_80e58268;
            *(void **)(w + 0xb4) = lbl_80e58268;
            s.x = lbl_80cf2248[0x18 / 4] * scale;
            s.y = lbl_80cf2248[0x1c / 4] * scale;
            *(Vec3 *)(w + 0xb8) = s;
            break;
        }
        default: {
            Vec3 s = lbl_80cf1c28;
            *(const char **)(w + 0xa8) = lbl_80cf1e34 + 0x3f;
            *(const char **)(w + 0xac) = lbl_80cf1e34 + 0x4b;
            *(void **)(w + 0xb0) = lbl_80e58200;
            *(void **)(w + 0xb4) = lbl_80e58258;
            s.x = lbl_80cf2248[0x18 / 4] * scale;
            s.y = lbl_80cf2248[0x1c / 4] * scale;
            *(Vec3 *)(w + 0xb8) = s;
            break;
        }
    }

    {
        Rel49e04Item *item = (Rel49e04Item *)(lbl_80f65bbc + 0x350);
        for (i = 0; i < 300; i++, item++) {
            item->f00 = -1;
            item->f08 = -1;
        }
    }

    return 2;
}

}
