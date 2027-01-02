#include <common.h>

extern "C" {

typedef struct Vec { f32 x, y, z; } Vec;

u8 *effEntry(void);
void *__memAlloc(s32, u32);
s32 func_8005fc64(const char *, const char *);
s32 func_8005fe84(s32);
void func_800ad294(u8 *);

u8 *func_800acf78(s32 a0, f32 x, f32 y, f32 z, f32 scale);

u8 *func_800acf78(s32 a0, f32 x, f32 y, f32 z, f32 scale) {
    u8 *eff = effEntry();
    u8 *w;
    s32 i;

    *(const char **)(eff + 0x14) = "clear";
    w = (u8 *)__memAlloc(4, 0x284);
    *(u8 **)(eff + 0xc) = w;
    *(void **)(eff + 0x10) = (void *)func_800ad294;
    *(u16 *)eff |= 2;

    *(s32 *)(w + 0) = a0;
    *(f32 *)(w + 4) = x;
    *(f32 *)(w + 8) = y;
    *(f32 *)(w + 0xc) = z;
    *(f32 *)(w + 0x10) = scale;

    *(s32 *)(w + 0x14) = func_8005fc64("clear", "A");
    *(s32 *)(w + 0x18) = func_8005fe84(*(s32 *)(w + 0x14));
    *(s32 *)(w + 0x1c) = 0;

    for (i = 0; i < 8; i++) {
        Vec *v = &((Vec *)(w + 0x24))[i];
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 45.0f * (f32)-i;
    }
    *(s32 *)(w + 0x20) = 8;

    *(s32 *)(w + 0x84) = func_8005fc64("clear", "B");
    *(s32 *)(w + 0x88) = func_8005fe84(*(s32 *)(w + 0x84));

    for (i = 0; i < 30; i++) {
        *(u8 *)(w + 0x8c + i * 0x10) = 0;
    }

    *(s32 *)(w + 0x26c) = func_8005fc64("clear", "C");
    *(s32 *)(w + 0x274) = func_8005fe84(*(s32 *)(w + 0x14));
    *(s32 *)(w + 0x270) = 0;

    *(s32 *)(w + 0x278) = func_8005fc64("clear", "D");
    *(s32 *)(w + 0x280) = func_8005fe84(*(s32 *)(w + 0x14));
    *(s32 *)(w + 0x27c) = 0;

    return eff;
}

}
