#include <common.h>

extern s32 func_801b20dc(u8 *p);
extern s32 func_801b2640(u8 *p);

s32 func_802153b8(u8 *p);
s32 func_802153b8(u8 *p) {
    if (*(s32 *)(p + 0x40c) != 0) {
        return func_801b20dc(p);
    }
    return 0;
}

s32 func_802153d0(u8 *p);
s32 func_802153d0(u8 *p) {
    if (*(s32 *)(p + 0x40c) != 0) {
        return func_801b2640(p);
    }
    return 0;
}
