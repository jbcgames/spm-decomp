#include <common.h>
#include <spm/camdrv.h>
#define dispEntry _hdr_dispEntry
#include <spm/dispdrv.h>
#undef dispEntry
#define func_80061eb8 _hdr_func_80061eb8
#define func_80063198 _hdr_func_80063198
#define func_800631a4 _hdr_func_800631a4
#define func_800631ac _hdr_func_800631ac
#define func_800631b8 _hdr_func_800631b8
#include <spm/effdrv.h>
#undef func_80061eb8
#undef func_80063198
#undef func_800631a4
#undef func_800631ac
#undef func_800631b8
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

void dispEntry(s32 cameraId, s32 renderMode, f32 z, DispCallback * callback, void * callbackParam);

typedef struct
{
    /* 0x00 */ s32 type;
    /* 0x04 */ u32 data[6];
} RecoverySub;

typedef struct
{
    /* 0x00 */ s32 frame;
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s32 amount;
    /* 0x10 */ Vec3 pos;
    /* 0x1C */ f32 rotZ;
    /* 0x20 */ Vec3 offset;
    /* 0x2C */ s32 numDrops;
    /* 0x30 */ s32 spawnedDrops;
    /* 0x34 */ RecoverySub sub;
} EffSpmRecoveryWork;

typedef struct
{
    /* 0x00 */ void * anim;
    /* 0x04 */ s32 frame;
    /* 0x08 */ Vec3 pos;
    /* 0x14 */ f32 rotZ;
    /* 0x18 */ f32 scale;
    /* 0x1C */ Vec3 offset;
    /* 0x28 */ Vec3 localPos;
    /* 0x34 */ Vec3 vel;
    /* 0x40 */ RecoverySub sub;
} EffSpmRecoveryAWork;

typedef struct
{
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 vx;
    /* 0x0C */ f32 vy;
} RecoveryParticle;

typedef struct
{
    /* 0x000 */ void * anim;
    /* 0x004 */ s32 frame;
    /* 0x008 */ Vec3 pos;
    /* 0x014 */ f32 rotZ;
    /* 0x018 */ f32 scale;
    /* 0x01C */ Vec3 offset;
    /* 0x028 */ s32 count;
    /* 0x02C */ RecoveryParticle particles[32];
    /* 0x22C */ RecoverySub sub;
} EffSpmRecoveryBWork;

typedef struct
{
    /* 0x00 */ void * anim;
    /* 0x04 */ s32 frame;
    /* 0x08 */ s32 maxFrame;
    /* 0x0C */ s32 amount;
    /* 0x10 */ Vec3 pos;
    /* 0x1C */ f32 rotZ;
    /* 0x20 */ f32 scale;
    /* 0x24 */ Vec3 offset;
    /* 0x30 */ RecoverySub sub;
    /* 0x4C */ u8 firstFrame;
    /* 0x4D */ u8 pad_4d[3];
    /* 0x50 */ f32 unk_50;
} EffSpmRecoveryCWork;

typedef struct
{
    /* 0x00 */ u8 active;
    /* 0x01 */ s8 frame;
    /* 0x02 */ s16 rotZ;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
} RecoverySpark;

typedef struct
{
    /* 0x00 */ void * animD;
    /* 0x04 */ void * animE;
    /* 0x08 */ s32 frame;
    /* 0x0C */ Vec3 pos;
    /* 0x18 */ f32 rotZ;
    /* 0x1C */ f32 velX;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 localX;
    /* 0x2C */ f32 localY;
    /* 0x30 */ f32 velY;
    /* 0x34 */ f32 scale;
    /* 0x38 */ Vec3 offset;
    /* 0x44 */ s32 spawnCount;
    /* 0x48 */ s32 spawnTimer;
    /* 0x4C */ RecoverySpark sparks[5];
    /* 0x88 */ RecoverySub sub;
} EffSpmRecoveryDWork;

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void * handle);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern void func_8005f9dc(s32 param_1);
extern void func_8005fa9c(void (*callback)(s32, Mtx34, EffEntry *), EffEntry * entry);
extern void func_80061eb8(RecoverySub * sub, s32 param_2, f32 * x, f32 * y, f32 * z,
    Vec3 * offset, s32 * param_7, s32 * param_8, s32 param_9, s32 * param_10,
    f32 * rotZ, f32 param_12, f32 param_13);
extern void func_80063198(RecoverySub * sub);
extern s32 func_800631a4(RecoverySub * sub);
extern void func_800631ac(RecoverySub * sub);
extern void func_800631b8(RecoverySub * sub, s32 param_2, s32 param_3);
extern void func_800cc480(Mtx34 mtx, s32 param_2, s32 amount, u8 alpha, s32 param_5);

EffEntry * func_80091654(s32 amount, f32 x, f32 y, f32 z);
void func_80091788(EffEntry * entry);
void func_80091794(EffEntry * entry, s32 param_2, s32 param_3);
EffEntry * func_800917a0(const RecoverySub * sub, s32 angle);
EffEntry * func_8009192c(const RecoverySub * sub, s32 count);
EffEntry * func_80091be0(const RecoverySub * sub, f32 param_2);
void func_80091dc4(EffEntry * entry);
void func_800921cc(EffEntry * entry);
void func_80092344(EffEntry * entry);
void func_800924dc(EffEntry * entry);
void func_80092674(EffEntry * entry);
void func_800928f8(s32 pass, Mtx34 mtx, EffEntry * entry);
void func_80092994(s32 cameraId, void * param);
void func_80092ac4(s32 cameraId, void * param);
void func_80092c88(s32 cameraId, void * param);
void func_80092e08(s32 cameraId, void * param);

EffEntry * func_80091654(s32 amount, f32 x, f32 y, f32 z)
{
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "spm_recovery";
    EffSpmRecoveryWork * wp = (EffSpmRecoveryWork *)__memAlloc(HEAP_EFFECT, sizeof(EffSpmRecoveryWork));
    entry->userWork = wp;
    entry->mainFunc = func_80091dc4;
    entry->flags |= 2;

    if (amount < 0)
    {
        amount = 100;
    }
    wp->state = 0;
    wp->timer = 0;
    wp->amount = amount;
    wp->numDrops = (amount > 32) ? 32 : amount;
    if (wp->numDrops < 0)
    {
        wp->numDrops = 0;
    }
    Vec3 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    wp->pos.x = (f32)(f64)pos.x;
    wp->pos.y = (f32)(f64)pos.y;
    wp->pos.z = (f32)(f64)pos.z;
    wp->spawnedDrops = 0;
    func_80063198(&wp->sub);
    func_800631ac(&wp->sub);
    return entry;
}

void func_80091788(EffEntry * entry)
{
    EffSpmRecoveryWork * wp = (EffSpmRecoveryWork *)entry->userWork;
    func_800631ac(&wp->sub);
}

void func_80091794(EffEntry * entry, s32 param_2, s32 param_3)
{
    EffSpmRecoveryWork * wp = (EffSpmRecoveryWork *)entry->userWork;
    func_800631b8(&wp->sub, param_2, param_3);
}

static inline f32 getRecoveryScale(RecoverySub * sub)
{
    MarioWork * mario = marioGetPtr();
    if (func_800631a4(sub) == 1 && (mario->flags & 0x2000000))
    {
        return 0.6f;
    }
    return 1.0f;
}

EffEntry * func_800917a0(const RecoverySub * sub, s32 angle)
{
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "spm_recovery";
    EffSpmRecoveryAWork * wp = (EffSpmRecoveryAWork *)__memAlloc(HEAP_EFFECT, sizeof(EffSpmRecoveryAWork));
    entry->userWork = wp;
    entry->mainFunc = func_800921cc;
    entry->flags |= 2;

    wp->anim = func_8005fc64("recovery", "A");
    wp->frame = 0;
    wp->pos.x = wp->pos.y = wp->pos.z = 0.0f;

    f32 sinVal;
    f32 cosVal;
    sincosf((f32)angle, &sinVal, &cosVal);
    wp->localPos.x = 50.0f * sinVal;
    wp->localPos.y = 50.0f * cosVal;
    wp->localPos.z = 0.0f;
    wp->vel.x = (50.0f * -sinVal) / 30.0f;
    wp->vel.y = (50.0f * -cosVal) / 30.0f;
    wp->vel.z = 0.0f;
    wp->sub = *sub;
    wp->scale = getRecoveryScale(&wp->sub);
    return entry;
}

void _eff_spm_recovery_rodata_dummy(void);
void _eff_spm_recovery_rodata_dummy(void)
{
    (void)func_8005fc64("recovery", "C");
}

static inline EffEntry * effSpmRecoveryCEntry(const RecoverySub * sub, s32 amount)
{
    EffEntry * subEntry = effEntry();
    *(const char **)subEntry->unknown_0x14 = "spm_recovery";
    EffSpmRecoveryCWork * cwp = (EffSpmRecoveryCWork *)__memAlloc(HEAP_EFFECT, sizeof(EffSpmRecoveryCWork));
    subEntry->userWork = cwp;
    subEntry->mainFunc = func_80092344;
    subEntry->flags |= 2;

    cwp->anim = func_8005fc64("recovery", "C");
    cwp->amount = amount;
    Vec3 zero = { 0.0f, 0.0f, 0.0f };
    cwp->pos = zero;
    cwp->frame = 0;
    cwp->maxFrame = func_8005fe84(cwp->anim);
    cwp->sub = *sub;
    cwp->firstFrame = 1;
    cwp->unk_50 = 0.0f;
    cwp->scale = getRecoveryScale(&cwp->sub);
    return subEntry;
}

EffEntry * func_8009192c(const RecoverySub * sub, s32 count)
{
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "spm_recovery";
    EffSpmRecoveryBWork * wp = (EffSpmRecoveryBWork *)__memAlloc(HEAP_EFFECT, sizeof(EffSpmRecoveryBWork));
    entry->userWork = wp;
    entry->mainFunc = func_800924dc;
    entry->flags |= 2;

    wp->anim = func_8005fc64("recovery", "B");
    wp->frame = 0;
    wp->pos.x = wp->pos.y = wp->pos.z = 0.0f;
    wp->count = (count > 32) ? 32 : count;
    if (wp->count < 0)
    {
        wp->count = 0;
    }

    s32 i;
    for (i = 0; i < wp->count; i++)
    {
        wp->particles[i].x = 0.0f;
        wp->particles[i].y = 0.0f;

        f32 angle = 22.5f / (f32)wp->count;
        if (i & 1)
        {
            angle = -angle;
        }
        f32 spread = 4.5f;
        f32 speed;
        if (i & 1)
        {
            speed = 2.0f - frand(0.2f);
        }
        else
        {
            speed = 1.8f - frand(0.5f);
        }
        angle *= (f32)i;
#pragma warn_implicitconv off
        angle += frand(spread) - spread * 0.5;
#pragma warn_implicitconv reset

        f32 sinVal;
        f32 cosVal;
        sincosf(angle, &sinVal, &cosVal);
        wp->particles[i].vx = sinVal * speed;
        wp->particles[i].vy = -cosVal * speed;
    }

    wp->sub = *sub;
    wp->scale = getRecoveryScale(&wp->sub);
    return entry;
}

EffEntry * func_80091be0(const RecoverySub * sub, f32 param_2)
{
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "spm_recovery";
    EffSpmRecoveryDWork * wp = (EffSpmRecoveryDWork *)__memAlloc(HEAP_EFFECT, sizeof(EffSpmRecoveryDWork));
    entry->userWork = wp;
    entry->mainFunc = func_80092674;
    entry->flags |= 2;

    wp->animD = func_8005fc64("recovery", "D");
    wp->animE = func_8005fc64("recovery", "E");
    wp->frame = 0;
    wp->spawnCount = 0;
    wp->spawnTimer = 0;
    wp->pos.x = wp->pos.y = wp->pos.z = 0.0f;
    wp->unk_20 = param_2;
    wp->unk_24 = frand(0.5f);
    wp->localX = 0.0f;
    wp->velX = 2.0f * (0.5f + frand(0.1f));
    wp->localY = frand(360.0f);
    wp->velY = 4.0f + frand(2.0f);
    if (irand(1) != 0)
    {
        wp->velY *= -1.0f;
    }

    s32 i;
    for (i = 0; i < 5; i++)
    {
        wp->sparks[i].active = 0;
        wp->sparks[i].x = 0.0f;
        wp->sparks[i].y = 0.0f;
        wp->sparks[i].frame = 0;
        wp->sparks[i].rotZ = (s16)irand(360);
    }

    wp->sub = *sub;
    wp->scale = getRecoveryScale(&wp->sub);
    return entry;
}

void func_80091dc4(EffEntry * entry)
{
    EffSpmRecoveryWork * wp = (EffSpmRecoveryWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    s32 sp20;
    s32 sp1c;
    s32 sp18;
    func_80061eb8(&wp->sub, 1, &wp->pos.x, &wp->pos.y, &wp->pos.z, &wp->offset, &sp20, &sp1c, 0, &sp18, &wp->rotZ, 0.0f, 0.5f);

    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;

    switch (wp->state)
    {
        case 0:
            if (wp->spawnedDrops < wp->numDrops)
            {
                s32 i;
                s32 target;
                s32 diff;
                target = (wp->numDrops * wp->frame) / 20;
                if (target > wp->numDrops)
                {
                    target = wp->numDrops;
                }
                diff = target - wp->spawnedDrops;
                for (i = 0; i < diff; i++)
                {
                    func_800917a0(&wp->sub, irand(360));
                }
                wp->spawnedDrops = target;
            }
            else
            {
                wp->state++;
                wp->timer = 0;
                if (wp->amount < 11)
                {
                    spsndSFXOn_3D("SFX_I_RECOVER_HP_EFFECT_SMALL1", &wp->pos);
                }
                else if (wp->amount < 50)
                {
                    spsndSFXOn_3D("SFX_I_RECOVER_HP_EFFECT_MIDDLE1", &wp->pos);
                }
                else
                {
                    spsndSFXOn_3D("SFX_I_RECOVER_HP_EFFECT_BIG1", &wp->pos);
                }
            }
            break;
        case 1:
            if (wp->timer < 20)
            {
                wp->timer++;
            }
            else
            {
                effSpmRecoveryCEntry(&wp->sub, wp->amount);

                wp->state++;
                wp->timer = 0;
                if (wp->amount < 11)
                {
                    spsndSFXOn_3D("SFX_I_RECOVER_HP_SMALL1", &wp->pos);
                }
                else if (wp->amount < 50)
                {
                    spsndSFXOn_3D("SFX_I_RECOVER_HP_MIDDLE1", &wp->pos);
                }
                else
                {
                    spsndSFXOn_3D("SFX_I_RECOVER_HP_BIG1", &wp->pos);
                }
            }
            break;
        case 2:
            if (wp->timer < 4)
            {
                wp->timer++;
            }
            else
            {
                func_8009192c(&wp->sub, wp->amount);
                wp->state++;
                wp->timer = 0;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (wp->timer < 18)
            {
                wp->timer++;
            }
            else
            {
                static const f32 rates[5] = { -1.0f, 1.0f, 0.5f, -0.75f, 0.75f };
                s32 idx = wp->state - 3;
                func_80091be0(&wp->sub, 0.5f * rates[idx]);
                wp->state++;
                wp->timer = 0;
            }
            break;
        case 8:
            if (wp->timer < 30)
            {
                wp->timer++;
            }
            else
            {
                wp->state++;
                wp->timer = 0;
                effDelete(entry);
                return;
            }
            break;
    }

    wp->frame++;
}

void func_800921cc(EffEntry * entry)
{
    EffSpmRecoveryAWork * wp = (EffSpmRecoveryAWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    s32 sp20;
    s32 sp1c;
    s32 sp18;
    func_80061eb8(&wp->sub, 1, &wp->pos.x, &wp->pos.y, &wp->pos.z, &wp->offset, &sp20, &sp1c, 0, &sp18, &wp->rotZ, 0.0f, 0.5f);

    f32 target = getRecoveryScale(&wp->sub);
    wp->scale += 0.2f * (target - wp->scale);

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;

    if (wp->frame > 30)
    {
        effDelete(entry);
        return;
    }

    wp->localPos.x += wp->vel.x;
    wp->localPos.y += wp->vel.y;
    wp->localPos.z += wp->vel.z;
    wp->frame++;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_80092994, entry);
}

void func_80092344(EffEntry * entry)
{
    EffSpmRecoveryCWork * wp = (EffSpmRecoveryCWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    if (wp->frame > wp->maxFrame)
    {
        effDelete(entry);
        return;
    }

    Vec3 tmpPos;
    s32 sp20;
    s32 sp1c;
    s32 sp18;
    func_80061eb8(&wp->sub, 1, &tmpPos.x, &tmpPos.y, &tmpPos.z, &wp->offset, &sp20, &sp1c, 0, &sp18, &wp->rotZ, 0.0f, 0.5f);

    f32 target = getRecoveryScale(&wp->sub);
    wp->scale += 0.2f * (target - wp->scale);

    if (wp->firstFrame)
    {
        wp->pos.x = tmpPos.x;
        wp->pos.y = tmpPos.y;
        wp->pos.z = tmpPos.z;
        wp->firstFrame = 0;
    }
    else
    {
        wp->pos.x += 0.2f * (tmpPos.x - wp->pos.x);
        wp->pos.y += 0.2f * (tmpPos.y - wp->pos.y);
        wp->pos.z += 0.2f * (tmpPos.z - wp->pos.z);
    }

    wp->frame++;
    dispEntry(7, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos) - 1.0f, func_80092ac4, entry);
}

void func_800924dc(EffEntry * entry)
{
    EffSpmRecoveryBWork * wp = (EffSpmRecoveryBWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    s32 sp20;
    s32 sp1c;
    s32 sp18;
    func_80061eb8(&wp->sub, 1, &wp->pos.x, &wp->pos.y, &wp->pos.z, &wp->offset, &sp20, &sp1c, 0, &sp18, &wp->rotZ, 0.0f, 0.5f);

    f32 target = getRecoveryScale(&wp->sub);
    wp->scale += 0.2f * (target - wp->scale);

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;

    if (wp->frame > 40)
    {
        effDelete(entry);
        return;
    }

    s32 i;
    for (i = 0; i < wp->count; i++)
    {
        wp->particles[i].x += wp->particles[i].vx;
        wp->particles[i].y += wp->particles[i].vy;
        wp->particles[i].vy += -0.1f;
    }

    wp->frame++;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_80092c88, entry);
}

void func_80092674(EffEntry * entry)
{
    EffSpmRecoveryDWork * wp = (EffSpmRecoveryDWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    s32 sp20;
    s32 sp1c;
    s32 sp18;
    func_80061eb8(&wp->sub, 1, &wp->pos.x, &wp->pos.y, &wp->pos.z, &wp->offset, &sp20, &sp1c, 0, &sp18, &wp->rotZ, wp->unk_20, wp->unk_24);

    f32 target = getRecoveryScale(&wp->sub);
    wp->scale += 0.2f * (target - wp->scale);

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;

    switch (wp->spawnCount)
    {
        case 5:
            if (wp->spawnTimer > 0)
            {
                wp->spawnTimer--;
            }
            else if (wp->frame > 35)
            {
                effDelete(entry);
                return;
            }
            break;
        default:
            if (wp->spawnTimer > 0)
            {
                wp->spawnTimer--;
            }
            else
            {
                wp->sparks[wp->spawnCount].active = 1;
                wp->sparks[wp->spawnCount].x = 2.0f * (frand(1.2f) - 0.6f);
                wp->sparks[wp->spawnCount].y = wp->localX;
                wp->spawnCount++;
                wp->spawnTimer = 5;
            }
            break;
    }

    s32 i;
    for (i = 0; i < 5; i++)
    {
        if (wp->sparks[i].active)
        {
            wp->sparks[i].frame++;
        }
    }

    wp->localX += wp->velX;
    wp->localY += wp->velY;
    wp->frame++;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_80092e08, entry);
}

void func_800928f8(s32 pass, Mtx34 mtx, EffEntry * entry)
{
    EffSpmRecoveryCWork * wp = (EffSpmRecoveryCWork *)entry->userWork;
    if (pass == 1)
    {
        Mtx34 tmp;
        Mtx34 out;
        PSMTXScale(tmp, 0.124f, 0.124f, 0.124f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, out);
        PSMTXTrans(tmp, 0.0f, 40.0f, 0.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(out, tmp, out);
        func_800cc480(out, 0, wp->amount, 0xFF, 0);
    }
}

void func_80092994(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *)param;
    EffSpmRecoveryAWork * wp = (EffSpmRecoveryAWork *)entry->userWork;
    Mtx34 mtx1;
    Mtx34 mtx2;
    Mtx34 rotMtx;

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(
        rotMtx, 'y', (f32)DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle));
    PSMTXTrans(mtx1, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXScale(mtx2, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx2, 'z', (f32)DEG_TO_RAD(wp->rotZ));
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, rotMtx, mtx1);

    PSMTXTrans(mtx2, wp->offset.x + wp->localPos.x, wp->offset.y + wp->localPos.y,
        5.9f + (wp->offset.z + wp->localPos.z));
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
    func_8005f82c(wp->anim, mtx1, (f32)(wp->frame - 1));
}

void func_80092ac4(s32 cameraId, void * param)
{
    EffSpmRecoveryCWork * wp;
    EffEntry * entry;
    entry = (EffEntry *)param;
    wp = (EffSpmRecoveryCWork *)entry->userWork;
    Mtx34 mtx1;
    Mtx34 mtx2;
    Mtx34 rotMtx;

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(
        rotMtx, 'y', (f32)DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle));
    PSMTXTrans(mtx1, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXScale(mtx2, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx2, 'z', (f32)DEG_TO_RAD(wp->rotZ));
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, rotMtx, mtx1);

    PSMTXTrans(mtx2, wp->offset.x, wp->offset.y, 6.1f + wp->offset.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx2);
    func_8005f9dc(12);
    func_8005f82c(wp->anim, mtx2, (f32)(wp->frame - 1));
    func_8005f9dc(-1);

    if (wp->amount < 100)
    {
        PSMTXTrans(mtx2, wp->offset.x, wp->offset.y, 6.15f + wp->offset.z);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx2);
        func_8005fa9c(func_800928f8, entry);
        func_8005f82c(wp->anim, mtx2, (f32)(wp->frame - 1));
        func_8005fa9c(NULL, NULL);
    }
}

void func_80092c88(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *)param;
    EffSpmRecoveryBWork * wp = (EffSpmRecoveryBWork *)entry->userWork;
    Mtx34 mtx1;
    Mtx34 mtx2;
    Mtx34 rotMtx;

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(
        rotMtx, 'y', (f32)DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle));
    PSMTXTrans(mtx1, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXScale(mtx2, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx2, 'z', (f32)DEG_TO_RAD(wp->rotZ));
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, rotMtx, mtx1);

    s32 i;
    for (i = 0; i < wp->count; i++)
    {
        PSMTXTrans(mtx2, wp->offset.x + wp->particles[i].x, wp->offset.y + wp->particles[i].y,
            6.0f + wp->offset.z);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx2);
        func_8005f82c(wp->anim, mtx2, (f32)(wp->frame - 1));
    }
}

void func_80092e08(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *)param;
    EffSpmRecoveryDWork * wp = (EffSpmRecoveryDWork *)entry->userWork;
    Mtx34 mtx1;
    Mtx34 mtx2;
    Mtx34 mtx3;
    Mtx34 rotMtx;

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(
        rotMtx, 'y', (f32)DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle));
    PSMTXTrans(mtx1, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXScale(mtx2, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx2, 'z', (f32)DEG_TO_RAD(wp->rotZ));
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, rotMtx, mtx1);

    PSMTXTrans(mtx2, wp->offset.x, wp->offset.y + wp->localX, 6.2f + wp->offset.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx2, 'z', (f32)DEG_TO_RAD(wp->localY));
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
    func_8005f82c(wp->animD, mtx1, (f32)(wp->frame - 1));

    PSMTXTrans(mtx1, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXScale(mtx2, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx2, 'z', (f32)DEG_TO_RAD(wp->rotZ));
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, rotMtx, mtx1);

    s32 i;
    for (i = 0; i < 5; i++)
    {
        if (wp->sparks[i].active)
        {
            PSMTXTrans(mtx2, wp->offset.x + wp->sparks[i].x, wp->offset.y + wp->sparks[i].y,
                6.3f + wp->offset.z);
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx3);
            ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx2, 'z', (f32)DEG_TO_RAD((f32)wp->sparks[i].rotZ));
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx3, mtx2, mtx3);
            func_8005f82c(wp->animE, mtx3, (f32)(wp->sparks[i].frame - 1));
        }
    }
}

}
