#include <common.h>

extern "C" {

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

typedef struct {
    Vec3Local pos; // 0x00
    Vec3Local vel; // 0x0c
    s32 timer;     // 0x18
} Particle9070;    // size 0x1c

typedef struct {
    s32 frame;              // 0x00
    s32 unk_04;             // 0x04
    Vec3Local pos;          // 0x08
    u8 pad_14[0x8];
    f32 alpha;              // 0x1c
    Particle9070 parts[6];  // 0x20..0xc8
    u8 sub_c8[0x1c];        // 0xc8
    u8 flag_e4;             // 0xe4
} Work9070;

extern void effDelete(u8 * eff);
extern void func_80099444(s32 a, f32 * px, f32 * py, f32 * pz, f32 * vx, f32 * vy, f32 * vz, s32 * timer, s32 max);
extern void func_80061eb8(void * sub, s32 a, f32 * x, f32 * y, f32 * z, s32 b, f32 * o1, f32 * o2, s32 c, f32 * o3, f32 * o4, f32 f1, f32 f2);
extern f32 dispCalcZ(Vec3Local * pos);
extern void func_80099270(void);
extern void dispEntry(s32 camId, s32 renderMode, void (*cb)(void), void * param, f32 order);

void func_80099070(u8 * eff);

void func_80099070(u8 * eff)
{
    Work9070 * w = *(Work9070 **)(eff + 0x0c);

    if (*(u16 *)(eff + 0x00) & 4)
    {
        *(u16 *)(eff + 0x00) &= ~4;
        w->flag_e4 = 1;
    }

    if (w->flag_e4 != 0)
    {
        w->alpha -= 0.008333334f;
        if (w->alpha <= 0.0f)
        {
            effDelete(eff);
            return;
        }
    }
    else
    {
        w->alpha += 0.05f;
        if (w->alpha > 1.0f)
        {
            w->alpha = 1.0f;
        }
    }

    for (s32 i = 0; i < 6; i++)
    {
        if (w->parts[i].timer > 30)
        {
            func_80099444(0,
                &w->parts[i].pos.x, &w->parts[i].pos.y, &w->parts[i].pos.z,
                &w->parts[i].vel.x, &w->parts[i].vel.y, &w->parts[i].vel.z,
                &w->parts[i].timer, 30);
        }
        w->parts[i].pos.x += w->parts[i].vel.x;
        w->parts[i].pos.y += w->parts[i].vel.y;
        w->parts[i].pos.z += w->parts[i].vel.z;
        w->parts[i].timer++;
    }

    w->frame++;

    {
        f32 o1, o2, o3, o4;
        Vec3Local v2, v1;
        func_80061eb8(w->sub_c8, 0, &w->pos.x, &w->pos.y, &w->pos.z, 0, &o1, &o2, 0, &o3, &o4, 0.0f, 0.0f);
        v1 = w->pos;
        v2 = v1;
        dispEntry(5, 13, func_80099270, eff, dispCalcZ(&v2));
    }
}

} // extern "C"
