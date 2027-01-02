#define gp _unused_gp
#define __assert _unused___assert
#define itemNameToPtr _unused_itemNameToPtr
#define itemEntry _unused_itemEntry
#define itemDelete _unused_itemDelete
#define sprintf _unused_sprintf
#define irand _unused_irand
#define camGetPtr _unused_camGetPtr
#define PSMTXRotRad _unused_PSMTXRotRad
#define PSMTXMultVec _unused_PSMTXMultVec
#define PSVECAdd _unused_PSVECAdd
#define effSetName _unused_effSetName
#define effNameToPtr _unused_effNameToPtr
#define effSoftDelete _unused_effSoftDelete
#define effDelete _unused_effDelete
#define __memAlloc _unused___memAlloc
#define memset _unused_memset
#define marioGetPtr _unused_marioGetPtr
#define spmarioGetSystemLevel _unused_spmarioGetSystemLevel

#include <common.h>
#include <spm/evtmgr.h>

#undef gp
#undef __assert
#undef itemNameToPtr
#undef itemEntry
#undef itemDelete
#undef sprintf
#undef irand
#undef camGetPtr
#undef PSMTXRotRad
#undef PSMTXMultVec
#undef PSVECAdd
#undef effSetName
#undef effNameToPtr
#undef effSoftDelete
#undef effDelete
#undef __memAlloc
#undef memset
#undef marioGetPtr
#undef spmarioGetSystemLevel

extern "C" {

typedef struct ChocobarWork {
    char names[2][0x100];
    u8 unk_200;
    s8 typeIdx;
    s16 seq;
    u8 unk_204[4];
    u64 prevTime;
    u64 spawnTime;
} ChocobarWork;

extern u8 * gp;
extern ChocobarWork * lbl_80f65bf8;
extern s16 lbl_80e5fe40[];

extern void __assert(const char * file, s32 line, const char * cond);
extern u8 * itemNameToPtr(const char * name);
extern s32 sprintf(char * dst, const char * fmt, ...);
extern s32 irand(s32 max);
extern u8 * itemEntry(const char * name, s32 type, f32 x, f32 y, f32 z, s32 a, s32 b, s32 c);
extern u8 * camGetPtr(s32 id);
extern void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
extern void PSMTXMultVec(Mtx34 m, Vec3 * src, Vec3 * dst);
extern void PSVECAdd(Vec3 * a, Vec3 * b, Vec3 * ab);
extern void * func_8025202c(s32 type, f32 x, f32 y, f32 z, f32 scale);
extern void effSetName(void * eff, const char * name);
extern void * __memAlloc(s32 heap, u32 size);
extern void * memset(void * dst, s32 val, u32 size);
extern void * marioGetPtr(void);
extern void * effNameToPtr(const char * name);
extern void effSoftDelete(void * eff);
extern void effDelete(void * eff);
extern void func_80252160(void * eff, f32 x, f32 y, f32 z);
extern s32 func_8007bc2c(const char * name);
extern void itemDelete(const char * name);
extern s32 spmarioGetSystemLevel(void);
extern s32 func_801c213c(void);

void func_80ca9148(void);
s32 func_80ca9400(EvtEntry * entry, bool isFirstCall);
s32 func_80ca9440(EvtEntry * entry, bool isFirstCall);

static inline ChocobarWork * getChocobarWork(void)
{
    if (lbl_80f65bf8 == NULL)
    {
        __assert("sp4_17.c", 0x4a, "chocobarWork");
    }
    return lbl_80f65bf8;
}

static inline s32 checkSpawn(void)
{
    ChocobarWork * wp = getChocobarWork();
    if (spmarioGetSystemLevel() != 0)
    {
        return 0;
    }
    if (func_801c213c() <= 0)
    {
        return 0;
    }
    u32 elapsed = (*(u32 *)(gp + 0xfc) - (u32)wp->spawnTime) / ((*(u32 *)0x800000f8 >> 2) / 1000);
    return !(0.001f * (f32)elapsed < 5.0f);
}

static inline void getEffPos(Vec3 * pos, Vec3 * effPos)
{
    Mtx34 mtx;
    Vec3 off;
    f32 rotY = *(f32 *)(camGetPtr(5) + 0x180);
    PSMTXRotRad(mtx, 'y', 0.017453292f * -rotY);
    off.x = 0.0f;
    off.y = 14.0f;
    off.z = 5.0f;
    PSMTXMultVec(mtx, &off, &off);
    PSVECAdd(pos, &off, effPos);
}

void func_80ca9148(void)
{
    ChocobarWork * wp = getChocobarWork();
    s32 i;
    for (i = 0; i < 2; i++)
    {
        char * p = wp->names[i];
        if (p[0] == '\0' || itemNameToPtr(p) == NULL)
        {
            break;
        }
    }
    if (i >= 2)
    {
        return;
    }
    wp->typeIdx++;
    if ((u32)(s32)wp->typeIdx >= 5)
    {
        wp->typeIdx = 0;
    }
    char * name = wp->names[i];
    sprintf(name, "chocobar%02d", wp->seq);
    wp->seq++;
    if (wp->seq > 99)
    {
        wp->seq = 0;
    }
    Vec3 pos;
    pos.x = 250.0f;
    pos.y = 50.0f + (200.0f * (f32)irand(9)) / 10.0f;
    pos.z = (200.0f * (f32)irand(9)) / 10.0f - 100.0f;
    s32 itemType = lbl_80e5fe40[wp->typeIdx];
    u8 * item = itemEntry(name, itemType, pos.x, pos.y, pos.z, 0, 0, 0);
    *(u32 *)item |= 0x01000000;

    Vec3 effPos;
    getEffPos(&pos, &effPos);

    s32 effType;
    switch (itemType)
    {
        case 0xb:
            effType = 3;
            break;
        case 0xc:
            effType = 2;
            break;
        case 0xd:
            effType = 1;
            break;
        case 0xe:
            effType = 4;
            break;
        case 0xf:
        default:
            effType = 0;
            break;
    }
    void * eff = func_8025202c(effType, effPos.x, effPos.y, effPos.z, 1.5f);
    effSetName(eff, name);
    wp->spawnTime = *(u64 *)(gp + 0xf8);
}

s32 func_80ca9400(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    lbl_80f65bf8 = (ChocobarWork *)__memAlloc(1, sizeof(ChocobarWork));
    memset(lbl_80f65bf8, 0, sizeof(ChocobarWork));
    return 2;
}

s32 func_80ca9440(EvtEntry * entry, bool isFirstCall)
{
    ChocobarWork * wp = getChocobarWork();
    marioGetPtr();
    if (isFirstCall)
    {
        wp->typeIdx = -1;
        wp->prevTime = *(u64 *)entry;
        wp->spawnTime = *(u64 *)entry;
    }

    u32 diffUs = ((*(u32 *)((u8 *)entry + 4) - (u32)wp->prevTime) * 8) / (((*(u32 *)0x800000f8 >> 2) / 125000));
    f32 dt = 60.0f * (0.000001f * (f32)diffUs);

    for (s32 i = 0; i < 2; i++)
    {
        char * name = wp->names[i];
        if (name[0] == '\0')
        {
            continue;
        }
        u8 * item = itemNameToPtr(name);
        if (item == NULL)
        {
            void * eff = effNameToPtr(name);
            if (eff != NULL)
            {
                effSoftDelete(eff);
            }
            name[0] = '\0';
            continue;
        }
        Vec3 pos;
        Vec3 effPos;
        if (*(u32 *)item & 0x00840000)
        {
            pos.x = *(f32 *)(item + 0x14);
            pos.y = *(f32 *)(item + 0x18);
            pos.z = *(f32 *)(item + 0x1c);
            getEffPos(&pos, &effPos);
            void * eff = effNameToPtr(name);
            if (eff != NULL)
            {
                func_80252160(eff, effPos.x, effPos.y, effPos.z);
            }
        }
        else if (!func_8007bc2c(name))
        {
            *(f32 *)(item + 0x14) -= 1.5f * dt;
            pos.x = *(f32 *)(item + 0x14);
            pos.y = *(f32 *)(item + 0x18);
            pos.z = *(f32 *)(item + 0x1c);
            getEffPos(&pos, &effPos);
            void * eff = effNameToPtr(name);
            if (eff != NULL)
            {
                func_80252160(eff, effPos.x, effPos.y, effPos.z);
            }
            if (*(f32 *)(item + 0x14) <= -250.0f)
            {
                itemDelete(name);
                void * eff2 = effNameToPtr(name);
                if (eff2 != NULL)
                {
                    effDelete(eff2);
                }
                name[0] = '\0';
            }
        }
    }

    if (checkSpawn())
    {
        func_80ca9148();
    }
    wp->prevTime = *(u64 *)entry;
    return 0;
}

}
