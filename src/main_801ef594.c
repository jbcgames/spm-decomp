#include <common.h>

extern void npcSfxOn(void *, const char *, s32);

void func_801ef594(void *a, s32 b, s32 c, s32 d);
void func_801ef594(void *a, s32 b, s32 c, s32 d) { (void)b; (void)c; npcSfxOn(a, "SFX_BS_DMNL_DOTRUIGI_DAMAGE1", d); }

