#include <common.h>
#define PSMTXConcat _unused_PSMTXConcat
#define PSVECMag _unused_PSVECMag
#define PSMTXRotRad _unused_PSMTXRotRad
#include <wii/mtx.h>
#undef PSMTXConcat
#undef PSVECMag
#undef PSMTXRotRad

extern "C" {

typedef struct {
    u8 r, g, b, a;
} GXColor5D;

typedef struct {
    u8 pad00[0x14];
    s32 * pCurData;
} EvtEntry5D;

typedef struct {
    u8 pad00[0xa4];
    char curMap[32];
} Gp5D;

typedef struct {
    u8 pad00[0x38];
    s8 charId;
    u8 pad39[0x23];
    Vec3 pos;
    u8 pad68[0x1b4];
    f32 f21c;
} Mario5D;

typedef struct {
    u32 flags;
    s32 idx;
    s32 iconId;
    u8 pad0c[0x4];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
} Item34;

typedef struct {
    s32 type;
    s32 f04;
    s32 count;
    Item34 items[10];
    Vec3 pos;
    u8 pad220[0x4];
} Struct224;

extern Gp5D * gp;
extern char lbl_80cf3cb4[];
extern const f32 lbl_80cf4554;
extern GXColor5D lbl_80cf4558;
extern GXColor5D lbl_80cf455c;
extern GXColor5D lbl_80cf4560;
extern Vec3 lbl_80cf4570;
extern Vec3 lbl_80cf457c;
extern Vec3 lbl_80cf4588;
extern const f32 lbl_80cf49c0[];
extern const f64 lbl_80cf4ac0[];

s32 strncmp(const char * a, const char * b, u32 n);
void evtSetValue(EvtEntry5D * entry, s32 expr, s32 val);
f32 evtGetFloat(EvtEntry5D * entry, s32 expr);
void func_8019bea8(f32 val);
Mario5D * marioGetPtr(void);
void marioChgMot(s32 mot);
void func_80c9d6d8(s32 arg);
void * memset(void * dst, s32 val, u32 size);
f32 PSVecMag(const Vec3 * v);
void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);
void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
void iconDispGxCol(Mtx34 mtx, s32 flags, u16 iconId, GXColor5D col);

s32 func_80ca2df0(EvtEntry5D * entry);
s32 func_80ca2e74(EvtEntry5D * entry);
s32 func_80ca2ea4(EvtEntry5D * entry);
s32 func_80ca2f5c(void);
void func_80ca2f84(s32 camId, Struct224 * s);
void func_80ca31f4(Struct224 * s, s32 a4, s32 type, s32 count, s32 cols, Vec3 pos);
void func_80ca3490(Struct224 * s, s32 a4, s32 type, s32 count, s32 cols);

s32 func_80ca2df0(EvtEntry5D * entry) {
    s32 * args = entry->pCurData;
    if (strncmp(gp->curMap, lbl_80cf3cb4 + 0x6e, 3) == 0) {
        evtSetValue(entry, args[0], 0);
    } else {
        evtSetValue(entry, args[0], 1);
    }
    return 2;
}

s32 func_80ca2e74(EvtEntry5D * entry) {
    func_8019bea8(evtGetFloat(entry, entry->pCurData[0]));
    return 2;
}

s32 func_80ca2ea4(EvtEntry5D * entry) {
    s32 * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    Mario5D * mp = marioGetPtr();
    mp->pos.x = x;
    mp->pos.y = y;
    mp->pos.z = z;
    mp->f21c = lbl_80cf4554;
    marioChgMot(0xd);
    return 2;
}

s32 func_80ca2f5c(void) {
    func_80c9d6d8(2);
    return 2;
}

void func_80ca2f84(s32 camId, Struct224 * s) {
    Mtx34 mtxE0, mtxB0, mtx80, mtx50, mtx20;
    s32 i;
    (void)camId;
    Vec3 basePos = s->pos;
    if (s->type == 1) {
        for (i = 0; i < s->count; i++) {
            PSMTXTrans(mtxB0, basePos.x + lbl_80cf49c0[0] * (f32)i, basePos.y, basePos.z);
            iconDispGxCol(mtxB0, 0x4010, 0x196, lbl_80cf4558);
            iconDispGxCol(mtxB0, 0x4010, 0x197, lbl_80cf455c);
        }
    }

    for (i = 0; i < s->count; i++) {
        Item34 * item = &s->items[i];
        if (PSVecMag(&item->scale) <= lbl_80cf49c0[1]) continue;
        {
            PSMTXTrans(mtxB0, basePos.x, basePos.y, basePos.z);
            PSMTXTrans(mtx80, item->pos.x, item->pos.y, item->pos.z);
            PSMTXRotRad(mtx20, 'y', lbl_80cf49c0[2] * item->rot.y);
            PSMTXScale(mtx50, item->scale.x, item->scale.y, item->scale.z);
            PSMTXIdentity(mtxE0);
            PSMTXConcat(mtx50, mtxE0, mtxE0);
            PSMTXConcat(mtx20, mtxE0, mtxE0);
            PSMTXConcat(mtxB0, mtxE0, mtxE0);
            PSMTXConcat(mtx80, mtxE0, mtxE0);
            iconDispGxCol(mtxE0, 0x4010, (u16)item->iconId, lbl_80cf4560);
        }
    }
}

void func_80ca31f4(Struct224 * s, s32 a4, s32 type, s32 count, s32 cols, Vec3 pos) {
    s32 i;
    s32 iconId;

    memset(s, 0, sizeof(Struct224));
    s->pos = pos;
    s->type = type;
    if (type == 0) {
        switch (marioGetPtr()->charId) {
            case 1:
                iconId = 0x19e;
                break;
            case 2:
                iconId = 0x19f;
                break;
            case 3:
                iconId = 0x19d;
                break;
            default:
                iconId = 0x19c;
                break;
        }
        s->count = count;
    } else {
        iconId = 0x19b;
        s->count = count;
    }
    s->f04 = a4;

    for (i = 0; i < 10; i++) {
        Item34 * item = &s->items[i];
        item->iconId = iconId;
        Vec3 z1 = { 0.0f, 0.0f, 0.0f };
        item->pos = z1;
        if (s->type == 0) {
            item->pos.x += lbl_80cf49c0[3] * (f32)(i % cols);
            if (s->pos.y >= lbl_80cf49c0[1]) {
                item->pos.y -= lbl_80cf49c0[3] * (f32)(i / cols);
            } else {
                item->pos.y += lbl_80cf49c0[3] * (f32)(i / cols);
            }
        } else if (i < s->count) {
            item->pos.x += lbl_80cf49c0[0] * (f32)((s->count - i) - 1);
        }
        Vec3 z2 = { 0.0f, 0.0f, 0.0f };
        item->rot = z2;
        Vec3 z3 = { 0.0f, 0.0f, 0.0f };
        item->scale = z3;
        item->idx = i;
        item->flags = 0;
        if (s->type == 0 && i < a4) {
            item->flags = 0x200;
            Vec3 one = lbl_80cf4570;
            item->scale = one;
        }
    }
}

void func_80ca3490(Struct224 * s, s32 a4, s32 type, s32 count, s32 cols) {
    Vec3 pos;
    if (s->type == 0) {
        Vec3 p = lbl_80cf457c;
        p.x = lbl_80cf49c0[4] - lbl_80cf49c0[3] * (f32)cols;
        pos = p;
    } else {
        Vec3 p = lbl_80cf4588;
        f32 w = lbl_80cf49c0[3] * (f32)cols; w = w * lbl_80cf49c0[5]; p.x = (f32)(lbl_80cf4ac0[0] - w);
        pos = p;
    }
    func_80ca31f4(s, a4, type, count, cols, pos);
}

}
