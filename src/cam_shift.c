#include <common.h>
#include <spm/camdrv.h>
#include <spm/mario.h>
#include <spm/spmario.h>
#include <wii/os.h>

extern "C" {

typedef struct
{
    f32 curShift;
    f32 targetShift;
    f32 rate;
    f32 holdTimer;
    f32 active;
    OSTime prevTime;
    f32 holdThreshold;
    f32 maxStep;
    f32 accel;
    f32 prevPosX;
    f32 prevPosZ;
} CamShiftWork;

void func_8005401c(void);
void func_80054080(CamEntry * cam, MarioWork * mp, f32 * outShift);
void func_80054784(void);
void func_800547a0(void);

static CamShiftWork work;
static CamShiftWork * wp = &work;
static f32 shiftMax = 25.0f;

static inline f32 calcDelta(f32 val)
{
    u64 prevMs = (u64)OSTicksToMilliseconds(wp->prevTime);
    u64 nowMs = (u64)OSTicksToMilliseconds(gp->time);
    u64 diff;
    if (nowMs >= prevMs)
    {
        diff = nowMs - prevMs;
    }
    else
    {
        diff = (0xFFFFFFFFFFFFFFFFULL - prevMs) + nowMs;
    }
    return 60.0f * val * (f32)diff / 1000.0f;
}

void func_8005401c(void)
{
    wp->curShift = 0.0f;
    wp->targetShift = 0.0f;
    wp->rate = 0.0f;
    wp->holdTimer = 0.0f;
    wp->active = 0.0f;
    wp->holdThreshold = 300.0f;
    wp->maxStep = 3.0f;
    wp->accel = 0.002f;
    wp->prevPosX = 0.0f;
    wp->prevPosZ = 0.0f;
}

void func_80054080(CamEntry * cam, MarioWork * mp, f32 * outShift)
{
    f32 stickX;
    f32 maxShift = shiftMax;
    s32 isCenter = 0;

    if (cam->flag & 0x10000)
    {
        isCenter = 1;
    }

    if (isCenter)
    {
        wp->rate = 1.0f;
        stickX = 0.0f;
        wp->targetShift = 0.0f;
        wp->active = 1.0f;
    }
    else
    {
        stickX = (f32)(s8)mp->pseudoJoystickX;
        if (stickX > 0.0f)
        {
            stickX = 25.0f;
        }
        if (stickX < 0.0f)
        {
            stickX = -25.0f;
        }
        if (mp->position.x == wp->prevPosX && mp->position.z == wp->prevPosZ)
        {
            stickX = 0.0f;
        }
        wp->prevPosX = mp->position.x;
        wp->prevPosZ = mp->position.z;
    }

    if (stickX)
    {
        if (stickX < 0.0f)
        {
            if (wp->holdTimer > 0.0f)
            {
                wp->holdTimer = calcDelta(stickX);
            }
            else
            {
                wp->holdTimer += calcDelta(stickX);
            }
            if (wp->holdTimer <= -wp->holdThreshold)
            {
                wp->active = 1.0f;
                if (wp->targetShift > 0.0f)
                {
                    wp->rate = 0.0f;
                }
                wp->targetShift = -maxShift;
                wp->holdTimer = -wp->holdThreshold;
            }
        }
        else
        {
            if (wp->holdTimer < 0.0f)
            {
                wp->holdTimer = calcDelta(stickX);
            }
            else
            {
                wp->holdTimer += calcDelta(stickX);
            }
            if (wp->holdTimer >= wp->holdThreshold)
            {
                wp->active = 1.0f;
                if (wp->targetShift < 0.0f)
                {
                    wp->rate = 0.0f;
                }
                wp->targetShift = maxShift;
                wp->holdTimer = wp->holdThreshold;
            }
        }
    }

    if (wp->active)
    {
        wp->rate += calcDelta(wp->accel);
        if (wp->rate > 1.0f)
        {
            wp->rate = 1.0f;
        }
    }

    if (0.0f == wp->targetShift - wp->curShift)
    {
        wp->rate = 0.0f;
        wp->active = 0.0f;
    }

    {
        f32 diff = wp->targetShift - wp->curShift;
        f32 step = wp->rate * diff;
        if (diff > 0.0f)
        {
            if (diff < 0.0001f)
            {
                step = diff;
            }
            if (step > wp->maxStep)
            {
                step = wp->maxStep;
            }
        }
        else
        {
            if (diff > -0.0001f)
            {
                step = diff;
            }
            if (step < -wp->maxStep)
            {
                step = -wp->maxStep;
            }
        }

        if (stickX || isCenter)
        {
            wp->curShift += calcDelta(step);
            if (wp->targetShift < 0.0f)
            {
                if (wp->curShift < wp->targetShift)
                {
                    wp->curShift = wp->targetShift;
                }
            }
            else
            {
                if (wp->curShift > wp->targetShift)
                {
                    wp->curShift = wp->targetShift;
                }
            }
        }
        else
        {
            wp->rate = 0.0f;
        }
    }

    *outShift = wp->curShift;
}

void func_80054784(void)
{
    wp->prevTime = gp->time;
}

void func_800547a0(void)
{
    wp->curShift = 0.0f;
    wp->targetShift = 0.0f;
    wp->rate = 0.0f;
    wp->holdTimer = 0.0f;
    wp->active = 0.0f;
    wp->holdThreshold = 300.0f;
    wp->maxStep = 3.0f;
    wp->accel = 0.002f;
    wp->prevPosX = 0.0f;
    wp->prevPosZ = 0.0f;
}

}
