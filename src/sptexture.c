#define sptextureSetUnusedBool _hdr_sptextureSetUnusedBool
#define sptextureGet _hdr_sptextureGet
#define sptextureIsLoaded _hdr_sptextureIsLoaded

#include <common.h>
#include <spm/filemgr.h>
#include <spm/memory.h>
#include <spm/sptexture.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/tpl.h>
#include <msl/string.h>

#undef sptextureSetUnusedBool
#undef sptextureGet
#undef sptextureIsLoaded

extern "C" {

void sptextureSetUnusedBool();
void sptextureGet(s32 id, GXTexObj * out);
bool sptextureIsLoaded();

typedef struct
{
    bool loaded;
    u8 unknown_0x1[0x8 - 0x1];
    FileEntry * tpl;
    bool unusedBool;
    u8 unknown_0xd[0x10 - 0xd];
} SpTextureWork;
SIZE_ASSERT(SpTextureWork, 0x10)

static SpTextureWork work;
static SpTextureWork * wp = &work;
static u32 dummyTex;

void sptextureInit()
{
    memset(wp, 0, sizeof(*wp));
    wp->loaded = false;
    wp->unusedBool = false;
}

void sptextureSetUnusedBool()
{
    wp->unusedBool = true;
}

void sptextureMain()
{
    if (!wp->loaded && wp->unusedBool)
    {
        wp->tpl = fileAsyncf(FILETYPE_TPL, NULL, "%s/sptexture.tpl", getSpmarioDVDRoot());
#ifdef TARGET_PC
        if (wp->tpl != NULL && (intptr_t) wp->tpl != -1)
#else
        if (wp->tpl != NULL && (s32) wp->tpl != -1)
#endif
        {
            wp->tpl = fileAllocf(FILETYPE_TPL, "%s/sptexture.tpl", getSpmarioDVDRoot());
            wp->loaded = true;
        }
    }
}

void sptextureGet(s32 id, GXTexObj * out)
{
    if (wp->loaded)
    {
        TPLGetGXTexObjFromPalette((TPLHeader *) wp->tpl->sp->data, out, (u32) id);
    }
    else
    {
        GXInitTexObj(out, &dummyTex, 1, 1, 0, 0, 0, 0);
    }
}

bool sptextureIsLoaded()
{
    return wp->loaded;
}

}
