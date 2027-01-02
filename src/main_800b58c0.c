#include <common.h>

extern "C" {

extern char lbl_8032a820[];
extern s32 strcmp(const char *a, const char *b);
extern void effDelete(u8 *eff);

void func_800b58c0(u8 *eff);

void func_800b58c0(u8 *eff)
{
    u8 *wp = *(u8 **)(eff + 0xc);
    u8 *sub = *(u8 **)(wp + 0x24);

    if (sub != NULL && (*(u16 *)(sub + 0) & 1U) && strcmp(*(const char **)(sub + 0x14), lbl_8032a820 + 0x1a) == 0)
    {
        effDelete(sub);
    }
    effDelete(eff);
}

} // extern "C"
