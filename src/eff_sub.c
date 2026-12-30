#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

extern u8 *lbl_805ae7e4;
extern u16 lbl_805ae7e0;
extern void PSMTXScale(void *m, f32 sx, f32 sy, f32 sz);
extern void PSMTXConcat(void *a, void *b, void *ab);
extern void func_8005f1a8(u8 *a, s16 b, s16 c, void *mtx, s32 d, s32 e, f32 f);

extern void func_8004caec(void *a, u32 b, u32 c, s32 d);

void func_8005f9dc(s32 val);
void func_8005fb5c(s32 val);
void func_8005fb68(s32 val);
void func_8005fb74(s32 val);
void func_8005fc3c(s32 val);
u8 func_800611cc(void);
void func_800611d8(u8 val);
void func_8005fa9c(s32 a, s32 b);
void func_8005fc48(u8 a, f32 f1, f32 f2);
void func_8005fa44(s32 a, f32 f1, f32 f2, f32 f3);
void func_8005fab0(const u8 *col);
void func_8005fad8(const u8 *col);
void func_8005fa68(s32 enable, f32 f1, f32 f2, f32 f3, f32 f4);
u8 *func_80060bc8(void);
void func_8005fbe4(s32 enable);
void func_8005f9e8(s32 a, const u8 *c1, const u8 *c2, f32 f1);
void func_8005fb00(s32 enable, const u8 *c1, const u8 *c2);
void func_8005fb80(u32 id, s32 val);
s32 func_80060c58(u32 val);
u32 func_8005ff78(u8 *a, s32 b, s32 c);
u32 func_8005fe84(u32 id);
void func_8005f82c(u32 id, void *mtx, f32 f1);

void func_8005f9dc(s32 val) {
    *(s32 *)(lbl_805ae7e4 + 0x2c) = val;
}

void func_8005fb5c(s32 val) {
    *(s32 *)(lbl_805ae7e4 + 0x90) = val;
}

void func_8005fb68(s32 val) {
    *(s32 *)(lbl_805ae7e4 + 0x3c) = val;
}

void func_8005fb74(s32 val) {
    *(s32 *)(lbl_805ae7e4 + 0x40) = val;
}

void func_8005fc3c(s32 val) {
    *(s32 *)(lbl_805ae7e4 + 0x9c) = val;
}

u8 func_800611cc(void) {
    return lbl_805ae7e4[0xe9];
}

void func_800611d8(u8 val) {
    lbl_805ae7e4[0xe9] = val;
}

void func_8005fa9c(s32 a, s32 b) {
    *(s32 *)(lbl_805ae7e4 + 0x30) = a;
    *(s32 *)(lbl_805ae7e4 + 0x34) = b;
}

void func_8005fc48(u8 a, f32 f1, f32 f2) {
    lbl_805ae7e4[0x4c] = a;
    *(f32 *)(lbl_805ae7e4 + 0x44) = f1;
    *(f32 *)(lbl_805ae7e4 + 0x48) = f2;
}

void func_8005fa44(s32 a, f32 f1, f32 f2, f32 f3) {
    *(s32 *)(lbl_805ae7e4 + 0x64) = a;
    *(f32 *)(lbl_805ae7e4 + 0x68) = f1;
    *(f32 *)(lbl_805ae7e4 + 0x6c) = f2;
    *(f32 *)(lbl_805ae7e4 + 0x70) = f3;
}

void func_8005fab0(const u8 *col) {
    u8 *wp = lbl_805ae7e4;
    wp[0x88] = col[0];
    wp[0x89] = col[1];
    wp[0x8a] = col[2];
    wp[0x8b] = col[3];
}

void func_8005fad8(const u8 *col) {
    u8 *wp = lbl_805ae7e4;
    wp[0x8c] = col[0];
    wp[0x8d] = col[1];
    wp[0x8e] = col[2];
    wp[0x8f] = col[3];
}

void func_8005fa68(s32 enable, f32 f1, f32 f2, f32 f3, f32 f4) {
    lbl_805ae7e4[0x74] = (u8)enable;
    if (enable != 0) {
        *(f32 *)(lbl_805ae7e4 + 0x78) = f1;
        *(f32 *)(lbl_805ae7e4 + 0x7c) = f2;
        *(f32 *)(lbl_805ae7e4 + 0x80) = f3;
        *(f32 *)(lbl_805ae7e4 + 0x84) = f4;
    }
}

#pragma dont_inline on
u8 *func_80060bc8(void) {
    s32 i;
    for (i = 0; i < 1; i++) {
        if (*(u32 *)(lbl_805ae7e4 + i * 0x2c + 0xa8) != 0 &&
            *(u32 *)(lbl_805ae7e4 + 0xa4) == *(u32 *)(lbl_805ae7e4 + i * 0x2c + 0xd0)) {
            return lbl_805ae7e4 + i * 0x2c + 0xa8;
        }
    }
    for (i = 0; i < 1; i++) {
        if (*(u32 *)(lbl_805ae7e4 + i * 0x2c + 0xa8) == 0) {
            *(u32 *)(lbl_805ae7e4 + i * 0x2c + 0xa8) = *(u32 *)(lbl_805ae7e4 + 0xd4);
            lbl_805ae7e4[i * 0x2c + 0xcc] = 0;
            *(u32 *)(lbl_805ae7e4 + i * 0x2c + 0xd0) = *(u32 *)(lbl_805ae7e4 + 0xa4);
            return lbl_805ae7e4 + i * 0x2c + 0xa8;
        }
    }
    return lbl_805ae7e4 + 0xa8;
}
#pragma dont_inline reset

void func_8005fbe4(s32 enable) {
    if (enable != 0) {
        *(u8 **)(lbl_805ae7e4 + 0x98) = func_80060bc8();
    } else {
        *(u8 **)(lbl_805ae7e4 + 0x98) = NULL;
    }
    *(s32 *)(lbl_805ae7e4 + 0x9c) = 1;
    *(s32 *)(lbl_805ae7e4 + 0xa0) = 0;
}

void func_8005f9e8(s32 a, const u8 *c1, const u8 *c2, f32 f1) {
    *(s32 *)(lbl_805ae7e4 + 0x50) = a;
    {
        u8 *wp = lbl_805ae7e4;
        wp[0x58] = c1[0];
        wp[0x59] = c1[1];
        wp[0x5a] = c1[2];
        wp[0x5b] = c1[3];
    }
    {
        u8 *wp = lbl_805ae7e4;
        wp[0x5c] = c2[0];
        wp[0x5d] = c2[1];
        wp[0x5e] = c2[2];
        wp[0x5f] = c2[3];
    }
    *(f32 *)(lbl_805ae7e4 + 0x54) = f1;
}

void func_8005fb00(s32 enable, const u8 *c1, const u8 *c2) {
    lbl_805ae7e4[0xe0] = (u8)enable;
    if (enable != 0) {
        u8 *wp = lbl_805ae7e4;
        wp[0xe1] = c1[0];
        wp[0xe2] = c1[1];
        wp[0xe3] = c1[2];
        wp[0xe4] = c1[3];
        wp = lbl_805ae7e4;
        wp[0xe5] = c2[0];
        wp[0xe6] = c2[1];
        wp[0xe7] = c2[2];
        wp[0xe8] = c2[3];
    }
}

void func_8005fb80(u32 id, s32 val) {
    u32 high = (id >> 31) & 1U;
    u32 idx = (id >> 16) & 0x7fffU;
    u32 sub = (id >> 8) & 0xffU;
    u8 *p = high != 0 ? *(u8 **)(lbl_805ae7e4 + 0x20) : *(u8 **)(lbl_805ae7e4 + 0xc);
    if ((id & 1U) && p != NULL) {
        u32 limit = high != 0 ? *(u32 *)(lbl_805ae7e4 + 0x28) : *(u32 *)(lbl_805ae7e4 + 0x14);
        if (idx < limit) {
            func_8004caec(**(void ***)(p + 0xa4), sub, idx, val);
        }
    }
}

s32 func_80060c58(u32 val) {
    if (val != 0) {
        u8 *wp = lbl_805ae7e4;
        u32 cur = *(u32 *)(wp + 0x1c);
        if (cur == 0) {
            if (*(u32 *)(wp + 0x20) != 0 || *(u32 *)(wp + 0x24) != 0) {
                return 0;
            }
        } else if (cur != val) {
            return 0;
        }
    }
    *(u32 *)(lbl_805ae7e4 + 0x1c) = val;
    if (val == 0) {
        return 1;
    }
    if (*(u32 *)(lbl_805ae7e4 + 0x18) == val) {
        return *(u32 *)(lbl_805ae7e4 + 0x20) != 0 && *(u32 *)(lbl_805ae7e4 + 0x24) != 0;
    }
    return 0;
}

u32 func_8005ff78(u8 *a, s32 b, s32 c) {
    u8 *slot = *(u8 **)(a + 0x1c) + b * 6;
    u16 i;
    u16 count;
    u8 *p;
    u16 start = *(u16 *)(slot + 0);
    count = *(u16 *)(slot + 2);
    p = *(u8 **)(a + 0x20) + ((u32)start << 3);
    for (i = 0; i < count; i++, p += 8) {
        u8 *entry = *(u8 **)(a + 0x14) + ((u32)*(u16 *)p << 4);
        if (entry[0xa] != 0) {
            s16 idx = *(s16 *)(entry + 0xc);
            if (idx >= 0) {
                u8 *wp = lbl_805ae7e4;
                u8 *item = *(u8 **)(a + 0x10) + idx * 0x1c;
                s16 id = *(s16 *)item;
                if (*(s32 *)wp == 0) {
                    return 0;
                }
                if (c == *(s32 *)(wp + 0x94)) {
                    return ((u32)(s32)id << 16) | ((u32)item[2] << 8) | 1U;
                }
                *(s32 *)(wp + 0x94) += 1;
            }
        }
    }
    return 0;
}

u32 func_8005fe84(u32 id) {
    u32 high = id >> 31;
    u32 low = id & 0xffffU;
    u32 idx = (id >> 16) & 0x7fffU;
    u8 *base;
    u8 *hdr;
    u8 *entry;
    if (id == 0xffffffffU) {
        return 0;
    }
    if (high != 0) {
        base = *(u8 **)(lbl_805ae7e4 + 0x24);
    } else {
        base = *(u8 **)(lbl_805ae7e4 + 0x10);
    }
    hdr = **(u8 ***)(base + 0xa4);
    entry = *(u8 **)hdr + idx * 0x2c;
    if (*(u32 *)(entry + 0x28) == 0xffffffffU) {
        return 0;
    }
    if (low == 0xffffU) {
        u32 n = *(u32 *)(entry + 0x24);
        u32 maxVal = 0;
        u32 i;
        for (i = 0; i < n; i++) {
            u8 *sub = *(u8 **)(hdr + 4) + (*(u32 *)(entry + 0x20) + i) * 0x14;
            if (*(u16 *)(sub + 0x10) != 0xffffU) {
                u32 v = *(u16 *)(sub + 0x12);
                if (v > maxVal) {
                    maxVal = v;
                }
            }
        }
        return maxVal;
    } else {
        u8 *sub = *(u8 **)(hdr + 4) + (*(u32 *)(entry + 0x20) + low) * 0x14;
        if (*(u16 *)(sub + 0x10) == 0xffffU) {
            return 0;
        }
        return *(u16 *)(sub + 0x12);
    }
}


void func_8005f82c(u32 id, void *mtx, f32 f1) {
    f32 scaleMtx[3][4];
    u32 subIdx = id & 0xffffU;
    u32 isAlt = id >> 31;
    u32 entryIdx = (id >> 16) & 0x7fffU;
    u8 *entry;
    u8 *dat;
    u32 type;
    if (id == 0xffffffffU) {
        return;
    }
    *(s32 *)(lbl_805ae7e4 + 0x38) = 0;
    lbl_805ae7e0 = 0;
    PSMTXScale(scaleMtx, 2.0f, 2.0f, 2.0f);
    PSMTXConcat(mtx, scaleMtx, scaleMtx);
    if (isAlt != 0) {
        *(u32 *)(lbl_805ae7e4 + 0) = *(u32 *)(lbl_805ae7e4 + 0x20);
        *(u32 *)(lbl_805ae7e4 + 4) = *(u32 *)(lbl_805ae7e4 + 0x24);
    } else {
        *(u32 *)(lbl_805ae7e4 + 0) = *(u32 *)(lbl_805ae7e4 + 0xc);
        *(u32 *)(lbl_805ae7e4 + 4) = *(u32 *)(lbl_805ae7e4 + 0x10);
    }
    dat = *(u8 **)(*(u8 **)(*(u8 **)(lbl_805ae7e4 + 4) + 0xa4) + 0);
    entry = *(u8 **)dat + entryIdx * 0x2c;
    type = *(u32 *)(entry + 0x28);
    if (type == 0xffffffffU) {
        return;
    }
    if (subIdx == 0xffffU) {
        u32 i;
        u32 count = *(u32 *)(entry + 0x24);
        for (i = 0; i < count; i++) {
            u8 *sub = *(u8 **)(dat + 4) + (*(u32 *)(entry + 0x20) + i) * 0x14;
            u16 idx = *(u16 *)(sub + 0x10);
            if (idx != 0xffffU) {
                func_8005f1a8(dat, (s16)*(u32 *)(entry + 0x28), (s16)idx, scaleMtx, 0xff, 0, f1);
            }
        }
    } else {
        u8 *sub = *(u8 **)(dat + 4) + (*(u32 *)(entry + 0x20) + subIdx) * 0x14;
        u16 idx = *(u16 *)(sub + 0x10);
        if (idx != 0xffffU) {
            func_8005f1a8(dat, (s16)type, (s16)idx, scaleMtx, 0xff, 0, f1);
        }
    }
}


extern s32 strcmp(const char *a, const char *b);

s32 func_8005fc64(const char *name1, const char *name2);
#pragma inline_depth(4)
#pragma inline_max_auto_size(500)
#pragma inline_max_total_size(10000)
u32 func_8006002c(u8 *dat, s32 baseIdx, s32 nodeIdx, s32 val);

s32 func_8005fc64(const char *name1, const char *name2) {
    u8 *wp = lbl_805ae7e4;
    u8 *dat = *(u8 **)(*(u8 **)(*(u8 **)(wp + 0x10) + 0xa4) + 0);
    u32 count = (*(u32 *)(dat + 4) - *(u32 *)dat) / 0x2cU;
    u32 i;
    for (i = 0; i < count; i++) {
        u8 *d = *(u8 **)(*(u8 **)(*(u8 **)(wp + 0x10) + 0xa4) + 0);
        u8 *entry = *(u8 **)d + i * 0x2c;
        const char *ename = (i == 0) ? (const char *)(entry + 4) : (const char *)entry;
        if (strcmp(ename, name1) == 0) {
            u32 j;
            u32 subCount = *(u32 *)(entry + 0x24);
            if (name2 == NULL) {
                return (s32)((i << 16) | 0xffffU);
            }
            {
                for (j = 0; j < subCount; j++) {
                    u8 *sub = *(u8 **)(d + 4) + (*(u32 *)(*(u8 **)d + i * 0x2c + 0x20) + j) * 0x14;
                    if (strcmp((const char *)sub, name2) == 0) {
                        return (s32)((i << 16) | j);
                    }
                }
            }
        }
    }
    {
    u32 count;
    if (*(u32 *)(lbl_805ae7e4 + 0x18) == *(u32 *)(lbl_805ae7e4 + 0x1c) && *(void **)(wp + 0x24) != NULL) {
        u8 *d2 = *(u8 **)(*(u8 **)(*(u8 **)(wp + 0x24) + 0xa4) + 0);
        count = (*(u32 *)(d2 + 4) - *(u32 *)d2) / 0x2cU;
    } else {
        count = 0;
    }
    for (i = 0; i < count; i++) {
        u8 *d = *(u8 **)(*(u8 **)(*(u8 **)(wp + 0x24) + 0xa4) + 0);
        u8 *entry = *(u8 **)d + i * 0x2c;
        const char *ename = (i == 0) ? (const char *)(entry + 4) : (const char *)entry;
        if (strcmp(ename, name1) == 0) {
            u32 subCount = *(u32 *)(entry + 0x24);
            if (name2 == NULL) {
                return (s32)((i << 16) | 0x8000ffffU);
            }
            {
                u32 j;
                for (j = 0; j < subCount; j++) {
                    u8 *sub = *(u8 **)(d + 4) + (*(u32 *)(*(u8 **)d + i * 0x2c + 0x20) + j) * 0x14;
                    if (strcmp((const char *)sub, name2) == 0) {
                        return (s32)((i << 16) | (j | 0x80000000U));
                    }
                }
            }
        }
    }
    }
    return -1;
}

static inline u32 func_8006002c_leaf(u8 *dat, s32 baseIdx, s32 nodeIdx, s32 val) {
    u8 *node = *(u8 **)(dat + 0x24) + (baseIdx + nodeIdx) * 0x14;
    u32 res;
    if (*(s16 *)(node + 4) != -1) {
        res = func_8005ff78(dat, *(s16 *)(node + 4), val);
        if (res != 0) return res;
    }
    if (*(s16 *)(node + 2) != -1) {
        res = func_8006002c(dat, baseIdx, *(s16 *)(node + 2), val);
        if (res != 0) return res;
    }
    if (*(s16 *)node != -1) {
        res = func_8006002c(dat, baseIdx, *(s16 *)node, val);
        if (res != 0) return res;
    }
    return 0;
}


u32 func_8006002c(u8 *dat, s32 baseIdx, s32 nodeIdx, s32 val) {
    u8 *node = *(u8 **)(dat + 0x24) + (baseIdx + nodeIdx) * 0x14;
    u32 res;
    if (*(s16 *)(node + 4) != -1) {
        res = func_8005ff78(dat, *(s16 *)(node + 4), val);
        if (res != 0) return res;
    }
    if (*(s16 *)(node + 2) != -1) {
        res = func_8006002c_leaf(dat, baseIdx, *(s16 *)(node + 2), val);
        if (res != 0) return res;
    }
    if (*(s16 *)node != -1) {
        res = func_8006002c_leaf(dat, baseIdx, *(s16 *)node, val);
        if (res != 0) return res;
    }
    return 0;
}


u32 func_800603b0(u32 handle, s32 val);
u32 func_800603b0(u32 handle, s32 val) {
    u32 highBit = handle & 0x80000000U;
    u32 grpIdx = (handle >> 16) & 0x7fffU;
    u32 subIdx = handle & 0xffffU;
    u8 *dat;
    u8 *grp;
    u32 baseIdx;

    *(u32 *)(lbl_805ae7e4 + 0x94) = 0;
    if (handle == 0xffffffffU) {
        return 0;
    }
    if (highBit != 0) {
        *(u32 *)(lbl_805ae7e4 + 0) = *(u32 *)(lbl_805ae7e4 + 0x20);
        *(u32 *)(lbl_805ae7e4 + 4) = *(u32 *)(lbl_805ae7e4 + 0x24);
    } else {
        *(u32 *)(lbl_805ae7e4 + 0) = *(u32 *)(lbl_805ae7e4 + 0xc);
        *(u32 *)(lbl_805ae7e4 + 4) = *(u32 *)(lbl_805ae7e4 + 0x10);
    }
    dat = **(u8 ***)(*(u8 **)(lbl_805ae7e4 + 4) + 0xa4);
    grp = *(u8 **)dat + grpIdx * 0x2c;
    baseIdx = *(u32 *)(grp + 0x28);
    if (baseIdx == 0xffffffffU) {
        return 0;
    }
    if (subIdx == 0xffffU) {
        u32 count = *(u32 *)(grp + 0x24);
        u32 i;
        for (i = 0; i < count; i++) {
            u8 *sub = *(u8 **)(dat + 4) + (*(u32 *)(grp + 0x20) + i) * 0x14;
            u16 nodeIdx = *(u16 *)(sub + 0x10);
            if (nodeIdx != 0xffffU) {
                s32 base = (s16)baseIdx;
                u32 res = func_8006002c(dat, base, (s16)nodeIdx, val);
                if (res != 0) {
                    return res | highBit;
                }
                break;
            }
        }
    } else {
        u8 *sub = *(u8 **)(dat + 4) + (*(u32 *)(grp + 0x20) + subIdx) * 0x14;
        u16 nodeIdx = *(u16 *)(sub + 0x10);
        if (nodeIdx == 0xffffU) {
            return 0;
        }
        {
            s32 base = (s16)baseIdx;
            u32 res = func_8006002c(dat, base, (s16)nodeIdx, val);
            if (res != 0) {
                return res | highBit;
            }
        }
    }
    return 0;
}



extern u8 *gp;
extern const char lbl_8032756c[];
extern const char *lbl_80407ed0[];
typedef struct {
    const char *tplFmt;
    const char *datFmt;
} EffSubFilePair;
extern EffSubFilePair lbl_80407e90[];
extern const char *getSpmarioDVDRoot(void);
extern s32 fileAsyncf(s32 type, void *cb, const char *fmt, ...);
extern void *fileAllocf(s32 type, const char *fmt, ...);
extern void fileFree(void *entry);

void func_8005bf88(s32 idx);
void func_8005bf88(s32 idx) {
    const char *lang = lbl_8032756c;
    if (idx >= 2) {
        lang = lbl_80407ed0[*(s32 *)(gp + 8)];
    }

    if (*(void **)(lbl_805ae7e4 + 0xc) == NULL) {
        if (fileAsyncf(4, NULL, lbl_80407e90[idx].tplFmt, getSpmarioDVDRoot(), lang) != 0) {
            *(void **)(lbl_805ae7e4 + 0xc) = fileAllocf(4, lbl_80407e90[idx].tplFmt, getSpmarioDVDRoot(), lang);
        }
    }

    if (*(void **)(lbl_805ae7e4 + 0x10) == NULL) {
        if (fileAsyncf(0xb, NULL, lbl_80407e90[idx].datFmt, getSpmarioDVDRoot(), lang) != 0) {
            *(void **)(lbl_805ae7e4 + 0x10) = fileAllocf(0xb, lbl_80407e90[idx].datFmt, getSpmarioDVDRoot(), lang);
            {
                u8 *hdr = ***(u8 ****)((*(u8 **)(lbl_805ae7e4 + 0x10)) + 0xa4);
                if (hdr[0] == 'E' && hdr[1] == 'F' && hdr[2] == 'D' && hdr[3] == 'T') {
                    *(u32 *)(lbl_805ae7e4 + 8) = *(u32 *)(hdr + 0x20);
                } else {
                    *(u32 *)(lbl_805ae7e4 + 8) = 0;
                }
                *(u32 *)(lbl_805ae7e4 + 0x14) = *(u16 *)(hdr + 0x28);
            }
        }
    }

    if (*(void **)(lbl_805ae7e4 + 0xec) == NULL && *(void **)(lbl_805ae7e4 + 0x10) != NULL && *(void **)(lbl_805ae7e4 + 0xc) != NULL) {
        *(u32 *)(lbl_805ae7e4 + 0xec) = func_800603b0((u32)func_8005fc64(lbl_8032756c + 1, lbl_8032756c + 8), 0);
    }
    if (*(void **)(lbl_805ae7e4 + 0xf0) == NULL && *(void **)(lbl_805ae7e4 + 0x10) != NULL && *(void **)(lbl_805ae7e4 + 0xc) != NULL) {
        *(u32 *)(lbl_805ae7e4 + 0xf0) = func_800603b0((u32)func_8005fc64(lbl_8032756c + 1, lbl_8032756c + 0x15), 0);
    }
    if (*(void **)(lbl_805ae7e4 + 0xf4) == NULL && *(void **)(lbl_805ae7e4 + 0x10) != NULL && *(void **)(lbl_805ae7e4 + 0xc) != NULL) {
        *(u32 *)(lbl_805ae7e4 + 0xf4) = func_800603b0((u32)func_8005fc64(lbl_8032756c + 1, lbl_8032756c + 0x21), 0);
    }
    if (*(void **)(lbl_805ae7e4 + 0xf8) == NULL && *(void **)(lbl_805ae7e4 + 0x10) != NULL && *(void **)(lbl_805ae7e4 + 0xc) != NULL) {
        *(u32 *)(lbl_805ae7e4 + 0xf8) = func_800603b0((u32)func_8005fc64(lbl_8032756c + 1, lbl_8032756c + 0x2d), 0);
    }
    if (*(void **)(lbl_805ae7e4 + 0xfc) == NULL && *(void **)(lbl_805ae7e4 + 0x10) != NULL && *(void **)(lbl_805ae7e4 + 0xc) != NULL) {
        *(u32 *)(lbl_805ae7e4 + 0xfc) = func_800603b0((u32)func_8005fc64(lbl_8032756c + 1, lbl_8032756c + 0x39), 0);
    }

    if (*(const char **)(lbl_805ae7e4 + 0x1c) != NULL) {
        const char *stageLang = lbl_80407ed0[*(s32 *)(gp + 8)];
        if (*(void **)(lbl_805ae7e4 + 0x20) == NULL) {
            if (fileAsyncf(4, NULL, lbl_8032756c + 0x46, getSpmarioDVDRoot(), stageLang, *(const char **)(lbl_805ae7e4 + 0x1c)) != 0) {
                *(void **)(lbl_805ae7e4 + 0x20) = fileAllocf(4, lbl_8032756c + 0x46, getSpmarioDVDRoot(), stageLang, *(const char **)(lbl_805ae7e4 + 0x1c));
            }
        }
        if (*(void **)(lbl_805ae7e4 + 0x24) == NULL) {
            if (fileAsyncf(0xb, NULL, lbl_8032756c + 0x57, getSpmarioDVDRoot(), stageLang, *(const char **)(lbl_805ae7e4 + 0x1c)) != 0) {
                *(void **)(lbl_805ae7e4 + 0x24) = fileAllocf(0xb, lbl_8032756c + 0x57, getSpmarioDVDRoot(), stageLang, *(const char **)(lbl_805ae7e4 + 0x1c));
                {
                    u8 *hdr = ***(u8 ****)((*(u8 **)(lbl_805ae7e4 + 0x24)) + 0xa4);
                    if (hdr[0] == 'E' && hdr[1] == 'F' && hdr[2] == 'D' && hdr[3] == 'T') {
                        *(u32 *)(lbl_805ae7e4 + 8) = *(u32 *)(hdr + 0x20);
                    } else {
                        *(u32 *)(lbl_805ae7e4 + 8) = 0;
                    }
                    *(u32 *)(lbl_805ae7e4 + 0x28) = *(u16 *)(hdr + 0x28);
                }
            }
        }
        if (*(void **)(lbl_805ae7e4 + 0x24) != NULL && *(void **)(lbl_805ae7e4 + 0x20) != NULL) {
            *(const char **)(lbl_805ae7e4 + 0x18) = *(const char **)(lbl_805ae7e4 + 0x1c);
        }
    } else {
        if (*(void **)(lbl_805ae7e4 + 0x20) != NULL) {
            fileFree(*(void **)(lbl_805ae7e4 + 0x20));
            *(void **)(lbl_805ae7e4 + 0x20) = NULL;
        }
        if (*(void **)(lbl_805ae7e4 + 0x24) != NULL) {
            fileFree(*(void **)(lbl_805ae7e4 + 0x24));
            *(void **)(lbl_805ae7e4 + 0x24) = NULL;
        }
        *(void **)(lbl_805ae7e4 + 0x18) = NULL;
    }
}


extern u32 lbl_80327548[];



u32 func_800611e4(s32 idx);
u32 func_800611e4(s32 idx) {
    return lbl_80327548[idx];
}


extern s32 strncmp(const char *a, const char *b, u32 n);
extern s32 strcmp(const char *a, const char *b);
extern s32 swByteGet(s32 idx);

typedef struct {
    u8 r, g, b, a;
} EffSubColor;

void func_80060cf4(EffSubColor *c1, EffSubColor *c2, f32 y);
s32 func_800611f8(f32 *x, f32 *y, f32 *w, f32 *h, f32 marioX);

void func_80060cf4(EffSubColor *c1, EffSubColor *c2, f32 y) {
    const char *map = (const char *)(gp + 0x44);
    if (strncmp(map, lbl_8032756c + 0x68, 2) == 0 || strcmp(map, lbl_8032756c + 0x6b) == 0) {
        EffSubColor a = {255, 230, 205, 255};
        *c1 = a;
        { EffSubColor b = {255, 123, 45, 255}; *c2 = b; }
    } else if (strncmp(map, lbl_8032756c + 0x72, 2) == 0 || strcmp(map, lbl_8032756c + 0x75) == 0 || strcmp(map, lbl_8032756c + 0x7c) == 0 ||
               strcmp(map, lbl_8032756c + 0x83) == 0 || strcmp(map, lbl_8032756c + 0x8a) == 0 || strcmp(map, lbl_8032756c + 0x91) == 0) {
        EffSubColor a = {174, 211, 255, 255};
        *c1 = a;
        { EffSubColor b = {59, 121, 245, 255}; *c2 = b; }
    } else if (strcmp(map, lbl_8032756c + 0x98) == 0) {
        if (swByteGet(0) < 0xdd) {
            EffSubColor a = {118, 155, 103, 255};
            *c1 = a;
            { EffSubColor b = {85, 97, 85, 255}; *c2 = b; }
        } else {
            EffSubColor a = {174, 211, 255, 255};
            *c1 = a;
            { EffSubColor b = {59, 121, 245, 255}; *c2 = b; }
        }
    } else if (strcmp(map, lbl_8032756c + 0x9f) == 0) {
        EffSubColor a = {255, 255, 145, 255};
        *c1 = a;
        { EffSubColor b = {182, 182, 89, 255}; *c2 = b; }
    } else if (strcmp(map, lbl_8032756c + 0xa6) == 0) {
        f32 t = (y - 700.0f) / 700.0f;
        f32 inv;
        if (t < 0.0f) {
            t = 0.0f;
        }
        if (t > 1.0f) {
            t = 1.0f;
        }
        inv = 1.0f - t;
        *c1 = (EffSubColor){(u8)(184.0f * t + 13.0f * inv), (u8)(112.0f * t + 98.0f * inv), (u8)(193.0f * t + 150.0f * inv), 255};
        *c2 = (EffSubColor){(u8)(113.0f * t + 8.0f * inv), (u8)(69.0f * t + 64.0f * inv), (u8)(121.0f * t + 91.0f * inv), 255};
    } else {
        *c1 = (EffSubColor){255, 255, 255, 255};
        *c2 = (EffSubColor){128, 128, 160, 255};
    }
}

s32 func_800611f8(f32 *x, f32 *y, f32 *w, f32 *h, f32 marioX) {
    const char *map = (const char *)(gp + 0x44);
    if (strcmp(map, lbl_8032756c + 0x8a) == 0) {
        *y = 0.0f;
        *h = 300.0f;
        if (marioX < -40.0f) {
            *x = -100.0f;
            *w = 100.0f;
            return 1;
        } else {
            *x = 250.0f;
            *w = 100.0f;
            return 1;
        }
    } else if (strcmp(map, lbl_8032756c + 0x91) == 0) {
        *y = 0.0f;
        *h = 100.0f;
        if (marioX < -190.0f) {
            *x = -250.0f;
            *w = 100.0f;
            return 1;
        } else {
            *x = 100.0f;
            *w = 100.0f;
            return 1;
        }
    } else if (strcmp(map, lbl_8032756c + 0x98) == 0) {
        *y = -5.0f;
        *h = 310.0f;
        if (marioX < 1410.0f) {
            *x = 1337.0f;
            *w = 126.0f;
            return 1;
        } else {
            *x = 2561.0f;
            *w = 178.0f;
            return 1;
        }
    } else if (strcmp(map, lbl_8032756c + 0xa6) == 0) {
        *x = 0.0f;
        *w = 1700.0f;
        *y = 0.0f;
        *h = 520.0f;
        return 1;
    } else if (strcmp(map, lbl_8032756c + 0x9f) == 0) {
        *x = 150.0f;
        *w = 700.0f;
        *y = 0.0f;
        *h = 400.0f;
        return 1;
    } else if (strcmp(map, lbl_8032756c + 0x83) == 0) {
        *x = 175.0f;
        *w = 350.0f;
        *y = -5.0f;
        *h = 310.0f;
        return 1;
    } else if (strcmp(map, lbl_8032756c + 0xad) == 0) {
        *y = -5.0f;
        *h = 310.0f;
        if (marioX < -1690.0f) {
            *x = -1850.0f;
            *w = 300.0f;
            return 1;
        } else if (marioX < -790.0f) {
            *x = -1050.0f;
            *w = 500.0f;
            return 1;
        } else {
            *x = -150.0f;
            *w = 900.0f;
            return 1;
        }
    } else if (strcmp(map, lbl_8032756c + 0xb4) == 0) {
        *x = -550.0f;
        *w = 900.0f;
        *y = -5.0f;
        *h = 310.0f;
        return 1;
    }
    return 0;
}


extern s32 camGetCurNo(void);
extern u8 *camGetPtr(s32 camNo);
extern void PSMTXIdentity(void *m);
extern void PSMTXTrans(void *m, f32 x, f32 y, f32 z);
extern void PSMTXRotRad(void *m, char axis, f32 rad);
extern void func_8005c47c(u8 *dat, s16 meshIdx, void *mtx, s32 vis, s32 flipFlag, f32 time);

#pragma dont_inline on
void func_8005f1a8(u8 *dat, s16 baseIdx, s16 nodeIdx, void *mtx, s32 vis, s32 flipFlag, f32 time) {
    s32 visOut;
    u8 *node = *(u8 **)(dat + 0x24) + (baseIdx + nodeIdx) * 0x14;
    f32 outMtx[12];

    if (vis == 0) {
        return;
    }

    visOut = *(u8 *)(node + 0xe);
    if (*(s16 *)(node + 0x12) != 0 || *(u8 *)(node + 0xf) != 0) {
        f32 trs[10];
        s16 i;
        f32 tMtx[12], rMtx[12], sMtx[12], tmpMtx[12];
        f32 *localMtx;
        u32 flags;
        f32 *rot = (f32 *)(*(u8 **)(dat + 0x30) + *(s16 *)(node + 0xa) * 0xc);
        f32 *pos = (f32 *)(*(u8 **)(dat + 0x30) + *(s16 *)(node + 0x8) * 0xc);
        f32 *scl = (f32 *)(*(u8 **)(dat + 0x30) + *(s16 *)(node + 0xc) * 0xc);
        u8 *ch = *(u8 **)(dat + 0x28) + *(s16 *)(node + 0x10) * 8;

        trs[9] = (f32)*(u8 *)(node + 0xe);
        trs[0] = pos[0];
        trs[1] = pos[1];
        trs[2] = pos[2];
        trs[3] = rot[0];
        trs[4] = rot[1];
        trs[5] = rot[2];
        trs[6] = scl[0];
        trs[7] = scl[1];
        trs[8] = scl[2];

        for (i = 0; i < *(s16 *)(node + 0x12); i++, ch += 8) {
            u8 *track = *(u8 **)(dat + 8) + *(u32 *)(ch + 4);
            u32 len = *(u32 *)track;
            u16 start = *(u16 *)(track + 4);
            u16 end = *(u16 *)(track + 6);
            u16 loop = *(u16 *)(track + 8);
            u16 isByte = *(u16 *)(track + 0xa);
            f32 t = time;

            if (loop != 0) {
                f32 step = (f32)(len << 6);
                while (t < 0.0f) {
                    t += step;
                }
                t = (f32)((u32)(s32)t % len);
            } else {
                if (t < 0.0f) {
                    t = 0.0f;
                }
                if (t >= (f32)len) {
                    t = (f32)(len - 1);
                }
            }

            if (t < (f32)start) {
                continue;
            }
            if (t > (f32)end) {
                t = (f32)end;
            }
            t -= (f32)start;
            if (isByte == 0) {
                trs[*(u32 *)ch] = *(f32 *)(track + 0xc + (s32)t * 4);
            } else {
                trs[*(u32 *)ch] = (f32)*(u8 *)(track + 0xc + (s32)t);
            }
        }

        if (*(u8 *)(node + 0xf) != 0) {
            trs[4] -= *(f32 *)(camGetPtr(camGetCurNo()) + 0x180);
        }

        flags = 0;
        {
            f32 tx = trs[0];
            f32 ty = trs[1];
            f32 tz = trs[2];
            if (tx != 0.0f || ty != 0.0f || tz != 0.0f) {
                PSMTXTrans(tMtx, tx, ty, tz);
                flags |= 1;
            }
        }
        PSMTXIdentity(rMtx);
        {
            f32 rx = trs[3];
            f32 ry = trs[4];
            f32 rz = trs[5];
            if (rz != 0.0f) {
                PSMTXRotRad(tmpMtx, 'z', 0.01745329238474369f * rz);
                PSMTXConcat(rMtx, tmpMtx, rMtx);
                flags |= 4;
            }
            if (ry != 0.0f) {
                PSMTXRotRad(tmpMtx, 'y', 0.01745329238474369f * ry);
                PSMTXConcat(rMtx, tmpMtx, rMtx);
                flags |= 4;
            }
            if (rx != 0.0f) {
                PSMTXRotRad(tmpMtx, 'x', 0.01745329238474369f * rx);
                PSMTXConcat(rMtx, tmpMtx, rMtx);
                flags |= 4;
            }
        }
        {
            f32 sx = trs[6];
            f32 sy = trs[7];
            f32 sz = trs[8];
            if (sx != 1.0f || sy != 1.0f || sz != 1.0f) {
                PSMTXScale(sMtx, sx, sy, sz);
                flags |= 2;
            }
        }

        switch (flags) {
        case 0:
            PSMTXIdentity(tmpMtx);
            localMtx = tmpMtx;
            break;
        case 1:
            localMtx = tMtx;
            break;
        case 2:
            localMtx = sMtx;
            break;
        case 3:
            PSMTXConcat(tMtx, sMtx, tmpMtx);
            localMtx = tmpMtx;
            break;
        case 4:
            localMtx = rMtx;
            break;
        case 5:
            PSMTXConcat(tMtx, rMtx, tmpMtx);
            localMtx = tmpMtx;
            break;
        case 6:
            PSMTXConcat(rMtx, sMtx, tmpMtx);
            localMtx = tmpMtx;
            break;
        case 7:
            PSMTXConcat(tMtx, rMtx, tmpMtx);
            PSMTXConcat(tmpMtx, sMtx, tMtx);
            localMtx = tMtx;
            break;
        }

        visOut = (s32)trs[9];
        PSMTXConcat(mtx, localMtx, outMtx);

        if (trs[6] < 0.0f) {
            flipFlag = (flipFlag ^ 1) != 0;
        }
        if (trs[7] < 0.0f) {
            flipFlag = (flipFlag ^ 1) != 0;
        }
        if (trs[8] < 0.0f) {
            flipFlag = (flipFlag ^ 1) != 0;
        }
    } else {
        f32 *scl = (f32 *)(*(u8 **)(dat + 0x30) + *(s16 *)(node + 0xc) * 0xc);
        if (scl[0] < 0.0f) {
            flipFlag = (flipFlag ^ 1) != 0;
        }
        if (scl[1] < 0.0f) {
            flipFlag = (flipFlag ^ 1) != 0;
        }
        if (scl[2] < 0.0f) {
            flipFlag = (flipFlag ^ 1) != 0;
        }
        PSMTXConcat(mtx, *(u8 **)(dat + 0x18) + *(s16 *)(node + 0x6) * 0x30, outMtx);
    }

    if ((visOut & 0xff) != 0) {
        u8 nextVis = (u8)((vis * ((visOut & 0xff) + 1)) >> 8);
        if (nextVis != 0) {
            if (*(s16 *)(node + 4) != -1) {
                void (*cb)(u32, void *, u32, f32) = *(void (**)(u32, void *, u32, f32))(lbl_805ae7e4 + 0x30);
                if (cb != NULL) {
                    cb(*(u32 *)(lbl_805ae7e4 + 0x38), outMtx, *(u32 *)(lbl_805ae7e4 + 0x34), time);
                    *(u32 *)(lbl_805ae7e4 + 0x38) = *(u32 *)(lbl_805ae7e4 + 0x38) + 1;
                } else {
                    func_8005c47c(dat, *(s16 *)(node + 4), outMtx, nextVis, flipFlag, time);
                }
            }
            if (*(s16 *)(node + 2) != -1) {
                func_8005f1a8(dat, baseIdx, *(s16 *)(node + 2), outMtx, nextVis, flipFlag, time);
            }
        }
    }

    if (*(s16 *)node != -1) {
        func_8005f1a8(dat, baseIdx, *(s16 *)node, mtx, vis, flipFlag, time);
    }
}
#pragma dont_inline off


typedef struct {
    u8 r, g, b, a;
} EffSubGXColor;

typedef struct {
    u32 val[8];
} EffSubGXTexObj;

extern void *camGetCurPtr(void);
extern void GXLoadPosMtxImm(void *mtx, u32 id);
extern void PSMTXInvXpose(void *src, void *dst);
extern void GXLoadNrmMtxImm(void *mtx, u32 id);
extern void GXSetCurrentMtx(u32 id);
extern void GXSetCullMode(u32 mode);
extern void GXSetBlendMode(u32 type, u32 src, u32 dst, u32 op);
extern void GXSetZCompLoc(u32 beforeTex);
extern void GXSetAlphaCompare(u32 comp0, u8 ref0, u32 op, u32 comp1, u8 ref1);
extern void GXSetZMode(u32 compareEnable, u32 func, u32 updateEnable);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(u32 attr, u32 type);
extern void GXSetArray(u32 attr, const void *base, u8 stride);
extern void GXSetVtxAttrFmt(u32 vtxfmt, u32 attr, u32 cnt, u32 type, u8 frac);
extern void GXSetChanAmbColor(u32 chan, EffSubGXColor color);
extern void GXSetChanMatColor(u32 chan, EffSubGXColor color);
extern void GXSetChanCtrl(u32 chan, u32 enable, u32 ambSrc, u32 matSrc, u32 lightMask, u32 diffFn, u32 attnFn);
extern void GXSetTevKColorSel(u32 stage, u32 sel);
extern void GXSetTevKAlphaSel(u32 stage, u32 sel);
extern void GXSetTevKColor(u32 id, EffSubGXColor color);
extern void GXSetTevColor(u32 id, EffSubGXColor color);
extern void GXSetTexCoordGen2(u32 dstCoord, u32 func, u32 srcParam, u32 mtx, u32 normalize, u32 ptMtx);
extern void GXLoadTexMtxImm(void *mtx, u32 id, u32 type);
extern void GXSetFog(u32 type, f32 startz, f32 endz, f32 nearz, f32 farz, EffSubGXColor color);
extern void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
extern void GXSetTevColorOp(u32 stage, u32 op, u32 bias, u32 scale, u32 clamp, u32 outReg);
extern void GXSetTevAlphaOp(u32 stage, u32 op, u32 bias, u32 scale, u32 clamp, u32 outReg);
extern void GXSetTevColorIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
extern void GXSetTevAlphaIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
extern void GXSetTevSwapMode(u32 stage, u32 rasSel, u32 texSel);
extern void GXSetIndTexMtx(u32 id, const f32 offset[2][3], s8 scaleExp);
extern void GXSetIndTexOrder(u32 indStage, u32 texCoord, u32 texMap);
extern void GXSetIndTexCoordScale(u32 indStage, u32 scaleS, u32 scaleT);
extern void GXSetTevIndWarp(u32 stage, u32 indStage, u32 signedOffset, u32 replaceMode, u32 matrixSel);
extern void GXSetTevDirect(u32 stage);
extern void GXSetNumTexGens(u8 nTexGens);
extern void GXSetNumTevStages(u8 nStages);
extern void GXSetNumChans(u8 nChans);
extern void GXSetNumIndStages(u8 nIndStages);
extern void GXCallDisplayList(const void *list, u32 nbytes);
extern void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
extern void GXSetTexCopyDst(u16 wd, u16 ht, u32 fmt, u32 mipmap);
extern void GXCopyTex(void *dest, u32 clear);
extern void GXPixModeSync(void);
extern void GXInitTexObj(EffSubGXTexObj *obj, void *imagePtr, u16 width, u16 height, u32 format, u32 wrapS, u32 wrapT, u32 mipmap);
extern void GXInitTexObjLOD(EffSubGXTexObj *obj, u32 minFilt, u32 magFilt, f32 minLod, f32 maxLod, f32 lodBias, u32 biasClamp, u32 doEdgeLod, u32 maxAniso);
extern void GXLoadTexObj(EffSubGXTexObj *obj, u32 id);
extern void C_MTXLightOrtho(f32 m[3][4], f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
extern void C_MTXLightPerspective(f32 m[3][4], f32 fovY, f32 aspect, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
extern void func_800615cc(s32 id, void **outFile, s32 *outIdx);
extern void func_8004cd30(void *a, s32 b, s32 c, s32 d, s32 e);
extern void func_8005b60c(void *params, s32 a, s32 b, s32 c, s32 d);

#define EFF_SUB_BIND_TEX(idExpr, texMapExpr) do { \
    u32 _id = (idExpr); \
    u32 _high = (_id >> 31) & 1U; \
    u32 _idx = (_id >> 16) & 0x7fffU; \
    u32 _sub = (_id >> 8) & 0xffU; \
    u8 *_wp = lbl_805ae7e4; \
    u8 *_p = _high != 0 ? *(u8 **)(_wp + 0x20) : *(u8 **)(_wp + 0xc); \
    if ((_id & 1U) && _p != NULL) { \
        u32 _limit = _high != 0 ? *(u32 *)(_wp + 0x28) : *(u32 *)(_wp + 0x14); \
        if (_idx < _limit) { \
            func_8004caec(**(void ***)(_p + 0xa4), _sub, _idx, (texMapExpr)); \
        } \
    } \
} while (0)

#define EFF_SUB_BIND_TEX_CD30(idExpr, texMapExpr) do { \
    u32 _id = (idExpr); \
    u32 _high = (_id >> 31) & 1U; \
    u32 _idx = (_id >> 16) & 0x7fffU; \
    u32 _sub = (_id >> 8) & 0xffU; \
    u8 *_wp = lbl_805ae7e4; \
    u8 *_p = _high != 0 ? *(u8 **)(_wp + 0x20) : *(u8 **)(_wp + 0xc); \
    if ((_id & 1U) && _p != NULL) { \
        u32 _limit = _high != 0 ? *(u32 *)(_wp + 0x28) : *(u32 *)(_wp + 0x14); \
        if (_idx < _limit) { \
            func_8004cd30(**(void ***)(_p + 0xa4), (s32)_sub, (s32)_idx, (texMapExpr), 1); \
        } \
    } \
} while (0)

#pragma dont_inline on
void func_8005c47c(u8 *dat, s16 meshIdx, void *mtx, s32 vis, s32 flipFlag, f32 time) {
    u8 *mesh = *(u8 **)(dat + 0x1c) + meshIdx * 6;
    u8 *cam;
    f32 mvMtx[3][4];
    f32 nrmMtx[3][4];
    u8 colors[16][4];
    s32 blendMode;
    u16 subIdx;
    u16 subCount;
    u8 *sub;
    u8 *tbl = (u8 *)lbl_80407e90;

    cam = (u8 *)camGetCurPtr();
    PSMTXConcat(cam + 0x54, mtx, mvMtx);
    GXLoadPosMtxImm(mvMtx, 0);
    PSMTXInvXpose(mvMtx, nrmMtx);
    GXLoadNrmMtxImm(nrmMtx, 0);
    GXSetCurrentMtx(0);

    {
        s32 cull = *(s32 *)(lbl_805ae7e4 + 0x90);
        if (cull >= 0) {
            if (flipFlag != 0) {
                if (cull == 2) {
                    GXSetCullMode(1);
                } else if (cull == 1) {
                    GXSetCullMode(2);
                } else {
                    GXSetCullMode((u32)cull);
                }
            } else {
                GXSetCullMode((u32)cull);
            }
        } else {
            GXSetCullMode(((u32 *)(tbl + 0x60))[mesh[5]]);
        }
    }

    subCount = *(u16 *)(mesh + 2);
    sub = *(u8 **)(dat + 0x20) + ((u32)*(u16 *)(mesh + 0) << 3);
    {
        u32 i;
        u32 visMul = (u32)(u8)vis + 1U;
        u8 *wp = lbl_805ae7e4;
        for (i = 0; (u16)i < subCount; i++, sub += 8) {
            u8 *mat = *(u8 **)(dat + 0x14) + ((u32)*(u16 *)sub << 4);
            u8 col[4];
            col[0] = mat[0];
            col[1] = mat[1];
            col[2] = mat[2];
            col[3] = mat[3];
            if (*(s16 *)(mat + 6) != 0) {
                u8 *ch = *(u8 **)(dat + 0x28) + *(s16 *)(mat + 4) * 8;
                s32 j;
                for (j = 0; (s16)j < *(s16 *)(mat + 6); j++, ch += 8) {
                    u8 *track = *(u8 **)(dat + 8) + *(u32 *)(ch + 4);
                    u32 len = *(u32 *)track;
                    u16 start = *(u16 *)(track + 4);
                    u16 end = *(u16 *)(track + 6);
                    u16 loop = *(u16 *)(track + 8);
                    u16 isByte = *(u16 *)(track + 0xa);
                    f32 t = time;
                    if (loop != 0) {
                        f32 step = (f32)(len << 6);
                        while (t < 0.0f) {
                            t += step;
                        }
                        t = (f32)((u32)(s32)t % len);
                    } else {
                        if (t < 0.0f) {
                            t = 0.0f;
                        }
                        if (t >= (f32)len) {
                            t = (f32)(len - 1);
                        }
                    }
                    if (t >= (f32)start) {
                        f32 rel = (t <= (f32)end) ? (t - (f32)start) : ((f32)end - (f32)start);
                        u32 k = (u32)(s32)rel;
                        u32 dst = *(u32 *)ch;
                        if (isByte == 0) {
                            col[dst] = (u8)(s32)*(f32 *)(track + 0xc + k * 4);
                        } else {
                            col[dst] = *(u8 *)(track + 0xc + k);
                        }
                    }
                }
            }
            {
                u8 a = (u8)(((s32)(wp[0x8b] + 1) * (s32)((u32)col[3] * visMul)) >> 16);
                u8 r = (u8)(((s32)col[0] * (s32)(wp[0x88] + 1)) >> 8);
                u8 g = (u8)(((s32)col[1] * (s32)(wp[0x89] + 1)) >> 8);
                u8 b = (u8)(((s32)col[2] * (s32)(wp[0x8a] + 1)) >> 8);
                colors[(u16)i][0] = r;
                colors[(u16)i][1] = g;
                colors[(u16)i][2] = b;
                colors[(u16)i][3] = a;
            }
        }
    }

    {
        u32 mode = mesh[4];
        u32 flags;
        s32 checkMat;
        blendMode = (s32)mode;
        switch (mode) {
        case 0:
            flags = 0;
            checkMat = 1;
            break;
        case 1:
            flags = 0;
            checkMat = 0;
            break;
        case 2:
            flags = 1;
            checkMat = 0;
            break;
        case 3:
            flags = 2;
            checkMat = 0;
            break;
        default:
            flags = 2;
            checkMat = 0;
            break;
        }
        if ((flags & 2) == 0) {
            u32 i;
            sub = *(u8 **)(dat + 0x20) + ((u32)*(u16 *)(mesh + 0) << 3);
            for (i = 0; (u16)i < subCount; i++, sub += 8) {
                u8 *mat = *(u8 **)(dat + 0x14) + ((u32)*(u16 *)sub << 4);
                if (checkMat) {
                    if (mat[0xa] != 0 && *(s16 *)(mat + 0xc) >= 0) {
                        u8 *tex = *(u8 **)(dat + 0x10) + *(s16 *)(mat + 0xc) * 0x1c;
                        flags = (u8)(flags | (u32)((s32)tex[3] >> 2));
                    }
                    if (*(u16 *)(sub + 2) & 0x8000U) {
                        flags |= 2;
                    }
                }
                if (colors[(u16)i][3] != 0 && colors[(u16)i][3] < 0xff) {
                    flags = (u8)(flags | 2);
                }
                if (flags & 2) {
                    break;
                }
            }
            if (flags & 2) {
                blendMode = 3;
            } else {
                blendMode = (s32)((flags & 1) + 1);
            }
        }
    }

    if (*(s32 *)(lbl_805ae7e4 + 0x40) != 0) {
        blendMode = *(s32 *)(lbl_805ae7e4 + 0x40);
    }
    if (lbl_805ae7e4[0x74] != 0 && blendMode == 1) {
        blendMode = 2;
    }

    {
        u32 zEnable;
        u32 zFunc;
        u32 zUpdate;
        s32 zMode;
        switch (blendMode) {
        case 1:
            GXSetBlendMode(0, 1, 0, 7);
            GXSetZCompLoc(1);
            GXSetAlphaCompare(7, 0, 0, 7, 0);
            zEnable = 1;
            zFunc = 3;
            zUpdate = 1;
            break;
        case 2:
            GXSetBlendMode(0, 1, 0, 0);
            GXSetZCompLoc(0);
            GXSetAlphaCompare(6, 0x80, 1, 0, 0);
            zEnable = 1;
            zFunc = 3;
            zUpdate = 1;
            break;
        case 3:
            GXSetBlendMode(1, 4, 5, 0);
            GXSetZCompLoc(1);
            GXSetAlphaCompare(7, 0, 0, 7, 0);
            zEnable = 1;
            zFunc = 3;
            zUpdate = 0;
            break;
        case 4:
            GXSetBlendMode(1, 4, 1, 0);
            GXSetZCompLoc(1);
            GXSetAlphaCompare(7, 0, 0, 7, 0);
            zEnable = 1;
            zFunc = 3;
            zUpdate = 0;
            break;
        case 5:
            GXSetBlendMode(3, 4, 5, 0);
            GXSetZCompLoc(1);
            GXSetAlphaCompare(7, 0, 0, 7, 0);
            zEnable = 1;
            zFunc = 3;
            zUpdate = 0;
            break;
        case 6:
            GXSetBlendMode(1, 3, 3, 0);
            GXSetZCompLoc(1);
            GXSetAlphaCompare(7, 0, 0, 7, 0);
            zEnable = 1;
            zFunc = 3;
            zUpdate = 0;
            break;
        }
        zMode = *(s32 *)(lbl_805ae7e4 + 0x3c);
        if (zMode == 0) {
            zEnable = 0;
            zFunc = 7;
            zUpdate = 0;
        } else if (zMode == 1) {
            zEnable = 1;
            zFunc = 6;
            zUpdate = 0;
        }
        GXSetZMode(zEnable, zFunc, zUpdate);
    }

    if (*(s32 *)(lbl_805ae7e4 + 0xd8) == 2) {
        GXSetBlendMode(1, 6, 7, 0);
    }

    sub = *(u8 **)(dat + 0x20) + ((u32)*(u16 *)(mesh + 0) << 3);
    for (subIdx = 0; subIdx < subCount; subIdx++, sub += 8) {
        u8 *mat = *(u8 **)(dat + 0x14) + ((u32)*(u16 *)sub << 4);
        u8 *dl = *(u8 **)(dat + 0xc) + *(u32 *)(sub + 4);
        u16 vtxFlags = *(u16 *)(sub + 2);
        u32 hasVtxAlpha = (vtxFlags >> 15) & 1U;
        u8 *tex = NULL;
        u32 hasTex = 0;
        u32 numChans = 0;
        u32 numTexMaps = 0;
        u32 numTexGens = 0;
        u32 numTevStages = 0;
        u32 texMtxId = 0x1e;
        u32 numIndStages = 0;
        u32 kColorSel = 0xc;
        u32 kAlphaSel = 0x1c;
        u32 kColorId = 0;
        s32 useKColor = 0;
        s32 useKAlpha = 0;
        u32 texHasColor = 0;
        u32 texHasAlpha = 0;
        EffSubGXColor matCol;
        EffSubGXColor ambCol;

        if (colors[subIdx][3] == 0) {
            continue;
        }

        if (lbl_805ae7e0 != vtxFlags) {
            GXClearVtxDesc();
            GXSetVtxDesc(9, 3);
            GXSetArray(9, *(void **)(dat + 0x34), 6);
            if (vtxFlags & 2) {
                GXSetVtxDesc(10, 3);
                GXSetArray(10, *(void **)(dat + 0x38), 3);
            }
            if (vtxFlags & 4) {
                GXSetVtxDesc(11, 3);
                GXSetArray(11, *(void **)(dat + 0x3c), 4);
            }
            if (vtxFlags & 8) {
                GXSetVtxDesc(13, 3);
                GXSetArray(13, *(void **)(dat + 0x2c), 8);
            }
            GXSetVtxAttrFmt(0, 9, 1, 3, 6);
            if (vtxFlags & 2) {
                GXSetVtxAttrFmt(0, 10, 0, 1, 6);
            }
            if (vtxFlags & 4) {
                GXSetVtxAttrFmt(0, 11, 1, 5, 0);
            }
            if (vtxFlags & 8) {
                GXSetVtxAttrFmt(0, 13, 1, 4, 9);
            }
            lbl_805ae7e0 = vtxFlags;
        }

        {
            u32 hasVtxClr = (vtxFlags & 4) != 0;
            u32 chanIdx = 0;
            u32 aChanIdx = 2;
            ambCol.r = 0xff;
            ambCol.g = 0xff;
            ambCol.b = 0xff;
            ambCol.a = 0xff;
            matCol.r = colors[subIdx][0];
            matCol.g = colors[subIdx][1];
            matCol.b = colors[subIdx][2];
            matCol.a = colors[subIdx][3];

            if (hasVtxClr) {
                GXSetChanAmbColor(4, ambCol);
                GXSetChanMatColor(4, matCol);
                GXSetChanCtrl(0, 0, 0, hasVtxClr, 0, 2, 2);
                GXSetChanCtrl(2, 0, 0, hasVtxAlpha, 0, 0, 2);
                chanIdx = 1;
                aChanIdx = 3;
                numChans = 1;
            }
            if (hasVtxClr || numChans == 0) {
                useKColor = 1;
            }
            if ((hasVtxAlpha || numChans == 0) && matCol.a < 0xff) {
                useKAlpha = 1;
            }
            while ((s32)chanIdx < 2) {
                GXSetChanCtrl(chanIdx, 0, 0, 0, 0, 0, 0);
                GXSetChanCtrl(aChanIdx, 0, 0, 0, 0, 0, 2);
                chanIdx++;
                aChanIdx++;
            }
        }

        if (useKColor || useKAlpha) {
            if (useKColor) {
                GXSetTevKColorSel(0, 0xc);
            } else {
                GXSetTevKColorSel(0, 0);
            }
            if (useKAlpha) {
                GXSetTevKAlphaSel(0, 0x1c);
            } else {
                GXSetTevKAlphaSel(0, 0);
            }
            GXSetTevKColor(0, matCol);
            kColorSel = 0xd;
            kAlphaSel = 0x1d;
            kColorId = 1;
        }

        hasTex = mat[0xa];
        if (*(s16 *)(mat + 0xc) < 0) {
            hasTex = 0;
        }
        if (hasTex) {
            void *texFile = NULL;
            s32 texIdx;
            u8 *wp = lbl_805ae7e4;
            tex = *(u8 **)(dat + 0x10) + *(s16 *)(mat + 0xc) * 0x1c;
            if (*(s32 *)(wp + 0x2c) >= 0) {
                func_800615cc(*(s32 *)(wp + 0x2c), &texFile, &texIdx);
            } else {
                texIdx = *(s16 *)tex;
                texFile = *(void **)wp;
            }
            if (texFile == NULL) {
                return;
            }
            func_8004caec(**(void ***)((u8 *)texFile + 0xa4), tex[2], (u32)texIdx, 0);
            {
                f32 uv[5];
                u32 uvFlags = 0;
                f32 rMtx[3][4];
                f32 tMtx[3][4];
                f32 sMtx[3][4];
                f32 tmpMtx[3][4];
                void *uvMtx = NULL;

                uv[0] = *(f32 *)(tex + 4);
                uv[1] = *(f32 *)(tex + 8);
                uv[2] = *(f32 *)(tex + 0xc);
                uv[3] = *(f32 *)(tex + 0x10);
                uv[4] = *(f32 *)(tex + 0x14);
                if (*(s16 *)(tex + 0x1a) != 0) {
                    u8 *ch = *(u8 **)(dat + 0x28) + *(s16 *)(tex + 0x18) * 8;
                    s32 j;
                    for (j = 0; (s16)j < *(s16 *)(tex + 0x1a); j++, ch += 8) {
                        u8 *track = *(u8 **)(dat + 8) + *(u32 *)(ch + 4);
                        u32 len = *(u32 *)track;
                        u16 start = *(u16 *)(track + 4);
                        u16 end = *(u16 *)(track + 6);
                        u16 loop = *(u16 *)(track + 8);
                        u16 isByte = *(u16 *)(track + 0xa);
                        f32 t = time;
                        if (loop != 0) {
                            f32 step = (f32)(len << 6);
                            while (t < 0.0f) {
                                t += step;
                            }
                            t = (f32)((u32)(s32)t % len);
                        } else {
                            if (t < 0.0f) {
                                t = 0.0f;
                            }
                            if (t >= (f32)len) {
                                t = (f32)(len - 1);
                            }
                        }
                        if (t >= (f32)start) {
                            f32 rel = (t <= (f32)end) ? (t - (f32)start) : ((f32)end - (f32)start);
                            u32 k = (u32)(s32)rel;
                            u32 dst = *(u32 *)ch;
                            if (isByte == 0) {
                                uv[dst] = *(f32 *)(track + 0xc + k * 4);
                            } else {
                                uv[dst] = (f32)*(u8 *)(track + 0xc + k);
                            }
                        }
                    }
                }
                if (lbl_805ae7e4[0x4c] != 0) {
                    uv[0] = *(f32 *)(lbl_805ae7e4 + 0x44);
                    uv[1] = *(f32 *)(lbl_805ae7e4 + 0x48);
                }
                if (uv[4] != 0.0f) {
                    uvFlags |= 1;
                    PSMTXTrans(tmpMtx, 0.5f, 0.5f, 0.0f);
                    PSMTXRotRad(rMtx, 'z', 0.017453292f * -uv[4]);
                    PSMTXConcat(tmpMtx, rMtx, tMtx);
                    PSMTXTrans(tmpMtx, -0.5f, -0.5f, 0.0f);
                    PSMTXConcat(tMtx, tmpMtx, rMtx);
                }
                if (uv[0] != 0.0f || uv[1] != 0.0f || uv[3] != 0.0f) {
                    uvFlags |= 2;
                    PSMTXTrans(tMtx, uv[0], (1.0f - uv[1]) - uv[3], 0.0f);
                }
                if (uv[2] != 1.0f || uv[3] != 1.0f) {
                    uvFlags |= 4;
                    PSMTXScale(sMtx, uv[2], uv[3], 1.0f);
                }
                switch (uvFlags) {
                case 0:
                    break;
                case 1:
                    uvMtx = rMtx;
                    break;
                case 2:
                    uvMtx = tMtx;
                    break;
                case 3:
                    PSMTXConcat(rMtx, tMtx, tmpMtx);
                    uvMtx = tmpMtx;
                    break;
                case 4:
                    uvMtx = sMtx;
                    break;
                case 5:
                    PSMTXConcat(rMtx, sMtx, tmpMtx);
                    uvMtx = tmpMtx;
                    break;
                case 6:
                    PSMTXConcat(tMtx, sMtx, tmpMtx);
                    uvMtx = tmpMtx;
                    break;
                case 7:
                    PSMTXConcat(rMtx, tMtx, tmpMtx);
                    PSMTXConcat(tmpMtx, sMtx, tMtx);
                    uvMtx = tMtx;
                    break;
                }
                if (uvFlags == 0) {
                    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
                } else {
                    GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
                    GXLoadTexMtxImm(uvMtx, 0x1e, 1);
                }
            }
        }

        {
            EffSubGXColor fogCol = {0xff, 0xff, 0xff, 0xff};
            GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, fogCol);
        }

        if (tex != NULL) {
            texHasColor = (u32)(tex[3] & 2);
            texHasAlpha = (u32)(tex[3] & 1);
        }

        if (numChans == 0) {
            if (hasTex == 0) {
                GXSetTexCoordGen2(0, 1, 0, 0x3c, 0, 0x7d);
                GXSetTevOrder(0, 0xff, 0xff, 0xff);
                GXSetTevColorOp(0, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
                GXSetTevColorIn(0, 0xf, 0xf, 0xf, 0xe);
                GXSetTevAlphaIn(0, 7, 7, 7, 6);
                GXSetTevSwapMode(0, 0, 0);
                numTexGens = 1;
                numTevStages = 1;
            } else if (hasTex == 1) {
                GXSetTevOrder(0, 0, 0, 0xff);
                GXSetTevColorOp(0, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
                GXSetTevColorIn(0, 0xf, 0xe, texHasColor ? 8U : 0xcU, 0xf);
                GXSetTevAlphaIn(0, 7, 6, texHasAlpha ? 4U : 6U, 7);
                GXSetTevSwapMode(0, 0, 0);
                numTevStages = 1;
                numTexMaps = 1;
                numTexGens = 1;
                texMtxId = 0x21;
            }
        } else if (numChans == 1) {
            if (hasTex == 0) {
                GXSetTevOrder(0, 0xff, 0xff, 4);
                GXSetTevColorOp(0, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
                if (useKColor) {
                    GXSetTevColorIn(0, 0xf, 0xa, 0xe, 0xf);
                } else {
                    GXSetTevColorIn(0, 0xf, 0xf, 0xf, 0xa);
                }
                if (useKAlpha) {
                    GXSetTevAlphaIn(0, 7, 5, 6, 7);
                } else {
                    GXSetTevAlphaIn(0, 7, 7, 7, 5);
                }
                GXSetTevSwapMode(0, 0, 0);
                numTevStages = 1;
            } else if (hasTex == 1) {
                GXSetTevOrder(0, 0, 0, 4);
                GXSetTevColorOp(0, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
                GXSetTevColorIn(0, 0xf, 0xa, texHasColor ? 8U : 0xcU, 0xf);
                GXSetTevAlphaIn(0, 7, 5, texHasAlpha ? 4U : 6U, 7);
                GXSetTevSwapMode(0, 0, 0);
                numTevStages = 1;
                numTexMaps = 1;
                numTexGens = 1;
                texMtxId = 0x21;
                if (useKAlpha || useKColor) {
                    GXSetTevKColorSel(1, kColorSel - 1);
                    GXSetTevKAlphaSel(1, kAlphaSel - 1);
                    GXSetTevOrder(1, 0, 0, 4);
                    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
                    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
                    GXSetTevColorIn(1, 0xf, 0, 0xe, 0xf);
                    GXSetTevAlphaIn(1, 7, 0, 6, 7);
                    GXSetTevSwapMode(1, 0, 0);
                    numTevStages = 2;
                }
            }
        }

        if (lbl_805ae7e4[0xe0] != 0) {
            EffSubGXColor c1;
            EffSubGXColor c2;
            c1.r = lbl_805ae7e4[0xe1];
            c1.g = lbl_805ae7e4[0xe2];
            c1.b = lbl_805ae7e4[0xe3];
            c1.a = lbl_805ae7e4[0xe4];
            GXSetTevColor(1, c1);
            c2.r = lbl_805ae7e4[0xe5];
            c2.g = lbl_805ae7e4[0xe6];
            c2.b = lbl_805ae7e4[0xe7];
            c2.a = lbl_805ae7e4[0xe8];
            GXSetTevColor(2, c2);
            GXSetTevOrder(numTevStages, numTexGens - 1, 0xff, 0xff);
            GXSetTevColorOp(numTevStages, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(numTevStages, 0, 0, 0, 1, 0);
            GXSetTevColorIn(numTevStages, 4, 2, 0, 0xf);
            GXSetTevAlphaIn(numTevStages, 7, 7, 7, 0);
            GXSetTevSwapMode(numTevStages, 0, 0);
            numTevStages++;
        }

        if (*(s32 *)(lbl_805ae7e4 + 0x50) >= 0) {
            void *ovFile = NULL;
            s32 ovIdx;
            f32 scale;
            f32 lightMtx[3][4];
            f32 tmpMtx[3][4];
            EffSubGXColor c1;
            EffSubGXColor c2;
            f32 s7;
            f32 s8;
            u32 gpf;

            func_800615cc(*(s32 *)(lbl_805ae7e4 + 0x50), &ovFile, &ovIdx);
            if (ovFile == NULL) {
                return;
            }
            func_8004cd30(**(void ***)((u8 *)ovFile + 0xa4), 3, ovIdx, (s32)numTexMaps, 1);
            GXSetTexCoordGen2(numTexGens, 0, 0, texMtxId, 0, 0x7d);
            scale = 25.0f / *(f32 *)(lbl_805ae7e4 + 0x54);
            gpf = *(u32 *)(gp + 0x14) & 0x3f;
            s7 = (f32)gpf * 0.015625f + 0.5f;
            s8 = 0.5f - (f32)gpf * 0.015625f;
            if (*(s32 *)(cam + 0x158) == 1) {
                C_MTXLightOrtho(lightMtx,
                                *(f32 *)(cam + 0xf4),
                                *(f32 *)(cam + 0xf0),
                                *(f32 *)(cam + 0xf8),
                                *(f32 *)(cam + 0xfc),
                                (608.0f * scale) / 480.0f,
                                scale,
                                s7,
                                s8);
            } else {
                C_MTXLightPerspective(lightMtx,
                                      *(f32 *)(cam + 0x188),
                                      *(f32 *)(cam + 0x18c),
                                      (608.0f * scale) / 480.0f,
                                      -scale,
                                      s7,
                                      s8);
            }
            PSMTXConcat(lightMtx, mvMtx, tmpMtx);
            GXLoadTexMtxImm(tmpMtx, texMtxId, 0);
            c1.r = lbl_805ae7e4[0x58];
            c1.g = lbl_805ae7e4[0x59];
            c1.b = lbl_805ae7e4[0x5a];
            c1.a = lbl_805ae7e4[0x5b];
            GXSetTevColor(1, c1);
            c2.r = lbl_805ae7e4[0x5c];
            c2.g = lbl_805ae7e4[0x5d];
            c2.b = lbl_805ae7e4[0x5e];
            c2.a = lbl_805ae7e4[0x5f];
            GXSetTevColor(2, c2);
            GXSetTevOrder((u8)numTevStages, numTexGens, numTexMaps, 0xff);
            GXSetTevColorOp((u8)numTevStages, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp((u8)numTevStages, 0, 0, 0, 1, 0);
            GXSetTevColorIn((u8)numTevStages, 2, 4, 8, 0xf);
            GXSetTevAlphaIn((u8)numTevStages, 7, 7, 7, 0);
            GXSetTevSwapMode((u8)numTevStages, 0, 0);
            numTevStages++;
            numTexMaps++;
            numTexGens++;
            texMtxId += 3;
        } else if (*(u32 *)(lbl_805ae7e4 + 0x64) != 0) {
            f32 scale;
            f32 lightMtx[3][4];
            f32 tmpMtx[3][4];
            EffSubGXColor c1;
            EffSubGXColor c2;
            f32 s7;
            f32 s8;

            GXSetTexCoordGen2(numTexGens, 0, 0, texMtxId, 0, 0x7d);
            scale = 25.0f / *(f32 *)(lbl_805ae7e4 + 0x68);
            s7 = 0.5f + *(f32 *)(lbl_805ae7e4 + 0x6c);
            s8 = 0.5f + *(f32 *)(lbl_805ae7e4 + 0x70);
            if (*(s32 *)(cam + 0x158) == 1) {
                C_MTXLightOrtho(lightMtx,
                                *(f32 *)(cam + 0xf4),
                                *(f32 *)(cam + 0xf0),
                                *(f32 *)(cam + 0xf8),
                                *(f32 *)(cam + 0xfc),
                                (608.0f * scale) / 480.0f,
                                scale,
                                s7,
                                s8);
            } else {
                C_MTXLightPerspective(lightMtx,
                                      *(f32 *)(cam + 0x188),
                                      *(f32 *)(cam + 0x18c),
                                      (608.0f * scale) / 480.0f,
                                      -scale,
                                      s7,
                                      s8);
            }
            PSMTXConcat(lightMtx, mvMtx, tmpMtx);
            GXLoadTexMtxImm(tmpMtx, texMtxId, 0);
            EFF_SUB_BIND_TEX(*(u32 *)(lbl_805ae7e4 + 0x64), (s32)numTexMaps);
            c1.r = lbl_805ae7e4[0x58];
            c1.g = lbl_805ae7e4[0x59];
            c1.b = lbl_805ae7e4[0x5a];
            c1.a = lbl_805ae7e4[0x5b];
            GXSetTevColor(1, c1);
            c2.r = lbl_805ae7e4[0x5c];
            c2.g = lbl_805ae7e4[0x5d];
            c2.b = lbl_805ae7e4[0x5e];
            c2.a = lbl_805ae7e4[0x5f];
            GXSetTevColor(2, c2);
            GXSetTevOrder((u8)numTevStages, numTexGens, numTexMaps, 0xff);
            GXSetTevColorOp((u8)numTevStages, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp((u8)numTevStages, 0, 0, 0, 1, 0);
            GXSetTevColorIn((u8)numTevStages, 8, 0xc, 0, 0xf);
            GXSetTevAlphaIn((u8)numTevStages, 7, 7, 7, 0);
            GXSetTevSwapMode((u8)numTevStages, 0, 0);
            numTevStages++;
            numTexMaps++;
            numTexGens++;
            texMtxId += 3;
        } else {
            u8 *copyRec = *(u8 **)(lbl_805ae7e4 + 0x98);
            if (copyRec != NULL) {
                EffSubGXTexObj *tobj = (EffSubGXTexObj *)(copyRec + 4);
                void *texBuf = **(void ***)copyRec;
                f32 lightMtx[3][4];
                f32 tmpMtx[3][4];
                f32 t6 = 0.5f;
                f32 t7 = 0.5f;
                f32 t8 = 0.5f;
                s32 indMode;

                if (copyRec[0x24] == 0) {
                    copyRec[0x24] = 1;
                    GXSetTexCopySrc(0, 0, 0x260, 0x1e0);
                    GXSetTexCopyDst(0x130, 0xf0, 4, 1);
                    GXCopyTex(texBuf, 0);
                    GXPixModeSync();
                    GXInitTexObj(tobj, texBuf, 0x130, 0xf0, 4, 0, 0, 0);
                    GXInitTexObjLOD(tobj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
                }
                GXLoadTexObj((EffSubGXTexObj *)(*(u8 **)(lbl_805ae7e4 + 0x98) + 4), numTexMaps);
                GXSetTexCoordGen2(numTexGens, 0, 0, texMtxId, 0, 0x7d);
                indMode = *(s32 *)(lbl_805ae7e4 + 0x9c);
                switch (indMode) {
                case 3:
                    t7 = 0.5f + 0.01f;
                    break;
                case 4:
                case 5:
                case 6:
                    if (indMode == 6) {
                        t7 = 0.5f + 0.01f;
                        t8 = t7;
                    } else if (indMode == 4) {
                        u32 cnt = *(u32 *)(lbl_805ae7e4 + 0xa0);
                        f32 off = (f32)(cnt & 0xf) * 0.025f + 0.01f;
                        *(u32 *)(lbl_805ae7e4 + 0xa0) = cnt + 1;
                        if (cnt & 1) {
                            t7 = 0.5f + off;
                        } else {
                            t7 = 0.5f - off;
                        }
                    }
                    break;
                default:
                    break;
                }
                if (*(s32 *)(cam + 0x158) == 1) {
                    C_MTXLightOrtho(lightMtx,
                                    *(f32 *)(cam + 0xf4),
                                    *(f32 *)(cam + 0xf0),
                                    *(f32 *)(cam + 0xf8),
                                    *(f32 *)(cam + 0xfc),
                                    t6, t7, 0.5f, t8);
                } else {
                    C_MTXLightPerspective(lightMtx,
                                          *(f32 *)(cam + 0x188),
                                          *(f32 *)(cam + 0x18c),
                                          0.5f, -0.5f, t7, t8);
                }
                PSMTXConcat(lightMtx, mvMtx, tmpMtx);
                GXLoadTexMtxImm(tmpMtx, texMtxId, 0);

                indMode = *(s32 *)(lbl_805ae7e4 + 0x9c);
                switch (indMode) {
                case 0:
                    break;
                case 1:
                    GXSetTevOrder((u8)numTevStages, numTexGens, numTexMaps, 0xff);
                    GXSetTevColorOp((u8)numTevStages, 0, 0, 0, 1, 0);
                    GXSetTevAlphaOp((u8)numTevStages, 0, 0, 0, 1, 0);
                    GXSetTevColorIn((u8)numTevStages, 0xf, 0xd, 0, 8);
                    GXSetTevAlphaIn((u8)numTevStages, 0, 7, 7, 0);
                    GXSetTevSwapMode((u8)numTevStages, 0, 0);
                    numTevStages++;
                    numTexMaps++;
                    numTexGens++;
                    texMtxId += 3;
                    GXSetIndTexMtx(1, (const f32 (*)[3])(tbl + 0x70), -2);
                    GXSetIndTexOrder(0, 0, 0);
                    GXSetIndTexCoordScale(0, 0, 0);
                    GXSetTevIndWarp((u8)(numTevStages - 1), 0, 0, 0, 1);
                    numIndStages = 1;
                    break;
                case 2:
                    GXSetTevOrder((u8)numTevStages, numTexGens, numTexMaps, 0xff);
                    GXSetTevColorOp((u8)numTevStages, 0, 0, 0, 1, 0);
                    GXSetTevAlphaOp((u8)numTevStages, 0, 0, 0, 1, 0);
                    GXSetTevColorIn((u8)numTevStages, 0xf, 0xd, 0, 8);
                    GXSetTevAlphaIn((u8)numTevStages, 0, 7, 7, 0);
                    GXSetTevSwapMode((u8)numTevStages, 0, 0);
                    numTevStages++;
                    numTexGens++;
                    texMtxId += 3;
                    GXSetIndTexMtx(1, (const f32 (*)[3])(tbl + 0x88), -3);
                    EFF_SUB_BIND_TEX(*(u32 *)(lbl_805ae7e4 + 0xf0), (s32)(numTexMaps + 1));
                    GXSetIndTexOrder(0, 0, numTexMaps + 1);
                    GXSetIndTexCoordScale(0, 0, 0);
                    GXSetTevIndWarp((u8)(numTevStages - 1), 0, 1, 0, 1);
                    numIndStages = 1;
                    numTexMaps += 2;
                    break;
                case 8:
                    GXSetTevOrder((u8)numTevStages, numTexGens, numTexMaps, 0xff);
                    GXSetTevColorOp((u8)numTevStages, 0, 0, 0, 1, 0);
                    GXSetTevAlphaOp((u8)numTevStages, 0, 0, 0, 1, 0);
                    GXSetTevColorIn((u8)numTevStages, 0xf, 0xd, 0, 8);
                    GXSetTevAlphaIn((u8)numTevStages, 0, 7, 7, 0);
                    GXSetTevSwapMode((u8)numTevStages, 0, 0);
                    numTevStages++;
                    numTexGens++;
                    GXSetIndTexMtx(1, (const f32 (*)[3])(tbl + 0xa0), 1);
                    EFF_SUB_BIND_TEX(*(u32 *)(lbl_805ae7e4 + 0xf8), (s32)(numTexMaps + 1));
                    GXSetIndTexOrder(0, (u8)numTexGens, numTexMaps + 1);
                    GXSetIndTexCoordScale(0, 0, 0);
                    GXSetTevIndWarp(1, 0, 1, 0, 1);
                    if (*(s32 *)(cam + 0x158) == 1) {
                        tmpMtx[0][3] = 0.003f * (f32)*(u32 *)(gp + 0x14);
                    } else {
                        C_MTXLightPerspective(lightMtx,
                                              *(f32 *)(cam + 0x188),
                                              *(f32 *)(cam + 0x18c),
                                              0.5f, -0.5f, 0.5f,
                                              0.003f * (f32)*(u32 *)(gp + 0x14) + 0.5f);
                        PSMTXConcat(lightMtx, mvMtx, tmpMtx);
                    }
                    GXLoadTexMtxImm(tmpMtx, texMtxId + 3, 0);
                    GXSetTexCoordGen2((u8)numTexGens, 0, 0, texMtxId + 3, 0, 0x7d);
                    numIndStages = 1;
                    numTexGens++;
                    numTexMaps += 2;
                    texMtxId += 6;
                    break;
                case 7:
                    GXSetTevOrder((u8)numTevStages, numTexGens, numTexMaps, 0xff);
                    GXSetTevColorOp((u8)numTevStages, 0, 0, 0, 1, 0);
                    GXSetTevAlphaOp((u8)numTevStages, 0, 0, 0, 1, 0);
                    GXSetTevColorIn((u8)numTevStages, 0xf, 0xd, 0, 8);
                    GXSetTevAlphaIn((u8)numTevStages, 0, 7, 7, 0);
                    GXSetTevSwapMode((u8)numTevStages, 0, 0);
                    numTevStages++;
                    numTexGens++;
                    GXSetIndTexMtx(1, (const f32 (*)[3])(tbl + 0xb8), 1);
                    EFF_SUB_BIND_TEX(*(u32 *)(lbl_805ae7e4 + 0xf4), (s32)(numTexMaps + 1));
                    GXSetIndTexOrder(0, (u8)numTexGens, numTexMaps + 1);
                    GXSetIndTexCoordScale(0, 0, 0);
                    GXSetTevIndWarp((u8)(numTevStages - 1), 0, 1, 0, 1);
                    if (*(s32 *)(cam + 0x158) == 1) {
                        tmpMtx[0][3] = 0.003f * (f32)*(u32 *)(gp + 0x14);
                    } else {
                        C_MTXLightPerspective(lightMtx,
                                              *(f32 *)(cam + 0x188),
                                              *(f32 *)(cam + 0x18c),
                                              0.5f, -0.5f, 0.5f,
                                              0.003f * (f32)*(u32 *)(gp + 0x14) + 0.5f);
                        PSMTXConcat(lightMtx, mvMtx, tmpMtx);
                    }
                    GXLoadTexMtxImm(tmpMtx, texMtxId + 3, 0);
                    GXSetTexCoordGen2((u8)numTexGens, 0, 0, texMtxId + 3, 0, 0x7d);
                    numIndStages = 1;
                    numTexGens++;
                    numTexMaps += 2;
                    texMtxId += 6;
                    break;
                case 3:
                    GXSetTevOrder((u8)numTevStages, numTexGens, numTexMaps, 0xff);
                    GXSetTevColorOp((u8)numTevStages, 0, 0, 0, 1, 0);
                    GXSetTevAlphaOp((u8)numTevStages, 0, 0, 0, 1, 0);
                    GXSetTevColorIn((u8)numTevStages, 0xf, 0xd, 0, 8);
                    GXSetTevAlphaIn((u8)numTevStages, 0, 7, 7, 0);
                    GXSetTevSwapMode((u8)numTevStages, 0, 0);
                    numTevStages++;
                    numTexMaps++;
                    numTexGens++;
                    texMtxId += 3;
                    break;
                case 6:
                    GXSetTevOrder((u8)numTevStages, numTexGens, numTexMaps, 0xff);
                    GXSetTevColorOp((u8)numTevStages, 0, 0, 0, 1, 0);
                    GXSetTevAlphaOp((u8)numTevStages, 0, 0, 0, 1, 0);
                    GXSetTevColorIn((u8)numTevStages, 0xf, 0xf, 0xf, 8);
                    GXSetTevAlphaIn((u8)numTevStages, 0, 7, 7, 0);
                    GXSetTevSwapMode((u8)numTevStages, 0, 0);
                    numTevStages++;
                    numTexMaps++;
                    numTexGens++;
                    texMtxId += 3;
                    break;
                case 4: {
                    u8 prevStage = (u8)(numTevStages - 1);
                    GXSetTevColorIn(prevStage, 0xf, 0xf, 0xf, texHasColor ? 8U : 0xcU);
                    GXSetTevAlphaIn(prevStage, 7, useKAlpha ? 6U : (numChans != 0 ? 5U : 6U), texHasAlpha ? 4U : 6U, 7);
                    if (useKColor) {
                        GXSetTevKColorSel((u8)numTevStages, kColorSel - 1);
                        GXSetTevOrder((u8)numTevStages, numTexGens, numTexMaps, 0xff);
                        GXSetTevColorOp((u8)numTevStages, 0, 0, 0, 1, 0);
                        GXSetTevAlphaOp((u8)numTevStages, 0, 0, 0, 1, 0);
                        GXSetTevColorIn((u8)numTevStages, 8, 0xe, 0, 0xf);
                        GXSetTevAlphaIn((u8)numTevStages, 7, 7, 7, 0);
                    } else {
                        GXSetTevOrder((u8)numTevStages, numTexGens, numTexMaps, numChans != 0 ? 4U : 0xffU);
                        GXSetTevColorOp((u8)numTevStages, 0, 0, 0, 1, 0);
                        GXSetTevAlphaOp((u8)numTevStages, 0, 0, 0, 1, 0);
                        GXSetTevColorIn((u8)numTevStages, 8, numChans != 0 ? 0xaU : 0xcU, 0, 0xf);
                        GXSetTevAlphaIn((u8)numTevStages, 7, 7, 7, 0);
                    }
                    GXSetTevSwapMode((u8)numTevStages, 0, 0);
                    numTevStages++;
                    numTexMaps++;
                    numTexGens++;
                    texMtxId += 3;
                    break;
                }
                case 5: {
                    u8 prevStage = (u8)(numTevStages - 1);
                    GXSetTevColorIn(prevStage, 0xf, 0xf, 0xf, texHasColor ? 8U : 0xcU);
                    GXSetTevAlphaIn(prevStage, 7, useKAlpha ? 6U : (numChans != 0 ? 5U : 6U), texHasAlpha ? 4U : 6U, 7);
                    if (useKColor) {
                        GXSetTevKColorSel((u8)numTevStages, kColorSel - 1);
                        GXSetTevOrder((u8)numTevStages, numTexGens, numTexMaps, 0xff);
                        GXSetTevColorOp((u8)numTevStages, 0, 0, 0, 1, 0);
                        GXSetTevAlphaOp((u8)numTevStages, 0, 0, 0, 1, 0);
                        GXSetTevColorIn((u8)numTevStages, 8, 0xe, 0, 0xf);
                        GXSetTevAlphaIn((u8)numTevStages, 7, 7, 7, 0);
                    } else {
                        GXSetTevOrder((u8)numTevStages, numTexGens, numTexMaps, numChans != 0 ? 4U : 0xffU);
                        GXSetTevColorOp((u8)numTevStages, 0, 0, 0, 1, 0);
                        GXSetTevAlphaOp((u8)numTevStages, 0, 0, 0, 1, 0);
                        GXSetTevColorIn((u8)numTevStages, 8, numChans != 0 ? 0xaU : 0xcU, 0, 0xf);
                        GXSetTevAlphaIn((u8)numTevStages, 7, 7, 7, 0);
                    }
                    GXSetTevSwapMode((u8)numTevStages, 0, 0);
                    numTevStages++;
                    numTexMaps++;
                    numTexGens++;
                    texMtxId += 3;
                    GXSetIndTexMtx(1, (const f32 (*)[3])(tbl + 0xd0), 1);
                    EFF_SUB_BIND_TEX(*(u32 *)(lbl_805ae7e4 + 0xf4), (s32)(numTexMaps + 1));
                    GXSetIndTexOrder(0, (u8)numTexGens, numTexMaps + 1);
                    GXSetIndTexCoordScale(0, 0, 0);
                    GXSetTevIndWarp((u8)(numTevStages - 1), 0, 1, 0, 1);
                    if (*(s32 *)(cam + 0x158) == 1) {
                        tmpMtx[0][3] = 0.003f * (f32)*(u32 *)(gp + 0x14);
                    } else {
                        C_MTXLightPerspective(lightMtx,
                                              *(f32 *)(cam + 0x188),
                                              *(f32 *)(cam + 0x18c),
                                              0.5f, -0.5f, 0.5f,
                                              0.003f * (f32)*(u32 *)(gp + 0x14) + 0.5f);
                        PSMTXConcat(lightMtx, mvMtx, tmpMtx);
                    }
                    GXLoadTexMtxImm(tmpMtx, texMtxId + 3, 0);
                    GXSetTexCoordGen2((u8)numTexGens, 0, 0, texMtxId + 3, 0, 0x7d);
                    numIndStages = 1;
                    numTexGens++;
                    numTexMaps += 2;
                    texMtxId += 6;
                    break;
                }
                }
            }
        }

        if (mat[8] != 0 && (vtxFlags & 2)) {
            u8 kVal = (u8)(((u32)(u8)vis * (u32)(lbl_805ae7e4[0x8f] + 1)) >> 8);
            EffSubGXColor kc;
            struct {
                void *camMtx;
                void *mtx;
                void *mvMtx;
                f32 f1;
                f32 f2;
                f32 f3;
            } rimParams;

            GXSetTevKColorSel((u8)numTevStages, kColorSel);
            GXSetTevKAlphaSel((u8)numTevStages, kAlphaSel);
            kc.r = kVal;
            kc.g = kVal;
            kc.b = kVal;
            kc.a = kVal;
            GXSetTevKColor(kColorId, kc);
            GXSetTevOrder((u8)numTevStages, (u8)numTexGens, numTexMaps, 0xff);
            GXSetTevColorOp((u8)numTevStages, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp((u8)numTevStages, 0, 0, 0, 1, 0);
            GXSetTevSwapMode((u8)numTevStages, 0, 0);
            GXSetTevColorIn((u8)numTevStages, 0xf, 9, 0xe, 0);
            GXSetTevAlphaIn((u8)numTevStages, 7, 4, 6, 0);
            if (blendMode == 5) {
                rimParams.f1 = 0.045f;
                rimParams.f2 = 135.0f;
            } else {
                rimParams.f1 = 0.1f;
                rimParams.f2 = 45.0f;
            }
            rimParams.f3 = 45.0f;
            rimParams.camMtx = (u8 *)camGetCurPtr() + 0x54;
            rimParams.mtx = mtx;
            rimParams.mvMtx = mvMtx;
            EFF_SUB_BIND_TEX(*(u32 *)(lbl_805ae7e4 + 0xec), (s32)numTexMaps);
            GXSetTexCoordGen2((u8)numTexGens, 1, 1, texMtxId, 0, 0x7d);
            func_8005b60c(&rimParams, 3, (s32)texMtxId, 0x40, 1);
            numTevStages++;
            numTexMaps++;
            numTexGens++;
            texMtxId += 3;
        }

        if (lbl_805ae7e4[0x74] != 0) {
            u8 *wp = lbl_805ae7e4;
            f32 m[3][4];
            f32 sx = 1.0f / (1.1428572f * *(f32 *)(wp + 0x80));
            f32 sy = 1.0f / (1.1428572f * *(f32 *)(wp + 0x84));
            m[0][0] = sx;
            m[0][1] = 0.0f;
            m[0][2] = 0.0f;
            m[0][3] = -sx * *(f32 *)(wp + 0x78) + 0.5f;
            m[1][0] = 0.0f;
            m[1][1] = sy;
            m[1][2] = 0.0f;
            m[1][3] = -sy * *(f32 *)(wp + 0x7c) + 0.5f;
            m[2][0] = 0.0f;
            m[2][1] = 0.0f;
            m[2][2] = 0.0f;
            m[2][3] = 1.0f;
            PSMTXConcat(m, mtx, m);
            GXLoadTexMtxImm(m, texMtxId, 0);
            GXSetTexCoordGen2((u8)numTexGens, 0, 0, texMtxId, 0, 0x7d);
            EFF_SUB_BIND_TEX_CD30(*(u32 *)(lbl_805ae7e4 + 0xfc), (s32)numTexMaps);
            GXSetTevOrder((u8)numTevStages, (u8)numTexGens, numTexMaps, 0xff);
            GXSetTevColorOp((u8)numTevStages, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp((u8)numTevStages, 0, 0, 0, 1, 0);
            GXSetTevSwapMode((u8)numTevStages, 0, 0);
            GXSetTevColorIn((u8)numTevStages, 0xf, 0xf, 0xf, 0);
            GXSetTevAlphaIn((u8)numTevStages, 7, 4, 0, 7);
            numTevStages++;
            numTexGens++;
        }

        if (blendMode == 5 || blendMode == 6) {
            GXSetTevOrder((u8)numTevStages, 0xff, 0xff, 0xff);
            GXSetTevColorOp((u8)numTevStages, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp((u8)numTevStages, 0, 0, 0, 1, 0);
            GXSetTevSwapMode((u8)numTevStages, 0, 0);
            GXSetTevColorIn((u8)numTevStages, 0xf, 0, 1, 0xf);
            GXSetTevAlphaIn((u8)numTevStages, 7, 7, 7, 0);
            numTevStages++;
        }

        GXSetNumTexGens((u8)numTexGens);
        GXSetNumTevStages((u8)numTevStages);
        GXSetNumChans((u8)numChans);
        GXSetNumIndStages((u8)numIndStages);
        GXCallDisplayList(dl + 0x20, *(u32 *)dl);
        if (numIndStages != 0) {
            GXSetTevDirect(0);
            GXSetTevDirect(1);
            GXSetTevDirect(2);
            GXSetTevDirect(3);
            GXSetTevDirect(4);
            GXSetNumIndStages(0);
        }
    }
}
#pragma dont_inline reset

#ifdef __cplusplus
}
#endif
