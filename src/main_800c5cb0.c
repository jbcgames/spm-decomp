#include <common.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

void *marioGetPtr(void);
void marioGetGravUnitDown(Vec3 *out);
f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
void iconDispGxCol(Mtx34 mtx, s32 flags, s32 iconId, GXColor color);
u16 FontGetMessageWidth(const char *msg);
void FontDrawStart_alpha(u8 alpha);
void FontDrawMessageMtx(Mtx34 mtx, const char *msg);

typedef struct {
    u32 flags;
    f32 x;
    f32 y;
    f32 z;
    u8 unknown_0x10[0x1c];
    f32 scale;
    u8 unknown_0x30[0x18];
    s32 alpha;
    u8 unknown_0x4c[0xc];
    char msg[1];
} Eff800c5cb0Work;

void func_800c5cb0(s32 camId, EffEntry *entry);

void func_800c5cb0(s32 camId, EffEntry *entry) {
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 scaleMtx;
    Vec3 grav;
    GXColor col = { 0xFF, 0xFF, 0xFF, 0xFF };
    Eff800c5cb0Work *wp = (Eff800c5cb0Work *)entry->userWork;

    marioGetPtr();
    marioGetGravUnitDown(&grav);

    PSMTXTrans(mtx, wp->x, wp->y, wp->z);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(tmp, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(camId) + 0x180));
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(tmp, 'z', 0.017453292f * angleABf(0.0f, 0.0f, grav.x, grav.y));
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scaleMtx, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, scaleMtx, mtx);

    switch (wp->flags & 0xf) {
        case 0:
            iconDispGxCol(mtx, 0x8080, 0x14f, col);
            break;
        case 1:
            iconDispGxCol(mtx, 0x8080, 0x150, col);
            break;
        case 2:
            iconDispGxCol(mtx, 0x8080, 0x151, col);
            break;
        case 3:
            iconDispGxCol(mtx, 0x8080, 0x152, col);
            break;
        case 4:
            iconDispGxCol(mtx, 0x8080, 0x153, col);
            break;
    }

    const char *msg = wp->msg;
    if (wp->alpha != 0) {
        col.a = (u8)wp->alpha;
        PSMTXTrans(tmp, 0.0f, 25.0f, 0.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
        iconDispGxCol(mtx, 0x8080, 0x154, col);

        if (msg[0] != '\0') {
            f32 w = (f32)FontGetMessageWidth(msg);
            PSMTXTrans(tmp, -w / 2.0f, 38.0f, 0.0f);
            ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scaleMtx, 0.4f, 0.5f, 1.0f);
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, scaleMtx, mtx);
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
            FontDrawStart_alpha(col.a);
            ((void (*)(u8, s32, u8))GXSetZMode)(0, 3, 0);
            FontDrawMessageMtx(mtx, msg);
        }
    }
}

}
