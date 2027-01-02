#include <common.h>

extern void func_800631ac(void *);
extern void func_800631b8(void *);

void func_800974e4(u8 *p);
void func_800974e4(u8 *p) { func_800631ac(*(u8 **)(p + 0xc) + 0x34); }

void func_800974f0(u8 *p);
void func_800974f0(u8 *p) { func_800631b8(*(u8 **)(p + 0xc) + 0x34); }

void func_800974fc(u8 *p);
void func_800974fc(u8 *p) {
    u8 *d = *(u8 **)(p + 0xc);
    *(u8 *)(d + 0x50) = (*(u8 *)(d + 0x50) ^ 1) != 0;
}
