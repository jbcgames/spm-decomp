#include <common.h>

extern "C" {

extern u8 *gp;
extern char lbl_80342600[];
extern s32 strcmp(const char *a, const char *b);

s32 func_80218afc(u8 *npc);

s32 func_80218afc(u8 *npc)
{
    const char *strs = lbl_80342600;
    const char *mapName = (const char *)(gp + 0x44);

    if (strcmp(mapName, strs + 0x1c) != 0)
    {
        if (strcmp(mapName, strs) == 0 ||
            strcmp(mapName, strs + 7) == 0 ||
            strcmp(mapName, strs + 0xe) == 0 ||
            strcmp(mapName, strs + 0x15) == 0)
        {
            return *(s32 *)(npc + 0x2ec) == 1;
        }
        return 0;
    }
    return 1;
}

} // extern "C"
