#include <common.h>
#include <spm/camdrv.h>
#define dispEntry _hdr_dispEntry
#include <spm/dispdrv.h>
#undef dispEntry
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

void dispEntry(s32 cameraId, s32 renderMode, f32 z, DispCallback * callback, void * callbackParam);

extern void * func_8005fc64(const char * group, const char * name);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern void func_8005fab0(GXColor col);
extern void func_8005fad8(GXColor col);
extern void func_8005fb5c(s32 param_1);
extern void func_8005fb68(s32 param_1);
extern void func_8005fb74(s32 param_1);
extern void func_8005fbe4(s32 param_1);
extern void func_8005fc3c(s32 param_1);
extern GXColor func_800611e4(s32 colorType);
extern EffEntry * func_800ab2ec(s32 type, f32 x, f32 y, f32 z);
extern void func_800ab3f0(EffEntry * entry, s32 cameraId);
extern void func_800ab3fc(EffEntry * entry, Vec3 * pos);

typedef struct
{
    /* 0x00 */ u8 visible;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 vx;
    /* 0x10 */ f32 vy;
    /* 0x14 */ s32 frame;
} PureHeartPartC;

typedef struct
{
    /* 0x00 */ u8 visible;
    /* 0x04 */ f32 rotX;
    /* 0x08 */ f32 rotY;
    /* 0x0C */ f32 rotZ;
    /* 0x10 */ f32 velX;
    /* 0x14 */ f32 velY;
    /* 0x18 */ f32 velZ;
    /* 0x1C */ s32 frame;
} PureHeartPartD;

typedef struct
{
    /* 0x00 */ u8 visible;
    /* 0x04 */ s32 frame;
} PureHeartSubE;

typedef struct
{
    /* 0x000 */ s32 type;
    /* 0x004 */ s32 colorType;
    /* 0x008 */ s32 state;
    /* 0x00C */ u8 active;
    /* 0x010 */ Vec3 pos;
    /* 0x01C */ s32 unk_01c;
    /* 0x020 */ void * animA;
    /* 0x024 */ void * animB;
    /* 0x028 */ void * animC;
    /* 0x02C */ void * animD;
    /* 0x030 */ void * animE;
    /* 0x034 */ void * animE2;
    /* 0x038 */ u8 showHeart;
    /* 0x03C */ s32 frame;
    /* 0x040 */ PureHeartPartC partC[3];
    /* 0x088 */ PureHeartPartD partD[12];
    /* 0x208 */ PureHeartSubE subE[2];
    /* 0x218 */ f32 scale;
    /* 0x21C */ s32 cameraId;
    /* 0x220 */ u8 auraFlag;
    /* 0x224 */ f32 auraAlpha;
    /* 0x228 */ f32 targetAlpha;
    /* 0x22C */ f32 alpha;
    /* 0x230 */ f32 rotY;
    /* 0x234 */ f32 rotSpeed;
    /* 0x238 */ f32 targetRotY;
    /* 0x23C */ u8 bodyFlag;
    /* 0x240 */ f32 bodyAlpha;
    /* 0x244 */ u8 colorBlendFlag;
    /* 0x248 */ f32 colorBlend;
    /* 0x24C */ s32 mode;
    /* 0x250 */ s32 modeState;
    /* 0x254 */ f32 heartScale;
    /* 0x258 */ f32 auraScale;
    /* 0x25C */ f32 fadeAlpha;
    /* 0x260 */ f32 modeAlpha;
    /* 0x264 */ EffEntry * childEff;
} EffPureHeartWork;

EffEntry * func_80094e44(s32 type, f32 x, f32 y, f32 z);
void func_80095244(EffEntry * entry, f32 x, f32 y, f32 z);
void func_80095258(EffEntry * entry, f32 * x, f32 * y, f32 * z);
void func_80095278(EffEntry * entry, s32 * type);
void func_80095288(EffEntry * entry, u32 alpha);
void func_800952d8(EffEntry * entry, s32 cameraId);
void func_800952e4(EffEntry * entry);
void func_800952fc(EffEntry * entry, f32 alpha);
void func_8009530c(EffEntry * entry, u8 flag);
void func_80095318(EffEntry * entry, s32 flag);
void func_800953a8(EffEntry * entry, u8 flag);
void func_800953b4(EffEntry * entry, u8 flag);
void func_800953c0(EffEntry * entry, s32 flag);
void func_800953e0(EffEntry * entry, s32 a, s32 b, s32 c, s32 d);
void func_80095444(EffEntry * entry, s32 mode);
void func_80095568(EffEntry * entry);
void func_80095cf0(s32 cameraId, void * param);

EffEntry * func_80094e44(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = effEntry();
    *(const char **) entry->unknown_0x14 = "pure_heart";
    EffPureHeartWork * wp = (EffPureHeartWork *) __memAlloc(HEAP_EFFECT, sizeof(EffPureHeartWork));
    entry->userWork = wp;
    entry->mainFunc = func_80095568;
    entry->flags |= 2;
    wp->cameraId = 5;
    wp->type = type;
    wp->state = 0;

    if (type < 8)
    {
        wp->active = 1;
    }
    else if (type < 16)
    {
        wp->active = 0;
    }
    else
    {
        wp->active = 1;
    }

    if (wp->type < 16)
    {
        wp->colorType = type % 8;
    }
    else
    {
        wp->colorType = 8;
    }

    if (wp->type == 16)
    {
        wp->animA = func_8005fc64("pure_heart", "A");
        wp->animB = func_8005fc64("chaos", "A");
        wp->animC = func_8005fc64("chaos", "C");
        wp->animD = func_8005fc64("chaos", "D");
        wp->animE = func_8005fc64("chaos", "E");
        wp->animE2 = func_8005fc64("pure_heart", "E");
    }
    else
    {
        wp->animA = func_8005fc64("pure_heart", "A");
        wp->animB = func_8005fc64("pure_heart", "B");
        wp->animC = func_8005fc64("pure_heart", "C");
        wp->animD = func_8005fc64("pure_heart", "D");
        wp->animE = func_8005fc64("pure_heart", "E");
    }

    wp->frame = 0;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->rotY = 0.0f;
    wp->rotSpeed = 2.0f;

    s32 i;
    for (i = 0; i < 3; i++)
    {
        wp->partC[i].frame = i * 20;
        f32 angle = frand(360.0f);
        f32 radius = 10.0f;
        f32 cosx;
        f32 sinx;
        f32 t = (f32) wp->partC[i].frame / 60.0f;
        sincosf(angle, &sinx, &cosx);
        wp->partC[i].x = t * (sinx * radius);
        wp->partC[i].y = t * (cosx * radius);
        wp->partC[i].vx = (sinx * radius) / 60.0f;
        wp->partC[i].vy = (cosx * radius) / 60.0f;
    }

    for (i = 0; i < 12; i++)
    {
        wp->partD[i].frame = (i / 3) * 30;
        wp->partD[i].rotX = frand(360.0f);
        wp->partD[i].rotY = frand(360.0f);
        wp->partD[i].rotZ = frand(360.0f);
        wp->partD[i].velX = frand(3.0f) - 1.5f;
        wp->partD[i].velY = frand(3.0f) - 1.5f;
        wp->partD[i].velZ = frand(3.0f) - 1.5f;
    }

    wp->subE[0].frame = 0;
    wp->subE[1].frame = 30;

    wp->showHeart = 0;
    wp->partC[0].visible = 0;
    wp->partC[1].visible = 0;
    wp->partC[2].visible = 0;
    for (i = 0; i < 12; i++)
    {
        wp->partD[i].visible = 1;
    }
    wp->subE[0].visible = 0;
    wp->subE[1].visible = 0;
    wp->scale = 1.0f;
    wp->auraFlag = 1;
    wp->auraAlpha = 1.0f;
    wp->targetAlpha = 1.0f;
    wp->alpha = 1.0f;
    wp->targetRotY = -1.0f;
    wp->bodyFlag = 1;
    wp->bodyAlpha = 1.0f;
    wp->colorBlendFlag = 1;
    wp->colorBlend = 1.0f;
    wp->mode = -1;
    wp->modeState = 0;
    wp->heartScale = 1.0f;
    wp->auraScale = 1.0f;
    wp->fadeAlpha = 1.0f;
    wp->modeAlpha = 1.0f;
    wp->childEff = NULL;
    return entry;
}

void func_80095244(EffEntry * entry, f32 x, f32 y, f32 z)
{
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
}

void func_80095258(EffEntry * entry, f32 * x, f32 * y, f32 * z)
{
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    *x = wp->pos.x;
    *y = wp->pos.y;
    *z = wp->pos.z;
}

void func_80095278(EffEntry * entry, s32 * type)
{
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    *type = wp->type;
}

void func_80095288(EffEntry * entry, u32 alpha)
{
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    wp->auraAlpha = (f32) alpha / 255.0f;
    wp->scale = (f32) alpha / 255.0f;
}

void func_800952d8(EffEntry * entry, s32 cameraId)
{
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    wp->cameraId = cameraId;
}

void func_800952e4(EffEntry * entry)
{
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    wp->active = 1;
    wp->scale = 0.0f;
}

void func_800952fc(EffEntry * entry, f32 alpha)
{
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    wp->alpha = alpha;
    wp->targetAlpha = alpha;
}

void func_8009530c(EffEntry * entry, u8 flag)
{
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    wp->auraFlag = flag;
}

void func_80095318(EffEntry * entry, s32 flag)
{
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    if (flag != 0)
    {
        wp->targetRotY = -1.0f;
    }
    else if (wp->targetRotY < 0.0f)
    {
        wp->targetRotY = (f32) (((s32) (wp->rotY + 180.0f) / 180) * 180);
    }
}

void func_800953a8(EffEntry * entry, u8 flag)
{
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    wp->bodyFlag = flag;
}

void func_800953b4(EffEntry * entry, u8 flag)
{
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    wp->colorBlendFlag = flag;
}

void func_800953c0(EffEntry * entry, s32 flag)
{
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    wp->targetAlpha = (flag != 0) ? 1.0f : 0.0f;
}

void func_800953e0(EffEntry * entry, s32 a, s32 b, s32 c, s32 d)
{
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    if (b != 0)
    {
        wp->auraFlag = 0;
        wp->auraAlpha = 0.0f;
    }
    if (c != 0)
    {
        wp->bodyFlag = 0;
        wp->bodyAlpha = 0.0f;
    }
    if (a != 0)
    {
        wp->targetRotY = 0.0f;
        wp->rotY = 0.0f;
    }
    if (d != 0)
    {
        wp->colorBlendFlag = 0;
        wp->colorBlend = 0.0f;
    }
}

void func_80095444(EffEntry * entry, s32 mode)
{
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    switch (mode)
    {
        case 5:
            if (wp->childEff != NULL)
            {
                effSoftDelete(wp->childEff);
                wp->childEff = NULL;
            }
            wp->childEff = func_800ab2ec(1, wp->pos.x, wp->pos.y, wp->pos.z);
            func_800ab3f0(wp->childEff, wp->cameraId);
            return;
        case 1:
            if (wp->childEff != NULL)
            {
                effSoftDelete(wp->childEff);
                wp->childEff = NULL;
            }
            wp->childEff = func_800ab2ec(0, wp->pos.x, wp->pos.y, wp->pos.z);
            func_800ab3f0(wp->childEff, wp->cameraId);
            break;
        case 3:
            if (wp->childEff != NULL)
            {
                effSoftDelete(wp->childEff);
                wp->childEff = NULL;
            }
            break;
        case 2:
        case 4:
            if (wp->childEff != NULL)
            {
                effSoftDelete(wp->childEff);
                wp->childEff = NULL;
            }
            break;
        case 7:
            wp->modeAlpha = 0.2f;
            break;
        case 8:
            wp->modeAlpha = 1.0f;
            break;
        case 0:
        case 6:
            break;
    }
    wp->mode = mode;
    wp->modeState = 0;
}

void func_80095568(EffEntry * entry)
{
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    switch (wp->state)
    {
        case 0:
            if (wp->active != 0)
            {
                wp->showHeart = 1;
                s32 i;
                for (i = 0; i < 3; i++)
                {
                    wp->partC[i].visible = 1;
                }
                for (i = 0; i < 12; i++)
                {
                    wp->partD[i].visible = 1;
                }
                wp->subE[0].visible = 1;
                wp->subE[1].visible = 1;
                wp->state++;
            }
            break;
        case 1:
            wp->scale += 1.0f / 120.0f;
            if (wp->scale > 1.0f)
            {
                wp->scale = 1.0f;
            }
            break;
    }

    if (wp->auraFlag != 0)
    {
        wp->auraAlpha += 1.0f / 120.0f;
        if (wp->auraAlpha > 1.0f)
        {
            wp->auraAlpha = 1.0f;
        }
    }
    else
    {
        wp->auraAlpha -= 1.0f / 120.0f;
        if (wp->auraAlpha < 0.0f)
        {
            wp->auraAlpha = 0.0f;
        }
    }

    s32 i;
    for (i = 0; i < 3; i++)
    {
        if (wp->partC[i].visible != 0)
        {
            if (wp->partC[i].frame > 60)
            {
                wp->partC[i].frame = 0;
                f32 angle = frand(360.0f);
                f32 radius = 10.0f;
                f32 cosx;
                f32 sinx;
                f32 t = (f32) wp->partC[i].frame / 60.0f;
                sincosf(angle, &sinx, &cosx);
                wp->partC[i].x = t * (sinx * radius);
                wp->partC[i].y = t * (cosx * radius);
                wp->partC[i].vx = (sinx * radius) / 60.0f;
                wp->partC[i].vy = (cosx * radius) / 60.0f;
            }
            wp->partC[i].x += wp->partC[i].vx;
            wp->partC[i].y += wp->partC[i].vy;
            wp->partC[i].frame++;
        }
    }

    for (i = 0; i < 2; i++)
    {
        if (wp->subE[i].visible != 0)
        {
            if (wp->subE[i].frame > 60)
            {
                wp->subE[i].frame = 0;
            }
            wp->subE[i].frame++;
        }
    }

    for (i = 0; i < 12; i++)
    {
        if (wp->partD[i].visible != 0)
        {
            if (wp->partD[i].frame > 120)
            {
                wp->partD[i].frame = 0;
                wp->partD[i].rotX = frand(360.0f);
                wp->partD[i].rotY = frand(360.0f);
                wp->partD[i].rotZ = frand(360.0f);
                wp->partD[i].velX = frand(3.0f) - 1.5f;
                wp->partD[i].velY = frand(3.0f) - 1.5f;
                wp->partD[i].velZ = frand(3.0f) - 1.5f;
            }
            wp->partD[i].rotX += wp->partD[i].velX;
            wp->partD[i].rotY += wp->partD[i].velY;
            wp->partD[i].rotZ += wp->partD[i].velZ;
            wp->partD[i].frame++;
        }
    }

    if (wp->targetRotY >= 0.0f)
    {
        f32 step = 0.2f + (wp->rotSpeed * (wp->targetRotY - wp->rotY)) / 90.0f;
        if (step > wp->rotSpeed)
        {
            step = wp->rotSpeed;
        }
        wp->rotY += step;
        if (wp->rotY > wp->targetRotY)
        {
            wp->rotY = wp->targetRotY;
        }
    }
    else
    {
        wp->rotY += wp->rotSpeed;
    }

    if (wp->bodyFlag != 0)
    {
        wp->bodyAlpha += 1.0 / 120.0;
        if (wp->bodyAlpha > 1.0f)
        {
            wp->bodyAlpha = 1.0f;
        }
    }
    else
    {
        wp->bodyAlpha -= 1.0 / 120.0;
        if (wp->bodyAlpha < 0.0f)
        {
            wp->bodyAlpha = 0.0f;
        }
    }

    if (wp->colorBlendFlag != 0)
    {
        wp->colorBlend += 1.0 / 120.0;
        if (wp->colorBlend > 1.0f)
        {
            wp->colorBlend = 1.0f;
        }
    }
    else
    {
        wp->colorBlend -= 1.0 / 120.0;
        if (wp->colorBlend < 0.0f)
        {
            wp->colorBlend = 0.0f;
        }
    }

    wp->frame++;

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;

    if (wp->childEff != NULL)
    {
        func_800ab3fc(wp->childEff, &pos2);
    }

    switch (wp->mode)
    {
        case 0:
            wp->heartScale = 0.0f;
            wp->auraScale = 0.0f;
            break;
        case 1:
            switch (wp->modeState)
            {
                case 0:
                    wp->modeState++;
                    break;
                case 1:
                    wp->auraScale += 1.0f / 120.0f;
                    if (wp->auraScale > 1.0f)
                    {
                        wp->auraScale = 1.0f;
                        wp->modeState++;
                    }
                    break;
            }
            break;
        case 2:
            switch (wp->modeState)
            {
                case 0:
                    wp->modeState++;
                    break;
                case 1:
                    wp->auraScale -= 1.0f / 120.0f;
                    if (wp->auraScale < 0.0f)
                    {
                        wp->auraScale = 0.0f;
                        wp->modeState++;
                    }
                    break;
            }
            break;
        case 3:
            switch (wp->modeState)
            {
                case 0:
                    wp->modeState++;
                    break;
                case 1:
                    wp->heartScale += 1.0f / 120.0f;
                    if (wp->heartScale > 1.0f)
                    {
                        wp->heartScale = 1.0f;
                        wp->modeState++;
                    }
                    break;
            }
            break;
        case 4:
            switch (wp->modeState)
            {
                case 0:
                    wp->modeState++;
                    break;
                case 1:
                    wp->heartScale -= 1.0f / 120.0f;
                    if (wp->heartScale < 0.0f)
                    {
                        wp->heartScale = 0.0f;
                        wp->modeState++;
                    }
                    break;
            }
            break;
        case 5:
            break;
        case 6:
            switch (wp->modeState)
            {
                case 0:
                    wp->fadeAlpha = 0.0f;
                    wp->auraScale = 1.0f;
                    wp->heartScale = 1.0f;
                    wp->modeState++;
                    break;
                case 1:
                    wp->fadeAlpha += 0.3f;
                    if (wp->fadeAlpha > 1.0f)
                    {
                        wp->fadeAlpha = 1.0f;
                        wp->modeState++;
                    }
                    break;
                case 2:
                    wp->fadeAlpha -= 0.05f;
                    if (wp->fadeAlpha < 0.0f)
                    {
                        wp->fadeAlpha = 0.0f;
                        effDelete(entry);
                        return;
                    }
                    break;
            }
            break;
    }

    if (0.0f == wp->heartScale && 0.0f == wp->auraScale)
    {
        return;
    }
    if (0.0f == wp->fadeAlpha)
    {
        return;
    }

    dispEntry(wp->cameraId, 10, ((f32 (*)(Vec3 *)) dispCalcZ)(&pos2), func_80095cf0, entry);
}

void func_80095cf0(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EffPureHeartWork * wp = (EffPureHeartWork *) entry->userWork;
    Mtx34 mtx1;
    Mtx34 mtx2;
    Mtx34 mtx3;
    Mtx34 rotMtx;
    GXColor col = func_800611e4(wp->colorType);
    PSMTXTrans(mtx1, wp->pos.x, wp->pos.y, wp->pos.z);

    if (wp->targetRotY < 0.0f)
    {
        ((void (*)(Mtx34, char, f32)) PSMTXRotRad)(
            rotMtx, 'y', (f32) DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle));
        ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, rotMtx, mtx1);
    }

    f32 scale = wp->scale;
    if (wp->type == 16)
    {
        scale *= 1.8f;
    }
    PSMTXScale(mtx2, scale, scale, scale);
    ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, mtx2, mtx1);

    if (1.0f != wp->colorBlend)
    {
        col.r = (u8) (wp->colorBlend * (f32) col.r);
        col.g = (u8) (wp->colorBlend * (f32) col.g);
        col.b = (u8) (wp->colorBlend * (f32) col.b);
    }

    if (wp->targetAlpha != wp->alpha)
    {
        f32 target = wp->targetAlpha;
        if (0.0f == wp->targetAlpha)
        {
            target += -0.001f;
        }
        if (1.0f == wp->targetAlpha)
        {
            target += 0.001f;
        }
        wp->alpha += 0.05f * (target - wp->alpha);
        if (wp->alpha < 0.0f)
        {
            wp->alpha = 0.0f;
        }
        if (wp->alpha > 1.0f)
        {
            wp->alpha = 1.0f;
        }
    }

    func_8005fbe4(1);
    func_8005fb68(0);

    if (wp->type == 16)
    {
        GXColor colE = { 0xFF, 0xFF, 0xFF, (u8) ((f32) col.a * wp->fadeAlpha) };
        func_8005fab0(colE);
        func_8005fc3c(0);
        s32 i;
        for (i = 0; i < 2; i++)
        {
            if (wp->subE[i].visible != 0)
            {
                ((void (*)(Mtx34, char, f32)) PSMTXRotRad)(
                    mtx2, 'y', (f32) DEG_TO_RAD((f32) (wp->frame * 2)));
                ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, mtx2, mtx2);
                func_8005fb5c(2);
                func_8005f82c(wp->animE, mtx2, (f32) (wp->subE[i].frame - 1));
                func_8005fb5c(-1);
            }
        }
    }

    {
        func_8005fab0((GXColor) { 0x00, 0x00, 0x00, (u8) ((f32) col.a * wp->fadeAlpha * wp->bodyAlpha * wp->modeAlpha) });
        s32 i;
        for (i = 0; i < 2; i++)
        {
            if (wp->subE[i].visible != 0)
            {
                if (wp->type == 16)
                {
                    func_8005fb74(0);
                    func_8005fc3c(3);
                    func_8005f82c(wp->animE2, mtx1, (f32) (wp->subE[i].frame - 1));
                }
                else
                {
                    func_8005fc3c(2);
                    func_8005f82c(wp->animE, mtx1, (f32) (wp->subE[i].frame - 1));
                }
            }
        }
    }

    func_8005fbe4(0);
    func_8005fb74(0);
    func_8005fab0((GXColor) { 0xFF, 0xFF, 0xFF, 0xFF });
    func_8005fb68(-1);

    f32 zero = 0.0f;
    if (zero != wp->auraAlpha)
    {
        GXColor colD = col;
        colD.a = (u8) (255.0f * (wp->auraAlpha * wp->auraScale * wp->fadeAlpha));
        if (wp->type == 16)
        {
            colD.r = colD.g = colD.b = 0xFF;
        }
        func_8005fab0(colD);
        s32 i;
        for (i = 0; i < 12; i++)
        {
            if (wp->partD[i].visible != 0)
            {
                ((void (*)(Mtx34, char, f32)) PSMTXRotRad)(
                    mtx2, 'z', (f32) DEG_TO_RAD(wp->partD[i].rotZ));
                ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, mtx2, mtx3);
                ((void (*)(Mtx34, char, f32)) PSMTXRotRad)(
                    mtx2, 'y', (f32) DEG_TO_RAD(wp->partD[i].rotY));
                ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx3, mtx2, mtx3);
                ((void (*)(Mtx34, char, f32)) PSMTXRotRad)(
                    mtx2, 'x', (f32) DEG_TO_RAD(wp->partD[i].rotX));
                ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx3, mtx2, mtx2);
                func_8005f82c(wp->animD, mtx2, (f32) (wp->partD[i].frame - 1));
            }
        }
        func_8005fb74(0);
        func_8005fab0((GXColor) { 0xFF, 0xFF, 0xFF, 0xFF });
    }

    f32 hs = wp->heartScale * wp->alpha;
    PSMTXScale(mtx2, hs, hs, hs);
    ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, mtx2, mtx1);

    if (wp->showHeart != 0)
    {
        ((void (*)(Mtx34, char, f32)) PSMTXRotRad)(
            mtx2, 'y', (f32) DEG_TO_RAD(wp->rotY));
        ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, mtx2, mtx3);

        func_8005fab0((GXColor) { col.r, col.g, col.b, (u8) ((f32) col.a * wp->fadeAlpha) });
        func_8005fad8((GXColor) { 0xFF, 0xFF, 0xFF, (u8) ((f32) col.a * wp->fadeAlpha) });
        func_8005fb5c(1);
        func_8005f82c(wp->animA, mtx3, (f32) (wp->frame - 1));
        func_8005fb5c(-1);

        func_8005fad8((GXColor) { 0xFF, 0xFF, 0xFF, 0xFF });

        func_8005fab0((GXColor) { 0xFF, 0xFF, 0xFF, (u8) ((f32) col.a * wp->fadeAlpha * wp->colorBlend) });
        func_8005f82c(wp->animB, mtx3, (f32) (wp->frame - 1));

        func_8005fab0((GXColor) { col.r, col.g, col.b, (u8) ((f32) col.a * wp->fadeAlpha) });
        func_8005fad8((GXColor) { 0xFF, 0xFF, 0xFF, (u8) ((f32) col.a * wp->fadeAlpha) });
        func_8005fb5c(2);
        func_8005f82c(wp->animA, mtx3, (f32) (wp->frame - 1));
        func_8005fb5c(-1);

        func_8005fab0((GXColor) { 0xFF, 0xFF, 0xFF, 0xFF });
        func_8005fad8((GXColor) { 0xFF, 0xFF, 0xFF, 0xFF });
    }

    func_8005fab0((GXColor) { col.r, col.g, col.b, (u8) ((f32) col.a * wp->fadeAlpha) });
    func_8005fad8((GXColor) { 0xFF, 0xFF, 0xFF, (u8) ((f32) col.a * wp->fadeAlpha) });

    s32 i;
    for (i = 0; i < 3; i++)
    {
        if (wp->partC[i].visible != 0)
        {
            PSMTXTrans(mtx2, wp->partC[i].x, wp->partC[i].y, 0.0f);
            ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, mtx2, mtx3);
            func_8005f82c(wp->animC, mtx3, (f32) (wp->partC[i].frame - 1));
        }
    }

    func_8005fab0((GXColor) { 0xFF, 0xFF, 0xFF, 0xFF });
    func_8005fad8((GXColor) { 0xFF, 0xFF, 0xFF, 0xFF });
}

}
