#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

typedef struct EffKamereFlashWork {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ s32 handle;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 duration;
    /* 0x18 */ u8 flag;
    /* 0x19 */ GXColor color;
    /* 0x1D */ u8 pad_1d[3];
} EffKamereFlashWork;

extern s32 func_8005fc64(const char *, const char *);
extern void func_8005f82c(s32, Mtx34, f32);
extern void gxsubInit_Cam(void);
extern void gxsubDrawQuad(f32, f32, f32, f32, GXColor *);

EffEntry *func_8009a084(f32 x, f32 y, f32 z);
void func_8009a180(EffEntry *entry);
void func_8009a300(s32 cameraId, EffEntry *entry);
void func_8009a3a0(s32 cameraId, EffEntry *entry);

EffEntry *func_8009a084(f32 x, f32 y, f32 z) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "kamere_flash";
    EffKamereFlashWork *wp = (EffKamereFlashWork *)__memAlloc(4, sizeof(EffKamereFlashWork));
    entry->userWork = wp;
    entry->mainFunc = func_8009a180;
    entry->flags |= 2;

    wp->handle = func_8005fc64("kamere_flash", NULL);
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->timer = 0;
    wp->duration = 300;

    GXColor col = { 200, 200, 200, 0 };
    wp->color = col;
    wp->flag = 0;
    return entry;
}

void func_8009a180(EffEntry *entry) {
    EffKamereFlashWork *wp = (EffKamereFlashWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    if (wp->timer > wp->duration) {
        effDelete(entry);
        return;
    }

    if (wp->timer < 5) {
        wp->color.a = (u8)((wp->timer * 255) / 5);
    } else if (wp->timer < 60) {
        wp->color.a = 255;
    } else if (wp->timer < 300) {
        wp->color.a = (u8)(255 - ((wp->timer - 60) * 255) / 240);
    } else {
        wp->color.a = 0;
    }

    if (wp->flag != 0 || spmarioGetSystemLevel() == 0) {
        wp->timer++;
    }

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_8009a300, entry);

    if (wp->color.a != 0) {
        dispEntry(CAM_ID_2D, 4, 800.0f, (DispCallback *)func_8009a3a0, entry);
    }
}

void func_8009a300(s32 cameraId, EffEntry *entry) {
    EffKamereFlashWork *wp = (EffKamereFlashWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 rotMtx;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(rotMtx, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotMtx, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

void func_8009a3a0(s32 cameraId, EffEntry *entry) {
    EffKamereFlashWork *wp = (EffKamereFlashWork *)entry->userWork;
    CamEntry *cam = camGetPtr(cameraId);
    f32 h = (f32)(*(u16 *)((u8 *)gp + 0x18));
    f32 w = h * *(f32 *)((u8 *)cam + 0x18c);
    gxsubInit_Cam();
    GXColor col = wp->color;
    gxsubDrawQuad(-w / 2.0f, h / 2.0f, w, h, &col);
}

}
