#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef f32 Mtx[3][4];

typedef struct {
    u16 flags;
    u8 pad02[0x6];
    s32 count;
    void *userdata;
    void *mainFunc;
    const char *name;
} EffEntry800c1d60;

typedef struct {
    s32 type;
    Vec3 pos;
    Vec3 vel;
    f32 f1c;
    f32 f20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    u8 unk30;
    u8 pad31[0x3];
} Part800c1d60;

typedef struct {
    u8 pad00[0x180];
    f32 f180;
} Cam800c1d60;

extern "C" {
extern f32 lbl_805ae8b8;

EffEntry800c1d60 *effEntry(void);
void *__memAlloc(s32 heap, u32 size);
void func_800c23b0(EffEntry800c1d60 *eff);
Cam800c1d60 *camGetPtr(s32 id);
void PSMTXRotAxisRad(Mtx m, const Vec3 *axis, f32 rad);
f64 sqrt(f64 x);
f64 sin(f64 x);
f64 cos(f64 x);

EffEntry800c1d60 *func_800c1d60(s32 type, s32 count, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);
}

static inline f32 sin_f(f32 x) {
    return (f32)sin(x);
}

static inline f32 cos_f(f32 x) {
    return (f32)cos(x);
}

EffEntry800c1d60 *func_800c1d60(s32 type, s32 count, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz) {
    EffEntry800c1d60 *eff = effEntry();
    if (count == 0) {
        return NULL;
    }

    f32 magSq = dx * dx + dy * dy + dz * dz;
    if (!magSq) {
        return NULL;
    }
    f32 invMag = -1.0f / (f32)sqrt(magSq);
    dx *= invMag;
    dy *= invMag;
    dz *= invMag;

    f32 px, py;
    f32 pz = 0.0f;
    if (dx) {
        py = 1.0f;
        px = -dy / dx;
    } else if (dy) {
        px = 1.0f;
        py = -dx / dy;
    } else {
        px = 1.0f;
        py = pz;
        pz = -dx / dz;
    }

    f32 pmagSq = px * px + py * py + pz * pz;
    if (!pmagSq) {
        return NULL;
    }
    f32 invPMag = 1.0f / (f32)sqrt(pmagSq);
    px *= invPMag;
    py *= invPMag;
    pz *= invPMag;

    dx *= 8.0f;
    dy *= 8.0f;
    dz *= 8.0f;
    px *= 8.0f;
    py *= 8.0f;
    pz *= 8.0f;

    eff->name = "SmallStarN64";
    eff->count = count;
    Part800c1d60 *wp = (Part800c1d60 *)__memAlloc(4, count * sizeof(Part800c1d60));
    eff->userdata = wp;
    eff->mainFunc = (void *)func_800c23b0;

    for (s32 i = 0; i < count; i++, wp++) {
        Cam800c1d60 *cam = camGetPtr(5);
        f32 camRad = 0.017453292f * cam->f180;
        wp->type = type;
        wp->pos.x = x;
        wp->pos.y = y;
        wp->pos.z = z;
        wp->unk30 = 5;

        Mtx mtx;
        Vec3 axisCopy;
        switch (type) {
            case 0:
            case 1:
            case 2: {
                Vec3 axis;
                axis.x = dx;
                axis.y = dy;
                axis.z = dz;
                axisCopy = axis;
                f32 deg = 360.0f * (f32)i / (f32)(count - 1);
                PSMTXRotAxisRad(mtx, &axisCopy, 0.017453292f * deg);
                wp->vel.x = dx + mtx[0][0] * px + mtx[0][1] * py + mtx[0][2] * pz;
                wp->vel.y = dy + mtx[1][0] * px + mtx[1][1] * py + mtx[1][2] * pz;
                wp->vel.z = dz + mtx[2][0] * px + mtx[2][1] * py + mtx[2][2] * pz;
                break;
            }
            case 3: {
                Vec3 axis = {0.0f, 0.0f, 0.0f};
                axis.x = sin_f(camRad);
                axis.z = -cos_f(camRad);
                axisCopy = axis;
                f32 deg;
                if (count == 1) {
                    deg = 0.0f;
                } else {
                    deg = 100.0f * (f32)i / (f32)(count - 1) - 50.0f;
                }
                PSMTXRotAxisRad(mtx, &axisCopy, 0.017453292f * deg);
                wp->vel.x = mtx[0][0] * dx + mtx[0][1] * dy + mtx[0][2] * dz;
                wp->vel.y = mtx[1][0] * dx + mtx[1][1] * dy + mtx[1][2] * dz;
                wp->vel.z = mtx[2][0] * dx + mtx[2][1] * dy + mtx[2][2] * dz;
                break;
            }
            case 4: {
                Vec3 axis = {0.0f, 0.0f, 0.0f};
                axis.x = sin_f(camRad);
                axis.z = -cos_f(camRad);
                axisCopy = axis;
                f32 deg = 360.0f * (f32)i / (f32)(count - 1);
                PSMTXRotAxisRad(mtx, &axisCopy, 0.017453292f * deg);
                wp->vel.x = mtx[0][0] * dx + mtx[0][1] * dy + mtx[0][2] * dz;
                wp->vel.y = mtx[1][0] * dx + mtx[1][1] * dy + mtx[1][2] * dz;
                wp->vel.z = mtx[2][0] * dx + mtx[2][1] * dy + mtx[2][2] * dz;
                break;
            }
        }

        switch (type) {
            case 0:
                wp->f20 = 0.0f;
                wp->unk28 = 24;
                break;
            case 1:
                wp->f20 = 20.0f;
                wp->unk28 = 24;
                break;
            case 2:
                wp->f20 = 20.0f;
                wp->vel.x *= 0.5f;
                wp->vel.y *= 0.5f;
                wp->vel.z *= 0.5f;
                wp->unk28 = 40;
                break;
            case 3:
            case 4:
                wp->f20 = 20.0f;
                wp->unk28 = 24;
                break;
        }

        wp->f1c = 0.0f;
        wp->unk2c = 0;
        wp->unk24 = 0xff;
    }

    lbl_805ae8b8 += 15.0f;
    if (lbl_805ae8b8 > 360.0f) {
        lbl_805ae8b8 = 0.0f;
    }

    return eff;
}
