#include <common.h>
#include <spm/itemdrv.h>
#include <spm/setup_data.h>
#include <spm/system.h>

extern "C" {

typedef struct
{
/* 0x0000 */ u16 version;
/* 0x0002 */ u8 unknown_0x2[0x2a34 - 0x2];
/* 0x2A34 */ s32 itemCount;
/* 0x2A38 */ s32 itemVersion;
/* 0x2A3C */ SetupItem items[1];
} SetupFileV5WithItems;

static SetupItemTemplate * searchItemTemplate(s32 type)
{
    for (s32 i = 0; i < (s32)(sizeof(setupItemTemplates) / sizeof(setupItemTemplates[0])); i++)
    {
        if (type == setupItemTemplates[i].id)
            return &setupItemTemplates[i];
    }
    return NULL;
}

void setupSpawnItems(s32 count, SetupItem * items)
{
    for (s32 i = 0; i < count; i++, items++)
    {
        if ((items->flags & 1) == 0)
            continue;
        if ((items->flags & 0x10) == 0)
            continue;
        SetupItemTemplate * templ = searchItemTemplate(items->type);
        if (templ == NULL)
            continue;
        itemEntry(NULL, templ->itemTeplateId, 0, items->pos.x, items->pos.y, items->pos.z, NULL, 0);
    }
}

void setupReadItemInfo(void * file, s32 * count, s32 * version, SetupItem ** data)
{
    *count = 0;
    *version = 0;
    *data = NULL;

    u16 fileVersion = *(u16 *)file;
    switch (fileVersion)
    {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;

        case 5:
        {
            SetupFileV5WithItems * v5 = (SetupFileV5WithItems *)file;
            *count = v5->itemCount;
            *version = v5->itemVersion;
            *data = v5->items;
            break;
        }

        case 6:
        {
            SetupFileV6WithItems * v6 = (SetupFileV6WithItems *)file;
            *count = v6->itemCount;
            *version = v6->itemVersion;
            *data = v6->items;
            break;
        }

        default:
            SPM_ASSERT_(142, 0, "データが変更になったみたいなので、呼んでください（中山）");
            break;
    }
}

}
