#include <common.h>
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];

#define F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define U32(p, off) (*(u32 *)((u8 *)(p) + (off)))
#define S16(p, off) (*(s16 *)((u8 *)(p) + (off)))
#define U16(p, off) (*(u16 *)((u8 *)(p) + (off)))
#define U8(p, off)  (*(u8  *)((u8 *)(p) + (off)))
#define S8(p, off)  (*(s8  *)((u8 *)(p) + (off)))
#define PTR(p, off) (*(u8 **)((u8 *)(p) + (off)))

extern f64 sin(f64);
extern f64 cos(f64);
extern f64 tan(f64);
extern f64 atan2(f64, f64);
extern f64 sqrt(f64);
extern f64 fabs(f64);
extern f64 floor(f64);
extern f64 fmod(f64, f64);
extern f32 sinf(f32);
extern f32 cosf(f32);


extern u8 *wpadGetWork(void);
extern s32 animGroupBaseAsync(const char *name, s32 a, s32 b);
extern s32 animPoseEntry(const char *name, s32 a);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseSetAnim(s32 id, const char *anim, s32 a);
extern f32 animPoseGetLoopTimes(s32 id);
extern s32 irand(s32 max);
extern void spsndSFXOn(const char *name);

void func_8024c110(u8 *arg);
void func_8024c110(u8 *arg) {
    u8 *w = PTR(arg, 0xc);
    u8 *wp = wpadGetWork();

    switch (S32(w, 0x0)) {
        case 0:
            if (animGroupBaseAsync("n_controler", 0, 0) != 0) {
                S32(w, 0x18) = animPoseEntry("n_controler", 0);
                animPoseSetFlagF0On(S32(w, 0x18), 0x60000000);
                animPoseSetAnim(S32(w, 0x18), "O_1", 1);
                S32(arg, 0x8) = 1;
                S32(w, 0x0) = 10;
            }
            break;
        case 10:
            if (animPoseGetLoopTimes(S32(w, 0x18)) >= 1.0f) {
                animPoseSetAnim(S32(w, 0x18), "Z_1", 1);
                S32(w, 0x4) = 0;
                S32(w, 0x0)++;
            }
            break;
        case 11:
            if (++S32(w, 0x4) > 30) {
                S32(w, 0x4) = 0;
                S32(w, 0x0) = 20;
                if (fabs(F32(wp, 0x80)) > 0.65f) {
                    U8(w, 0x11) = 1;
                }
            }
            break;
        case 20:
            if (irand(10000) < 5000) {
                S32(w, 0x1c) = 0;
            } else {
                S32(w, 0x1c) = 1;
            }
            S32(w, 0x20) = 0;
            S32(w, 0x0)++;
            /* fallthrough */
        case 21:
            if (S32(w, 0x20) < 15) {
                S32(w, 0x20)++;
                if (S32(w, 0x20) >= 15) {
                    S32(w, 0x20) = 15;
                    S32(w, 0x0)++;
                    S32(w, 0x4) = 0;
                }
            }
            break;
        case 22:
            if (++S32(w, 0x4) >= 30) {
                S32(w, 0x0)++;
                S32(w, 0x4) = 0;
            }
            break;
        case 23:
            if (++S32(w, 0x4) >= 90) {
                U8(w, 0xc + S32(w, 0x8)) = 0;
                S32(w, 0x14) = 0;
                U8(w, 0x11) = 1;
                spsndSFXOn("SFX_I_AC_BUTTON_NG1");
                S32(w, 0x0) = 30;
            } else {
                s32 res = 0;
                f32 acc = F32(wp, 0x80);
                if (acc >= 0.65f) {
                    res = (S32(w, 0x1c) == 0) ? 1 : 2;
                } else if (acc <= -0.65f) {
                    res = (S32(w, 0x1c) == 1) ? 1 : 2;
                }
                if (res != 0) {
                    U8(w, 0xc + S32(w, 0x8)) = (u8)((res == 1) ? 1 : 0);
                    S32(w, 0x14) = 0;
                    U8(w, 0x11) = 1;
                    if (res == 1) {
                        spsndSFXOn("SFX_I_AC_BUTTON_OK1");
                    } else {
                        spsndSFXOn("SFX_I_AC_BUTTON_NG1");
                    }
                    S32(w, 0x0) = 30;
                }
            }
            break;
        case 30:
            if (++S32(w, 0x14) >= 30) {
                if (++S32(w, 0x8) >= 5) {
                    S32(w, 0x0) = 50;
                } else {
                    S32(w, 0x1c) = -1;
                    S32(w, 0x4) = 0;
                    S32(w, 0x0) = 20;
                }
            }
            break;
        case 40:
            S32(w, 0x1c) = -1;
            S32(w, 0x14) = 0;
            S32(w, 0x0)++;
            /* fallthrough */
        case 41:
            if (++S32(w, 0x14) >= 18) {
                S32(w, 0x4) = 0;
                S32(w, 0x0) = 20;
            }
            break;
        case 50:
            S32(w, 0x4) = 0;
            S32(w, 0x0)++;
            /* fallthrough */
        case 51:
            if (++S32(w, 0x4) >= 30) {
                s32 ok = 0;
                s32 i;
                for (i = 0; i < S32(w, 0x8); i++) {
                    if (U8(w, 0xc + i) != 0) {
                        ok++;
                    }
                }
                S32(arg, 0x8) = ok + 2;
                S32(w, 0x0)++;
            }
            break;
    }
}
