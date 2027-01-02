#include <common.h>

extern "C" {

extern void effDelete(u8 *eff);
extern s32 acIsRunning(void);
extern f32 dispCalcZ(void *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 z, void (*cb)(s32, void *), void *arg);
extern void func_800bcf24(s32 camId, void *arg);
extern void func_800bcd20(s32 camId, void *arg);

void func_800bcb68(u8 *eff);

void func_800bcb68(u8 *eff)
{
    u8 *work = *(u8 **)(eff + 0xc);

    if (*(u16 *)eff & 4U)
    {
        *(u16 *)eff &= ~4U;
        effDelete(eff);
        return;
    }
    if (*(s16 *)(work + 0x16) > *(s16 *)(work + 0x18))
    {
        effDelete(eff);
        return;
    }
    (*(s16 *)(work + 0x16))++;
    if (acIsRunning())
    {
        dispEntry(11, 13, dispCalcZ(work + 8), func_800bcf24, eff);
    }
    else
    {
        dispEntry(9, 13, dispCalcZ(work + 8), func_800bcd20, eff);
    }
}

} // extern "C"
