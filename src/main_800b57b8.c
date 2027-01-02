#include <common.h>

extern "C" {

extern s32 func_800633fc(void);
extern void sysWaitDrawSync(void);
extern void GXClearBoundingBox(void);
extern void func_800b5318(s32 a, void *b);
extern void GXReadBoundingBox(u16 *left, u16 *right, u16 *top, u16 *bottom);
extern void offscreenAddBoundingBox(s32 id, u16 left, u16 right, u16 top, u16 bottom);

void func_800b57b8(s32 a, void *b);

void func_800b57b8(s32 a, void *b)
{
    u16 left;
    u16 right;
    u16 top;
    u16 bottom;

    if (func_800633fc() != -1)
    {
        sysWaitDrawSync();
        GXClearBoundingBox();
        func_800b5318(a, b);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &right, &top, &bottom);
        offscreenAddBoundingBox(func_800633fc(), left, right, top, bottom);
    }
}

} // extern "C"
