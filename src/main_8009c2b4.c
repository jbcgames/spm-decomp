#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern u8 *__memAlloc(s32, s32);
extern void func_8009c61c(void *);
extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern f32 frand(f32);
extern void func_80063198(void *);

u8 *func_8009c2b4(f32 x, f32 y, f32 z);

u8 *func_8009c2b4(f32 x, f32 y, f32 z) {
    u8 *eff = effEntry();
    *(const char **)(eff + 0x14) = "jigen_darkness";
    u8 *work = __memAlloc(4, 0x200);
    *(u8 **)(eff + 0xc) = work;
    *(void **)(eff + 0x10) = (void *)func_8009c61c;
    *(u16 *)eff |= 2;

    *(f32 *)(work + 0x0) = x;
    *(f32 *)(work + 0x4) = y;
    *(f32 *)(work + 0x8) = z;
    *(f32 *)(work + 0xc) = 1.0f;
    *(f32 *)(work + 0x10) = 0.0f;
    *(s32 *)(work + 0x14) = 0;
    *(s32 *)(work + 0x18) = 0;

    s32 idA = func_8005fc64("jigen_derkness", "A");
    *(s32 *)(work + 0x20) = idA;
    *(f32 *)(work + 0x24) = (f32)func_8005fe84(idA);
    *(s32 *)(work + 0x28) = 0;
    *(s32 *)(work + 0x2c) = 0;

    u8 *p = work;
    s32 i;
    for (i = 0; i < 8; i++, p += 0x18) {
        *(s16 *)(p + 0x30) = 1;
        f32 dur = *(f32 *)(work + 0x24);
        f32 vx = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
        f32 vy = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
        *(f32 *)(p + 0x38) = vx;
        *(f32 *)(p + 0x3c) = vy;
        *(f32 *)(p + 0x40) = -vx / dur;
        *(f32 *)(p + 0x44) = -vy / dur;
        *(f32 *)(p + 0x34) = (f32)(-i * 12);
    }

    s32 idB = func_8005fc64("jigen_derkness", "B");
    *(s32 *)(work + 0xf0) = idB;
    *(f32 *)(work + 0xf4) = (f32)func_8005fe84(idB);
    *(s32 *)(work + 0xf8) = 0;
    *(s32 *)(work + 0xfc) = 0;

    for (i = 0; i < 6; i++) {
        u8 *p2 = work + i * 0x18;
        *(s16 *)(p2 + 0x100) = 1;
        f32 vx = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
        f32 vy = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
        *(f32 *)(p2 + 0x108) = vx;
        *(f32 *)(p2 + 0x10c) = vy;
        *(f32 *)(p2 + 0x110) = 0.0f;
        *(f32 *)(p2 + 0x114) = 0.0f;
        *(f32 *)(p2 + 0x104) = (f32)(-i * 16);
    }

    s32 idC = func_8005fc64("jigen_derkness", "C");
    *(s32 *)(work + 0x190) = idC;
    *(f32 *)(work + 0x194) = (f32)func_8005fe84(idC);
    *(s16 *)(work + 0x198) = 0;
    *(s32 *)(work + 0x1b4) = 0;
    *(s32 *)(work + 0x1b0) = 0;
    *(s32 *)(work + 0x1b8) = 0;

    *(s32 *)(work + 0x1a0) = func_8005fc64("jigen_derkness", "D1");
    *(s32 *)(work + 0x1a4) = func_8005fc64("jigen_derkness", "D2");
    *(f32 *)(work + 0x1a8) = (f32)func_8005fe84(*(s32 *)(work + 0x1a0));
    *(f32 *)(work + 0x1ac) = (f32)func_8005fe84(*(s32 *)(work + 0x1a4));
    *(s16 *)(work + 0x1bc) = 0;
    *(s16 *)(work + 0x1d0) = 0;
    *(s32 *)(work + 0x1c) = 0;
    func_80063198(work + 0x1e4);

    return eff;
}

}
