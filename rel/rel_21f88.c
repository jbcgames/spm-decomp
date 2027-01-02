#define PSVECDistance _unused_PSVECDistance
#define effNameToPtr _unused_effNameToPtr

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/memory.h>
#include <msl/string.h>

#undef PSVECDistance
#undef effNameToPtr

extern "C" {

extern void * evtNpcNameToPtr(EvtEntry * entry, const char * name);
extern void * npcNameToPtr(const char * name);
extern void * npcNameToPtr_NoAssert(const char * name);
extern void * effNameToPtr(const char * name);
extern void * marioGetPtr(void);
extern f32 PSVECDistance(const Vec3 * a, const Vec3 * b);
extern void func_80095244(void * eff, f32 x, f32 y, f32 z);
extern void func_80095258(void * eff, f32 * x, f32 * y, f32 * z);

typedef struct {
    Vec3 nodes[4][10]; // 0x000..0x1e0
    Vec3 basePos;      // 0x1e0..0x1ec
    u8 * npcs[4];      // 0x1ec..0x1fc
} Rel21f88Work;

s32 func_80c67884(EvtEntry * entry, bool isFirstCall);
s32 func_80c67cdc(EvtEntry * entry, bool isFirstCall);
s32 func_80c67d90(EvtEntry * entry, bool isFirstCall);
s32 func_80c67dcc(EvtEntry * entry, bool isFirstCall);
s32 func_80c67e80(EvtEntry * entry, bool isFirstCall);
const char * func_80c67f24(const char * name);

s32 func_80c67884(EvtEntry * entry, bool isFirstCall)
{
    if (isFirstCall)
    {
        Rel21f88Work * w = (Rel21f88Work *)__memAlloc(1, sizeof(Rel21f88Work));
        memset(w, 0, sizeof(Rel21f88Work));
        evtSetValue(entry, (EvtVar)0xfd050f8a, (s32)w);
        *(s32 *)((u8 *)entry + 0x74) = 0;
    }

    Rel21f88Work * work = (Rel21f88Work *)evtGetValue(entry, (EvtVar)0xfd050f8a);
    switch (*(s32 *)((u8 *)entry + 0x74))
    {
        case 0:
        {
            u8 * rose = (u8 *)evtNpcNameToPtr(entry, "rose");
            work->basePos.x = *(f32 *)(rose + 0x2a0);
            work->basePos.y = *(f32 *)(rose + 0x2a4);
            work->basePos.z = *(f32 *)(rose + 0x2a8);
            work->basePos.y = 0.0f;
            work->npcs[0] = (u8 *)evtNpcNameToPtr(entry, "rose");
            work->npcs[1] = (u8 *)npcNameToPtr_NoAssert("H0");
            work->npcs[2] = (u8 *)npcNameToPtr_NoAssert("H1");
            work->npcs[3] = (u8 *)npcNameToPtr_NoAssert("H2");
            if (work->npcs[0] == NULL || work->npcs[1] == NULL || work->npcs[2] == NULL || work->npcs[3] == NULL)
            {
                break;
            }
            for (s32 i = 0; i < 4; i++)
            {
                for (s32 j = 0; j < 10; j++)
                {
                    work->nodes[i][j].x = work->basePos.x + ((f32)j * (*(f32 *)(work->npcs[i] + 0x2a0) - work->basePos.x)) / 10.0f;
                    work->nodes[i][j].y = work->basePos.y + ((f32)j * (*(f32 *)(work->npcs[i] + 0x2a4) - work->basePos.y)) / 10.0f;
                    work->nodes[i][j].z = work->basePos.z + ((f32)j * (*(f32 *)(work->npcs[i] + 0x2a8) - work->basePos.z)) / 10.0f;
                }
            }
            (*(s32 *)((u8 *)entry + 0x74))++;
            break;
        }
        case 1:
        {
            for (s32 i = 0; i < 4; i++)
            {
                f32 segLen = PSVECDistance(&work->basePos, (Vec3 *)(work->npcs[i] + 0x2a0)) / 10.0f;
                if (segLen < 15.0f)
                {
                    segLen = 15.0f;
                }
                f32 grav = 300.0f / (segLen * segLen);
                work->nodes[i][0].x = work->basePos.x;
                work->nodes[i][0].y = work->basePos.y;
                work->nodes[i][0].z = work->basePos.z;
                work->nodes[i][0].y = 0.0f;
                work->nodes[i][9].x = *(f32 *)(work->npcs[i] + 0x2a0);
                work->nodes[i][9].y = *(f32 *)(work->npcs[i] + 0x2a4);
                work->nodes[i][9].z = *(f32 *)(work->npcs[i] + 0x2a8) - 10.0f;

                for (s32 j = 0; j < 8; j++)
                {
                    work->nodes[i][j + 1].y -= grav;
                    f32 d = PSVECDistance(&work->nodes[i][j], &work->nodes[i][j + 1]);
                    f32 t = 1.0f - segLen / d;
                    work->nodes[i][j + 1].x += t * (work->nodes[i][j].x - work->nodes[i][j + 1].x);
                    work->nodes[i][j + 1].y += t * (work->nodes[i][j].y - work->nodes[i][j + 1].y);
                    work->nodes[i][j + 1].z += t * (work->nodes[i][j].z - work->nodes[i][j + 1].z);
                    if (work->nodes[i][j + 1].y < 0.0f)
                    {
                        work->nodes[i][j + 1].y = 0.0f;
                    }
                }
                for (s32 j = 9; j > 0; j--)
                {
                    work->nodes[i][j - 1].y -= grav;
                    f32 d = PSVECDistance(&work->nodes[i][j], &work->nodes[i][j - 1]);
                    f32 t = 1.0f - segLen / d;
                    work->nodes[i][j - 1].x += t * (work->nodes[i][j].x - work->nodes[i][j - 1].x);
                    work->nodes[i][j - 1].y += t * (work->nodes[i][j].y - work->nodes[i][j - 1].y);
                    work->nodes[i][j - 1].z += t * (work->nodes[i][j].z - work->nodes[i][j - 1].z);
                    if (work->nodes[i][j - 1].y < 0.0f)
                    {
                        work->nodes[i][j - 1].y = 0.0f;
                    }
                }
            }
            break;
        }
    }
    return 0;
}

s32 func_80c67cdc(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 i = evtGetValue(entry, args[0]);
    s32 j = evtGetValue(entry, args[1]);
    Rel21f88Work * work = (Rel21f88Work *)evtGetValue(entry, (EvtVar)0xfd050f8a);
    evtSetFloat(entry, args[2], work->nodes[i][j].x);
    evtSetFloat(entry, args[3], work->nodes[i][j].y);
    evtSetFloat(entry, args[4], work->nodes[i][j].z);
    return EVT_RET_CONTINUE;
}

s32 func_80c67d90(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    *(void **)((u8 *)entry + 0x168) = npcNameToPtr("rose");
    return EVT_RET_CONTINUE;
}

s32 func_80c67dcc(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    void * eff = effNameToPtr(name);
    if (eff != NULL)
    {
        func_80095244(eff, x, y, z);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c67e80(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    void * eff = effNameToPtr(name);
    f32 x, y, z;
    if (eff != NULL)
    {
        func_80095258(eff, &x, &y, &z);
    }
    else
    {
        x = y = z = 0.0f;
    }
    evtSetFloat(entry, args[1], x);
    evtSetFloat(entry, args[2], y);
    evtSetFloat(entry, args[3], z);
    return EVT_RET_CONTINUE;
}

const char * func_80c67f24(const char * name)
{
    if ((s32)*(u8 *)((u8 *)marioGetPtr() + 0x38) == 1)
    {
        if (strcmp(name, "S_1") == 0)
        {
            return "S_1B";
        }
    }
    return name;
}

}
