#include <common.h>

extern void func_801cc644(u8 *p);
extern void func_801cc8d0(void);
extern void func_801ccf74(u8 *p);
extern void func_801cd124(void);

void func_801fb29c(u8 *p);
void func_801fb29c(u8 *p) {
    if (*(s32 *)(p + 0x51c) != 0) {
        *(s32 *)(p + 0x524) = 1;
    }
    func_801cc644(p);
}

void func_801fb2b4(void);
void func_801fb2b4(void) { func_801cc8d0(); }

void func_801fb2b8(u8 *p);
void func_801fb2b8(u8 *p) {
    if (*(s32 *)(p + 0x51c) != 0) {
        *(s32 *)(p + 0x524) = 1;
    }
    func_801ccf74(p);
}

void func_801fb2d0(void);
void func_801fb2d0(void) { func_801cd124(); }
