#include <common.h>

extern "C" {

typedef struct Work80225988 {
    s32 a[3];
    s32 b[3];
    s32 c[3];
    u8 pad[0x30];
} Work80225988;

extern void *__memAlloc(s32 heap, s32 size);
extern void *memset(void *dst, s32 val, u32 size);

s32 func_80225988(u8 *evt, s32 isFirstCall);

s32 func_80225988(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    Work80225988 *wp = (Work80225988 *)__memAlloc(1, sizeof(Work80225988));

    (void)isFirstCall;
    *(Work80225988 **)(npc + 0x514) = wp;
    memset(wp, 0, sizeof(Work80225988));
    wp->a[0] = 0;
    wp->a[1] = 0;
    wp->a[2] = 0;
    wp->c[0] = 0;
    wp->c[1] = 0;
    wp->c[2] = 0;
    return 2;
}

} // extern "C"
