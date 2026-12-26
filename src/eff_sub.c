#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

extern u8 *lbl_805ae7e4;
extern u16 lbl_805ae7e0;
extern void PSMTXScale(void *m, f32 sx, f32 sy, f32 sz);
extern void PSMTXConcat(void *a, void *b, void *ab);
extern void func_8005f1a8(void *a, s16 b, s16 c, void *mtx, s32 d, s32 e, f32 f);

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
    u8 *wp = lbl_805ae7e4;
    s32 i = 0;
    if (*(u32 *)(wp + 0xa8) != 0 && *(u32 *)(wp + 0xa4) == *(u32 *)(wp + 0xd0)) {
        return wp + i * 0x2c + 0xa8;
    }
    i = 0;
    if (*(u32 *)(wp + 0xa8) == 0) {
        *(u32 *)(lbl_805ae7e4 + i * 0x2c + 0xa8) = *(u32 *)(lbl_805ae7e4 + 0xd4);
        lbl_805ae7e4[i * 0x2c + 0xcc] = 0;
        *(u32 *)(lbl_805ae7e4 + i * 0x2c + 0xd0) = *(u32 *)(lbl_805ae7e4 + 0xa4);
        return lbl_805ae7e4 + i * 0x2c + 0xa8;
    }
    return wp + 0xa8;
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
        if (*(u32 *)(lbl_805ae7e4 + 0x20) != 0 && *(u32 *)(lbl_805ae7e4 + 0x24) != 0) {
            return 1;
        }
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
    u32 i;
    u8 *dat = *(u8 **)(*(u8 **)(*(u8 **)(wp + 0x10) + 0xa4) + 0);
    u32 count = (*(u32 *)(dat + 4) - *(u32 *)dat) / 0x2cU;
    for (i = 0; i < count; i++) {
        u8 *d = *(u8 **)(*(u8 **)(*(u8 **)(wp + 0x10) + 0xa4) + 0);
        u8 *entry = *(u8 **)d + i * 0x2c;
        const char *ename = (i == 0) ? (const char *)(entry + 4) : (const char *)entry;
        if (strcmp(ename, name1) == 0) {
            u32 subCount = *(u32 *)(entry + 0x24);
            if (name2 == NULL) {
                return (s32)((i << 16) | 0xffffU);
            }
            {
                u32 j;
                for (j = 0; j < subCount; j++) {
                    u8 *sub = *(u8 **)(d + 4) + (*(u32 *)(*(u8 **)d + i * 0x2c + 0x20) + j) * 0x14;
                    if (strcmp((const char *)sub, name2) == 0) {
                        return (s32)((i << 16) | j);
                    }
                }
            }
        }
    }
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
    return -1;
}

u32 func_8006002c(u8 *dat, s32 baseIdx, s32 nodeIdx, s32 val) {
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
                u32 res = func_8006002c(dat, (s16)baseIdx, (s16)nodeIdx, val);
                if (res != 0) {
                    return res | highBit;
                }
                return 0;
            }
        }
    } else {
        u8 *sub = *(u8 **)(dat + 4) + (*(u32 *)(grp + 0x20) + subIdx) * 0x14;
        u16 nodeIdx = *(u16 *)(sub + 0x10);
        if (nodeIdx == 0xffffU) {
            return 0;
        }
        {
            u32 res = func_8006002c(dat, (s16)baseIdx, (s16)nodeIdx, val);
            if ((highBit | res) != 0) {
                return res | highBit;
            }
            return 0;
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
        if (t < 0.0f) {
            t = 0.0f;
        }
        if (t > 1.0f) {
            t = 1.0f;
        }
        {
            EffSubColor a = {0, 0, 0, 255};
            a.r = (u8)(184.0f * t + 13.0f * (1.0f - t));
            a.g = (u8)(112.0f * t + 98.0f * (1.0f - t));
            a.b = (u8)(193.0f * t + 150.0f * (1.0f - t));
            *c1 = a;
        }
        {
            EffSubColor b = {0, 0, 0, 255};
            b.r = (u8)(113.0f * t + 8.0f * (1.0f - t));
            b.g = (u8)(69.0f * t + 64.0f * (1.0f - t));
            b.b = (u8)(121.0f * t + 91.0f * (1.0f - t));
            *c2 = b;
        }
    } else {
        EffSubColor a = {255, 255, 255, 255};
        *c1 = a;
        { EffSubColor b = {128, 128, 160, 255}; *c2 = b; }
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
void func_8005f1a8(void *datPtr, s16 baseIdx, s16 nodeIdx, void *mtx, s32 vis, s32 flipFlag, f32 time) {
    u8 *dat = (u8 *)datPtr;
    u8 *node = *(u8 **)(dat + 0x24) + (baseIdx + nodeIdx) * 0x14;
    f32 outMtx[12];
    s32 visOut;

    if (vis == 0) {
        return;
    }

    visOut = *(u8 *)(node + 0xe);
    if (*(s16 *)(node + 0x12) != 0 || *(u8 *)(node + 0xf) != 0) {
        f32 trs[10];
        s32 i;
        f32 tMtx[12], rMtx[12], sMtx[12], tmpMtx[12];
        f32 *localMtx;
        u32 flags;
        f32 *pos = (f32 *)(*(u8 **)(dat + 0x30) + *(s16 *)(node + 0x8) * 0xc);
        f32 *rot = (f32 *)(*(u8 **)(dat + 0x30) + *(s16 *)(node + 0xa) * 0xc);
        f32 *scl = (f32 *)(*(u8 **)(dat + 0x30) + *(s16 *)(node + 0xc) * 0xc);
        u8 *ch = *(u8 **)(dat + 0x28) + *(s16 *)(node + 0x10) * 8;

        trs[0] = pos[0];
        trs[1] = pos[1];
        trs[2] = pos[2];
        trs[3] = rot[0];
        trs[4] = rot[1];
        trs[5] = rot[2];
        trs[6] = scl[0];
        trs[7] = scl[1];
        trs[8] = scl[2];
        trs[9] = (f32)*(u8 *)(node + 0xe);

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
                t = (f32)((u32)t % len);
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
                u32 k = (u32)rel;
                u32 dst = *(u32 *)ch;
                if (isByte == 0) {
                    trs[dst] = *(f32 *)(track + 0xc + k * 4);
                } else {
                    trs[dst] = (f32)*(u8 *)(track + 0xc + k);
                }
            }
        }

        if (*(u8 *)(node + 0xf) != 0) {
            trs[4] -= *(f32 *)(camGetPtr(camGetCurNo()) + 0x180);
        }

        flags = 0;
        if (trs[0] != 0.0f || trs[1] != 0.0f || trs[2] != 0.0f) {
            PSMTXTrans(tMtx, trs[0], trs[1], trs[2]);
            flags |= 1;
        }
        PSMTXIdentity(rMtx);
        if (trs[5] != 0.0f) {
            PSMTXRotRad(tmpMtx, 'z', 0.01745329238474369f * trs[5]);
            PSMTXConcat(rMtx, tmpMtx, rMtx);
            flags |= 4;
        }
        if (trs[4] != 0.0f) {
            PSMTXRotRad(tmpMtx, 'y', 0.01745329238474369f * trs[4]);
            PSMTXConcat(rMtx, tmpMtx, rMtx);
            flags |= 4;
        }
        if (trs[3] != 0.0f) {
            PSMTXRotRad(tmpMtx, 'x', 0.01745329238474369f * trs[3]);
            PSMTXConcat(rMtx, tmpMtx, rMtx);
            flags |= 4;
        }
        if (trs[6] != 1.0f || trs[7] != 1.0f || trs[8] != 1.0f) {
            PSMTXScale(sMtx, trs[6], trs[7], trs[8]);
            flags |= 2;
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
            flipFlag = !flipFlag;
        }
        if (trs[7] < 0.0f) {
            flipFlag = !flipFlag;
        }
        if (trs[8] < 0.0f) {
            flipFlag = !flipFlag;
        }
    } else {
        f32 *scl = (f32 *)(*(u8 **)(dat + 0x30) + *(s16 *)(node + 0xc) * 0xc);
        if (scl[0] < 0.0f) {
            flipFlag = !flipFlag;
        }
        if (scl[1] < 0.0f) {
            flipFlag = !flipFlag;
        }
        if (scl[2] < 0.0f) {
            flipFlag = !flipFlag;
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

#ifdef __cplusplus
}
#endif
