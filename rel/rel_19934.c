#define marioGetPtr _unused_marioGetPtr
#define cos _unused_cos
#define sin _unused_sin
#define PSVECAdd _unused_PSVECAdd

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

#undef marioGetPtr
#undef cos
#undef sin
#undef PSVECAdd

extern "C" {

typedef struct UnkWork19934 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ Vec3 up;
    /* 0x1c */ Vec3 fwd;
    /* 0x28 */ f32 dist;
    /* 0x2c */ u8 unk_2c[0x1c];
    /* 0x48 */ Vec3 dir;
} UnkWork19934;

extern UnkWork19934 * lbl_80f65008;

extern u8 * marioGetPtr(void);
extern f64 cos(f64 x);
extern f64 sin(f64 x);
extern void PSVECAdd(Vec3 * a, Vec3 * b, Vec3 * ab);

s32 func_80c5f230(void);
void func_80c5f50c(EvtEntry * entry, s32 mode);

s32 func_80c5f230(void)
{
    marioGetPtr();
    UnkWork19934 * wp = lbl_80f65008;
    s32 ret = 1;
    s32 inRange = 0;
    f32 start;
    f32 end;
    f32 mid;

    if (1200.0f <= wp->dist && wp->dist <= 1400.0f)
    {
        start = 1200.0f;
        end = 1400.0f;
        mid = 1300.0f;
        inRange = 1;
    }
    else if (2200.0f <= wp->dist && wp->dist <= 2400.0f)
    {
        start = 2200.0f;
        end = 2400.0f;
        mid = 2300.0f;
        inRange = 1;
    }
    else if (3200.0f <= wp->dist && wp->dist <= 3400.0f)
    {
        start = 3200.0f;
        end = 3400.0f;
        mid = 3300.0f;
        inRange = 1;
    }

    if (inRange)
    {
        ret = 0;
        if (wp->dist <= mid)
        {
            f32 t = (wp->dist - start) / (mid - start);
            wp->up.x = 0.0f;
            f32 rad = 0.017453292f * (180.0f * t);
            lbl_80f65008->up.y = (f32)cos(rad);
            lbl_80f65008->up.z = (f32)sin(rad);
            lbl_80f65008->fwd.x = 0.0f;
            lbl_80f65008->fwd.y = -(f32)sin(rad);
            lbl_80f65008->fwd.z = (f32)cos(rad);
        }
        else
        {
            f32 t = (wp->dist - mid) / (end - mid);
            wp->up.x = 0.0f;
            f32 rad = 0.017453292f * (180.0f * t + 180.0f);
            lbl_80f65008->up.y = (f32)cos(rad);
            lbl_80f65008->up.z = (f32)sin(rad);
            lbl_80f65008->fwd.x = 0.0f;
            lbl_80f65008->fwd.y = -(f32)sin(rad);
            lbl_80f65008->fwd.z = (f32)cos(rad);
        }
    }
    else if (wp->dist > 1000.0f)
    {
        Vec3 v1 = { 0.0f, 1.0f, 0.0f };
        wp->up = v1;
        Vec3 v2 = { 0.0f, 0.0f, 1.0f };
        lbl_80f65008->fwd = v2;
    }

    return ret;
}

void func_80c5f50c(EvtEntry * entry, s32 mode)
{
    u8 * mario = marioGetPtr();
    Vec3 vx = { 1.0f, 0.0f, 0.0f };
    *(Vec3 *)(mario + 0x1364) = vx;
    Vec3 vy = { 0.0f, 1.0f, 0.0f };
    *(Vec3 *)(mario + 0x1370) = vy;
    Vec3 vz = { 0.0f, 0.0f, 1.0f };
    *(Vec3 *)(mario + 0x137c) = vz;

    PSVECAdd((Vec3 *)(mario + 0x5c), (Vec3 *)(mario + 0x8c), (Vec3 *)(mario + 0x5c));
    Vec3 zero = { 0.0f, 0.0f, 0.0f };
    *(Vec3 *)(mario + 0x8c) = zero;

    lbl_80f65008->unk_00 = 0;
    switch (mode)
    {
        case 0:
        {
            lbl_80f65008->unk_02 = 0;
            Vec3 d = { 1.0f, 0.0f, 0.0f };
            lbl_80f65008->dir = d;
            evtSetValue(entry, (s32)0xf5de02e3, 0);
            break;
        }
        case 1:
        {
            lbl_80f65008->unk_02 = 1;
            Vec3 d = { -1.0f, 0.0f, 0.0f };
            lbl_80f65008->dir = d;
            evtSetValue(entry, (s32)0xf5de02e3, 1);
            break;
        }
        case 2:
        {
            lbl_80f65008->unk_02 = 2;
            Vec3 d = { -1.0f, 0.0f, 0.0f };
            lbl_80f65008->dir = d;
            evtSetValue(entry, (s32)0xf5de02e3, 2);
            break;
        }
        default:
        {
            if (lbl_80f65008->unk_02 == 0)
            {
                lbl_80f65008->unk_02 = 2;
                Vec3 d = { -1.0f, 0.0f, 0.0f };
                lbl_80f65008->dir = d;
            }
            else
            {
                lbl_80f65008->unk_02 = 0;
                Vec3 d = { 1.0f, 0.0f, 0.0f };
                lbl_80f65008->dir = d;
            }
            break;
        }
    }
}

}
