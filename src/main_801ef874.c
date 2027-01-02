#include <common.h>

extern "C" {

extern u8 * marioGetPtr(void);
extern void PSVECSubtract(const f32 * a, const f32 * b, f32 * out);
extern void mobjSetPosition(const char * name, f32 x, f32 y, f32 z);
extern void mobjCalcMtx(u8 * mobj);
extern u8 * func_80130e80(s32 idx);

void func_801ef874(u8 * work);

void func_801ef874(u8 * work)
{
    u8 * mario = marioGetPtr();
    u8 * entry = work + 8;
    s32 i;

    for (i = 0; i < *(s32 *)(work + 4); i++, entry += 0x20)
    {
        u8 * npc = *(u8 **)(entry + 0x1c);
        s32 onMobj;
        u8 * hit;

        PSVECSubtract((const f32 *)(npc + 0x2a0), (const f32 *)entry, (f32 *)(entry + 0x0c));
        *(f32 *)(entry + 0x00) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(entry + 0x04) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(entry + 0x08) = *(f32 *)(npc + 0x2a8);

        mobjSetPosition((const char *)(*(u8 **)(entry + 0x18) + 8), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8));
        mobjCalcMtx(*(u8 **)(entry + 0x18));

        onMobj = 0;
        hit = *(u8 **)(mario + 0x1c4);
        if (hit != 0)
        {
            u8 * mobj = *(u8 **)(entry + 0x18);
            if (hit == *(u8 **)(mobj + 0x5c))
            {
                onMobj = 1;
            }
            else if (hit == *(u8 **)(mobj + 0xe4))
            {
                onMobj = 1;
            }
            else if (hit == *(u8 **)(mobj + 0x16c))
            {
                onMobj = 1;
            }
        }

        if (onMobj != 0)
        {
            *(f32 *)(mario + 0x134) += *(f32 *)(entry + 0x0c);
            *(f32 *)(mario + 0x138) += *(f32 *)(entry + 0x10);
            *(f32 *)(mario + 0x13c) += *(f32 *)(entry + 0x14);
            *(s32 *)(npc + 0x514) = 1;
        }
        else
        {
            *(s32 *)(npc + 0x514) = 0;
        }

        {
            u8 * fairy = func_80130e80(0);
            s32 fairyOn = 0;
            if (fairy != 0)
            {
                u8 * fhit = *(u8 **)(fairy + 0x30);
                if (fhit != 0)
                {
                    u8 * mobj = *(u8 **)(entry + 0x18);
                    if (fhit == *(u8 **)(mobj + 0x5c))
                    {
                        fairyOn = 1;
                    }
                    else if (fhit == *(u8 **)(mobj + 0xe4))
                    {
                        fairyOn = 1;
                    }
                    else if (fhit == *(u8 **)(mobj + 0x16c))
                    {
                        fairyOn = 1;
                    }
                }
            }
            if (fairyOn != 0)
            {
                *(f32 *)(fairy + 0x34) += *(f32 *)(entry + 0x0c);
                *(f32 *)(fairy + 0x38) += *(f32 *)(entry + 0x10);
                *(f32 *)(fairy + 0x3c) += *(f32 *)(entry + 0x14);
            }
        }
    }
}

} // extern "C"
