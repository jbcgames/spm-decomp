#define marioGetPtr _unused_marioGetPtr
#define evtSetValue _unused_evtSetValue
#define spsndSFXOn _unused_spsndSFXOn
#define hitObjGetPos _unused_hitObjGetPos
#define msgSearch _unused_msgSearch
#define camGetPtr _unused_camGetPtr
#define angleABf _unused_angleABf
#define pouchGetArcadeTokens _unused_pouchGetArcadeTokens
#define irand _unused_irand
#define frand _unused_frand

#include <common.h>
#include <wii/mtx.h>

#undef marioGetPtr
#undef evtSetValue
#undef spsndSFXOn
#undef hitObjGetPos
#undef msgSearch
#undef camGetPtr
#undef angleABf
#undef pouchGetArcadeTokens
#undef irand
#undef frand

typedef struct {
    s32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0c;
    u32 unk_10;
    s32 unk_14;
} UnkTable5B6E0;

typedef struct {
    u8 pad_00[0x30];
    s32 unk_30;
    u8 pad_34[0xc08];
    u8 unk_c3c[0x54];
    f32 unk_c90;
    s32 unk_c94;
} UnkWork5B6E0;

typedef struct {
    u8 pad_00[0xb4];
    Vec3 unk_b4;
    u8 pad_c0[0x25c];
    s32 unk_31c;
    u32 unk_320;
    s32 unk_324;
    u8 pad_328[0x8c];
    f32 unk_3b4;
    f32 unk_3b8;
    u8 pad_3bc[0x30];
    f32 unk_3ec;
    u8 pad_3f0[0x80];
    f32 unk_470;
} UnkObj10D4;

typedef struct {
    u8 pad_00[0x14];
    s32 * pCurData;
    u8 pad_18[0x5c];
    s32 lw0;
    u8 pad_78[0xf0];
    UnkObj10D4 * unk_168;
} EvtEntry5B6E0;

typedef struct {
    u8 pad_00[0x10];
    const char * nameMsg;
    u8 pad_14[0x18];
} ItemData5B6E0;

extern "C" {
extern UnkWork5B6E0 * lbl_80f65bd0;
extern UnkTable5B6E0 lbl_80e5a610[];
extern f32 lbl_80cf30a8[];
extern char lbl_80cf3cb4[];
extern s32 lbl_80e5bde0[];
extern ItemData5B6E0 itemDataTable[];

s32 irand(s32 max);
f32 frand(f32 max);
void * camGetPtr(s32 id);
f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
void func_80ca804c(void * ptr);
void func_80ca8040(void * ptr);
u8 * marioGetPtr(void);
void hitObjGetPos(const char * name, Vec3 * out);
s32 pouchGetArcadeTokens(void);
void evtSetValue(EvtEntry5B6E0 * entry, s32 var, s32 val);
s32 func_8003bc78(void * tbl, s32 a, s32 b);
void spsndSFXOn(const char * name);
s32 func_8003c8a8(s32 id);
void func_8003c90c(s32 id);
void __assert2(const char * file, s32 line, const char * cond, const char * msg, ...);
const char * msgSearch(const char * name);

s32 func_80ca0fdc(void);
s32 func_80ca10d4(EvtEntry5B6E0 * entry);
s32 func_80ca119c(void);
s32 func_80ca11cc(void);
void func_80ca11fc(void);
void func_80ca1250(void);
s32 func_80ca1254(EvtEntry5B6E0 * entry);
s32 func_80ca1348(EvtEntry5B6E0 * entry, s32 isFirstCall);
}

s32 func_80ca0fdc(void) {
    UnkTable5B6E0 * p = lbl_80e5a610;
    while (p->unk_00 != 0) {
        if (lbl_80f65bd0->unk_30 <= p->unk_00) {
            break;
        }
        p++;
    }
    if (lbl_80f65bd0->unk_30 == 0) {
        lbl_80f65bd0->unk_c90 = lbl_80cf30a8[28];
    } else if (lbl_80f65bd0->unk_c94 <= 0 && irand(99) < p->unk_14) {
        lbl_80f65bd0->unk_c94 = 2;
        lbl_80f65bd0->unk_c90 = p->unk_0c;
    } else {
        if (lbl_80f65bd0->unk_c94 > 0) {
            lbl_80f65bd0->unk_c94--;
        }
        lbl_80f65bd0->unk_c90 = p->unk_04 + frand(p->unk_08 - p->unk_04);
    }
    return 2;
}

s32 func_80ca10d4(EvtEntry5B6E0 * entry) {
    UnkObj10D4 * obj = entry->unk_168;
    Vec3 v0 = { 0.0f, 0.0f, 0.0f };
    camGetPtr(5);
    obj->unk_324 = 0;
    obj->unk_3b4 = angleABf(lbl_80cf30a8[1], lbl_80cf30a8[1], lbl_80cf30a8[29], lbl_80cf30a8[1]);
    obj->unk_470 = lbl_80cf30a8[0];
    obj->unk_3ec = lbl_80cf30a8[1];
    obj->unk_31c = 0;
    {
        Vec3 v1 = { 0.0f, 0.0f, 0.0f };
        obj->unk_b4 = v1;
    }
    obj->unk_3b8 = lbl_80f65bd0->unk_c90;
    return 2;
}

s32 func_80ca119c(void) {
    func_80ca804c(lbl_80f65bd0->unk_c3c);
    return 2;
}

s32 func_80ca11cc(void) {
    func_80ca8040(lbl_80f65bd0->unk_c3c);
    return 2;
}

void func_80ca11fc(void) {
    u8 * mp = marioGetPtr();
    Vec3 pos;
    hitObjGetPos(&lbl_80cf3cb4[0], &pos);
    *(f32 *)(mp + 0x5c) = pos.x;
    *(f32 *)(mp + 0xe0) = pos.x;
    *(f32 *)(mp + 0xec) = pos.x;
}

void func_80ca1250(void) {
}

s32 func_80ca1254(EvtEntry5B6E0 * entry) {
    s32 * args = entry->pCurData;
    s32 tokens = pouchGetArcadeTokens();
    s32 i;
    for (i = 0; i < 8; i++) {
        if (lbl_80e5bde0[i * 2 + 1] <= tokens) {
            break;
        }
    }
    if ((u32)i >= 8) {
        evtSetValue(entry, args[0], 0);
    } else {
        evtSetValue(entry, args[0], 1);
    }
    return 2;
}

s32 func_80ca1348(EvtEntry5B6E0 * entry, s32 isFirstCall) {
    s32 * args = entry->pCurData;
    s32 res;
    s32 i;

    if (isFirstCall) {
        entry->lw0 = func_8003bc78(lbl_80e5bde0, 0, 0x401);
        spsndSFXOn(&lbl_80cf3cb4[0xa]);
    }
    res = func_8003c8a8(entry->lw0);
    if (res == 0) {
        return 0;
    }
    func_8003c90c(entry->lw0);
    if (res == -1) {
        evtSetValue(entry, args[0], 0);
        evtSetValue(entry, args[1], 0);
        evtSetValue(entry, args[2], 0);
    } else {
        for (i = 0; i < 8; i++) {
            if (res == lbl_80e5bde0[i * 2]) {
                break;
            }
        }
        if ((u32)i >= 8) {
            __assert2(&lbl_80cf3cb4[0x1d], 0x90, &lbl_80cf3cb4[0x26], &lbl_80cf3cb4[0x4b]);
        }
        evtSetValue(entry, args[0], lbl_80e5bde0[i * 2]);
        evtSetValue(entry, args[1], lbl_80e5bde0[(i << 1) + 1]);
        evtSetValue(entry, args[2], (s32)msgSearch(itemDataTable[lbl_80e5bde0[i * 2]].nameMsg));
    }
    return 2;
}
