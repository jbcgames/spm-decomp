#include <common.h>
#include <msl/string.h>
#include <spm/map_data.h>
#include <spm/system.h>

extern "C" {

MapData * mapDataPtr(const char * mapName)
{
    s32 n;
    for (n = 0; mapData[n] != NULL; n++)
        ;
    SPM_ASSERT_(2948, n == MAP_ID_MAX, "テーブル確認");

    MapData * p;
    for (s32 i = 0; i < MAP_ID_MAX; i++)
    {
        p = mapData[i];
        if (strcmp(p->name, mapName) == 0)
            return p;
    }

    return NULL;
}

EvtScriptCode * mapDataEvtPtr(const char * mapName)
{
    MapData * p = mapDataPtr(mapName);
    return p != NULL ? p->initScript : NULL;
}

}
