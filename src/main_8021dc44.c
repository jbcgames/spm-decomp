#include <common.h>

extern "C" {

extern f32 func_801b2460(void);
extern f32 reviseAngle(f32 angle);

s32 func_8021dc44(u8 * evt, s32 isFirstCall);

s32 func_8021dc44(u8 * evt, s32 isFirstCall)
{
    u8 * npc = *(u8 **)(evt + 0x168);

    (void)isFirstCall;
    if (*(s32 *)(npc + 0x18) == 0x25)
    {
        *(f32 *)(npc + 0x618) = func_801b2460();
        *(s32 *)(npc + 0x528) = 1;
        return 2;
    }

    {
        u8 * work = *(u8 **)(npc + 0x510);
        switch (*(s32 *)(work + 0xc))
        {
            case 0:
                if (*(s32 *)(npc + 0x2ec) == 0)
                {
                    *(u8 *)(npc + 0x110) = 3;
                    *(f32 *)(npc + 0xbc) = reviseAngle(0.0f);
                }
                else
                {
                    *(u8 *)(npc + 0x110) = 2;
                    *(f32 *)(npc + 0xbc) = *(f32 *)(work + 0x10);
                    *(f32 *)(npc + 0xb4) = reviseAngle(-0.0f);
                }
                break;
            case 1:
                if (*(s32 *)(npc + 0x2ec) == 0)
                {
                    *(u8 *)(npc + 0x110) = 3;
                    *(f32 *)(npc + 0xbc) = reviseAngle(180.0f);
                }
                else
                {
                    *(u8 *)(npc + 0x110) = 2;
                    *(f32 *)(npc + 0xbc) = *(f32 *)(work + 0x10);
                    *(f32 *)(npc + 0xb4) = reviseAngle(-180.0f);
                }
                break;
            case 2:
                if (*(s32 *)(npc + 0x2ec) == 0)
                {
                    *(u8 *)(npc + 0x110) = 3;
                    *(f32 *)(npc + 0xbc) = reviseAngle(270.0f);
                }
                else
                {
                    *(u8 *)(npc + 0x110) = 2;
                    *(f32 *)(npc + 0xbc) = *(f32 *)(work + 0x10);
                    *(f32 *)(npc + 0xb4) = reviseAngle(-270.0f);
                }
                break;
            case 3:
                if (*(s32 *)(npc + 0x2ec) == 0)
                {
                    *(u8 *)(npc + 0x110) = 3;
                    *(f32 *)(npc + 0xbc) = reviseAngle(90.0f);
                }
                else
                {
                    *(u8 *)(npc + 0x110) = 2;
                    *(f32 *)(npc + 0xbc) = *(f32 *)(work + 0x10);
                    *(f32 *)(npc + 0xb4) = reviseAngle(-90.0f);
                }
                break;
            case 1000:
                break;
        }
    }

    return 2;
}

} // extern "C"
