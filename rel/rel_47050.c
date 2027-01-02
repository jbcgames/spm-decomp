#define func_80058700 _unused_func_80058700
#include <common.h>
#include <msl/math.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/animdrv.h>
#include <spm/dispdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/gxsub.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>

extern "C" {
#undef func_80058700
void func_80058700(s32, s32, f32, f32, f32);

extern u8 *lbl_80f65bac;
extern const f32 lbl_80cf17b8[];

typedef struct {
    s32 id;
    const char *name;
} Rel47050Anim;

typedef struct {
    u8 pad00[4];
    Rel47050Anim *anims;
    u8 pad08[0x34];
} Rel47050Tbl; // size 0x3c

extern Rel47050Tbl lbl_80e56fc0[];

s32 func_80ca3b4c(void *);
void func_80ca3aa0(void *);
void func_80c8f448(void);

s32 func_80c8c94c(EvtEntry *e, s32 firstCall);
void func_80c8ca58(s32 camId, void *param);
s32 func_80c8cafc(EvtEntry *e, s32 firstCall);
s32 func_80c8cd7c(EvtEntry *e, s32 firstCall);
s32 func_80c8cf20(EvtEntry *e, s32 firstCall);
s32 func_80c8d06c(EvtEntry *e, s32 firstCall);
s32 func_80c8d1f8(EvtEntry *e, s32 firstCall);
s32 func_80c8d330(EvtEntry *e, s32 firstCall);

typedef struct {
    s32 id;         // 0x00
    u8 pad04[8];    // 0x04
    u32 flags;      // 0x0c
    s32 f10;        // 0x10
    s32 f14;        // 0x14
    s32 f18;        // 0x18
    s32 f1c;        // 0x1c
    s32 f20;        // 0x20
    Vec3 pos;       // 0x24
    u8 pad30[0xc];  // 0x30
    s32 f3c;        // 0x3c
    u8 pad40[0x48]; // 0x40
    f32 f88;        // 0x88
    u8 pad8c[0x1c]; // 0x8c
    f32 fa8;        // 0xa8
    f32 fac;        // 0xac
    f32 fb0;        // 0xb0
    f32 fb4;        // 0xb4
    f32 fb8;        // 0xb8
    u8 padbc[0x18]; // 0xbc
    f32 fd4;        // 0xd4
    f32 fd8;        // 0xd8
    f32 fdc;        // 0xdc
    u8 pade0[4];    // 0xe0
} Rel47050Obj;      // size 0xe4

static Rel47050Obj *findObj(s32 id) {
    Rel47050Obj *p = (Rel47050Obj *)(lbl_80f65bac + 0x3b78);
    s32 i;
    for (i = 0; i < 500; i++, p++) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

s32 func_80c8c94c(EvtEntry *e, s32 firstCall) {
    Rel47050Obj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    (void)firstCall;
    obj->fb4 = obj->fb8;
    obj->fac = obj->fa8;
    obj->fb0 = obj->fa8 - lbl_80cf17b8[19];
    if (obj->fb0 < lbl_80cf17b8[12]) {
        obj->fb0 = lbl_80cf17b8[12];
    }
    return 2;
}

void func_80c8ca58(s32 camId, void *param) {
    Mtx34 mtx;
    s32 val = (s32)param;
    (void)camId;
    PSMTXIdentity(mtx);
    gxsubInit();
    {
        GXColor col = { (u8)val, 0, 0, (u8)(s32)(0.6 * (f64)val) };
        GXColor col2 = col;
        gxsubDrawQuadMtx(mtx, 832.0f, 480.0f, &col2);
    }
}

static s32 sub_hit(u8 *w) {
    if (func_80ca3b4c(w + 0x54) <= 0) {
        return 0;
    }
    if (*(f32 *)(w + 0x278) > lbl_80cf17b8[0]) {
        return 0;
    }
    func_80ca3aa0(w + 0x54);
    *(s32 *)(w + 0x27c) = 0;
    if (func_80ca3b4c(w + 0x54) <= 0) {
        *(f32 *)(w + 0x40) = lbl_80cf17b8[0];
    }
    func_80058700(5, 0x320, 5.0f, 5.0f, lbl_80cf17b8[0]);
    *(f32 *)(w + 0x278) = 2.0f;
    func_80c8f448();
    return 1;
}

s32 func_80c8cafc(EvtEntry *e, s32 firstCall) {
    s32 *args = e->pCurData;
    f32 x = evtGetFloat(e, args[0]);
    f32 y = evtGetFloat(e, args[1]);
    f32 z = evtGetFloat(e, args[2]);
    u8 *w = lbl_80f65bac;
    f32 angle;
    f32 c;
    s32 alpha;
    if (w == NULL) {
        return 2;
    }
    if (firstCall) {
        if (!sub_hit(w)) {
            return 2;
        }
        *(s32 *)((u8 *)e + 0x78) = 0;
    }
    switch (*(s32 *)((u8 *)e + 0x78)) {
        case 0: {
            Vec3 pos;
            Vec3 tmp;
            (*(s32 *)((u8 *)e + 0x78))++;
            *(f32 *)((u8 *)e + 0x7c) = lbl_80cf17b8[0];
            tmp.x = x;
            tmp.y = y;
            tmp.z = z;
            pos.x = tmp.x;
            pos.y = tmp.y;
            pos.z = tmp.z;
            spsndSFXOn_3D("SFX_E_TELESA_ATTACK1", &pos);
        }
        case 1:
            *(f32 *)((u8 *)e + 0x7c) += *(f32 *)(lbl_80f65bac + 0x20);
            if (*(f32 *)((u8 *)e + 0x7c) >= 1.0f) {
                return 2;
            }
            break;
    }
    angle = reviseAngle(intplGetValue(0, lbl_80cf17b8[0], 270.0f, (s32)(1024.0f * *(f32 *)((u8 *)e + 0x7c)), 0x400));
    c = (f32)cos(lbl_80cf17b8[39] * angle);
    alpha = (s32)(f32)fabs(255.0f * c);
    dispEntry(11, 4, 900.0f, func_80c8ca58, (void *)alpha);
    return 0;
}

s32 func_80c8cd7c(EvtEntry *e, s32 firstCall) {
    f32 speed = evtGetFloat(e, *(s32 *)e->pCurData);
    Rel47050Obj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    f32 deg;
    (void)firstCall;
    deg = (f32)irand(359);
    obj->fd4 = speed * (f32)sin(lbl_80cf17b8[39] * deg);
    obj->fd8 = speed * -(f32)cos(lbl_80cf17b8[39] * deg);
    obj->fdc = lbl_80cf17b8[0];
    return 2;
}

s32 func_80c8cf20(EvtEntry *e, s32 firstCall) {
    s32 *args = e->pCurData;
    s32 varX = args[0];
    s32 varY = args[1];
    s32 varZ = args[2];
    Rel47050Obj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    (void)firstCall;
    evtSetFloat(e, varX, obj->pos.x);
    evtSetFloat(e, varY, obj->pos.y);
    evtSetFloat(e, varZ, obj->pos.z);
    return 2;
}

s32 func_80c8d06c(EvtEntry *e, s32 firstCall) {
    s32 *args = e->pCurData;
    s32 animId = evtGetValue(e, args[0]);
    s32 forceReset = evtGetValue(e, args[1]);
    Rel47050Obj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    Rel47050Anim *anim = lbl_80e56fc0[obj->f20].anims;
    (void)firstCall;
    while (anim->id != -1) {
        if (anim->id == animId) {
            break;
        }
        anim++;
    }
    animPoseSetAnim(obj->f10, anim->name, forceReset != 0);
    return 2;
}

s32 func_80c8d1f8(EvtEntry *e, s32 firstCall) {
    Rel47050Obj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    if (firstCall) {
        obj->f18 = 1;
        obj->flags &= ~2;
        spsndSFXOn_3D("SFX_MINI_FLAME_TURN1", &obj->pos);
        return 0;
    }
    return obj->f3c ? 0 : 2;
}

s32 func_80c8d330(EvtEntry *e, s32 firstCall) {
    f32 dur = 0.001f * (f32)evtGetValue(e, *(s32 *)e->pCurData);
    Rel47050Obj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    if (firstCall) {
        obj->f88 = lbl_80cf17b8[0];
    }
    obj->f88 += *(f32 *)(lbl_80f65bac + 0x20);
    if (obj->f88 >= dur) {
        return 2;
    }
    return 0;
}

}
