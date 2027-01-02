#include <common.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <wii/gx.h>

extern "C" void sincosf(f32 angle, f32 * s, f32 * c);
extern "C" void func_8009bce4(s32 camId, void * param);
extern "C" void func_8009b1b8(EffEntry * effEntry);

typedef struct {
    s32 active;
    f32 t;
    f32 x;
    f32 y;
    f32 vx;
    f32 vy;
} Sub1; // 0x18

typedef struct {
    s32 active;
    f32 t;
    f32 f8;
    f32 angle;
    s32 kind;
} Sub4; // 0x14

typedef struct {
    s32 active;
    f32 t;
    f32 x;
    f32 y;
    f32 r;
    f32 vr;
    f32 angle;
    f32 vangle;
} Sub5; // 0x20

typedef struct {
    s32 pad;
    s32 active;
    f32 t;
    f32 x;
    f32 y;
    f32 r;
    f32 vr;
    f32 angle;
} Sub6; // 0x20

typedef struct {
    s32 type;         // 0x00
    f32 timer;        // 0x04
    u8 flag8;         // 0x08
    u8 pad9[3];       // 0x09
    Vec3 pos;         // 0x0c
    s32 state;        // 0x18
    s32 waitTimer;    // 0x1c
    u8 pad20[4];      // 0x20
    f32 maxT1;        // 0x24
    s32 count1;       // 0x28
    s32 subState1;    // 0x2c
    Sub1 p1[8];       // 0x30
    u8 padF0[4];      // 0xf0
    f32 maxT2;        // 0xf4
    s32 count2;       // 0xf8
    s32 subState2;    // 0xfc
    Sub1 p2[6];       // 0x100
    u8 pad190[8];     // 0x190
    s32 subState3;    // 0x198
    f32 t3;           // 0x19c
    u8 pad1a0[8];     // 0x1a0
    f32 maxT4[2];     // 0x1a8
    s32 timer4;       // 0x1b0
    s32 subState4;    // 0x1b4
    s32 count4;       // 0x1b8
    Sub4 p4[2];       // 0x1bc
    u8 pad1e4[4];     // 0x1e4
    f32 maxT5;        // 0x1e8
    s32 subState5;    // 0x1ec
    s32 count5;       // 0x1f0
    Sub5 p5[8];       // 0x1f4
    u8 pad2f4[4];     // 0x2f4
    f32 maxT6;        // 0x2f8
    s32 subState6;    // 0x2fc
    s32 count6;       // 0x300
    Sub6 p6[16];      // 0x304
    u8 flag504;       // 0x504
    GXColor color;    // 0x505
    u8 pad509[3];     // 0x509
    f32 t7;           // 0x50c
} Work8009b1b8;

struct Vec3C {
    f32 x, y, z;
    Vec3C() {}
    Vec3C(const Vec3 & p) { x = p.x; y = p.y; z = p.z; }
    Vec3C & operator=(const Vec3C & o) { x = o.x; y = o.y; z = o.z; return *this; }
};

void func_8009b1b8(EffEntry * effEntry) {
    Work8009b1b8 * w = (Work8009b1b8 *)effEntry->userWork;
    s32 i;

    if (w->type == 0) {
        if (effEntry->flags & 4) {
            effEntry->flags &= ~4;
            w->flag8 = 1;
        }
        if (w->flag8 != 0) {
            w->timer -= 1.0f / 60.0f;
            if (w->timer <= 0.0f) {
                w->subState4 = 5;
                w->timer = 0.0f;
            }
        }
        switch (w->state) {
            case 0:
                if (w->count1 >= 8 && w->count2 >= 6) {
                    w->subState3 = 1;
                    w->state++;
                }
                break;
            case 1:
                w->subState4 = 1;
                w->state++;
                break;
            case 2:
                if (w->count4 >= 1) {
                    w->subState5 = 1;
                    w->state++;
                }
                break;
        }
    } else {
        if (effEntry->flags & 4) {
            effEntry->flags &= ~4;
            effDelete(effEntry);
            return;
        }
        switch (w->state) {
            case 0:
                w->subState1 = 1;
                w->subState2 = 1;
                w->subState3 = 0;
                w->subState4 = 3;
                w->subState5 = 3;
                w->subState6 = 1;
                w->state++;
                w->waitTimer = 180;
                w->flag504 = 1;
                break;
            case 1:
                if (w->waitTimer > 0) {
                    w->waitTimer--;
                } else {
                    w->subState4 = 5;
                }
                break;
        }
    }

    if (w->flag504 != 0) {
        if (w->t7 == 0.0f) {
            GXColor c = { 0xFF, 0x00, 0x00, 0xFF };
            w->color = c;
        } else {
            GXColor c = { 0xFF, 0xFF, 0xFF, 0xFF };
            w->color = c;
        }
        if (w->t7 < 60.0f) {
            w->color.a = (u8)(255.0f - (255.0f * w->t7) / 60.0f);
        } else {
            w->color.a = 0;
        }
        w->t7 += gp->gameSpeed;
    }

    switch (w->subState1) {
        case 0:
            for (i = 0; i < 8; i++) {
                f32 maxT;
                if (w->p1[i].t > (maxT = w->maxT1)) {
                    f32 x = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
                    f32 y = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
                    w->p1[i].x = x;
                    w->p1[i].y = y;
                    w->p1[i].vx = -x / maxT;
                    w->p1[i].vy = -y / maxT;
                    w->p1[i].t = 0.0f;
                    w->count1++;
                }
                w->p1[i].t += gp->gameSpeed;
                if (w->p1[i].t > 0.0f) {
                    w->p1[i].x += w->p1[i].vx;
                    w->p1[i].y += w->p1[i].vy;
                }
            }
            break;
        case 1:
            for (i = 0; i < 8; i++) {
                w->p1[i].active = 0;
            }
            w->subState1++;
            break;
    }

    switch (w->subState2) {
        case 0:
            for (i = 0; i < 6; i++) {
                if (w->p2[i].t > w->maxT2) {
                    f32 x = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
                    f32 y = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
                    w->p2[i].x = x;
                    w->p2[i].y = y;
                    w->p2[i].vx = 0.0f;
                    w->p2[i].vy = 0.0f;
                    w->p2[i].t = 0.0f;
                    w->count2++;
                }
                w->p2[i].t += gp->gameSpeed;
                if (w->p2[i].t > 0.0f) {
                    w->p2[i].x += w->p2[i].vx;
                    w->p2[i].y += w->p2[i].vy;
                }
            }
            break;
        case 1:
            for (i = 0; i < 6; i++) {
                w->p2[i].active = 0;
            }
            w->subState2++;
            break;
    }

    if (w->subState3 != 0) {
        w->t3 += gp->gameSpeed;
    }

    switch (w->subState4) {
        case 1:
            w->p4[0].active = 1;
            w->p4[0].t = 0.0f;
            w->p4[0].f8 = 3.0f + frand(3.0f);
            w->p4[0].angle = (f32)(irand(3) * 90);
            w->p4[0].kind = irand(1);
            w->subState4++;
            w->timer4 = irand(50) + 10;
            break;
        case 2:
            if (w->timer4 > 0) {
                w->timer4--;
            } else {
                for (i = 0; i < 2; i++) {
                    if (w->p4[i].active == 0) {
                        w->p4[i].active = 1;
                        w->p4[i].t = 0.0f;
                        w->p4[i].f8 = 3.0f + frand(3.0f);
                        w->p4[i].angle = (f32)(irand(3) * 90);
                        w->p4[i].kind = irand(1);
                        w->timer4 = irand(50) + 10;
                        w->count4++;
                        break;
                    }
                }
            }
            break;
        case 3:
            for (i = 0; i < 2; i++) {
                w->p4[i].active = 0;
            }
            w->subState4++;
            break;
        case 4:
            w->timer4 = 60;
            w->subState4 = 2;
            break;
        case 5: {
            s32 alive = 0;
            for (i = 0; i < 2; i++) {
                if (w->p4[i].active != 0) {
                    if (!(w->p4[i].t > w->maxT4[w->p4[i].kind])) {
                        alive++;
                    }
                }
            }
            if (alive == 0) {
                effDelete(effEntry);
                return;
            }
            break;
        }
    }

    for (i = 0; i < 2; i++) {
        if (w->p4[i].active != 0) {
            if (w->p4[i].t > w->maxT4[w->p4[i].kind]) {
                w->p4[i].active = 0;
            } else {
                w->p4[i].t += gp->gameSpeed;
            }
        }
    }

    switch (w->subState5) {
        case 0:
            break;
        case 1:
            for (i = 0; i < 8; i++) {
                w->p5[i].active = 1;
            }
            w->subState5++;
            break;
        case 2:
            for (i = 0; i < 8; i++) {
                if (w->p5[i].t > w->maxT5) {
                    w->p5[i].r = 60.0f + frand(60.0f);
                    w->p5[i].vr = -1.3f;
                    w->p5[i].angle = frand(360.0f);
                    w->p5[i].vangle = -5.0f;
                    w->p5[i].t = 0.0f;
                    w->count5++;
                }
                w->p5[i].t += gp->gameSpeed;
                if (w->p5[i].t > 0.0f) {
                    f32 s, c;
                    sincosf(w->p5[i].angle, &s, &c);
                    w->p5[i].x = s * w->p5[i].r;
                    w->p5[i].y = c * w->p5[i].r;
                    w->p5[i].angle += gp->gameSpeed * w->p5[i].vangle;
                    if (w->p5[i].r > 0.0f) {
                        w->p5[i].r += gp->gameSpeed * w->p5[i].vr;
                    }
                }
            }
            break;
        case 3:
            for (i = 0; i < 8; i++) {
                w->p5[i].active = 0;
            }
            w->subState5++;
            break;
    }

    switch (w->subState6) {
        case 0:
            break;
        case 1:
            for (i = 0; i < 16; i++) {
                w->p6[i].active = 1;
            }
            w->subState6++;
            break;
        case 2:
            for (i = 0; i < 16; i++) {
                if (w->p6[i].t > w->maxT6) {
                    w->p6[i].active = 0;
                    w->count6++;
                }
                w->p6[i].t += gp->gameSpeed;
                if (w->p6[i].t > 0.0f) {
                    f32 s, c;
                    sincosf(w->p6[i].angle, &s, &c);
                    w->p6[i].x = s * w->p6[i].r;
                    w->p6[i].y = c * w->p6[i].r;
                    w->p6[i].r += gp->gameSpeed * w->p6[i].vr;
                }
            }
            if (w->count6 == 16) {
                w->subState6++;
            }
            break;
        case 3:
            for (i = 0; i < 16; i++) {
                w->p6[i].active = 0;
            }
            w->subState6++;
            break;
    }

    {
        Vec3C pos;
        pos = Vec3C(w->pos);
        dispEntry(5, 13, ((f32 (*)(Vec3C *))dispCalcZ)(&pos), func_8009bce4, effEntry);
    }
}
