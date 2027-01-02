#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern char *strcpy(char *dst, const char *src);
extern u8 *lbl_805aea10;

s32 func_8022a9a0(u8 *evt, s32 isFirstCall);

s32 func_8022a9a0(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    const char *s0 = (const char *)evtGetValue(evt, args[0]);
    const char *s1 = (const char *)evtGetValue(evt, args[1]);
    const char *s2 = (const char *)evtGetValue(evt, args[2]);
    const char *s3 = (const char *)evtGetValue(evt, args[3]);

    (void)isFirstCall;
    if (s0 != NULL)
    {
        strcpy((char *)(lbl_805aea10 + 0x24), s0);
    }
    if (s1 != NULL)
    {
        strcpy((char *)(lbl_805aea10 + 0x44), s1);
    }
    if (s2 != NULL)
    {
        strcpy((char *)(lbl_805aea10 + 0x64), s2);
    }
    if (s3 != NULL)
    {
        strcpy((char *)(lbl_805aea10 + 0x84), s3);
    }

    evtSetValue(evt, args[4], (s32)(lbl_805aea10 + 0x24));
    evtSetValue(evt, args[5], (s32)(lbl_805aea10 + 0x44));
    evtSetValue(evt, args[6], (s32)(lbl_805aea10 + 0x64));
    evtSetValue(evt, args[7], (s32)(lbl_805aea10 + 0x84));
    return 2;
}

} // extern "C"
