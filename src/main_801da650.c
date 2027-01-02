#include <common.h>

extern "C" {

extern u8 *animPoseGetAnimBaseDataPtr(s32 poseId);
extern void *__memAlloc(s32 heap, u32 size);
extern void __memFree(s32 heap, void *ptr);
extern u32 strlen(const char *s);
extern s32 strncmp(const char *a, const char *b, u32 n);
extern const char *msgSearch(const char *key);
extern s32 sprintf(char *buf, const char *fmt, ...);
extern s32 msgWindow_Entry(const char *msg, s32 a1, s32 a2);
extern s32 windowCheckID(s32 id);

s32 func_801da650(u8 *evt, s32 isFirstCall);

s32 func_801da650(u8 *evt, s32 isFirstCall)
{
    u8 *base = animPoseGetAnimBaseDataPtr(*(s32 *)(*(u8 **)(evt + 0x9c) + 0x18));
    if (isFirstCall != 0)
    {
        const char *name = (const char *)(base + 4);
        const char *msg;
        *(void **)(evt + 0x74) = __memAlloc(1, 0x800);
        if (strncmp(name, "aaaaaaaaaaa\0bbbbbbbbbbbbbb\0cccccccccccccc\0ddddd\0%s" + 0x2a, strlen("aaaaaaaaaaa\0bbbbbbbbbbbbbb\0cccccccccccccc\0ddddd\0%s" + 0x2a)) == 0)
        {
            msg = msgSearch("aaaaaaaaaaa\0bbbbbbbbbbbbbb\0cccccccccccccc\0ddddd\0%s" + 0xc);
        }
        else
        {
            msg = msgSearch("aaaaaaaaaaa\0bbbbbbbbbbbbbb\0cccccccccccccc\0ddddd\0%s" + 0x1b);
        }
        sprintf((char *)(*(void **)(evt + 0x74)), "aaaaaaaaaaa\0bbbbbbbbbbbbbb\0cccccccccccccc\0ddddd\0%s" + 0x30, msg);
        *(s32 *)(evt + 0x78) = msgWindow_Entry((const char *)(*(void **)(evt + 0x74)), 0, 0);
    }

    if (windowCheckID(*(s32 *)(evt + 0x78)) != 0)
    {
        return 0;
    }

    __memFree(1, *(void **)(evt + 0x74));
    return 2;
}

} // extern "C"
