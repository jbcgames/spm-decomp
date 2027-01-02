#include <common.h>

extern "C" {

extern u8 * marioGetPtr(void);
extern f32 func_801318bc(void);
extern void evtSetValue(u8 * evt, s32 expr, s32 val);

s32 func_80222604(u8 * evt, s32 isFirstCall);

s32 func_80222604(u8 * evt, s32 isFirstCall)
{
    s32 * args = *(s32 **)(evt + 0x14);
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * mario = marioGetPtr();
    f32 h = func_801318bc();
    f32 my;
    f32 dx;
    f32 dz;
    f32 mtop;
    s32 outY;
    f32 range;
    s32 res;

    (void)isFirstCall;
    if (*(s32 *)(npc + 0x2ec) == 0)
    {
        dx = *(f32 *)(npc + 0x2a0) - *(f32 *)(mario + 0x5c);
        dz = 0.0f;
    }
    else
    {
        dz = __fabsf(*(f32 *)(npc + 0x2a0) - *(f32 *)(mario + 0x5c));
        dx = *(f32 *)(npc + 0x2a8) - *(f32 *)(mario + 0x64);
    }

    my = *(f32 *)(mario + 0x60);
    mtop = my + h;
    if (*(s32 *)(npc + 0x524) == 0)
    {
        if (5.0f + *(f32 *)(npc + 0x2a4) >= mtop)
        {
            outY = 1;
        }
        else if (45.0f + *(f32 *)(npc + 0x2a4) <= my)
        {
            outY = 1;
        }
        else
        {
            outY = 0;
        }
    }
    else
    {
        if (*(f32 *)(npc + 0x2a4) - 5.0f <= my)
        {
            outY = 1;
        }
        else
        {
            outY = (*(f32 *)(npc + 0x2a4) - 45.0f >= mtop) ? 1 : 0;
        }
    }

    range = (*(s32 *)(npc + 0x520) != 0) ? 80.0f : 120.0f;
    res = 10;
    if (dz < 60.0f && outY == 0)
    {
        if (dx < -range || dx > range)
        {
            res = 10;
        }
        else if (dx < -15.0f)
        {
            res = 0;
        }
        else if (dx > 15.0f)
        {
            res = 1;
        }
        else
        {
            res = 2;
        }
    }

    evtSetValue(evt, args[0], res);
    return 2;
}

} // extern "C"
