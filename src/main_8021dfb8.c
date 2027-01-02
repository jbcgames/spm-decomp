#include <common.h>

extern void spsndSFXOff(u32);

void func_8021dfb8(u8 *p);
void func_8021dfb8(u8 *p) { *(u32 *)(p + 8) &= ~0x800U; }

void func_8021dfc8(u8 *p);
void func_8021dfc8(u8 *p) {
    u32 id = *(u32 *)(p + 0x538);
    if (id != 0xFFFFFFFFU) {
        spsndSFXOff(id);
    }
}
