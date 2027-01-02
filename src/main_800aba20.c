#include <common.h>

extern "C" {

extern const char lbl_8032a2d8[];

extern s32 func_80060c58(const char * name);
extern void effDelete(u8 * eff);
extern s32 func_8005fc64(const char * a, const char * b);
extern s32 func_8005fe84(u32 id);
extern void func_800abc20(void);
extern void dispEntry(s32 camId, s32 renderMode, void (*cb)(void), void * param, f32 order);

void func_800aba20(u8 * eff);

void func_800aba20(u8 * eff)
{
    u8 * work = *(u8 **)(eff + 0x0c);

    if (*(u16 *)(eff + 0x00) & 4)
    {
        *(u16 *)(eff + 0x00) &= ~4;
        func_80060c58(NULL);
        effDelete(eff);
        return;
    }

    switch (*(s32 *)(work + 0x20))
    {
        case 0:
        {
            const char * base = lbl_8032a2d8;
            if (func_80060c58(base + 0x0b) != 0)
            {
                if (*(s32 *)(work + 0x08) < 10)
                {
                    *(s32 *)(work + 0x0c) = func_8005fc64(base + 0x1f, base + 0x2c);
                    *(s32 *)(work + 0x10) = func_8005fc64(base + 0x1f, base + 0x2e);
                    *(s32 *)(work + 0x14) = func_8005fc64(base + 0x1f, base + 0x30);
                }
                else if (*(s32 *)(work + 0x08) < 100)
                {
                    *(s32 *)(work + 0x0c) = func_8005fc64(base + 0x32, base + 0x2c);
                    *(s32 *)(work + 0x10) = func_8005fc64(base + 0x32, base + 0x2e);
                    *(s32 *)(work + 0x18) = func_8005fc64(base + 0x32, base + 0x40);
                    *(s32 *)(work + 0x14) = func_8005fc64(base + 0x32, base + 0x43);
                }
                else
                {
                    *(s32 *)(work + 0x0c) = func_8005fc64(base + 0x46, base + 0x2c);
                    *(s32 *)(work + 0x10) = func_8005fc64(base + 0x46, base + 0x2e);
                    *(s32 *)(work + 0x1c) = func_8005fc64(base + 0x46, base + 0x40);
                    *(s32 *)(work + 0x18) = func_8005fc64(base + 0x46, base + 0x43);
                    *(s32 *)(work + 0x14) = func_8005fc64(base + 0x46, base + 0x55);
                }
                *(s32 *)(work + 0x00) = 0;
                *(s32 *)(work + 0x04) = func_8005fe84(*(u32 *)(work + 0x0c) | 0xffff);
                *(s32 *)(work + 0x20) += 1;
            }
            break;
        }
        case 1:
            if (*(u8 *)(work + 0x24) != 0)
            {
                *(s32 *)(work + 0x20) += 1;
            }
            break;
        case 2:
            if (*(s32 *)(work + 0x00) > *(s32 *)(work + 0x04))
            {
                func_80060c58(NULL);
                effDelete(eff);
            }
            else
            {
                *(s32 *)(work + 0x00) += 1;
                dispEntry(11, 4, func_800abc20, eff, 800.0f);
            }
            break;
    }
}

} // extern "C"
