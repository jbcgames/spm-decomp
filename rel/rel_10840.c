#define gp _unused_gp
#define mobjNameToPtr _unused_mobjNameToPtr
#define mobjGetModelName _unused_mobjGetModelName
#define marioGetPtr _unused_marioGetPtr
#define frand _unused_frand
#define strcmp _unused_strcmp
#define sin _unused_sin

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

#undef gp
#undef mobjNameToPtr
#undef mobjGetModelName
#undef marioGetPtr
#undef frand
#undef strcmp
#undef sin

extern "C" {

extern u8 * gp;

extern u8 * mobjNameToPtr(const char * name);
extern const char * mobjGetModelName(u8 * mobj);
extern u8 * marioGetPtr(void);
extern void func_800fab28(const char * name, f32 * x, f32 * y, f32 * z);
extern f32 frand(f32 max);
extern s32 strcmp(const char * a, const char * b);
extern s32 func_80166ae0(void);
extern f64 sin(f64 x);
extern void func_800fac0c(const char * name);
extern void func_800fab88(const char * name, f32 x, f32 y, f32 z);

s32 func_80c5613c(EvtEntry * entry, bool isFirstCall);
const char * func_80c56508(const char * name);
const char * func_80c565bc(const char * name);

s32 func_80c5613c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 dir = evtGetValue(entry, args[1]);
    u8 * mobj = mobjNameToPtr(name);
    const char * modelName = mobjGetModelName(mobj);
    u8 * mario = marioGetPtr();
    f32 x, y, z;
    func_800fab28(name, &x, &y, &z);

    if (isFirstCall)
    {
        if (dir == 0)
        {
            y = 1100.0f + frand(200.0f);
            z = -140.0f + frand(280.0f);
            *(f32 *)((u8 *)entry + 0x74) = 2.0f + frand(1.0f);
            *(f32 *)((u8 *)entry + 0x78) = 0.0f;
            if (strcmp(modelName, "MOBJ_ta3_kaze_aka") == 0)
            {
                f32 targetY = 1050.0f + frand(50.0f);
                f32 frames = (1600.0f - x) / *(f32 *)((u8 *)entry + 0x74);
                *(f32 *)((u8 *)entry + 0x78) = (targetY - y) / frames;
            }
        }
        else
        {
            *(f32 *)(mobj + 0x34) = 180.0f;
            y = (1100.0f + frand(200.0f)) - 300.0f;
            z = -140.0f + frand(280.0f);
            *(f32 *)((u8 *)entry + 0x74) = -(2.0f + frand(1.0f));
            *(f32 *)((u8 *)entry + 0x78) = 0.0f;
        }
    }

    u16 st = *(u16 *)(mario + 0x2c);
    if (st != 0x49 && st != 0x47 && st != 0x48 && !func_80166ae0())
    {
        x += *(f32 *)((u8 *)entry + 0x74);
        y += *(f32 *)((u8 *)entry + 0x78);
        y += (f32)sin((f32)*(u32 *)(gp + 0x14) / 20.0f + (f32)(*(s32 *)(mobj + 0x48) * 7));
    }

    if (strcmp(modelName, "MOBJ_ta3_kaze_aka") == 0)
    {
        if (dir == 0)
        {
            if (x > 1600.0f)
            {
                if ((*(u32 *)(gp + 0x14) + *(u32 *)(mobj + 0x48)) % 10 < 5)
                {
                    *(u32 *)mobj |= 0x4000;
                }
                else
                {
                    *(u32 *)mobj &= ~0x4000;
                }
            }
            if (x > 1700.0f)
            {
                func_800fac0c(name);
                return 2;
            }
        }
        else
        {
            if (x < -450.0f)
            {
                if ((*(u32 *)(gp + 0x14) + *(u32 *)(mobj + 0x48)) % 10 < 5)
                {
                    *(u32 *)mobj |= 0x4000;
                }
                else
                {
                    *(u32 *)mobj &= ~0x4000;
                }
            }
            if (x < -550.0f)
            {
                func_800fac0c(name);
                return 2;
            }
        }
    }

    if (x > 2000.0f)
    {
        func_800fac0c(name);
        return 2;
    }

    func_800fab88(name, x, y, z);
    return 0;
}

const char * func_80c56508(const char * name)
{
    u8 * mario = marioGetPtr();
    s8 ch = *(s8 *)(mario + 0x38);
    if (ch == 1)
    {
        if (strcmp(name, "S_1") == 0)
        {
            return "S_1B";
        }
    }
    else if (ch == 2)
    {
        if (strcmp(name, "S_1") == 0)
        {
            return "S_1H";
        }
        if (strcmp(name, "T_1") == 0)
        {
            return "T_1J";
        }
    }
    return name;
}

const char * func_80c565bc(const char * name)
{
    u8 * mario = marioGetPtr();
    if ((s32)*(u8 *)(mario + 0x38) == 1)
    {
        if (strcmp(name, "S_1") == 0)
        {
            return "S_1B";
        }
    }
    return name;
}

}
