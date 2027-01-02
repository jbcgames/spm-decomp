#include <common.h>

extern "C" {

typedef struct Table80409980 {
    s16 key;
    s16 vals[9];
} Table80409980;

extern u8 *gp;
extern const char **lbl_80409bd8[9];
extern Table80409980 lbl_80409980[];
extern s32 strcmp(const char *a, const char *b);
extern s32 swByteGet(s32 id);

s32 func_800b5f68(s32 flag);

s32 func_800b5f68(s32 flag)
{
    const char *mapName = (const char *)(gp + 0x44);
    s32 idx;
    s32 found = 0;
    s32 sw;
    s32 i;
    s32 res;

    for (idx = 0; idx < 9; idx++)
    {
        const char **list = lbl_80409bd8[idx];
        while (*list != NULL)
        {
            if (strcmp(*list, mapName) == 0)
            {
                found = 1;
                break;
            }
            list++;
        }
        if (found != 0)
        {
            break;
        }
    }

    if (found == 0)
    {
        return 0;
    }

    sw = swByteGet(0);
    i = 0;
    while (lbl_80409980[i].key != -1)
    {
        if (lbl_80409980[i].key > sw)
        {
            if (flag != 0)
            {
                res = lbl_80409980[i].vals[idx];
            }
            break;
        }
        res = lbl_80409980[i].vals[idx];
        i++;
    }

    return res;
}

} // extern "C"
