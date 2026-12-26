#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ s32 type;
    /* 0x18 */ s32 state;
    /* 0x1C */ u8 unk_1c[0x24 - 0x1c];
    /* 0x24 */ s32 subState;
    /* 0x28 */ bool active1;
    /* 0x2C */ void * anim1;
    /* 0x30 */ s32 frame1;
    /* 0x34 */ s32 maxFrame1;
    /* 0x38 */ bool active2;
    /* 0x3C */ void * anim2;
    /* 0x40 */ s32 frame2;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ bool active3;
    /* 0x4C */ void * anim3;
    /* 0x50 */ s32 frame3;
    /* 0x54 */ s32 maxFrame3;
    /* 0x58 */ u8 unk_58[0x74 - 0x58];
} EffCheriShellWork;

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);

EffEntry * func_80255334(s32 type, f32 x, f32 y, f32 z);
void func_802554ec(EffEntry * entry);
void func_802554f8(EffEntry * entry, s32 param_2);
void func_80255508(EffEntry * entry);
void func_802556f0(s32 cameraId, void * param);

EffEntry * func_80255334(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "cheri_shell";
    EffCheriShellWork * wp = (EffCheriShellWork *)__memAlloc(HEAP_EFFECT, sizeof(EffCheriShellWork));
    entry->userWork = wp;
    entry->mainFunc = func_80255508;
    entry->flags |= 2;
    wp->type = type;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = 1.0f;
    wp->rotY = 0.0f;
    wp->state = 0;
    wp->active1 = true;
    wp->anim1 = func_8005fc64("cheri_shell", type == 0 ? "A1" : (type == 1 ? "B1" : "C1"));
    wp->frame1 = 0;
    wp->maxFrame1 = func_8005fe84();
    wp->active2 = false;
    wp->anim2 = func_8005fc64("cheri_shell", type == 0 ? "A2" : (type == 1 ? "B2" : "C2"));
    wp->frame2 = 0;
    wp->unk_44 = 0;
    wp->active3 = false;
    wp->anim3 = func_8005fc64("cheri_shell", type == 0 ? "A3" : (type == 1 ? "B3" : "C3"));
    wp->frame3 = 0;
    wp->maxFrame3 = func_8005fe84();
    ((void (*)(void *))func_80063198)(wp->unk_58);
    return entry;
}

void func_802554ec(EffEntry * entry) {
    EffCheriShellWork * wp = (EffCheriShellWork *)entry->userWork;
    ((void (*)(void *))func_800631b8)(wp->unk_58);
}

void func_802554f8(EffEntry * entry, s32 param_2) {
    EffCheriShellWork * wp = (EffCheriShellWork *)entry->userWork;
    wp->subState = param_2 + 1;
}

void func_80255508(EffEntry * entry) {
    EffCheriShellWork * wp = (EffCheriShellWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        wp->subState = 1;
    }

    switch (wp->state) {
        case 0:
            if (wp->frame1 > wp->maxFrame1) {
                wp->state++;
                wp->active1 = false;
                wp->active2 = true;
            }
            break;
        case 1:
            if (wp->subState == 1) {
                wp->state = 2;
                wp->active2 = false;
                wp->active3 = true;
            } else if (wp->subState == 2) {
                wp->scale -= 1.0f / 60.0f;
                if (wp->scale < 0.0f) {
                    effDelete(entry);
                    return;
                }
            }
            break;
        case 2:
            if (wp->frame3 > wp->maxFrame3) {
                effDelete(entry);
                return;
            }
            break;
    }

    if (wp->active1) {
        wp->frame1++;
    }
    if (wp->active2) {
        wp->frame2++;
    }
    if (wp->active3) {
        wp->frame3++;
    }

    s32 sp20;
    s32 sp1c;
    s32 sp18;
    ((void (*)(void *, s32, f32 *, f32 *, f32 *, s32, s32 *, s32 *, s32, f32 *, s32 *, f32, f32))func_80061eb8)(
        wp->unk_58, 0, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sp20, &sp1c, 0, &wp->rotY, &sp18, 0.0f, 0.5f);

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_802556f0, entry);
}

void func_802556f0(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffCheriShellWork * wp = (EffCheriShellWork *)entry->userWork;
    Mtx34 mtx1;
    Mtx34 mtx2;

    PSMTXTrans(mtx1, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXScale(mtx2, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx2, 'y', (f32)DEG_TO_RAD(wp->rotY));
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);

    if (wp->active1) {
        func_8005f82c(wp->anim1, mtx1, (f32)(wp->frame1 - 1));
    }
    if (wp->active2) {
        func_8005f82c(wp->anim2, mtx1, (f32)(wp->frame2 - 1));
    }
    if (wp->active3) {
        func_8005f82c(wp->anim3, mtx1, (f32)(wp->frame3 - 1));
    }
}

}
