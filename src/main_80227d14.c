#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 var);

s32 func_80227d14(void);

s32 func_80227d14(void)
{
    return evtGetValue(NULL, (s32)0xf5de0180) < 0xdd;
}

} // extern "C"
