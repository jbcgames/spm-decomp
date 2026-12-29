#include <common.h>

#ifdef __cplusplus
extern "C" {
extern const u8 search_rodata_pad0[0x5268];
const u8 search_rodata_pad0[0x5268] = { 1 };
#endif

extern void * memset(void * ptr, s32 val, u32 size);
extern s32 strcmp(const char * a, const char * b);
extern void * __memAlloc(s32 heap, u32 size);
extern void * smartAlloc(u32 size, s32 type);
extern u32 GXGetTexBufferSize(u16 width, u16 height, u32 fmt, u8 mipmap, u8 maxLod);
extern void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
extern void GXSetTexCopyDst(u16 wd, u16 ht, u32 fmt, u8 mipmap);
extern void GXCopyTex(void * dest, u8 clear);
extern void GXPixModeSync(void);
extern void * marioGetPtr(void);
extern s32 evtGetValue(void * evt, s32 var);
extern void * evtDoorGetActiveDoorDesc(void);
extern void hitGrpFlagOn(s32 mapId, const char * name, u32 flag);

typedef struct SearchSubEntry {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1c */ u16 * unk_1c;
} SearchSubEntry;

typedef struct SearchWork {
    /* 0x000 */ u16 flag;
    /* 0x002 */ u8 unk_002[0x02];
    /* 0x004 */ s32 state;
    /* 0x008 */ s32 unk_008;
    /* 0x00c */ u8 unk_00c[0x0c];
    /* 0x018 */ s32 unk_018;
    /* 0x01c */ void ** texBuf1;
    /* 0x020 */ void * texBuf2;
    /* 0x024 */ void * unk_024;
    /* 0x028 */ u8 unk_028[0x410];
    /* 0x438 */ SearchSubEntry * subEntries;
    /* 0x43c */ s32 subEntryCount;
    /* 0x440 */ s32 unk_440;
    /* 0x444 */ s32 unk_444;
    /* 0x448 */ u8 unk_448[0x60];
} SearchWork;

typedef struct SearchMapEntry {
    /* 0x00 */ const char * mapName;
    /* 0x04 */ u8 unk_04[0x04];
    /* 0x08 */ s16 type;
    /* 0x0a */ u8 unk_0a[0x0a];
    /* 0x14 */ const char * hitNames[2];
} SearchMapEntry;

typedef struct SearchSortItem {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 a;
    /* 0x14 */ u8 unk_14[0x08];
    /* 0x1c */ f32 b;
} SearchSortItem;

extern SearchWork * lbl_805ae1c0;
extern u8 * gp;
extern SearchMapEntry lbl_8034ca60[];

#define GSW0_VAL ((-0xa22 << 16) + 0x180)
#define LSW1_VAL ((-0x8f1 << 16) + 0x2e81)
#define GSWF_VAL(off) ((-0x7c0 << 16) + (off))

/* Forward prototypes */
s32 func_80242938(void);
s32 func_80242964(void);
s32 func_802429ac(void);
s32 func_802429dc(void);
s32 func_80242a0c(void);
s32 func_80242a54(void);
s32 func_80242aa4(void);
s32 func_80242af4(void);
s32 func_80242b28(void);
s32 func_80242b64(void);
s32 func_80242bbc(void);
s32 func_80242c14(void);
s32 func_80242c54(void);
s32 func_80242c8c(void);
s32 func_80242cc0(void);
s32 func_80242cfc(void);
s32 func_80242d3c(void);
s32 func_80242d7c(void);
s32 func_80242dc4(void);
s32 func_80242e04(void);
s32 func_80242e3c(void);
s32 func_80242e7c(void);
s32 func_80242ebc(void);
s32 func_80242efc(void);
s32 func_80242f3c(void);
s32 func_80242fa0(void);
s32 func_80243028(void);
s32 func_8024308c(void);
s32 func_80243114(void);
s32 func_80243178(void);
s32 func_80243200(void);
s32 func_80243264(void);
s32 func_802432ec(void);
s32 func_80243350(void);
s32 func_802433d8(void);
s32 func_8024343c(void);
s32 func_802434c4(void);
s32 func_80243528(void);
s32 func_802435b0(void);
s32 func_80243614(void);
s32 func_8024369c(void);
s32 func_802436f4(void);
s32 func_80243754(void);
s32 func_802437ac(void);
s32 func_802437ec(void);
s32 func_8024382c(void);
s32 func_8024386c(void);
void func_802438ac(void);
void func_80243958(void);
void func_80243a28(void);
void func_80243aa8(void);
void func_80243abc(void);
void func_80243ad0(void);
s32 func_80247364(const SearchSortItem * a, const SearchSortItem * b);
s32 func_802498b0(void);
s32 func_802498dc(void);
void func_80249abc(void);
void func_8024a5e8(void);

s32 func_80242938(void) {
    return *(s32 *)((u8 *)marioGetPtr() + 0x1550) == 0;
}

s32 func_80242964(void) {
    s32 ret = 0;
    if ((void *)func_80242938 != NULL && evtDoorGetActiveDoorDesc() != NULL) {
        ret = 1;
    }
    return ret;
}

s32 func_802429ac(void) {
    return *(s32 *)((u8 *)marioGetPtr() + 0x1550) == 1;
}

s32 func_802429dc(void) {
    return *(s32 *)((u8 *)marioGetPtr() + 0x1550) == 2;
}

s32 func_80242a0c(void) {
    s32 ret = 0;
    if ((void *)func_802429dc != NULL && evtDoorGetActiveDoorDesc() != NULL) {
        ret = 1;
    }
    return ret;
}

s32 func_80242a54(void) {
    s32 ret = 0;
    if (*(s32 *)((u8 *)marioGetPtr() + 0x1550) == 0 || *(s32 *)((u8 *)marioGetPtr() + 0x1550) == 1) {
        ret = 1;
    }
    return ret;
}

s32 func_80242aa4(void) {
    s32 ret = 0;
    if (*(s32 *)((u8 *)marioGetPtr() + 0x1550) == 1 || *(s32 *)((u8 *)marioGetPtr() + 0x1550) == 2) {
        ret = 1;
    }
    return ret;
}

s32 func_80242af4(void) {
    return evtGetValue(NULL, GSWF_VAL(0x5d7e)) == 0;
}

s32 func_80242b28(void) {
    return !func_80242af4();
}

s32 func_80242b64(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0x30) {
        return 0;
    }
    return evtGetValue(NULL, LSW1_VAL) == 1;
}

s32 func_80242bbc(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0x30) {
        return 0;
    }
    return evtGetValue(NULL, LSW1_VAL) == 2;
}

s32 func_80242c14(void) {
    return evtGetValue(NULL, GSW0_VAL) >= 0x4a;
}

s32 func_80242c54(void) {
    return evtGetValue(NULL, GSWF_VAL(0x5ea9)) != 0;
}

s32 func_80242c8c(void) {
    return evtGetValue(NULL, GSWF_VAL(0x5ebe)) == 0;
}

s32 func_80242cc0(void) {
    return !func_80242c8c();
}

s32 func_80242cfc(void) {
    return evtGetValue(NULL, GSW0_VAL) >= 0x88;
}

s32 func_80242d3c(void) {
    return evtGetValue(NULL, GSW0_VAL) < 0xce;
}

s32 func_80242d7c(void) {
    return !func_80242d3c();
}

s32 func_80242dc4(void) {
    return evtGetValue(NULL, GSW0_VAL) < 0xd4;
}

s32 func_80242e04(void) {
    return evtGetValue(NULL, GSWF_VAL(0x5fce)) != 0;
}

s32 func_80242e3c(void) {
    return evtGetValue(NULL, GSW0_VAL) >= 0x135;
}

s32 func_80242e7c(void) {
    return evtGetValue(NULL, GSW0_VAL) >= 0x13d;
}

s32 func_80242ebc(void) {
    return evtGetValue(NULL, GSW0_VAL) >= 0x144;
}

s32 func_80242efc(void) {
    return evtGetValue(NULL, GSW0_VAL) < 0x40;
}

s32 func_80242f3c(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 8) {
        return 0;
    }
    return evtGetValue(NULL, GSW0_VAL) < 0xb;
}

s32 func_80242fa0(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 8) {
        return 0;
    }
    return !func_80242f3c();
}

s32 func_80243028(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0x41) {
        return 0;
    }
    return evtGetValue(NULL, GSW0_VAL) < 0x42;
}

s32 func_8024308c(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0x41) {
        return 0;
    }
    return !func_80243028();
}

s32 func_80243114(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0x64) {
        return 0;
    }
    return evtGetValue(NULL, GSW0_VAL) < 0x65;
}

s32 func_80243178(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0x64) {
        return 0;
    }
    return !func_80243114();
}

s32 func_80243200(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0x80) {
        return 0;
    }
    return evtGetValue(NULL, GSW0_VAL) < 0x81;
}

s32 func_80243264(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0x80) {
        return 0;
    }
    return !func_80243200();
}

s32 func_802432ec(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0xb1) {
        return 0;
    }
    return evtGetValue(NULL, GSW0_VAL) < 0xb3;
}

s32 func_80243350(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0xb1) {
        return 0;
    }
    return !func_802432ec();
}

s32 func_802433d8(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0xe0) {
        return 0;
    }
    return evtGetValue(NULL, GSW0_VAL) < 0xe1;
}

s32 func_8024343c(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0xe0) {
        return 0;
    }
    return !func_802433d8();
}

s32 func_802434c4(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0x12f) {
        return 0;
    }
    return evtGetValue(NULL, GSW0_VAL) < 0x130;
}

s32 func_80243528(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0x12f) {
        return 0;
    }
    return !func_802434c4();
}

s32 func_802435b0(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0x164) {
        return 0;
    }
    return evtGetValue(NULL, GSW0_VAL) < 0x167;
}

s32 func_80243614(void) {
    if (evtGetValue(NULL, GSW0_VAL) < 0x164) {
        return 0;
    }
    return !func_802435b0();
}

s32 func_8024369c(void) {
    if (func_802429dc() && evtGetValue(NULL, GSW0_VAL) < 0x163) {
        return 1;
    }
    return 0;
}

s32 func_802436f4(void) {
    return !func_8024369c();
}

s32 func_80243754(void) {
    s32 ret = 0;
    if (*(s32 *)((u8 *)marioGetPtr() + 0x1550) == 1 && evtGetValue(NULL, GSWF_VAL(0x5d7c)) == 0) {
        ret = 1;
    }
    return ret;
}

s32 func_802437ac(void) {
    return evtGetValue(NULL, GSW0_VAL) >= 0x99;
}

s32 func_802437ec(void) {
    return evtGetValue(NULL, GSW0_VAL) < 0x98;
}

s32 func_8024382c(void) {
    return evtGetValue(NULL, GSW0_VAL) < 0x9a;
}

s32 func_8024386c(void) {
    return evtGetValue(NULL, GSW0_VAL) >= 0x9d;
}

void func_802438ac(void) {
    SearchMapEntry * entry = lbl_8034ca60;
    u32 i;
    s32 j;
    for (i = 0; i < 0x17a; i++, entry++) {
        if (strcmp(entry->mapName, (const char *)(gp + 0x44)) == 0 && entry->type == 1) {
            for (j = 1; j < 3; j++) {
                const char * name = entry->hitNames[j - 1];
                if (name != NULL) {
                    hitGrpFlagOn(0, name, 4);
                }
            }
        }
    }
}

void func_80243958(void) {
    memset(lbl_805ae1c0, 0, sizeof(SearchWork));
    lbl_805ae1c0->texBuf1 = (void **)smartAlloc(GXGetTexBufferSize(0x260, 0x1e0, 6, 0, 0), 0);
    lbl_805ae1c0->texBuf2 = smartAlloc(GXGetTexBufferSize(0x20, 0x20, 3, 0, 0), 0);
    lbl_805ae1c0->unk_024 = __memAlloc(0, 0x240);
    lbl_805ae1c0->subEntryCount = 0x20;
    lbl_805ae1c0->subEntries = (SearchSubEntry *)__memAlloc(0, (u32)(lbl_805ae1c0->subEntryCount * (s32)sizeof(SearchSubEntry)));
    lbl_805ae1c0->unk_440 = 0;
    lbl_805ae1c0->unk_444 = -1;
}

void func_80243a28(void) {
    lbl_805ae1c0->flag = 0;
    lbl_805ae1c0->state = 0;
    lbl_805ae1c0->unk_008 = 0;
    lbl_805ae1c0->unk_018 = 0;
    lbl_805ae1c0->unk_440 = 0;
    lbl_805ae1c0->unk_444 = -1;
    memset(lbl_805ae1c0->unk_024, 0, 0x240);
    memset(lbl_805ae1c0->subEntries, 0, (u32)(lbl_805ae1c0->subEntryCount * (s32)sizeof(SearchSubEntry)));
}

void func_80243aa8(void) {
    lbl_805ae1c0->flag = (u16)(lbl_805ae1c0->flag & ~4U);
}

void func_80243abc(void) {
    lbl_805ae1c0->flag |= 4;
}

void func_80243ad0(void) {
    lbl_805ae1c0->flag |= 8;
}

s32 func_80247364(const SearchSortItem * a, const SearchSortItem * b) {
    f32 va = (a->a + a->b) / 2.0f;
    f32 vb = (b->a + b->b) / 2.0f;
    if (va > vb) {
        return 1;
    }
    if (va < vb) {
        return -1;
    }
    return 0;
}

s32 func_802498b0(void) {
    SearchWork * wp = lbl_805ae1c0;
    if (wp->state < 1 || wp->state > 3) {
        return 0;
    }
    return wp->flag & 1;
}

s32 func_802498dc(void) {
    return lbl_805ae1c0->state != 0;
}

void func_80249abc(void) {
    GXSetTexCopySrc(0, 0, 0x260, 0x1e0);
    GXSetTexCopyDst(0x260, 0x1e0, 6, 0);
    GXCopyTex(*lbl_805ae1c0->texBuf1, 0);
    GXPixModeSync();
    lbl_805ae1c0->flag |= 1;
}

void func_8024a5e8(void) {
    SearchSubEntry * e = lbl_805ae1c0->subEntries;
    s32 i;
    for (i = 0; i < lbl_805ae1c0->subEntryCount; i++, e++) {
        if (*e->unk_1c & 8) {
            e->unk_1c = NULL;
        }
    }
}


typedef struct SearchGXColor {
    u8 r, g, b, a;
} SearchGXColor;

extern u8 * gp;
extern u8 lbl_805b6485;
extern u8 lbl_805b6486;
extern u8 lbl_805b6487;
extern u8 lbl_805b63fc;
extern u8 lbl_805b63fd;
extern u8 lbl_805b63fe;
extern u8 lbl_805b63ff;
extern u8 lbl_805b6400;
extern u8 lbl_805b6401;
extern u8 lbl_805b6402;
extern u8 lbl_805b6403;
extern f32 intplGetValue(s32 mode, u32 t, s32 dur, f32 a, f32 b);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevSwapMode(s32 stage, s32 ras, s32 tex);
extern void GXSetTevKColorSel(s32 stage, s32 sel);
extern void GXSetTevKColor(s32 id, SearchGXColor col);
extern void GXSetTevColor(s32 id, SearchGXColor col);

void func_802498f4(u8 * ctx);
void func_80243ae4(u8 * ctx);

void func_802498f4(u8 * ctx) {
    s32 stage = *(s32 *)(ctx + 0x10);
    f32 v = intplGetValue(11, *(u32 *)(gp + 0x14) % 60U, 30, 0.0f, 1.0f);
    SearchWork * wp = lbl_805ae1c0;
    s32 active;
    if (wp->state < 1 || wp->state > 3) {
        active = 0;
    } else {
        active = wp->flag & 1;
    }
    if (active) {
        SearchGXColor col;
        GXSetTevOrder(stage, 0xff, 0xff, 0xff);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        GXSetTevColorIn(stage, 15, 0, 4, 14);
        GXSetTevAlphaIn(stage, 7, 7, 7, 0);
        GXSetTevSwapMode(stage, 0, 0);
        GXSetTevKColorSel(stage, 15);
        col.r = (u8)(255.0f * v);
        col.g = lbl_805b6485;
        col.b = lbl_805b6486;
        col.a = lbl_805b6487;
        GXSetTevKColor(3, col);
        col.r = col.g = col.b = (u8)(255.0f - 48.0f * v);
        GXSetTevColor(2, col);
        *(s32 *)(ctx + 0x10) = stage + 1;
    }
}

void func_80243ae4(u8 * ctx) {
    s32 stage = *(s32 *)(ctx + 0x10);
    if (*((u8 *)lbl_805ae1c0 + 0x30) != 0) {
        f32 v = intplGetValue(11, *(u32 *)(gp + 0x14) % 60U, 30, 0.0f, 1.0f);
        GXSetTevOrder(stage, 0xff, 0xff, 0xff);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        GXSetTevColorIn(stage, 14, 4, 5, 15);
        GXSetTevAlphaIn(stage, 7, 7, 7, 0);
        GXSetTevSwapMode(stage, 0, 0);
        GXSetTevKColorSel(stage, 15);
        {
            SearchGXColor c1 = { lbl_805b63fc, lbl_805b63fd, lbl_805b63fe, lbl_805b63ff };
            GXSetTevKColor(3, c1);
        }
        {
            SearchGXColor c2 = { lbl_805b6400, lbl_805b6401, lbl_805b6402, (u8)(255.0f * v) };
            GXSetTevColor(2, c2);
        }
        *(s32 *)(ctx + 0x10) = stage + 1;
    }
}


extern const char *msgSearch(const char *key);
extern int sprintf(char *buf, const char *fmt, ...);
extern const char lbl_8034f6c0[];
char *func_80245d40(u8 *entry);

char *func_80245d40(u8 *entry) {
    const char *key = 0;

    switch (*(s32 *)(entry + 4)) {
        case 0xdd: key = lbl_8034f6c0 + 0x150; break;
        case 0xde: key = lbl_8034f6c0 + 0xaf; break;
        case 0xdf: key = lbl_8034f6c0 + 0x161; break;
        case 0xe0: key = lbl_8034f6c0 + 0x171; break;
        case 0xe1: key = lbl_8034f6c0 + 0x180; break;
        case 0xe2: key = lbl_8034f6c0 + 0x190; break;
        case 0xe3: key = lbl_8034f6c0 + 0x1a0; break;
        case 0xe4: key = lbl_8034f6c0 + 0x1b2; break;
        case 0xe5: key = lbl_8034f6c0 + 0x1c2; break;
        case 0xe6: key = lbl_8034f6c0 + 0x1d3; break;
        case 0xe7: key = lbl_8034f6c0 + 0x1e6; break;
    }

    if (key != 0) {
        sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(key));
        return (char *)((u8 *)lbl_805ae1c0 + 0x38);
    } else {
        sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0x91));
        return (char *)((u8 *)lbl_805ae1c0 + 0x38);
    }
}


extern f32 frand(f32 max);
extern f64 cos(f64 x);
extern f64 sin(f64 x);
extern s32 animPoseEntry(const char *name, s32 group);
extern void animPoseSetAnim(s32 id, const char *anim, s32 flag);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseSetDispCallBack2(s32 id, void *cb, void *param);
void func_80243cac(f32 x, f32 y);

void func_80243cac(f32 x, f32 y) {
    s32 i;
    u8 *entry = *(u8 **)((u8 *)lbl_805ae1c0 + 0x24);
    f32 baseAngle;
    f32 angle;
    f32 speed;
    s32 poseId;

    for (i = 0; i < 16; i++, entry += 0x24) {

        *(f32 *)(entry + 8) = x;
        *(f32 *)(entry + 0xc) = y;
        if (*((u8 *)lbl_805ae1c0 + 0x30) != 0) {
            baseAngle = (4.0f * (0.04f * (f32)*(u32 *)((u8 *)gp + 0x14))) / 3.0f;
        } else {
            baseAngle = ((3.0f * (0.04f * (f32)*(u32 *)((u8 *)gp + 0x14))) / 4.0f) / 2.0f;
        }
        angle = 0.39269909f * (f32)i + baseAngle;
        speed = 20.0f + frand(10.0f);
        *(f32 *)(entry + 0x14) = speed * (f32)cos(angle);
        *(f32 *)(entry + 0x18) = speed * (f32)sin(angle);
        *(f32 *)(entry + 0x10) = 1.5707964f + angle;
        *(s32 *)(entry + 0x20) = ((i + 1) << 1) + 8;
        *(s32 *)(entry + 0x1c) = 0;
        *(s32 *)(entry + 4) = 1;
        poseId = animPoseEntry(lbl_8034f6c0 + 0x0, 0);
        *(s32 *)(entry + 0) = poseId;
        animPoseSetAnim(poseId, lbl_8034f6c0 + 0xb, 1);
        animPoseSetFlagF0On(*(s32 *)(entry + 0), 0x60000000);
        animPoseSetDispCallBack2(*(s32 *)(entry + 0), (void *)func_80243ae4, 0);
    }

    {
        u8 *w2 = (u8 *)lbl_805ae1c0;
        s32 poseId = animPoseEntry(lbl_8034f6c0 + 0x0, 0);
        *(s32 *)(w2 + 0x28) = poseId;
        animPoseSetAnim(poseId, lbl_8034f6c0 + 0xf, 1);
        animPoseSetFlagF0On(*(s32 *)(w2 + 0x28), 0x60000000);
    }
}


extern void animPoseSetFlagF4On(s32 id, u32 flag);
extern void animPoseSetFlagF4Off(s32 id, u32 flag);
extern void mapGrpFlagOn(s32 a, const char *name, u32 flag);
extern void mapGrpFlagOff(s32 a, const char *name, u32 flag);
extern void mapGrpFlag4On(s32 a, const char *name, u32 flag);
extern void mapGrpFlag4Off(s32 a, const char *name, u32 flag);
extern void *mapGetMapObj(const char *name);
extern void *itemNameToPtr(const char *name);
extern void *npcNameToPtr_NoAssert(const char *name);
extern void *mobjNameToPtrNoAssert(const char *name);
extern void *iconNameToPtr(const char *name);
extern void iconFlagOn(const char *name, u32 flag);
extern void iconFlagOff(const char *name, u32 flag);
extern void *func_80130e80(s32 idx);

void func_80246cb8(s32 type, u8 *ptr);
void func_80247028(s32 type, u8 *ptr);

void func_80246cb8(s32 type, u8 *ptr) {
    if (ptr == NULL) {
        return;
    }
    *(u32 *)((u8 *)lbl_805ae1c0 + 0x460) = 0;
    switch (type) {
        case -1:
            break;
        case 0: {
            s32 i;
            for (i = 0; i < 5; i++) {
                if (*(s32 *)(ptr + 0x24c) != -1) {
                    animPoseSetFlagF4On(*(s32 *)(ptr + 0x24c), 0x100000U);
                }
                ptr += 4;
            }
            break;
        }
        case 1:
        case 2:
            animPoseSetFlagF4On(*(s32 *)(ptr + 0xc), 0x100000U);
            break;
        case 3: {
            u8 *part;
            if (*(s32 *)(ptr + 0x44) != -1) {
                animPoseSetFlagF4On(*(s32 *)(ptr + 0x44), 0x100000U);
            }
            for (part = *(u8 **)(ptr + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
                if (*(s32 *)(part + 0x54) != -1) {
                    animPoseSetFlagF4On(*(s32 *)(part + 0x54), 0x100000U);
                }
            }
            break;
        }
        case 4:
            animPoseSetFlagF4On(*(s32 *)(ptr + 0x48), 0x100000U);
            break;
        case 5:
            *(u32 *)ptr |= 0x08000000U;
            break;
        case 6:
            if (*(const char **)(ptr + 4) != NULL) {
                mapGrpFlagOff(0, *(const char **)(ptr + 4), 0x80U);
                mapGrpFlag4On(0, *(const char **)(ptr + 4), 0x100000U);
            }
            if (*(const char **)(ptr + 8) != NULL) {
                mapGrpFlagOff(0, *(const char **)(ptr + 8), 0x80U);
                mapGrpFlag4On(0, *(const char **)(ptr + 8), 0x100000U);
            }
            break;
        case 7: {
            u8 *sub = *(u8 **)(ptr + 0x1c);
            if (*(const char **)(sub + 4) != NULL) {
                mapGrpFlagOff(0, *(const char **)(sub + 4), 0x80U);
                mapGrpFlag4On(0, *(const char **)(*(u8 **)(ptr + 0x1c) + 4), 0x100000U);
            } else if (*(s32 *)(sub + 0x14) != 0) {
                animPoseSetFlagF4On(*(s32 *)(sub + 0x18), 0x100000U);
            }
            break;
        }
        case 8:
            switch (*(s16 *)(ptr + 8)) {
                case 0:
                    *(u32 *)((u8 *)lbl_805ae1c0 + 0x460) = *(u32 *)mapGetMapObj(*(const char **)(ptr + 0x10)) & 0x80U;
                    mapGrpFlagOff(0, *(const char **)(ptr + 0x10), 0x80U);
                    mapGrpFlag4On(0, *(const char **)(ptr + 0x10), 0x100000U);
                    break;
                case 1:
                case 2:
                    if (*(const char **)(ptr + 0x10) != NULL) {
                        *(u32 *)((u8 *)lbl_805ae1c0 + 0x460) = *(u32 *)mapGetMapObj(*(const char **)(ptr + 0x10)) & 0x80U;
                        mapGrpFlagOff(0, *(const char **)(ptr + 0x10), 0x80U);
                        mapGrpFlag4On(0, *(const char **)(ptr + 0x10), 0x100000U);
                    }
                    break;
                case 3:
                    *(u32 *)itemNameToPtr(*(const char **)(ptr + 0x10)) |= 0x08000000U;
                    break;
                case 4: {
                    u8 *npc = (u8 *)npcNameToPtr_NoAssert(*(const char **)(ptr + 0x10));
                    if (npc != NULL) {
                        u8 *part;
                        if (*(s32 *)(npc + 0x44) != -1) {
                            animPoseSetFlagF4On(*(s32 *)(npc + 0x44), 0x100000U);
                        }
                        for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
                            if (*(s32 *)(part + 0x54) != -1) {
                                animPoseSetFlagF4On(*(s32 *)(part + 0x54), 0x100000U);
                            }
                        }
                    }
                    break;
                }
                case 5: {
                    u8 *mobj = (u8 *)mobjNameToPtrNoAssert(*(const char **)(ptr + 0x10));
                    animPoseSetFlagF4On(*(s32 *)(mobj + 0x48), 0x100000U);
                    break;
                }
                case 6:
                    if (iconNameToPtr(*(const char **)(ptr + 0x10)) != NULL) {
                        iconFlagOn(*(const char **)(ptr + 0x10), 0x100000U);
                    }
                    break;
            }
            break;
        case 9:
            animPoseSetFlagF4On(*(s32 *)(ptr + 8), 0x100000U);
            break;
        case 10: {
            u8 *p = (u8 *)func_80130e80(0);
            if (p != NULL) {
                animPoseSetFlagF4On(*(s32 *)(p + 0xc), 0x100000U);
            }
            break;
        }
        case 11:
            if (*(const char **)(ptr + 0xc) != NULL) {
                mapGrpFlagOff(0, *(const char **)(ptr + 0xc), 0x80U);
                mapGrpFlag4On(0, *(const char **)(ptr + 0xc), 0x100000U);
            }
            break;
        case 12:
            if (ptr != NULL) {
                *(u8 *)(*(u8 **)(ptr + 0xc) + 0x28) = 1;
            }
            break;
    }
}

void func_80247028(s32 type, u8 *ptr) {
    if (ptr == NULL) {
        return;
    }
    switch (type) {
        case -1:
            break;
        case 0: {
            s32 i;
            for (i = 0; i < 5; i++) {
                if (*(s32 *)(ptr + 0x24c) != -1) {
                    animPoseSetFlagF4Off(*(s32 *)(ptr + 0x24c), 0x100000U);
                }
                ptr += 4;
            }
            break;
        }
        case 1:
        case 2:
            animPoseSetFlagF4Off(*(s32 *)(ptr + 0xc), 0x100000U);
            break;
        case 3: {
            u8 *part;
            if (*(s32 *)(ptr + 0x44) != -1) {
                animPoseSetFlagF4Off(*(s32 *)(ptr + 0x44), 0x100000U);
            }
            for (part = *(u8 **)(ptr + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
                if (*(s32 *)(part + 0x54) != -1) {
                    animPoseSetFlagF4Off(*(s32 *)(part + 0x54), 0x100000U);
                }
            }
            break;
        }
        case 4:
            animPoseSetFlagF4Off(*(s32 *)(ptr + 0x48), 0x100000U);
            break;
        case 5:
            *(u32 *)ptr &= ~0x08000000U;
            break;
        case 6:
            if (*(const char **)(ptr + 4) != NULL) {
                mapGrpFlagOn(0, *(const char **)(ptr + 4), 0x80U);
                mapGrpFlag4Off(0, *(const char **)(ptr + 4), 0x100000U);
            }
            if (*(const char **)(ptr + 8) != NULL) {
                mapGrpFlagOn(0, *(const char **)(ptr + 8), 0x80U);
                mapGrpFlag4Off(0, *(const char **)(ptr + 8), 0x100000U);
            }
            break;
        case 7: {
            u8 *sub = *(u8 **)(ptr + 0x1c);
            if (*(const char **)(sub + 4) != NULL) {
                mapGrpFlagOn(0, *(const char **)(sub + 4), 0x80U);
                mapGrpFlag4Off(0, *(const char **)(*(u8 **)(ptr + 0x1c) + 4), 0x100000U);
            } else if (*(s32 *)(sub + 0x14) != 0) {
                animPoseSetFlagF4Off(*(s32 *)(sub + 0x18), 0x100000U);
            }
            break;
        }
        case 8:
            switch (*(s16 *)(ptr + 8)) {
                case 0:
                    mapGrpFlagOn(0, *(const char **)(ptr + 0x10), *(u32 *)((u8 *)lbl_805ae1c0 + 0x460));
                    mapGrpFlag4Off(0, *(const char **)(ptr + 0x10), 0x100000U);
                    break;
                case 1:
                case 2:
                    if (*(const char **)(ptr + 0x10) != NULL) {
                        mapGrpFlagOn(0, *(const char **)(ptr + 0x10), *(u32 *)((u8 *)lbl_805ae1c0 + 0x460));
                        mapGrpFlag4Off(0, *(const char **)(ptr + 0x10), 0x100000U);
                    }
                    break;
                case 3:
                    *(u32 *)itemNameToPtr(*(const char **)(ptr + 0x10)) &= ~0x08000000U;
                    break;
                case 4: {
                    u8 *npc = (u8 *)npcNameToPtr_NoAssert(*(const char **)(ptr + 0x10));
                    if (npc != NULL) {
                        u8 *part;
                        if (*(s32 *)(npc + 0x44) != -1) {
                            animPoseSetFlagF4Off(*(s32 *)(npc + 0x44), 0x100000U);
                        }
                        for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
                            if (*(s32 *)(part + 0x54) != -1) {
                                animPoseSetFlagF4Off(*(s32 *)(part + 0x54), 0x100000U);
                            }
                        }
                    }
                    break;
                }
                case 5: {
                    u8 *mobj = (u8 *)mobjNameToPtrNoAssert(*(const char **)(ptr + 0x10));
                    animPoseSetFlagF4Off(*(s32 *)(mobj + 0x48), 0x100000U);
                    break;
                }
                case 6:
                    if (iconNameToPtr(*(const char **)(ptr + 0x10)) != NULL) {
                        iconFlagOff(*(const char **)(ptr + 0x10), 0x100000U);
                    }
                    break;
            }
            break;
        case 9:
            animPoseSetFlagF4Off(*(s32 *)(ptr + 8), 0x100000U);
            break;
        case 10: {
            u8 *p = (u8 *)func_80130e80(0);
            if (p != NULL) {
                animPoseSetFlagF4Off(*(s32 *)(p + 0xc), 0x100000U);
            }
            break;
        }
        case 11:
            if (*(const char **)(ptr + 0xc) != NULL) {
                mapGrpFlagOn(0, *(const char **)(ptr + 0xc), 0x80U);
                mapGrpFlag4Off(0, *(const char **)(ptr + 0xc), 0x100000U);
            }
            break;
        case 12:
            if (ptr != NULL) {
                *(u8 *)(*(u8 **)(ptr + 0xc) + 0x28) = 0;
            }
            break;
    }
}


extern u8 *animPoseGetAnimBaseDataPtr(s32 id);
extern const char *msgSearch(const char *key);
extern const char *msgSearchNoFallback(const char *key);
extern u8 *npcGetTribe(s32 id);
extern const char *mobjGetModelName(u8 *mobj);
extern const char *animPoseGetCurrentAnim(s32 id);
extern u32 strlen(const char *s);
extern s32 strncmp(const char *a, const char *b, u32 n);
extern char *strncpy(char *dst, const char *src, u32 n);
extern u8 itemDataTable[];
extern const char lbl_8034f6c0[];

typedef struct SearchNpcSpecial {
    s16 id;
    const char *msg;
} SearchNpcSpecial;

char *func_8024602c(u8 *npc);
char *func_802464dc(u8 *mobj);
char *func_802468d4(u8 *item);

static inline const char *findSpecialNpcMsg(s32 id) {
    SearchNpcSpecial special[11] = {
        { 271, "anna_ehelp_241_01" },
        { 272, "anna_ehelp_241_02" },
        { 273, "anna_ehelp_241_03" },
        { 292, "anna_ehelp_247_01" },
        { 282, "anna_ehelp_251_01" },
        { 284, "anna_ehelp_251_02" },
        { 334, "Y_koura_pon" },
        { 335, "Y_koura_pon" },
        { 281, "Y_money" },
        { 283, "Y_money" },
        { 285, "Y_money" },
    };
    s32 i;
    for (i = 0; i < 11; i++) {
        if (id == special[i].id) {
            return special[i].msg;
        }
    }
    return NULL;
}

static inline s32 isSpecialNpcTribe(s32 id) {
    s16 ids[23] = {
        1, 15, 23, 35, 37, 47, 48, 53, 54, 59, 60, 90, 92,
        224, 227, 230, 233, 464, 466, 469, 470, 471, 523
    };
    s32 i;
    for (i = 0; i < 23; i++) {
        if (id == ids[i]) {
            return 1;
        }
    }
    return 0;
}

char *func_8024602c(u8 *npc) {
    char buf2[0x400];
    char buf1[0x400];
    u8 *tribe;
    u8 *itemData;

    if (evtGetValue(NULL, -170000000) < 0x162) {
        if (*(s32 *)(npc + 0x44) != -1) {
            if (strcmp((const char *)(animPoseGetAnimBaseDataPtr(*(s32 *)(npc + 0x44)) + 4), lbl_8034f6c0 + 0x223) == 0) {
                sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0x1f6));
                return (char *)((u8 *)lbl_805ae1c0 + 0x38);
            }
        }
    }

    if (evtGetValue(NULL, -170000000) >= 0x1a5) {
        const char *msg;
        sprintf(buf2, lbl_8034f6c0 + 0x22c, (const char *)(gp + 0x44), (const char *)(npc + 0x24));
        msg = msgSearchNoFallback(buf2);
        if (msg != NULL) {
            sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msg);
            return (char *)((u8 *)lbl_805ae1c0 + 0x38);
        }
    }

    {
        const char *msg;
        sprintf(buf2, lbl_8034f6c0 + 0x235, (const char *)(gp + 0x44), (const char *)(npc + 0x24));
        msg = msgSearchNoFallback(buf2);
        if (msg != NULL) {
            sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msg);
            return (char *)((u8 *)lbl_805ae1c0 + 0x38);
        }
    }

    tribe = npcGetTribe(*(s32 *)(npc + 0x49c));
    itemData = itemDataTable + (*(s32 *)(tribe + 8)) * 0x2c;
    if (*(s32 *)(npc + 0x49c) == 0 && (*(u32 *)(npc + 8) & 0x00400000U)) {
        sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0x91));
        return (char *)((u8 *)lbl_805ae1c0 + 0x38);
    }

    {
        switch (*(s32 *)(npc + 0x49c)) {
        case 0x140:
        case 0x141:
        case 0x142:
            tribe = npcGetTribe(0x13f);
            break;
        case 0x12e:
        case 0x12f:
            tribe = npcGetTribe(0x12c);
            break;
        }
    }

    if (*(s32 *)(npc + 0x4a0) == 0x118 && *(u32 *)npc == 0x1000007bU) {
        sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0x23b));
        return (char *)((u8 *)lbl_805ae1c0 + 0x38);
    }

    {
        const char *found = findSpecialNpcMsg(*(s32 *)(npc + 0x4a0));
        if (found != NULL) {
            sprintf(buf2, msgSearch(found), *(u8 *)(tribe + 0x18), *(u8 *)(tribe + 0x64));
            sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, buf2);
            return (char *)((u8 *)lbl_805ae1c0 + 0x38);
        }
    }

    if (msgSearchNoFallback(*(const char **)(itemData + 0x14)) != NULL) {
        sprintf(buf1, lbl_8034f6c0 + 0x246, *(const char **)(itemData + 0x14), isSpecialNpcTribe(*(s32 *)(npc + 0x49c)) ? (lbl_8034f6c0 + 0x250) : (lbl_8034f6c0 + 0x254));
        sprintf(buf2, msgSearch(buf1), *(u8 *)(tribe + 0x18), *(u8 *)(tribe + 0x64));
        sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, buf2);
        return (char *)((u8 *)lbl_805ae1c0 + 0x38);
    }

    sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0x91));
    return (char *)((u8 *)lbl_805ae1c0 + 0x38);
}

char *func_802464dc(u8 *mobj) {
    char msgBuf[0x400];
    char modelBuf[0x80];
    const char *modelName = mobjGetModelName(mobj);
    const char *animName = animPoseGetCurrentAnim(*(s32 *)(mobj + 0x48));
    const char *msg;

    if (strlen(modelName) > 5 && strncmp(&modelName[strlen(modelName) - 5], lbl_8034f6c0 + 0x255, 5) == 0) {
        memset(modelBuf, 0, sizeof(modelBuf));
        strncpy(modelBuf, modelName, strlen(modelName) - 5);
        modelName = modelBuf;
    }

    if (strcmp(modelName, lbl_8034f6c0 + 0x25b) == 0 || strcmp(modelName, lbl_8034f6c0 + 0x266) == 0) {
        if (strcmp(animName, lbl_8034f6c0 + 0x13) == 0) {
            msg = msgSearchNoFallback(lbl_8034f6c0 + 0x271);
        } else {
            msg = msgSearchNoFallback(lbl_8034f6c0 + 0x27c);
        }
    } else if (strcmp(modelName, lbl_8034f6c0 + 0x287) == 0) {
        msg = msgSearchNoFallback(lbl_8034f6c0 + 0x295);
    } else if (strcmp(modelName, lbl_8034f6c0 + 0x2a8) == 0) {
        if (evtGetValue(NULL, -170000000) < 0x19d) {
            msg = msgSearchNoFallback(lbl_8034f6c0 + 0x2b9);
        } else {
            msg = msgSearchNoFallback(lbl_8034f6c0 + 0x2cf);
        }
    } else if (strcmp(modelName, lbl_8034f6c0 + 0x2e5) == 0) {
        msg = msgSearchNoFallback(lbl_8034f6c0 + 0x2f7);
    } else if (strcmp(modelName, lbl_8034f6c0 + 0x309) == 0 || strcmp(modelName, lbl_8034f6c0 + 0x318) == 0) {
        msg = msgSearchNoFallback(lbl_8034f6c0 + 0x32b);
    } else if (strcmp(modelName, lbl_8034f6c0 + 0x33e) == 0 || strcmp(modelName, lbl_8034f6c0 + 0x34d) == 0) {
        if (strcmp(animName, lbl_8034f6c0 + 0x13) == 0) {
            msg = msgSearchNoFallback(lbl_8034f6c0 + 0x35c);
        } else {
            msg = msgSearchNoFallback(lbl_8034f6c0 + 0x36b);
        }
    } else if (strcmp(modelName, lbl_8034f6c0 + 0x37a) == 0 && (*(u32 *)mobj & 0x100U)) {
        msg = msgSearchNoFallback(lbl_8034f6c0 + 0x38c);
    } else if (strcmp(modelName, lbl_8034f6c0 + 0x3a2) == 0) {
        msg = msgSearchNoFallback(lbl_8034f6c0 + 0x3af);
        if (msg == NULL) {
            msg = msgSearchNoFallback(lbl_8034f6c0 + 0x3c0);
        }
    } else if (strcmp(modelName, lbl_8034f6c0 + 0x3d4) == 0 || strcmp(modelName, lbl_8034f6c0 + 0x3dd) == 0) {
        msg = msgSearchNoFallback(lbl_8034f6c0 + 0x3e9);
    } else if (strcmp(modelName, lbl_8034f6c0 + 0x3f5) == 0 || strcmp(modelName, lbl_8034f6c0 + 0x400) == 0) {
        msg = msgSearchNoFallback(lbl_8034f6c0 + 0x40b);
    } else if (strcmp(modelName, lbl_8034f6c0 + 0x416) == 0 || strcmp(modelName, lbl_8034f6c0 + 0x428) == 0) {
        msg = msgSearchNoFallback(lbl_8034f6c0 + 0x43b);
    } else if (strcmp(modelName, lbl_8034f6c0 + 0x44c) == 0) {
        msg = msgSearchNoFallback(lbl_8034f6c0 + 0x45c);
    } else {
        sprintf(msgBuf, lbl_8034f6c0 + 0x46b, modelName + 5);
        msg = msgSearchNoFallback(msgBuf);
    }

    if (msg != NULL) {
        sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msg);
        return (char *)((u8 *)lbl_805ae1c0 + 0x38);
    }
    sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0x91));
    return (char *)((u8 *)lbl_805ae1c0 + 0x38);
}

char *func_802468d4(u8 *item) {
    const char *msg = NULL;
    s32 type = *(s16 *)(item + 0x10);

    switch (type) {
        case 1:
        case 2:
            if (*(u32 *)item & 0x4000U) {
                msg = msgSearch(lbl_8034f6c0 + 0x470);
            } else {
                msg = msgSearch(lbl_8034f6c0 + 0x480);
            }
            break;
        case 6:
            msg = msgSearch(lbl_8034f6c0 + 0x487);
            break;
        case 7:
            msg = msgSearch(lbl_8034f6c0 + 0x493);
            break;
        case 8:
            msg = msgSearch(lbl_8034f6c0 + 0x4a4);
            break;
        case 9:
            msg = msgSearch(lbl_8034f6c0 + 0x4b5);
            break;
        case 3:
            msg = msgSearch(lbl_8034f6c0 + 0x4bf);
            break;
        case 4:
            msg = msgSearch(lbl_8034f6c0 + 0x4ca);
            break;
        case 5:
            msg = msgSearch(lbl_8034f6c0 + 0x4d4);
            break;
        case 10:
            msg = msgSearch(lbl_8034f6c0 + 0x4df);
            break;
        case 22:
        case 23:
            msg = msgSearch(lbl_8034f6c0 + 0x4e9);
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            msg = msgSearch(lbl_8034f6c0 + 0x4fe);
            break;
        case 45:
            msg = msgSearch(lbl_8034f6c0 + 0x512);
            break;
        default:
            if (type >= 0x10 && type < 0x41) {
                switch (type) {
                    case 16: case 17: case 18: case 19: case 20: case 21:
                    case 26: case 27: case 28: case 29: case 33: case 34:
                    case 35: case 37: case 38: case 40: case 44: case 46:
                    case 47: case 48: case 49: case 56:
                        msg = msgSearch(lbl_8034f6c0 + 0x51f);
                        break;
                    default:
                        msg = msgSearch(lbl_8034f6c0 + 0x528);
                        break;
                }
                if (strcmp((const char *)(gp + 0x44), lbl_8034f6c0 + 0x533) == 0) {
                    if (evtGetValue(NULL, -170000000) < 0x2a) {
                        msg = msgSearch(lbl_8034f6c0 + 0x53a);
                    } else {
                        msg = msgSearch(lbl_8034f6c0 + 0x54c);
                    }
                }
            } else if (type >= 0x41 && type < 0xd8) {
                msg = msgSearch(lbl_8034f6c0 + 0x55c);
            } else if (type >= 0x11a && type < 0x21a) {
                msg = msgSearch(lbl_8034f6c0 + 0x566);
            }
            break;
    }

    if (msg != NULL) {
        sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msg);
        return (char *)((u8 *)lbl_805ae1c0 + 0x38);
    }
    sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0x91));
    return (char *)((u8 *)lbl_805ae1c0 + 0x38);
}


extern const char *lbl_804065e8[];
extern char *strstr(const char *hay, const char *needle);

char *func_80245b9c(void);
char *func_80245b9c(void) {
    char keyBuf[0x20];
    char patBuf[0x400];
    s32 idx = 0;

    if (strncmp((const char *)(gp + 0x44), lbl_8034f6c0 + 0xf9, 3) == 0) {
        s32 floor = evtGetValue(NULL, (s32)0xf5de0181);
        const char *key;
        if (floor == 100 || floor == 200) {
            key = lbl_8034f6c0 + 0xfd;
        } else if (floor % 10 != 0) {
            key = lbl_8034f6c0 + 0x10f;
        } else {
            key = lbl_8034f6c0 + 0x121;
        }
        sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(key));
        return (char *)((u8 *)lbl_805ae1c0 + 0x38);
    }

    {
        const char *msg;
        const char *endPat = lbl_8034f6c0 + 0x133;
        while (1) {
            s32 seq;
            sprintf(keyBuf, lbl_8034f6c0 + 0x13b, idx++);
            msg = msgSearch(keyBuf);
            if (strstr(msg, endPat) != NULL) {
                break;
            }
            for (seq = evtGetValue(NULL, (s32)0xf5de0180); seq < 0x1aa; seq++) {
                sprintf(patBuf, lbl_8034f6c0 + 0x14a, lbl_804065e8[seq]);
                if (strstr(msg, patBuf) != NULL) {
                    break;
                }
            }
            if (seq < 0x1aa) {
                break;
            }
        }
        sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msg);
        return (char *)((u8 *)lbl_805ae1c0 + 0x38);
    }
}

char *func_80245ea4(u8 *arg);
char *func_80245ea4(u8 *arg) {
    u8 *mp = (u8 *)marioGetPtr();
    if (*(u16 *)arg & 0x200) {
        if (*(u32 *)(mp + 4) & 0x80000U) {
            if (evtGetValue(NULL, (s32)0xf5de0180) < 0x162) {
                sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0x1f6));
                return (char *)((u8 *)lbl_805ae1c0 + 0x38);
            }
        } else if (evtGetValue(NULL, (s32)0xf5de0180) < 0x94) {
            sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0x202));
            return (char *)((u8 *)lbl_805ae1c0 + 0x38);
        } else if (evtGetValue(NULL, (s32)0xf5de0180) < 0xae) {
            sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0x20d));
            return (char *)((u8 *)lbl_805ae1c0 + 0x38);
        } else {
            sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0x218));
            return (char *)((u8 *)lbl_805ae1c0 + 0x38);
        }
    }
    sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0x91));
    return (char *)((u8 *)lbl_805ae1c0 + 0x38);
}

extern void *memcpy(void *dst, const void *src, u32 n);

extern void __assert2(const char *file, s32 line, const char *cond, const char *fmt, ...);
void func_802497e8(void *src);
void func_802497e8(void *src) {
    u8 *p = *(u8 **)((u8 *)lbl_805ae1c0 + 0x438);
    s32 i;
    for (i = 0; i < *(s32 *)((u8 *)lbl_805ae1c0 + 0x43c); i++, p += 0x20) {
        if (*(void **)(p + 0x1c) == NULL) {
            break;
        }
    }
    if (i >= *(s32 *)((u8 *)lbl_805ae1c0 + 0x43c)) {
        __assert2(lbl_8034f6c0 + 0x5d7, 0xe97, lbl_8034f6c0 + 0x5e0, lbl_8034f6c0 + 0x5f3);
    }
    memcpy(p, src, 0x1c);
    *(void **)(p + 0x1c) = p;
    if (*(const char **)(p + 4) != NULL && (*(u16 *)p & 4U)) {
        mapGrpFlag4On(0, *(const char **)(p + 4), 0x00200000U);
    }
}


extern u8 *func_8002d890(void);
extern s32 func_8002d89c(void);
extern void hitObjGetPos(void *, f32 *);
extern f32 PSVECDistance(f32 *, f32 *);
s32 func_80246bd4(u8 *arg0);

#pragma dont_inline on
s32 func_80246bd4(u8 *arg0) {
    u8 *mobj = func_8002d890();
    s32 count = func_8002d89c();
    void *obj = *(void **)(arg0 + 0x10);
    f32 pos[3];
    s32 i;
    if (obj == 0) {
        obj = *(void **)(arg0 + 0xc);
    }
    hitObjGetPos(obj, pos);
    for (i = 0; i < count; i++, mobj += 0x2a8) {
        if ((*(u32 *)mobj & 1U) && strcmp(mobjGetModelName(mobj), lbl_8034f6c0 + 0x570) == 0 &&
            PSVECDistance((f32 *)(mobj + 0x18), pos) < 100.0f) {
            return 1;
        }
    }
    return 0;
}
#pragma dont_inline reset

extern u8 *wpadGetWork(void);
extern u8 *camGetPtr(s32);
extern f32 distABf(f32, f32, f32, f32);
s32 func_80249658(void);

static inline s32 searchCheckCursorInScreen(void) {
    u8 *wpad = wpadGetWork();
    u16 h = *(u16 *)(gp + 0x1a);
    u8 *cam = camGetPtr(0xb);
    f32 maxX = *(f32 *)(cam + 0x18c) * (f32)h / 2.0f;
    f32 maxY = (f32)h / 2.0f;
    u8 *sw = (u8 *)lbl_805ae1c0;
    if (__fabsf(*(f32 *)(sw + 0x494)) < maxX && __fabsf(*(f32 *)(sw + 0x498)) < maxY && *(s8 *)(wpad + 0xca) > 1) {
        return 1;
    }
    return 0;
}

s32 func_80249658(void) {
    u8 *sw = (u8 *)lbl_805ae1c0;

    if (*(s32 *)(sw + 0x444) == -1 || *(s32 *)(sw + 0x440) == 0) {
        return 0;
    }
    if (!searchCheckCursorInScreen()) {
        return 0;
    }
    if (distABf(*(f32 *)((u8 *)lbl_805ae1c0 + 0x494), *(f32 *)((u8 *)lbl_805ae1c0 + 0x498),
                (*(f32 *)((u8 *)lbl_805ae1c0 + 0x448) + *(f32 *)((u8 *)lbl_805ae1c0 + 0x454)) / 2.0f,
                (*(f32 *)((u8 *)lbl_805ae1c0 + 0x44c) + *(f32 *)((u8 *)lbl_805ae1c0 + 0x458)) / 2.0f) < (256.0f / 3.0f)) {
        return 1;
    }
    sw = (u8 *)lbl_805ae1c0;
    if (*(f32 *)(sw + 0x494) < *(f32 *)(sw + 0x448) || *(f32 *)(sw + 0x494) > *(f32 *)(sw + 0x454)) {
        return 0;
    }
    if (*(f32 *)(sw + 0x498) < *(f32 *)(sw + 0x44c) || *(f32 *)(sw + 0x498) > *(f32 *)(sw + 0x458)) {
        return 0;
    }
    return 1;
}
typedef struct { f32 x, y, z; } Vec3;
typedef struct SearchVec3_9b28 { f32 x, y, z; } SearchVec3_9b28;
extern void GXSetCullMode(s32 mode);
extern void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, SearchGXColor color);
extern void GXSetNumChans(u8 nChans);
extern void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
extern void GXSetChanMatColor(s32 chan, SearchGXColor color);
extern f64 tan(f64 x);
extern void C_MTXLightPerspective(f32 m[3][4], f32 fovY, f32 aspect, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
extern void C_MTXLookAt(f32 m[3][4], const SearchVec3_9b28 *camPos, const SearchVec3_9b28 *camUp, const SearchVec3_9b28 *target);
extern void PSMTXConcat(const f32 a[3][4], const f32 b[3][4], f32 ab[3][4]);
extern void PSMTXTrans(f32 m[3][4], f32 x, f32 y, f32 z);
extern void PSMTXRotRad(f32 m[3][4], char axis, f32 rad);
extern void GXSetTexCoordGen2(s32 dst, s32 func, s32 src, u32 mtx, u8 norm, u32 postMtx);
extern void GXLoadTexMtxImm(const f32 mtx[3][4], u32 id, s32 type);
extern void GXSetNumTexGens(u8 nTexGens);
extern void sptextureGet(s32 id, void *texObj);
extern void GXLoadTexObj(const void *obj, s32 id);
extern void GXInitTexObj(void *obj, void *img, u16 w, u16 h, s32 fmt, s32 wrapS, s32 wrapT, u8 mipmap);
extern void GXSetTevKAlphaSel(s32 stage, s32 sel);
extern void GXSetNumTevStages(u8 nStages);
extern void DCFlushRange(void *addr, u32 nBytes);
extern void GXSetIndTexMtx(s32 mtxSel, const f32 offset[2][3], s8 scaleExp);
extern void GXSetIndTexOrder(s32 stage, s32 coord, s32 map);
extern void GXSetIndTexCoordScale(s32 stage, s32 scaleS, s32 scaleT);
extern void GXSetTevIndWarp(s32 tevStage, s32 indStage, u8 signedOff, u8 replaceMode, s32 mtxSel);
extern void GXSetNumIndStages(u8 nIndStages);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32 attr, s32 type);
extern void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
extern void GXSetBlendMode(s32 type, s32 srcFactor, s32 dstFactor, s32 op);
extern void GXSetZCompLoc(u8 beforeTex);
extern void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
extern void GXSetZMode(u8 compareEnable, s32 func, u8 updateEnable);
extern void GXLoadPosMtxImm(const f32 mtx[3][4], u32 pnidx);
extern void GXSetCurrentMtx(u32 mtx);
extern void GXBegin(u8 type, s32 vtxfmt, u16 nverts);
extern void GXSetTevDirect(s32 stage);
extern void animPoseMain(s32 id);
extern void animPoseDrawMtx(s32 id, const f32 mtx[3][4], s32 xlu, f32 rotY, f32 scale);

extern s32 rand(void);
void func_80249b28(s32 camId, void *param);
extern const u8 search_rodata_pad1[0x1b0];
const u8 search_rodata_pad1[0x1b0] = { 1 };
void func_80249b28(s32 camId, void *param) {
    u8 *sw = (u8 *)lbl_805ae1c0;
    f32 curX, curY;
    u8 *cam;
    f32 fbH, fbW;
    f32 camDist;
    f32 m1[3][4];
    f32 m2[3][4];
    f32 m3[3][4];
    f32 m4[3][4];
    u8 texObj[0x20];
    SearchVec3_9b28 camPos, camUp, camTarget;
    u8 *noiseBuf;
    s32 y, x;
    (void)param;

    if ((*(u16 *)(sw + 0) & 1) == 0) {
        return;
    }

    curX = *(f32 *)(sw + 0x494);
    curY = *(f32 *)(sw + 0x498);

    GXSetCullMode(0);
    {
        SearchGXColor fogColor = { 0xff, 0xff, 0xff, 0xff };
        GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, fogColor);
    }
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    {
        SearchGXColor matColor = { 0x80, 0x80, 0x80, 0xff };
        matColor.a = (u8)*(s32 *)((u8 *)lbl_805ae1c0 + 8);
        GXSetChanMatColor(4, matColor);
    }

    cam = camGetPtr(camId);
    fbH = (f32)*(u16 *)(gp + 0x1a);
    fbW = fbH * *(f32 *)(cam + 0x18c);
    camDist = 0.5f * ((fbH / 2.0f) / (f32)tan((f64)0.21816615760326385f));

    camPos = (SearchVec3_9b28){ 0.0f, 0.0f, camDist };
    camUp = (SearchVec3_9b28){ 0.0f, 1.0f, 0.0f };
    camTarget = (SearchVec3_9b28){ 0.0f, 0.0f, 0.0f };

    C_MTXLightPerspective(m3, 25.0f, 1.0f, 0.5f, 0.5f, 0.5f, 0.5f);
    C_MTXLookAt(m4, &camPos, &camUp, &camTarget);
    PSMTXConcat(m3, m4, m4);
    PSMTXTrans(m1, -curX, -curY, 0.0f);
    PSMTXConcat(m4, m1, m1);

    GXSetTexCoordGen2(0, 0, 0, 0x1e, 0, 0x7d);
    GXLoadTexMtxImm(m1, 0x1e, 0);
    GXSetTexCoordGen2(1, 1, 4, 0x3c, 0, 0x7d);
    GXSetTexCoordGen2(2, 1, 4, 0x3c, 0, 0x7d);
    GXSetNumTexGens(3);

    sptextureGet(1, texObj);
    GXLoadTexObj(texObj, 0);
    GXInitTexObj(texObj, *(void **)(*(void **)((u8 *)lbl_805ae1c0 + 0x1c)), 0x260, 0x1e0, 6, 0, 0, 0);
    GXLoadTexObj(texObj, 1);

    GXSetTevOrder(0, 0, 0, 0xff);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xf, 0xf, 0xf, 0xf);
    GXSetTevAlphaIn(0, 7, 7, 7, 4);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevKAlphaSel(0, 0);

    GXSetTevOrder(1, 1, 1, 4);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetTevColorIn(1, 0xf, 8, 0xa, 0xf);
    GXSetTevAlphaIn(1, 7, 0, 5, 7);
    GXSetTevSwapMode(1, 0, 0);
    GXSetNumTevStages(2);

    noiseBuf = *(u8 **)(*(void **)((u8 *)lbl_805ae1c0 + 0x20));
    for (y = 0; y < 0x20; y++) {
        s32 ym = y % 4;
        for (x = 0; x < 0x20; x++) {
            u8 *dst = (noiseBuf + (y / 4) * 0x20 + (x / 4) * 0x100) + (ym + (x % 4) * 4) * 2;
            dst[0] = (u8)(0x84 - (rand() % 8));
            dst[1] = 0x80;
        }
    }
    DCFlushRange(noiseBuf, 0x800);
    GXInitTexObj(texObj, noiseBuf, 0x20, 0x20, 3, 1, 1, 0);
    GXLoadTexObj(texObj, 2);

    {
        static const f32 indMtx[2][3] = {
            { 0.5f, 0.0f, 0.0f },
            { 0.0f, 0.5f, 0.0f }
        };
        GXSetIndTexMtx(1, indMtx, 1);
    }
    GXSetIndTexOrder(0, 0, 2);
    GXSetIndTexCoordScale(0, 0, 0);
    GXSetTevIndWarp(1, 0, 1, 0, 1);
    GXSetNumIndStages(1);

    if ((*(u16 *)((u8 *)lbl_805ae1c0 + 0) & 0x20) == 0) {
        GXSetTevOrder(2, 1, 1, 0xff);
        GXSetTevColorOp(2, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
        GXSetTevColorIn(2, 8, 0, 1, 0xf);
        GXSetTevAlphaIn(2, 7, 7, 7, 7);
        GXSetTevSwapMode(2, 0, 0);

        GXSetTevOrder(3, 0, 0, 0xff);
        GXSetTevColorOp(3, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(3, 0, 0, 0, 1, 0);
        GXSetTevColorIn(3, 0xf, 0xf, 0xf, 0);
        GXSetTevAlphaIn(3, 7, 7, 7, 4);
        GXSetTevSwapMode(3, 0, 0);
        GXSetNumTevStages(4);
    }

    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xd, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(0, 7, 0);
    GXLoadPosMtxImm((const f32 (*)[4])(cam + 0x54), 0);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    *(volatile f32 *)0xCC008000 = -fbW / 2.0f;
    *(volatile f32 *)0xCC008000 = fbH / 2.0f;
    *(volatile f32 *)0xCC008000 = 0.0f;
    *(volatile f32 *)0xCC008000 = 0.0f;
    *(volatile f32 *)0xCC008000 = 0.0f;

    *(volatile f32 *)0xCC008000 = -fbW / 2.0f;
    *(volatile f32 *)0xCC008000 = -fbH / 2.0f;
    *(volatile f32 *)0xCC008000 = 0.0f;
    *(volatile f32 *)0xCC008000 = 0.0f;
    *(volatile f32 *)0xCC008000 = 1.0f;

    *(volatile f32 *)0xCC008000 = fbW / 2.0f;
    *(volatile f32 *)0xCC008000 = -fbH / 2.0f;
    *(volatile f32 *)0xCC008000 = 0.0f;
    *(volatile f32 *)0xCC008000 = 1.0f;
    *(volatile f32 *)0xCC008000 = 1.0f;

    *(volatile f32 *)0xCC008000 = fbW / 2.0f;
    *(volatile f32 *)0xCC008000 = fbH / 2.0f;
    *(volatile f32 *)0xCC008000 = 0.0f;
    *(volatile f32 *)0xCC008000 = 1.0f;
    *(volatile f32 *)0xCC008000 = 0.0f;

    GXSetTevDirect(0);
    GXSetTevDirect(1);
    GXSetTevDirect(2);
    GXSetTevDirect(3);
    GXSetTevDirect(4);
    GXSetNumIndStages(0);

    {
        u8 *q = *(u8 **)((u8 *)lbl_805ae1c0 + 0x24);
        s32 j;
        for (j = 0; j < 0x10; j++) {
            animPoseMain(*(s32 *)(q + 0));
            PSMTXTrans(m1, *(f32 *)(q + 8), *(f32 *)(q + 0xc), 0.0f);
            PSMTXRotRad(m2, 'z', *(f32 *)(q + 0x10));
            PSMTXConcat(m1, m2, m1);
            animPoseDrawMtx(*(s32 *)(q + 0), m1, 1, 0.0f, 8.0f);
            animPoseDrawMtx(*(s32 *)(q + 0), m1, 2, 0.0f, 8.0f);
            animPoseDrawMtx(*(s32 *)(q + 0), m1, 3, 0.0f, 8.0f);
            q += 0x24;
        }
    }

    {
        u8 *sw2 = (u8 *)lbl_805ae1c0;
        f32 off2 = 0.0f;
        u8 lock2 = *(u8 *)(sw2 + 0x30);
        s32 k;
        if (*(s32 *)(sw2 + 4) == 2) {
            lock2 = 0;
        }
        if (lock2 != 0) {
            off2 = 5.0f * (f32)sin((f64)((f32)*(u32 *)(gp + 0x14) / 4.0f)) + 5.0f;
        }
        for (k = 0; k < 4; k++) {
            animPoseMain(*(s32 *)(sw2 + 0x28));
            PSMTXTrans(m1, *(f32 *)((u8 *)lbl_805ae1c0 + 0x47c), *(f32 *)((u8 *)lbl_805ae1c0 + 0x480), 0.0f);
            PSMTXRotRad(m2, 'z', 1.5707963705062866f * (f32)k);
            PSMTXConcat(m1, m2, m1);
            if (lock2 != 0) {
                PSMTXRotRad(m2, 'z', 2.0f * ((4.0f * (0.04f * (f32)*(u32 *)(gp + 0x14))) / 3.0f));
                PSMTXConcat(m1, m2, m1);
            }
            PSMTXTrans(m2, 0.0f, 15.0f + off2, 0.0f);
            PSMTXConcat(m1, m2, m1);
            animPoseDrawMtx(*(s32 *)(sw2 + 0x28), m1, 1, 0.0f, 8.0f);
            animPoseDrawMtx(*(s32 *)(sw2 + 0x28), m1, 2, 0.0f, 8.0f);
            animPoseDrawMtx(*(s32 *)(sw2 + 0x28), m1, 3, 0.0f, 8.0f);
        }
    }
}

extern f64 atan2(f64 y, f64 x);
extern s32 animGroupBaseAsync(const char *name, s32 a, s32 b);
extern s32 seqGetSeq(void);
extern s32 fadeIsFinish(void);
extern s32 guideCanSearch(void);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 func_80146f0c(void);
extern s32 func_8014701c(void);
extern s32 func_800583b4(void);
extern void pausewinPauseGame(void);
extern void pausewinUnpauseGame(void);
extern void hudHide(void);
extern void mapPauseAnimationAll(void);
extern void mapReStartAnimationAll(void);
extern void *guideGetWork(void);
extern void marioGetScreenPos(Vec3 *pos, f32 *x, f32 *y, f32 *z);
extern s32 spsndSFXOn(const char *name);
extern void spsndSFXOff(s32 id);
extern void dispEntry(s32 camId, s32 renderMode, void *cb, void *param, f32 order);
extern void func_802473a8(void);
extern void WPADControlMotor(s32 chan, s32 cmd);
extern u32 wpadGetButtonsPressed(s32 chan);
extern s32 func_800e1070(void);
extern s32 evtDoorCheckMapDoorDescExists(void *desc);
extern s32 msgWindow_Entry(const char *msg, s32 a, s32 b);
extern s32 func_8012b4ac(void);
extern void marioChgPose(const char *pose);
extern void *evtEntryType(void *code, s32 a, s32 b, s32 c);
extern s32 pouchCheckHaveItem(s32 item);
extern s32 windowCheckID(s32 id);
extern s32 evtCheckID(s32 id);
extern void animPoseRelease(s32 id);
extern void func_80254ea4(s32 a, f32 x, f32 y, f32 z, f32 w);
extern void func_80243f64(void);

extern s32 lbl_805ae1c4;
extern void *lbl_805aea30;
extern u8 lbl_804e5ec8[];
typedef struct SearchEffNode {
    /* 0x00 */ s32 poseId;
    /* 0x04 */ s32 state;
    /* 0x08 */ u8 unk_08[0x14];
    /* 0x1c */ s32 unk_1c;
    /* 0x20 */ s32 unk_20;
} SearchEffNode;

static inline s32 search_check_cursor_in_bounds(f32 *px, f32 *py, f32 scale) {
    u8 *wpad = (u8 *)wpadGetWork();
    u16 fbH = *(u16 *)(gp + 0x1a);
    u8 *cam = (u8 *)camGetPtr(11);
    f32 halfW = ((f32)fbH * *(f32 *)(cam + 0x18c)) * 0.5f;
    f32 halfH = (f32)fbH * 0.5f;
    if (__fabsf(*px) < halfW * scale && __fabsf(*py) < halfH * scale && *(s8 *)(wpad + 0xca) > 1) {
        return 1;
    }
    return 0;
}

static inline void search_clear_sub_entry(u16 *target) {
    s32 n = lbl_805ae1c0->subEntryCount;
    SearchSubEntry *se = lbl_805ae1c0->subEntries;
    s32 i;
    for (i = 0; i < n; i++, se++) {
        if (se->unk_1c == target) {
            const char *name = *(const char **)((u8 *)se->unk_1c + 4);
            if (name != NULL && mapGetMapObj(name) != NULL) {
                mapGrpFlag4Off(0, *(const char **)((u8 *)se->unk_1c + 4), 0x00100000);
                mapGrpFlag4Off(0, *(const char **)((u8 *)se->unk_1c + 4), 0x00200000);
            }
            se->unk_1c = NULL;
            break;
        }
    }
}

void func_80244740(void);
void func_80244740(void) {
    u8 *wpad1 = (u8 *)wpadGetWork();
    u8 *wpad2 = (u8 *)wpadGetWork();
    u16 fbH = *(u16 *)(gp + 0x1a);
    u8 *cam = (u8 *)camGetPtr(11);
    f32 halfW = ((f32)fbH * *(f32 *)(cam + 0x18c)) * 0.5f;
    f32 halfH = (f32)fbH * 0.5f;

    *(f32 *)((u8 *)lbl_805ae1c0 + 0x47c) = *(f32 *)(wpad2 + 0x8c) * (2.0f * halfW);
    *(f32 *)((u8 *)lbl_805ae1c0 + 0x480) = *(f32 *)(wpad2 + 0x90) * -(2.0f * halfH);
    *(f32 *)((u8 *)lbl_805ae1c0 + 0x488) = *(f32 *)(wpad2 + 0xb4);
    *(f32 *)((u8 *)lbl_805ae1c0 + 0x484) = (f32)atan2((f64)-*(f32 *)(wpad2 + 0xa4), (f64)*(f32 *)(wpad2 + 0xa0));
    *(f32 *)((u8 *)lbl_805ae1c0 + 0x48c) = *(f32 *)(wpad2 + 0x8c) * halfW;
    *(f32 *)((u8 *)lbl_805ae1c0 + 0x490) = *(f32 *)(wpad2 + 0x90) * -halfH;

    switch (lbl_805ae1c0->state) {
        case 0:
            if (animGroupBaseAsync(lbl_8034f6c0 + 0x0, 0, 0) == 0) {
                break;
            }
            if (seqGetSeq() != 2) {
                return;
            }
            if (!fadeIsFinish()) {
                break;
            }
            if (!guideCanSearch()) {
                break;
            }
            if (marioKeyOffChk()) {
                break;
            }
            if (marioCtrlOffChk()) {
                break;
            }
            if (!func_80146f0c()) {
                break;
            }
            if (!func_8014701c()) {
                break;
            }
            if (func_800583b4()) {
                break;
            }
            if (lbl_805ae1c0->flag & 4) {
                break;
            }
            if (*(u16 *)((u8 *)camGetPtr(5) + 8) == 2) {
                break;
            }
            if (evtGetValue(NULL, GSW0_VAL) > 0 && evtGetValue(NULL, GSW0_VAL) < 12) {
                break;
            }
            if (*(s8 *)(wpad1 + 0xca) < 2) {
                lbl_805ae1c0->flag &= ~8;
                break;
            }
            if (!search_check_cursor_in_bounds((f32 *)((u8 *)lbl_805ae1c0 + 0x48c), (f32 *)((u8 *)lbl_805ae1c0 + 0x490), 0.7f)) {
                lbl_805ae1c0->flag &= ~8;
                break;
            }
            if (lbl_805ae1c0->flag & 8) {
                break;
            }
            lbl_805ae1c0->state = 1;
            lbl_805aea30 = NULL;
            *(u64 *)((u8 *)lbl_805ae1c0 + 0x10) = *(u64 *)(gp + 0xf8);
            lbl_805ae1c0->unk_008 = 0xff;
            lbl_805ae1c4 = -1;
            lbl_805ae1c0->unk_440 = 0;
            lbl_805ae1c0->unk_444 = -1;
            *(f32 *)((u8 *)lbl_805ae1c0 + 0x494) = *(f32 *)((u8 *)lbl_805ae1c0 + 0x47c);
            *(f32 *)((u8 *)lbl_805ae1c0 + 0x498) = *(f32 *)((u8 *)lbl_805ae1c0 + 0x480);
            *(f32 *)((u8 *)lbl_805ae1c0 + 0x49c) = 1.0f;
            *(f32 *)((u8 *)lbl_805ae1c0 + 0x4a0) = 1.0f;
            pausewinPauseGame();
            hudHide();
            mapPauseAnimationAll();
            lbl_805ae1c0->flag &= ~1;
            {
                u8 *gw = (u8 *)guideGetWork();
                Vec3 pos;
                f32 sx, sy, sz;
                gw[2] |= 1;
                pos = *(Vec3 *)(gw + 0x40);
                marioGetScreenPos(&pos, &sx, &sy, &sz);
                sx -= 304.0f;
                sy = 240.0f - sy;
                func_80243cac(sx, sy);
            }
            *(s32 *)((u8 *)lbl_805ae1c0 + 0x474) = spsndSFXOn(lbl_8034f6c0 + 0x17);
            *(s32 *)((u8 *)lbl_805ae1c0 + 0x478) = -1;
            break;

        case 1: {
            u8 *cam5 = (u8 *)camGetPtr(5);
            if (*(u32 *)cam5 & 0x200) {
                break;
            }
            if (PSVECDistance((f32 *)(cam5 + 0x168), (f32 *)(cam5 + 0x1a8)) > 1.0f) {
                break;
            }
            if (PSVECDistance((f32 *)(cam5 + 0x15c), (f32 *)(cam5 + 0x19c)) > 1.0f) {
                break;
            }
            if (!(lbl_805ae1c0->flag & 1)) {
                dispEntry(11, 4, (void *)func_80249abc, NULL, 950.0f);
            }
            lbl_805ae1c0->unk_008 += 16;
            if (lbl_805ae1c0->unk_008 > 255) {
                lbl_805ae1c0->unk_008 = 255;
            }
            *(f32 *)((u8 *)lbl_805ae1c0 + 0x494) += 0.4f * (*(f32 *)((u8 *)lbl_805ae1c0 + 0x47c) - *(f32 *)((u8 *)lbl_805ae1c0 + 0x494));
            *(f32 *)((u8 *)lbl_805ae1c0 + 0x498) += 0.4f * (*(f32 *)((u8 *)lbl_805ae1c0 + 0x480) - *(f32 *)((u8 *)lbl_805ae1c0 + 0x498));
            func_802473a8();
            if (func_80249658() != 0) {
                if (lbl_805ae1c4 != lbl_805ae1c0->unk_444 || lbl_805aea30 != (void *)lbl_805ae1c0->unk_440) {
                    lbl_805ae1c4 = lbl_805ae1c0->unk_444;
                    lbl_805aea30 = (void *)lbl_805ae1c0->unk_440;
                    if (lbl_805ae1c0->unk_018 == 0) {
                        lbl_805ae1c0->unk_018 = 4;
                        WPADControlMotor(0, 1);
                    }
                }
                if (*(s32 *)((u8 *)lbl_805ae1c0 + 0x478) == -1) {
                    *(s32 *)((u8 *)lbl_805ae1c0 + 0x478) = spsndSFXOn(lbl_8034f6c0 + 0x2b);
                }
                *((u8 *)lbl_805ae1c0 + 0x30) = 1;
                if (wpadGetButtonsPressed(0) & 0xb00) {
                    spsndSFXOn(lbl_8034f6c0 + 0x3f);
                    lbl_805ae1c0->flag |= 0x10;
                    switch (lbl_805ae1c0->unk_444) {
                        case -1:
                            break;
                        case 0:
                            *(const char **)((u8 *)lbl_805ae1c0 + 0x34) = ((char *(*)(u8 *))func_80245b9c)((u8 *)lbl_805ae1c0->unk_440);
                            if (*(const char **)((u8 *)lbl_805ae1c0 + 0x34) != NULL) {
                                *(s32 *)((u8 *)lbl_805ae1c0 + 0xc) = msgWindow_Entry(*(const char **)((u8 *)lbl_805ae1c0 + 0x34), 0, 0);
                                lbl_805ae1c0->state = 2;
                                if (!func_8012b4ac() && *(s32 *)((u8 *)marioGetPtr() + 0x3a4) == 0) {
                                    marioChgPose(lbl_8034f6c0 + 0x54);
                                }
                            }
                            break;
                        case 1:
                            *(const char **)((u8 *)lbl_805ae1c0 + 0x34) = func_80245d40((u8 *)lbl_805ae1c0->unk_440);
                            if (*(const char **)((u8 *)lbl_805ae1c0 + 0x34) != NULL) {
                                *(s32 *)((u8 *)lbl_805ae1c0 + 0xc) = msgWindow_Entry(*(const char **)((u8 *)lbl_805ae1c0 + 0x34), 0, 0);
                                lbl_805ae1c0->state = 2;
                            }
                            break;
                        case 2:
                            *(const char **)((u8 *)lbl_805ae1c0 + 0x34) = func_80245ea4((u8 *)lbl_805ae1c0->unk_440);
                            if (*(const char **)((u8 *)lbl_805ae1c0 + 0x34) != NULL) {
                                *(s32 *)((u8 *)lbl_805ae1c0 + 0xc) = msgWindow_Entry(*(const char **)((u8 *)lbl_805ae1c0 + 0x34), 0, 0);
                                lbl_805ae1c0->state = 2;
                            }
                            break;
                        case 3:
                            *(const char **)((u8 *)lbl_805ae1c0 + 0x34) = func_8024602c((u8 *)lbl_805ae1c0->unk_440);
                            if (*(const char **)((u8 *)lbl_805ae1c0 + 0x34) != NULL) {
                                *(s32 *)((u8 *)lbl_805ae1c0 + 0xc) = msgWindow_Entry(*(const char **)((u8 *)lbl_805ae1c0 + 0x34), 0, 0);
                                lbl_805ae1c0->state = 2;
                            }
                            break;
                        case 4:
                            *(const char **)((u8 *)lbl_805ae1c0 + 0x34) = func_802464dc((u8 *)lbl_805ae1c0->unk_440);
                            if (*(const char **)((u8 *)lbl_805ae1c0 + 0x34) != NULL) {
                                *(s32 *)((u8 *)lbl_805ae1c0 + 0xc) = msgWindow_Entry(*(const char **)((u8 *)lbl_805ae1c0 + 0x34), 0, 0);
                                lbl_805ae1c0->state = 2;
                            }
                            break;
                        case 5:
                            *(const char **)((u8 *)lbl_805ae1c0 + 0x34) = func_802468d4((u8 *)lbl_805ae1c0->unk_440);
                            if (*(const char **)((u8 *)lbl_805ae1c0 + 0x34) != NULL) {
                                *(s32 *)((u8 *)lbl_805ae1c0 + 0xc) = msgWindow_Entry(*(const char **)((u8 *)lbl_805ae1c0 + 0x34), 0, 0);
                                lbl_805ae1c0->state = 2;
                            }
                            break;
                        case 6: {
                            u8 *obj = (u8 *)lbl_805ae1c0->unk_440;
                            void *desc = *(void **)(obj + 4);
                            const char *msg;
                            if (func_800e1070()) {
                                msg = msgSearch(lbl_8034f6c0 + 0x58);
                            } else if (!evtDoorCheckMapDoorDescExists(desc) && func_80246bd4(obj)) {
                                msg = msgSearch(lbl_8034f6c0 + 0x69);
                            } else {
                                msg = msgSearch(lbl_8034f6c0 + 0x7a);
                            }
                            if (msg != NULL) {
                                sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msg);
                                *(const char **)((u8 *)lbl_805ae1c0 + 0x34) = (const char *)((u8 *)lbl_805ae1c0 + 0x38);
                            } else {
                                sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0x91));
                                *(const char **)((u8 *)lbl_805ae1c0 + 0x34) = (const char *)((u8 *)lbl_805ae1c0 + 0x38);
                            }
                            if (*(const char **)((u8 *)lbl_805ae1c0 + 0x34) != NULL) {
                                *(s32 *)((u8 *)lbl_805ae1c0 + 0xc) = msgWindow_Entry(*(const char **)((u8 *)lbl_805ae1c0 + 0x34), 0, 0);
                                lbl_805ae1c0->state = 2;
                            }
                            break;
                        }
                        case 7:
                            *(void **)((u8 *)lbl_805ae1c0 + 0x464) = (void *)lbl_805ae1c0->unk_440;
                            *(void **)((u8 *)lbl_805ae1c0 + 0x468) = NULL;
                            {
                                void *evtCode = *(void **)(*(u8 **)((u8 *)*(void **)((u8 *)lbl_805ae1c0 + 0x464) + 0x1c) + 0x10);
                                if (evtCode != NULL) {
                                    *(void **)((u8 *)lbl_805ae1c0 + 0x46c) = evtEntryType(evtCode, 0, 0, 0);
                                    *(s32 *)((u8 *)lbl_805ae1c0 + 0x470) = *(s32 *)((u8 *)*(void **)((u8 *)lbl_805ae1c0 + 0x46c) + 0x158);
                                    *(void **)((u8 *)*(void **)((u8 *)lbl_805ae1c0 + 0x46c) + 0x98) = *(void **)(*(u8 **)((u8 *)*(void **)((u8 *)lbl_805ae1c0 + 0x464) + 0x1c) + 4);
                                    *(void **)((u8 *)*(void **)((u8 *)lbl_805ae1c0 + 0x46c) + 0x9c) = *(void **)((u8 *)*(void **)((u8 *)lbl_805ae1c0 + 0x464) + 0x1c);
                                    lbl_805ae1c0->state = 3;
                                }
                            }
                            break;
                        case 8:
                            *(void **)((u8 *)lbl_805ae1c0 + 0x464) = NULL;
                            *(void **)((u8 *)lbl_805ae1c0 + 0x468) = (void *)lbl_805ae1c0->unk_440;
                            *(void **)((u8 *)lbl_805ae1c0 + 0x46c) = evtEntryType(lbl_804e5ec8, 0, 0, 0);
                            *(s32 *)((u8 *)lbl_805ae1c0 + 0x470) = *(s32 *)((u8 *)*(void **)((u8 *)lbl_805ae1c0 + 0x46c) + 0x158);
                            *(void **)((u8 *)*(void **)((u8 *)lbl_805ae1c0 + 0x46c) + 0x98) = (void *)((u8 *)lbl_805ae1c0 + 0x38);
                            lbl_805ae1c0->state = 3;
                            sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(*(const char **)((u8 *)*(void **)((u8 *)lbl_805ae1c0 + 0x468) + 0xc)));
                            break;
                        case 9:
                            sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0xa1));
                            *(const char **)((u8 *)lbl_805ae1c0 + 0x34) = (const char *)((u8 *)lbl_805ae1c0 + 0x38);
                            if (*(const char **)((u8 *)lbl_805ae1c0 + 0x34) != NULL) {
                                *(s32 *)((u8 *)lbl_805ae1c0 + 0xc) = msgWindow_Entry(*(const char **)((u8 *)lbl_805ae1c0 + 0x34), 0, 0);
                                lbl_805ae1c0->state = 2;
                            }
                            break;
                        case 10:
                            sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0xaf));
                            *(const char **)((u8 *)lbl_805ae1c0 + 0x34) = (const char *)((u8 *)lbl_805ae1c0 + 0x38);
                            if (*(const char **)((u8 *)lbl_805ae1c0 + 0x34) != NULL) {
                                *(s32 *)((u8 *)lbl_805ae1c0 + 0xc) = msgWindow_Entry(*(const char **)((u8 *)lbl_805ae1c0 + 0x34), 0, 0);
                                lbl_805ae1c0->state = 2;
                            }
                            break;
                        case 11:
                            sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0x7a));
                            *(const char **)((u8 *)lbl_805ae1c0 + 0x34) = (const char *)((u8 *)lbl_805ae1c0 + 0x38);
                            if (*(const char **)((u8 *)lbl_805ae1c0 + 0x34) != NULL) {
                                *(s32 *)((u8 *)lbl_805ae1c0 + 0xc) = msgWindow_Entry(*(const char **)((u8 *)lbl_805ae1c0 + 0x34), 0, 0);
                                lbl_805ae1c0->state = 2;
                            }
                            break;
                        case 12:
                            if (strcmp(*(const char **)((u8 *)lbl_805ae1c0->unk_440 + 0x14), lbl_8034f6c0 + 0xbf) == 0) {
                                const char *msg;
                                if (pouchCheckHaveItem(0xe2)) {
                                    msg = msgSearch(lbl_8034f6c0 + 0xcd);
                                } else {
                                    msg = msgSearch(lbl_8034f6c0 + 0xd9);
                                }
                                sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msg);
                                *(const char **)((u8 *)lbl_805ae1c0 + 0x34) = (const char *)((u8 *)lbl_805ae1c0 + 0x38);
                            } else {
                                sprintf((char *)((u8 *)lbl_805ae1c0 + 0x38), lbl_8034f6c0 + 0x84, msgSearch(lbl_8034f6c0 + 0x91));
                                *(const char **)((u8 *)lbl_805ae1c0 + 0x34) = (const char *)((u8 *)lbl_805ae1c0 + 0x38);
                            }
                            if (*(const char **)((u8 *)lbl_805ae1c0 + 0x34) != NULL) {
                                *(s32 *)((u8 *)lbl_805ae1c0 + 0xc) = msgWindow_Entry(*(const char **)((u8 *)lbl_805ae1c0 + 0x34), 0, 0);
                                lbl_805ae1c0->state = 2;
                            }
                            break;
                    }
                }
            } else {
                lbl_805aea30 = NULL;
                *((u8 *)lbl_805ae1c0 + 0x30) = 0;
                lbl_805ae1c4 = -1;
                if (*(s32 *)((u8 *)lbl_805ae1c0 + 0x478) != -1) {
                    spsndSFXOff(*(s32 *)((u8 *)lbl_805ae1c0 + 0x478));
                    *(s32 *)((u8 *)lbl_805ae1c0 + 0x478) = -1;
                }
            }
            if (search_check_cursor_in_bounds((f32 *)((u8 *)lbl_805ae1c0 + 0x494), (f32 *)((u8 *)lbl_805ae1c0 + 0x498), 1.5f)) {
                *(u64 *)((u8 *)lbl_805ae1c0 + 0x10) = *(u64 *)(gp + 0xf8);
            } else {
                lbl_805ae1c0->state = 4;
            }
            break;
        }

        case 2:
            lbl_805ae1c0->unk_008 += 16;
            if (lbl_805ae1c0->unk_008 > 255) {
                lbl_805ae1c0->unk_008 = 255;
            }
            if (!windowCheckID(*(s32 *)((u8 *)lbl_805ae1c0 + 0xc))) {
                if (!func_8012b4ac() && *(s32 *)((u8 *)marioGetPtr() + 0x3a4) == 0) {
                    marioChgPose(lbl_8034f6c0 + 0x13);
                }
                *(u64 *)((u8 *)lbl_805ae1c0 + 0x10) = *(u64 *)(gp + 0xf8);
                lbl_805ae1c0->state = 1;
            }
            break;

        case 3:
            lbl_805ae1c0->unk_008 += 16;
            if (lbl_805ae1c0->unk_008 > 255) {
                lbl_805ae1c0->unk_008 = 255;
            }
            if (!evtCheckID(*(s32 *)((u8 *)lbl_805ae1c0 + 0x470))) {
                if (*(void **)((u8 *)lbl_805ae1c0 + 0x464) != NULL) {
                    u16 *target = *(u16 **)((u8 *)*(void **)((u8 *)lbl_805ae1c0 + 0x464) + 0x1c);
                    u16 flags = *target;
                    if (flags & 2) {
                        if (flags & 1) {
                            search_clear_sub_entry(target);
                        }
                        *(void **)((u8 *)lbl_805ae1c0 + 0x464) = NULL;
                        lbl_805ae1c0->unk_440 = 0;
                        lbl_805ae1c0->unk_444 = -1;
                        lbl_805ae1c0->flag |= 0x20;
                        lbl_805ae1c0->state = 4;
                    } else {
                        if (flags & 1) {
                            search_clear_sub_entry(target);
                        }
                        *(void **)((u8 *)lbl_805ae1c0 + 0x464) = NULL;
                        lbl_805ae1c0->unk_440 = 0;
                        lbl_805ae1c0->unk_444 = -1;
                        lbl_805ae1c0->state = 1;
                    }
                } else {
                    lbl_805ae1c0->state = 1;
                }
            }
            break;

        case 4: {
            SearchEffNode *nodes = (SearchEffNode *)lbl_805ae1c0->unk_024;
            s32 i;
            for (i = 0; i < 16; i++) {
                nodes[i].unk_20 = (i + 1) * 2;
                nodes[i].unk_1c = 0;
                nodes[i].state = 4;
            }
            spsndSFXOn(lbl_8034f6c0 + 0xe7);
            spsndSFXOff(*(s32 *)((u8 *)lbl_805ae1c0 + 0x474));
            spsndSFXOff(*(s32 *)((u8 *)lbl_805ae1c0 + 0x478));
            *(s32 *)((u8 *)lbl_805ae1c0 + 0x474) = -1;
            *(s32 *)((u8 *)lbl_805ae1c0 + 0x478) = -1;
            *(s32 *)((u8 *)lbl_805ae1c0 + 0x4a4) = 0;
            lbl_805ae1c0->state++;
            break;
        }

        case 5:
            lbl_805ae1c0->unk_008 -= 6;
            if (lbl_805ae1c0->unk_008 < 0) {
                lbl_805ae1c0->unk_008 = 0;
            }
            (*(s32 *)((u8 *)lbl_805ae1c0 + 0x4a4))++;
            if (*(s32 *)((u8 *)lbl_805ae1c0 + 0x4a4) > 3 && !(lbl_805ae1c0->flag & 0x20)) {
                if (search_check_cursor_in_bounds((f32 *)((u8 *)lbl_805ae1c0 + 0x47c), (f32 *)((u8 *)lbl_805ae1c0 + 0x480), 1.5f)) {
                    SearchEffNode *nodes = (SearchEffNode *)lbl_805ae1c0->unk_024;
                    s32 i;
                    for (i = 0; i < 16; i++) {
                        nodes[i].unk_1c = 0;
                        nodes[i].state = 2;
                    }
                    *(s32 *)((u8 *)lbl_805ae1c0 + 0x474) = spsndSFXOn(lbl_8034f6c0 + 0x17);
                    *(s32 *)((u8 *)lbl_805ae1c0 + 0x478) = -1;
                    lbl_805ae1c0->state = 1;
                    *(f32 *)((u8 *)lbl_805ae1c0 + 0x494) = *(f32 *)((u8 *)lbl_805ae1c0 + 0x47c);
                    *(f32 *)((u8 *)lbl_805ae1c0 + 0x498) = *(f32 *)((u8 *)lbl_805ae1c0 + 0x480);
                    break;
                }
            }
            {
                SearchEffNode *nodes = (SearchEffNode *)lbl_805ae1c0->unk_024;
                s32 i;
                s32 done = 0;
                for (i = 0; i < 16; i++) {
                    if (nodes[i].state == 6) {
                        done = 1;
                        break;
                    }
                }
                if (done) {
                    func_80247028(lbl_805ae1c0->unk_444, (u8 *)lbl_805ae1c0->unk_440);
                    nodes = (SearchEffNode *)lbl_805ae1c0->unk_024;
                    for (i = 0; i < 16; i++) {
                        nodes[i].state = 0;
                        animPoseRelease(nodes[i].poseId);
                    }
                    animPoseRelease(*(s32 *)((u8 *)lbl_805ae1c0 + 0x28));
                    lbl_805ae1c0->flag &= ~0x20;
                    lbl_805ae1c0->flag &= ~1;
                    {
                        u8 *gw = (u8 *)guideGetWork();
                        gw[2] &= ~1;
                        func_80254ea4(0, *(f32 *)(gw + 0x40), *(f32 *)(gw + 0x44), *(f32 *)(gw + 0x48), 1.0f);
                    }
                    mapReStartAnimationAll();
                    pausewinUnpauseGame();
                    lbl_805ae1c0->state = 6;
                }
            }
            break;

        case 6:
            if (!search_check_cursor_in_bounds((f32 *)((u8 *)lbl_805ae1c0 + 0x47c), (f32 *)((u8 *)lbl_805ae1c0 + 0x480), 1.5f)) {
                lbl_805ae1c0->state = 0;
            }
            break;
    }

    if (lbl_805ae1c0->unk_018 > 0) {
        lbl_805ae1c0->unk_018--;
        if (lbl_805ae1c0->unk_018 == 0) {
            WPADControlMotor(0, 0);
            lbl_805ae1c0->unk_018 = -10;
        }
    } else if (lbl_805ae1c0->unk_018 < 0) {
        lbl_805ae1c0->unk_018++;
    }

    func_80243f64();
    dispEntry(11, 4, (void *)func_80249b28, NULL, 900.0f);
}


typedef struct SearchStar {
    /* 0x00 */ s32 poseId;
    /* 0x04 */ s32 state;
    /* 0x08 */ f32 x;
    /* 0x0c */ f32 y;
    /* 0x10 */ f32 rotZ;
    /* 0x14 */ f32 vx;
    /* 0x18 */ f32 vy;
    /* 0x1c */ s32 timer;
    /* 0x20 */ s32 wait;
} SearchStar;

static inline f32 search_star_base_ang(void) {
    if (*(u8 *)((u8 *)lbl_805ae1c0 + 0x30) != 0) {
        return (4.0f * (0.04f * (f32)*(u32 *)(gp + 0x14))) / 3.0f;
    } else {
        return ((3.0f * (0.04f * (f32)*(u32 *)(gp + 0x14))) * 0.25f) * 0.5f;
    }
}

static inline void search_star_orbit(s32 idx, f32 *outX, f32 *outY, f32 *outAng) {
    u8 *sw = (u8 *)lbl_805ae1c0;
    f32 cx = *(f32 *)(sw + 0x494);
    f32 cy = *(f32 *)(sw + 0x498);
    f32 baseAng = search_star_base_ang();
    f32 ang = 0.39269909262657166f * (f32)idx - baseAng;
    if (idx >= 0) {
        *outX = cx + 128.0f * (f32)cos(ang);
        *outY = cy + 128.0f * (f32)sin(ang);
        if (outAng != NULL) {
            *outAng = 1.5707963705062866f + ang;
        }
    } else {
        *outX = cx;
        *outY = cy;
    }
}

void func_80243f64(void) {
    s32 i;
    SearchStar *star = (SearchStar *)lbl_805ae1c0->unk_024;

    for (i = 0; i < 16; i++, star++) {
        switch (star->state) {
            case 0:
                break;

            case 1:
                star->x += star->vx;
                star->y += star->vy;
                star->vx *= 0.95f;
                star->vy *= 0.95f;
                if (star->wait != 0) {
                    star->wait--;
                } else {
                    star->state++;
                }
                break;

            case 2: {
                f32 tx, ty, tAng;
                u8 *sw = (u8 *)lbl_805ae1c0;
                f32 cx = *(f32 *)(sw + 0x494);
                f32 cy = *(f32 *)(sw + 0x498);
                f32 baseAng = search_star_base_ang();
                f32 ang = 0.39269909262657166f * (f32)i - baseAng;
                if (i >= 0) {
                    tx = cx + 128.0f * (f32)cos(ang);
                    ty = cy + 128.0f * (f32)sin(ang);
                    tAng = 1.5707963705062866f + ang;
                } else {
                    tx = cx;
                    ty = cy;
                }
                star->x = intplGetValue(11, (u32)star->timer, 60, star->x, tx);
                star->y = intplGetValue(11, (u32)star->timer, 60, star->y, ty);
                star->rotZ = tAng;
                star->timer++;
                if (star->timer > 60) {
                    star->state++;
                }
                break;
            }

            case 3:
                search_star_orbit(i, &star->x, &star->y, &star->rotZ);
                animPoseSetAnim(star->poseId, lbl_8034f6c0 + 0x13, 0);
                break;

            case 4:
                search_star_orbit(i, &star->x, &star->y, &star->rotZ);
                animPoseSetAnim(star->poseId, lbl_8034f6c0 + 0x13, 0);
                if (star->wait != 0) {
                    star->wait--;
                } else {
                    star->state++;
                }
                break;

            case 5: {
                u8 *gw = (u8 *)guideGetWork();
                f32 baseAng = search_star_base_ang();
                f32 ang = 0.39269909262657166f * (f32)i + baseAng;
                u8 *cam;
                volatile Vec3 tmp5;
                Vec3 pos5;
                f32 sx5, sy5, sz5;
                tmp5.x = *(f32 *)(gw + 0x40);
                tmp5.y = *(f32 *)(gw + 0x44);
                tmp5.z = *(f32 *)(gw + 0x48);
                pos5.x = tmp5.x;
                pos5.y = tmp5.y;
                pos5.z = tmp5.z;
                marioGetScreenPos(&pos5, &sx5, &sy5, &sz5);
                sx5 += 15.0f * (f32)cos(ang);
                sy5 += 15.0f * (f32)sin(ang);
                sx5 -= 304.0f;
                sy5 = 240.0f - sy5;
                cam = camGetPtr(11);
                sx5 *= ((f32)*(u16 *)(gp + 0x1a) * *(f32 *)(cam + 0x18c)) / 608.0f;
                star->x = intplGetValue(11, (u32)star->timer, 40, star->x, sx5);
                star->y = intplGetValue(11, (u32)star->timer, 40, star->y, sy5);
                star->timer++;
                if (star->timer > 40) {
                    star->state++;
                }
                break;
            }

            case 6: {
                u8 *gw = (u8 *)guideGetWork();
                f32 baseAng = search_star_base_ang();
                f32 ang = 0.39269909262657166f * (f32)i + baseAng;
                u8 *cam;
                volatile Vec3 tmp6;
                Vec3 pos6;
                f32 sx6, sy6, sz6;
                tmp6.x = *(f32 *)(gw + 0x40);
                tmp6.y = *(f32 *)(gw + 0x44);
                tmp6.z = *(f32 *)(gw + 0x48);
                pos6.x = tmp6.x;
                pos6.y = tmp6.y;
                pos6.z = tmp6.z;
                marioGetScreenPos(&pos6, &sx6, &sy6, &sz6);
                sx6 += 15.0f * (f32)cos(ang);
                sy6 += 15.0f * (f32)sin(ang);
                sx6 -= 304.0f;
                sy6 = 240.0f - sy6;
                cam = camGetPtr(11);
                sx6 *= ((f32)*(u16 *)(gp + 0x1a) * *(f32 *)(cam + 0x18c)) / 608.0f;
                star->x = sx6;
                star->y = sy6;
                break;
            }
        }
    }
}


typedef struct SearchPickEntry {
    /* 0x00 */ void *ptr;
    /* 0x04 */ s32 type;
    /* 0x08 */ Vec3 min;
    /* 0x14 */ Vec3 max;
    /* 0x20 */ f32 unk_20;
} SearchPickEntry;

typedef struct SearchMapEntryFull {
    /* 0x00 */ const char *mapName;
    /* 0x04 */ s32 (*cond)(void);
    /* 0x08 */ s16 type;
    /* 0x0a */ u8 unk_0a[0x02];
    /* 0x0c */ const char *msgName;
    /* 0x10 */ const char *objName;
    /* 0x14 */ const char *hitNames[2];
} SearchMapEntryFull;

extern const u8 lbl_8034a150[];
extern void __memFree(s32 heap, void *ptr);
extern void func_80153978(s32 id, s32 a, s32 *x, s32 *y, s32 *w, s32 *h, s32 b);
extern void func_80154694(s32 id, s32 sx, s32 sy, s32 *x, s32 *y, s32 *w, s32 *h);
extern void getScreenPoint(const Vec3 *in, Vec3 *out);
extern void *fairyIdToPtr(s32 id);
extern void *fairyGetExtra(void);
extern u8 *npcGetWorkPtr(void);
extern s32 marioGetPaneForPos(const Vec3 *pos);
extern void func_801c4afc(void *npc, Vec3 *min, Vec3 *max);
extern u8 *mapGetWork(void);
extern u32 animPoseGetFlagF0(s32 id);
extern s32 camCheck3d(s32 camId);
extern void PSMTXScale(f32 m[3][4], f32 sx, f32 sy, f32 sz);
extern void PSMTXMultVec(const f32 m[3][4], const Vec3 *src, Vec3 *dst);
extern u8 *itemGetWork(void);
extern void PSVECScale(const Vec3 *src, Vec3 *dst, f32 scale);
extern f32 func_8007d868(void *item);
extern void PSVECAdd(const Vec3 *a, const Vec3 *b, Vec3 *ab);
extern u8 *evt_door_get_map_door_descs(void);
extern s32 evt_door_get_map_door_desc_num(void);
extern s32 evtDoorCheckMapDoorDescInUnkMask(const char *name);
extern s32 marioCheck3d(void);
extern u8 *hitNameToPtr(const char *name);
extern void hitObjGetNormal(void *obj, Vec3 *out);
extern f32 PSVECDotProduct(const Vec3 *a, const Vec3 *b);
extern void func_80090270(const char *name, Vec3 *min, Vec3 *max);
extern void func_80070790(const char *name, Vec3 *min, Vec3 *max);
extern u8 *func_8015ea1c(void);
extern void func_80061e18(const char *name, void **out, s32 *count);
extern void qqsort(void *base, s32 num, s32 size, s32 (*cmp)(const SearchSortItem *, const SearchSortItem *));

static inline void search_sort_bbox(Vec3 *min, Vec3 *max) {
    if (min->x > max->x) {
        f32 t = min->x;
        min->x = max->x;
        max->x = t;
    }
    if (min->y > max->y) {
        f32 t = min->y;
        min->y = max->y;
        max->y = t;
    }
    if (min->z > max->z) {
        f32 t = min->z;
        min->z = max->z;
        max->z = t;
    }
}

void func_802473a8(void) {
    void *prevPtr = (void *)lbl_805ae1c0->unk_440;
    s32 prevType = lbl_805ae1c0->unk_444;
    SearchPickEntry *list;
    SearchPickEntry *cur;
    u8 *mario;
    s32 x, y, w, h;
    Vec3 min, max;
    s32 i, j, n;
    const SearchMapEntryFull *mapTbl = (const SearchMapEntryFull *)(lbl_8034a150 + 0x2910);

    lbl_805ae1c0->unk_440 = 0;
    lbl_805ae1c0->unk_444 = -1;
    list = (SearchPickEntry *)__memAlloc(1, 0x2400);
    cur = list;

    /* Type 0: Mario */
    mario = (u8 *)marioGetPtr();
    func_80153978(*(s8 *)((u8 *)marioGetPtr() + 0x38), 1, &x, &y, &w, &h, 1);
    {
        Vec3 sp;
        getScreenPoint((const Vec3 *)(mario + 0x5c), &sp);
        y = 240 - y;
        x -= 304;
        min.x = (f32)x;
        min.y = (f32)(y - h);
        min.z = sp.z;
        max.x = (f32)(x + w);
        max.y = (f32)y;
        max.z = sp.z;
        if (*(u32 *)camGetPtr(11) & 0x10000000U) {
            min.x *= 1.3333333730697632f;
            max.x *= 1.3333333730697632f;
        }
    }
    cur->ptr = mario;
    cur->type = 0;
    cur->min = min;
    cur->max = max;
    cur++;

    /* Type 1: Main Fairy */
    {
        u8 *fairy = (u8 *)fairyIdToPtr(0);
        if (fairy != NULL) {
            Vec3 pos = *(Vec3 *)(fairy + 0x48);
            f32 sx, sy, sz;
            marioGetScreenPos(&pos, &sx, &sy, &sz);
            if (sz > 0.0f && sz < 1.0f) {
                func_80154694(*(s32 *)(fairy + 4), (s32)sx, (s32)sy, &x, &y, &w, &h);
                y = 240 - y;
                x -= 304;
                min.x = (f32)x;
                min.y = (f32)(y - h);
                min.z = sz;
                max.x = (f32)(x + w);
                max.y = (f32)y;
                max.z = sz;
                if (*(u32 *)camGetPtr(11) & 0x10000000U) {
                    min.x *= 1.3333333730697632f;
                    max.x *= 1.3333333730697632f;
                }
                cur->ptr = fairy;
                cur->type = 1;
                cur->min = min;
                cur->max = max;
                cur++;
            }
        }
    }

    /* Type 2: Extra Fairy */
    {
        u8 *fairy = (u8 *)fairyGetExtra();
        if (fairy != NULL) {
            Vec3 pos = *(Vec3 *)(fairy + 0x48);
            f32 sx, sy, sz;
            marioGetScreenPos(&pos, &sx, &sy, &sz);
            if (sz > 0.0f && sz < 1.0f) {
                func_80154694(0xdd, (s32)sx, (s32)sy, &x, &y, &w, &h);
                y = 240 - y;
                x -= 304;
                min.x = (f32)x;
                min.y = (f32)(y - h);
                min.z = sz;
                max.x = (f32)(x + w);
                max.y = (f32)y;
                max.z = sz;
                if (*(u32 *)camGetPtr(11) & 0x10000000U) {
                    min.x *= 1.3333333730697632f;
                    max.x *= 1.3333333730697632f;
                }
                cur->ptr = fairy;
                cur->type = 2;
                cur->min = min;
                cur->max = max;
                cur++;
            }
        }
    }

    /* Type 3: NPCs */
    {
        u8 *npcWork = npcGetWorkPtr();
        u8 *npc = *(u8 **)(npcWork + 8);
        for (i = 0; i < *(s32 *)(npcWork + 4); i++, npc += 0x748) {
            u32 flags = *(u32 *)(npc + 8);
            u8 *doorDesc;
            s32 id;

            if (!(flags & 1U) || (flags & 0x40000000U) || *(f32 *)(npc + 0x2a4) <= -1000.0f) {
                continue;
            }
            doorDesc = (u8 *)evtDoorGetActiveDoorDesc();
            if (doorDesc != NULL) {
                const char **names = *(const char ***)(doorDesc + 0x44);
                s32 found = 0;
                if (names != NULL) {
                    while (*names != NULL) {
                        u8 *other = (u8 *)npcNameToPtr_NoAssert(*names);
                        if (other != NULL && strcmp((const char *)(npc + 0x24), (const char *)(other + 0x24)) == 0) {
                            found = 1;
                        }
                        names++;
                    }
                    if (!found) {
                        continue;
                    }
                }
            } else {
                if (*(u32 *)(npc + 0x46c) & 0x00020000U) {
                    continue;
                }
                if (*(s32 *)(mario + 0x1550) != marioGetPaneForPos((const Vec3 *)(npc + 0x2a0))) {
                    continue;
                }
            }
            if (strcmp((const char *)(gp + 0x44), lbl_8034f6c0 + 0x579) == 0 &&
                strcmp((const char *)(npc + 0x24), lbl_8034f6c0 + 0x580) == 0) {
                continue;
            }
            id = *(s32 *)(npc + 0x4a0);
            if (id != 0xc8 && id != 0xc9 && id != 0xca && id != 0xbc && id != 0xbd && id != 0xbe) {
                if (*(u32 *)(npc + 0x88) & 0x80U) {
                    continue;
                }
            }
            if (id != 0x119 && id != 0x11b && id != 0x11d) {
                u8 *part = *(u8 **)(npc + 0x714);
                s32 skip = 0;
                const s32 *p = (const s32 *)(lbl_8034a150 + 0x5390);
                while (part != NULL) {
                    if ((*(u32 *)(part + 0x2c) & 0x00100000U) && (*(u32 *)(part + 0x30) & 0x100U)) {
                        skip = 1;
                    }
                    part = *(u8 **)(part + 0x390);
                }
                for (j = 0; j < 12; j++, p += 7) {
                    if (id == p[0]) {
                        skip = 1;
                        break;
                    } else if (id == p[1]) {
                        skip = 1;
                        break;
                    } else if (id == p[2]) {
                        skip = 1;
                        break;
                    } else if (id == p[3]) {
                        skip = 1;
                        break;
                    } else if (id == p[4]) {
                        skip = 1;
                        break;
                    } else if (id == p[5]) {
                        skip = 1;
                        break;
                    } else if (id == p[6]) {
                        skip = 1;
                        break;
                    }
                }
                if (skip) {
                    continue;
                }
            }
            func_801c4afc(npc, &min, &max);
            getScreenPoint(&min, &min);
            getScreenPoint(&max, &max);
            if (min.z > 0.0f && min.z < 1.0f && max.z > 0.0f && max.z < 1.0f) {
                search_sort_bbox(&min, &max);
                cur->ptr = npc;
                cur->type = 3;
                cur->min = min;
                cur->max = max;
                cur++;
            }
        }
    }

    /* Type 4: MOBJs */
    {
        u8 *mobj = func_8002d890();
        for (i = 0; i < func_8002d89c(); i++, mobj += 0x2a8) {
            u32 flags = *(u32 *)mobj;
            u8 *animBase;
            f32 mT[3][4];
            f32 mS[3][4];
            f32 mR[3][4];

            if (!(flags & 1U) || (*(u32 *)(mobj + 4) & 0x800U) || (flags & 0x4000U)) {
                continue;
            }
            if ((*(u16 *)(mapGetWork() + 4) & 2U) && !(animPoseGetFlagF0(*(s32 *)(mobj + 0x48)) & 0x20000000U)) {
                continue;
            }
            if ((*(u16 *)(mapGetWork() + 4) & 4U) && !(animPoseGetFlagF0(*(s32 *)(mobj + 0x48)) & 0x40000000U)) {
                continue;
            }
            if (strcmp(mobjGetModelName(mobj), lbl_8034f6c0 + 0x570) == 0) {
                continue;
            }
            if (strcmp((const char *)(gp + 0x44), lbl_8034f6c0 + 0x585) == 0) {
                if (strcmp((const char *)(mobj + 8), lbl_8034f6c0 + 0x58c) == 0 ||
                    strcmp((const char *)(mobj + 8), lbl_8034f6c0 + 0x591) == 0 ||
                    strcmp((const char *)(mobj + 8), lbl_8034f6c0 + 0x596) == 0) {
                    if (evtGetValue(NULL, GSW0_VAL) < 0x10) {
                        continue;
                    }
                }
            }
            if (!camCheck3d(5)) {
                if (!(*(u32 *)(mobj + 4) & 0x2000U)) {
                    if (*(s32 *)(mario + 0x1550) != marioGetPaneForPos((const Vec3 *)(mobj + 0x18))) {
                        continue;
                    }
                }
                if ((*(u32 *)mobj & 0x8000U) && !(*(u16 *)(mobj + 0x25a) & 0x1000U)) {
                    continue;
                }
            }
            animBase = animPoseGetAnimBaseDataPtr(*(s32 *)(mobj + 0x48));
            PSMTXTrans(mT, *(f32 *)(mobj + 0x18), *(f32 *)(mobj + 0x1c), *(f32 *)(mobj + 0x20));
            PSMTXScale(mS, 10.0f * *(f32 *)(mobj + 0x24), 10.0f * *(f32 *)(mobj + 0x28), 10.0f * *(f32 *)(mobj + 0x2c));
            PSMTXRotRad(mR, 'y', 0.01745329238474369f * *(f32 *)(mobj + 0x34));
            PSMTXConcat(mT, mR, mT);
            PSMTXConcat(mT, mS, mT);
            PSMTXMultVec(mT, (const Vec3 *)(animBase + 0xd0), &min);
            PSMTXMultVec(mT, (const Vec3 *)(animBase + 0xdc), &max);
            getScreenPoint(&min, &min);
            getScreenPoint(&max, &max);
            if (min.z > 0.0f && min.z < 1.0f && max.z > 0.0f && max.z < 1.0f) {
                search_sort_bbox(&min, &max);
                cur->ptr = mobj;
                cur->type = 4;
                cur->min = min;
                cur->max = max;
                cur++;
            }
            if (strcmp(mobjGetModelName(mobj), lbl_8034f6c0 + 0x3a2) == 0) {
                u8 *work = *(u8 **)(mobj + 0x230);
                u8 *node = work + 0xc;
                for (j = 1; j < *(s32 *)(work + 0xc); j++, node += 0xc) {
                    f32 px = *(f32 *)(node + 0x50);
                    f32 py = *(f32 *)(node + 0x54);
                    f32 pz = *(f32 *)(node + 0x58);
                    min.x = px - 10.0f;
                    min.y = py - 10.0f;
                    min.z = pz - 10.0f;
                    max.x = px + 10.0f;
                    max.y = py + 10.0f;
                    max.z = pz + 10.0f;
                    getScreenPoint(&min, &min);
                    getScreenPoint(&max, &max);
                    if (min.z > 0.0f && min.z < 1.0f && max.z > 0.0f && max.z < 1.0f) {
                        search_sort_bbox(&min, &max);
                        cur->ptr = mobj;
                        cur->type = 4;
                        cur->min = min;
                        cur->max = max;
                        cur++;
                    }
                }
            }
        }
    }

    /* Type 5: Items */
    {
        u8 *itemWork = itemGetWork();
        u8 *item = *(u8 **)(itemWork + 4);
        for (i = 0; i < *(s32 *)itemWork; i++, item += 0x88) {
            u32 flags = *(u32 *)item;
            Vec3 pos;
            Vec3 bmin, bmax;
            f32 mR[3][4];
            if (!(flags & 1U) || (flags & 0x04000000U)) {
                continue;
            }
            if ((*(u16 *)(mapGetWork() + 4) & 6U) && !(*(u32 *)(*(u8 **)(item + 0x24)) & 0x40U)) {
                continue;
            }
            pos = *(Vec3 *)(item + 0x14);
            bmin = *(const Vec3 *)(lbl_8034a150 + 0x54e0);
            bmax = *(const Vec3 *)(lbl_8034a150 + 0x54ec);
            min = bmin;
            max = bmax;
            PSVECScale(&min, &min, *(f32 *)(item + 0x20));
            PSVECScale(&max, &max, *(f32 *)(item + 0x20));
            PSMTXRotRad(mR, 'z', 0.01745329238474369f * func_8007d868(item));
            PSMTXMultVec(mR, &min, &min);
            PSMTXMultVec(mR, &max, &max);
            PSVECAdd(&min, &pos, &min);
            PSVECAdd(&max, &pos, &max);
            getScreenPoint(&min, &min);
            getScreenPoint(&max, &max);
            if (min.z > 0.0f && min.z < 1.0f && max.z > 0.0f && max.z < 1.0f) {
                search_sort_bbox(&min, &max);
                cur->ptr = item;
                cur->type = 5;
                cur->min = min;
                cur->max = max;
                cur++;
            }
        }
    }

    /* Type 6: Doors */
    {
        u8 *door = evt_door_get_map_door_descs();
        s32 doorNum = evt_door_get_map_door_desc_num();
        const char *mapName = (const char *)(gp + 0x44);
        if (strcmp(mapName, lbl_8034f6c0 + 0x59b) != 0 &&
            strcmp(mapName, lbl_8034f6c0 + 0x5a2) != 0) {
            for (i = 0; i < doorNum; i++, door += 0x20) {
                u8 *mapObj = (u8 *)mapGetMapObj(*(const char **)(door + 4));
                u32 f4 = *(u32 *)(mapObj + 4);
                u32 df = *(u32 *)door;
                u8 *hit;
                if ((f4 & 0x00200000U) || (*(u32 *)mapObj & 0x401U) || (f4 & 0x4000U)) {
                    continue;
                }
                if ((df & 2U) || (df & 0x00100000U)) {
                    continue;
                }
                if (evtDoorCheckMapDoorDescInUnkMask(*(const char **)(door + 4))) {
                    continue;
                }
                if ((df & 8U) && marioCheck3d() != 1) {
                    continue;
                }
                hit = hitNameToPtr(*(const char **)(door + 0xc));
                if (hit != NULL) {
                    Vec3 nrm, pos;
                    f32 dCam;
                    hitObjGetNormal(**(void ***)(hit + 8), &nrm);
                    hitObjGetPos(**(void ***)(hit + 8), (f32 *)&pos);
                    dCam = PSVECDotProduct(&nrm, (const Vec3 *)(camGetPtr(5) + 0x15c));
                    if (PSVECDotProduct(&nrm, &pos) > dCam) {
                        continue;
                    }
                }
                for (j = 0; j < 2; j++) {
                    const char *name = *(const char **)(door + 4 + j * 4);
                    if (name != NULL && mapGetMapObj(name) != NULL) {
                        func_80090270(name, &min, &max);
                        getScreenPoint(&min, &min);
                        getScreenPoint(&max, &max);
                        if (min.z > 0.0f && min.z < 1.0f && max.z > 0.0f && max.z < 1.0f) {
                            search_sort_bbox(&min, &max);
                            cur->ptr = door;
                            cur->type = 6;
                            cur->min = min;
                            cur->max = max;
                            cur++;
                        }
                    }
                }
            }
        }
    }

    /* Type 7: SubEntries */
    {
        SearchSubEntry *se = lbl_805ae1c0->subEntries;
        for (i = 0; i < lbl_805ae1c0->subEntryCount; i++, se++) {
            u16 *info = se->unk_1c;
            void (*cb)(void *, Vec3 *, Vec3 *);
            u8 *mapObj;
            if (info == NULL) {
                continue;
            }
            if ((*info & 0x10U) && evtDoorGetActiveDoorDesc() == NULL) {
                continue;
            }
            if ((*info & 0x20U) && evtDoorGetActiveDoorDesc() != NULL) {
                continue;
            }
            cb = *(void (**)(void *, Vec3 *, Vec3 *))((u8 *)info + 0x14);
            if (cb != NULL) {
                cb(info, &min, &max);
                cur->ptr = se;
                cur->type = 7;
                cur->min = min;
                cur->max = max;
                cur++;
                continue;
            }
            mapObj = (u8 *)mapGetMapObj(*(const char **)((u8 *)info + 4));
            if (mapObj == NULL || (*(u32 *)(mapObj + 4) & 0x4000U)) {
                continue;
            }
            for (j = 0; j < 2; j++) {
                const char *name = *(const char **)((u8 *)se->unk_1c + 8 + j * 4);
                u8 *hit;
                if (name == NULL) {
                    continue;
                }
                hit = hitNameToPtr(name);
                if (hit == NULL) {
                    continue;
                }
                if (*(u32 *)(hit + 4) & 0x40000000U) {
                    if (marioCheck3d() != 0) {
                        continue;
                    }
                } else if (*(u32 *)(hit + 4) & 0x20000000U) {
                    if (marioCheck3d() != 1) {
                        continue;
                    }
                }
                func_80070790(name, &min, &max);
                getScreenPoint(&min, &min);
                getScreenPoint(&max, &max);
                if (min.z > 0.0f && min.z < 1.0f && max.z > 0.0f && max.z < 1.0f) {
                    search_sort_bbox(&min, &max);
                    cur->ptr = se;
                    cur->type = 7;
                    cur->min = min;
                    cur->max = max;
                    cur++;
                }
            }
        }
    }

    /* Type 8: MapTable entries */
    {
        for (i = 0; i < 0x17a; i++) {
            const SearchMapEntryFull *e = &mapTbl[i];
            s32 ok = 0;
            if (strcmp(e->mapName, (const char *)(gp + 0x44)) != 0) {
                continue;
            }
            if (e->cond != NULL && e->cond() == 0) {
                continue;
            }
            switch (e->type) {
                case 0: {
                    u8 *mapObj = (u8 *)mapGetMapObj(e->objName);
                    if (mapObj != NULL && !(*(u32 *)(mapObj + 4) & 0x4000U)) {
                        func_80090270(e->objName, &min, &max);
                        ok = 1;
                        if ((*(u16 *)(mapGetWork() + 4) & 2U) && !(*(u32 *)mapObj & 0x20000000U)) {
                            ok = 0;
                        }
                        if ((*(u16 *)(mapGetWork() + 4) & 4U) && !(*(u32 *)mapObj & 0x40000000U)) {
                            ok = 0;
                        }
                    }
                    break;
                }
                case 1:
                case 2:
                    for (j = 1; j < 3; j++) {
                        const char *hitName = e->hitNames[j - 1];
                        u8 *hit = hitNameToPtr(hitName);
                        if (hit == NULL) {
                            continue;
                        }
                        if (*(u32 *)(hit + 4) & 0x40000000U) {
                            if (marioCheck3d() != 0) {
                                continue;
                            }
                        } else if (*(u32 *)(hit + 4) & 0x20000000U) {
                            if (marioCheck3d() != 1) {
                                continue;
                            }
                        }
                        func_80070790(hitName, &min, &max);
                        ok = 1;
                        if (e->objName != NULL) {
                            u8 *mapObj = (u8 *)mapGetMapObj(e->objName);
                            if (mapObj != NULL) {
                                if ((*(u32 *)mapObj & 0x401U) || (*(u32 *)(mapObj + 4) & 0x4000U)) {
                                    ok = 0;
                                }
                                if ((*(u16 *)(mapGetWork() + 4) & 2U) && !(*(u32 *)mapObj & 0x20000000U)) {
                                    ok = 0;
                                }
                                if ((*(u16 *)(mapGetWork() + 4) & 4U) && !(*(u32 *)mapObj & 0x40000000U)) {
                                    ok = 0;
                                }
                            }
                        }
                    }
                    break;
                case 3: {
                    u8 *item = (u8 *)itemNameToPtr(e->objName);
                    if (item != NULL) {
                        Vec3 pos = *(Vec3 *)(item + 0x14);
                        Vec3 bmin = *(const Vec3 *)(lbl_8034a150 + 0x54f8);
                        Vec3 bmax = *(const Vec3 *)(lbl_8034a150 + 0x5504);
                        f32 mR[3][4];
                        min = bmin;
                        max = bmax;
                        PSVECScale(&min, &min, *(f32 *)(item + 0x20));
                        PSVECScale(&max, &max, *(f32 *)(item + 0x20));
                        PSMTXRotRad(mR, 'z', 0.01745329238474369f * func_8007d868(item));
                        PSMTXMultVec(mR, &min, &min);
                        PSMTXMultVec(mR, &max, &max);
                        PSVECAdd(&min, &pos, &min);
                        PSVECAdd(&max, &pos, &max);
                        ok = 1;
                    }
                    break;
                }
                case 4: {
                    u8 *npc = (u8 *)npcNameToPtr_NoAssert(e->objName);
                    if (npc != NULL && !(*(u32 *)(npc + 8) & 0x40000000U)) {
                        func_801c4afc(npc, &min, &max);
                        ok = 1;
                    }
                    break;
                }
                case 5: {
                    u8 *mobj = (u8 *)mobjNameToPtrNoAssert(e->objName);
                    if (mobj != NULL) {
                        u8 *animBase = animPoseGetAnimBaseDataPtr(*(s32 *)(mobj + 0x48));
                        f32 mT[3][4];
                        f32 mS[3][4];
                        f32 mR[3][4];
                        PSMTXTrans(mT, *(f32 *)(mobj + 0x18), *(f32 *)(mobj + 0x1c), *(f32 *)(mobj + 0x20));
                        PSMTXScale(mS, 10.0f * *(f32 *)(mobj + 0x24), 10.0f * *(f32 *)(mobj + 0x28), 10.0f * *(f32 *)(mobj + 0x2c));
                        PSMTXRotRad(mR, 'y', 0.01745329238474369f * *(f32 *)(mobj + 0x34));
                        PSMTXConcat(mT, mR, mT);
                        PSMTXConcat(mT, mS, mT);
                        PSMTXMultVec(mT, (const Vec3 *)(animBase + 0xd0), &min);
                        PSMTXMultVec(mT, (const Vec3 *)(animBase + 0xdc), &max);
                        ok = 1;
                    }
                    break;
                }
                case 6: {
                    u8 *icon = (u8 *)iconNameToPtr(e->objName);
                    if (icon != NULL) {
                        Vec3 pos = *(Vec3 *)(icon + 4);
                        Vec3 bmin = *(const Vec3 *)(lbl_8034a150 + 0x5510);
                        Vec3 bmax = *(const Vec3 *)(lbl_8034a150 + 0x551c);
                        min = bmin;
                        max = bmax;
                        PSVECAdd(&min, &pos, &min);
                        PSVECAdd(&max, &pos, &max);
                        ok = 1;
                    }
                    break;
                }
            }
            if (!ok) {
                continue;
            }
            getScreenPoint(&min, &min);
            getScreenPoint(&max, &max);
            if (strcmp(e->msgName, lbl_8034f6c0 + 0x5a9) == 0) {
                if (min.z > 1.0f) {
                    Vec3 m1 = *(const Vec3 *)(lbl_8034a150 + 0x5528);
                    min = m1;
                    max.z = min.z;
                }
            } else if (strcmp(e->msgName, lbl_8034f6c0 + 0x5c0) == 0) {
                if (min.z > 1.0f) {
                    Vec3 m2 = *(const Vec3 *)(lbl_8034a150 + 0x5534);
                    min = m2;
                    max.z = min.z;
                }
            }
            if (min.z > 0.0f && min.z < 1.0f && max.z > 0.0f && max.z < 1.0f) {
                search_sort_bbox(&min, &max);
                cur->ptr = (void *)e;
                cur->type = 8;
                cur->min = min;
                cur->max = max;
                cur++;
            }
        }
    }

    /* Type 9: func_8015ea1c */
    {
        u8 *p = func_8015ea1c();
        if (p != NULL) {
            Vec3 pos = *(Vec3 *)(p + 0x14);
            f32 halfW = *(f32 *)(p + 0x70) * 0.5f;
            f32 ht = *(f32 *)(p + 0x74);
            min.x = -halfW;
            min.y = 0.0f;
            min.z = -halfW;
            max.x = halfW;
            max.y = ht;
            max.z = halfW;
            PSVECAdd(&min, &pos, &min);
            PSVECAdd(&max, &pos, &max);
            getScreenPoint(&min, &min);
            getScreenPoint(&max, &max);
            if (min.z > 0.0f && min.z < 1.0f && max.z > 0.0f && max.z < 1.0f) {
                search_sort_bbox(&min, &max);
                cur->ptr = p;
                cur->type = 9;
                cur->min = min;
                cur->max = max;
                cur++;
            }
        }
    }

    /* Type 10: func_80130e80 */
    {
        u8 *p = (u8 *)func_80130e80(0);
        if (p != NULL) {
            Vec3 pos = *(Vec3 *)(p + 0x34);
            f32 halfW = *(f32 *)(p + 0x20) * 0.5f;
            f32 ht = *(f32 *)(p + 0x24);
            min.x = -halfW;
            min.y = 0.0f;
            min.z = -halfW;
            max.x = halfW;
            max.y = ht;
            max.z = halfW;
            PSVECAdd(&min, &pos, &min);
            PSVECAdd(&max, &pos, &max);
            getScreenPoint(&min, &min);
            getScreenPoint(&max, &max);
            if (min.z > 0.0f && min.z < 1.0f && max.z > 0.0f && max.z < 1.0f) {
                search_sort_bbox(&min, &max);
                cur->ptr = p;
                cur->type = 10;
                cur->min = min;
                cur->max = max;
                cur++;
            }
        }
    }

    /* Type 11: Active door */
    {
        u8 *door = (u8 *)evtDoorGetActiveDoorDesc();
        if (door != NULL && *(const char **)(door + 0xc) != NULL) {
            func_80090270(*(const char **)(door + 0xc), &min, &max);
            getScreenPoint(&min, &min);
            getScreenPoint(&max, &max);
            if (min.z > 0.0f && min.z < 1.0f && max.z > 0.0f && max.z < 1.0f) {
                search_sort_bbox(&min, &max);
                cur->ptr = door;
                cur->type = 11;
                cur->min = min;
                cur->max = max;
                cur++;
            }
        }
    }

    /* Type 12: spm_dimension */
    {
        void *arr[0x200];
        s32 count = 0x200;
        func_80061e18(lbl_8034f6c0 + 0xbf, arr, &count);
        for (i = 0; i < count; i++) {
            u8 *sub = *(u8 **)((u8 *)arr[i] + 0xc);
            Vec3 pos;
            pos.x = *(f32 *)(sub + 8);
            pos.y = *(f32 *)(sub + 0xc);
            pos.z = *(f32 *)(sub + 0x10);
            min.x = -12.5f;
            min.y = -30.0f;
            min.z = -12.5f;
            max.x = 12.5f;
            max.y = 30.0f;
            max.z = 12.5f;
            PSVECAdd(&min, &pos, &min);
            PSVECAdd(&max, &pos, &max);
            getScreenPoint(&min, &min);
            getScreenPoint(&max, &max);
            if (min.z > 0.0f && min.z < 1.0f && max.z > 0.0f && max.z < 1.0f) {
                search_sort_bbox(&min, &max);
                cur->ptr = arr[i];
                cur->type = 12;
                cur->min = min;
                cur->max = max;
                cur++;
            }
        }
    }

    /* Sort by mid-Z */
    n = cur - list;
    qqsort(list, n, sizeof(SearchPickEntry), func_80247364);

    /* Priority reorder for MapTable entries */
    {
        SearchPickEntry *pi = list;
        for (i = 0; i < n - 1; i++, pi++) {
            SearchPickEntry *pj = pi + 1;
            for (j = i + 1; j < n; j++, pj++) {
                s32 doSwap = 0;
                if (pj->type == 8) {
                    const SearchMapEntryFull *e = (const SearchMapEntryFull *)pj->ptr;
                    switch (e->type) {
                        case 1:
                        case 2:
                            if (pi->type == 6) {
                                u8 *door = (u8 *)pi->ptr;
                                s32 k;
                                for (k = 0; k < 2; k++) {
                                    const char *hn = e->hitNames[k];
                                    if (hn == NULL) {
                                        continue;
                                    }
                                    if (*(const char **)(door + 0xc) != NULL) {
                                        if (strcmp(*(const char **)(door + 0xc), hn) == 0) {
                                            doSwap = 1;
                                        }
                                    } else if (*(const char **)(door + 0x10) != NULL) {
                                        if (strcmp(*(const char **)(door + 0x10), hn) == 0) {
                                            doSwap = 1;
                                        }
                                    }
                                }
                            }
                            break;
                        case 3:
                            if (pi->type == 8 || pi->type == 5) {
                                doSwap = 1;
                            }
                            break;
                        case 4:
                            if (pi->type == 3 && pi->ptr == npcNameToPtr_NoAssert(e->objName)) {
                                doSwap = 1;
                            }
                            break;
                        case 5:
                            if (pi->type == 4 && pi->ptr == mobjNameToPtrNoAssert(e->objName)) {
                                doSwap = 1;
                            }
                            break;
                    }
                }
                if (doSwap) {
                    SearchPickEntry tmp = *pi;
                    *pi = *pj;
                    *pj = tmp;
                }
            }
        }
    }

    /* Pick containing bbox */
    {
        u8 *sw = (u8 *)lbl_805ae1c0;
        SearchPickEntry *p = list;
        for (i = 0; i < n; i++, p++) {
            f32 cx = *(f32 *)(sw + 0x494);
            f32 cy;
            if (cx < p->min.x || cx > p->max.x) {
                continue;
            }
            cy = *(f32 *)(sw + 0x498);
            if (cy < p->min.y || cy > p->max.y) {
                continue;
            }
            lbl_805ae1c0->unk_440 = (s32)p->ptr;
            lbl_805ae1c0->unk_444 = p->type;
            *(Vec3 *)((u8 *)lbl_805ae1c0 + 0x448) = p->min;
            *(Vec3 *)((u8 *)lbl_805ae1c0 + 0x454) = p->max;
            break;
        }
    }

    /* Fallback: nearest bbox center */
    if (lbl_805ae1c0->unk_440 == 0) {
        f32 bestDist = 100000.0f;
        SearchPickEntry *p = list;
        for (i = 0; i < n; i++, p++) {
            f32 mx = (p->min.x + p->max.x) * 0.5f;
            f32 my = (p->min.y + p->max.y) * 0.5f;
            f32 d = distABf(*(f32 *)((u8 *)lbl_805ae1c0 + 0x494), *(f32 *)((u8 *)lbl_805ae1c0 + 0x498), mx, my);
            if (bestDist > d) {
                bestDist = d;
                lbl_805ae1c0->unk_440 = (s32)p->ptr;
                lbl_805ae1c0->unk_444 = p->type;
                *(Vec3 *)((u8 *)lbl_805ae1c0 + 0x448) = p->min;
                *(Vec3 *)((u8 *)lbl_805ae1c0 + 0x454) = p->max;
            }
        }
    }

    __memFree(1, list);

    if (prevPtr != (void *)lbl_805ae1c0->unk_440 || prevType != lbl_805ae1c0->unk_444) {
        func_80247028(prevType, (u8 *)prevPtr);
        func_80246cb8(lbl_805ae1c0->unk_444, (u8 *)lbl_805ae1c0->unk_440);
    }
}

#ifdef __cplusplus
}
#endif
