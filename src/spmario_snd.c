extern void * gp;
extern void * lbl_805aea18;
#include <common.h>
#include <wii/mtx.h>

#ifdef __cplusplus
extern "C" {
#endif
extern s32 strcmp(const char *, const char *);

typedef struct SndBgmPlayer {
    const char ** bgmEntry; /* 0x00 */
    void * soundHandle;     /* 0x04 */
    u8 field_0x08;          /* 0x08 */
    u8 pan;                 /* 0x09 */
    u8 pad_0a[0x18 - 0x0a]; /* 0x0a */
    s16 fadeState1;         /* 0x18 */
    s16 fadeCur1;           /* 0x1a */
    s16 fadeTarget1;        /* 0x1c */
    s16 fadeStep1;          /* 0x1e */
    s16 fadeState2;         /* 0x20 */
    s16 fadeCur2;           /* 0x22 */
    s16 fadeTarget2;        /* 0x24 */
    s16 fadeStep2;          /* 0x26 */
} SndBgmPlayer; /* 0x28 */

typedef struct SndSfxPlayer {
    const char ** sfxEntry; /* 0x00 */
    void * soundHandle1;    /* 0x04 */
    void * soundHandle2;    /* 0x08 */
    u8 vol;                 /* 0x0c */
    u8 pad_0d[0x12 - 0x0d];
    s16 delay;              /* 0x12 */
    s16 pitch;              /* 0x14 */
    u8 pad_16[0x1c - 0x16];
    u16 id;                 /* 0x1c */
    u16 flags;              /* 0x1e */
    Vec3 pos;               /* 0x20 */
    u8 pad_2c[0x34 - 0x2c];
    s16 fadeState;          /* 0x34 */
    s16 fadeCur;            /* 0x36 */
    s16 fadeTarget;         /* 0x38 */
    s16 fadeStep;           /* 0x3a */
} SndSfxPlayer; /* 0x3c */

typedef struct SndEnvPlayer {
    void * entry;           /* 0x00 */
    u8 pad_04[0x09 - 0x04];
    u8 group;               /* 0x09 */
    u8 pad_0a[0x14 - 0x0a];
    s16 fadeState1;         /* 0x14 */
    s16 fadeCur1;           /* 0x16 */
    s16 fadeTarget1;        /* 0x18 */
    s16 fadeStep1;          /* 0x1a */
    s16 fadeState2;         /* 0x1c */
    s16 fadeCur2;           /* 0x1e */
    s16 fadeTarget2;        /* 0x20 */
    s16 fadeStep2;          /* 0x22 */
    u8 pad_24[0x34 - 0x24];
} SndEnvPlayer; /* 0x34 */

typedef struct SpsndWork {
    void * buf;             /* 0x00 */
    char * bufCur;          /* 0x04 */
    char * bufEnd;          /* 0x08 */
    Vec3 listenerDir;       /* 0x0c */
    Vec3 listenerPos;       /* 0x18 */
    f32 listenerDist;       /* 0x24 */
    u8 pad_28[0x40 - 0x28];
    s16 unk_40;             /* 0x40 */
    s16 unk_42;             /* 0x42 */
    s16 unk_44;             /* 0x44 */
    s16 unk_46;             /* 0x46 */
    u8 pad_48[0x4a - 0x48];
    s16 unk_4a;             /* 0x4a */
    s16 unk_4c;             /* 0x4c */
    u8 pad_4e[0x50 - 0x4e];
    s16 unk_50;             /* 0x50 */
    s16 unk_52;             /* 0x52 */
    s16 unk_54;             /* 0x54 */
    s16 unk_56;             /* 0x56 */
    s16 unk_58;             /* 0x58 */
    s16 unk_5a;             /* 0x5a */
    s16 unk_5c;             /* 0x5c */
    s16 unk_5e;             /* 0x5e */
    u8 pad_60[0x68 - 0x60];
    u16 unk_68;             /* 0x68 */
    u16 unk_6a;             /* 0x6a */
    u16 flags;              /* 0x6c */
    u8 pad_6e;              /* 0x6e */
    u8 reverbMode;          /* 0x6f */
} SpsndWork; /* 0x70 */

typedef struct SndRaw16 { u32 w[4]; } SndRaw16;
static u8 sDtorArc[0x00c];
static u8 sArc[0x18c];
static u8 sDtorPlayer[0x010];
static u8 sPlayer[0x0e0];
static u8 sDtorHeap[0x00c];
static u8 sHeap[0x02c];
static u8 sDtorBgm[0x010];
static SndBgmPlayer sBgmPlayers[3];
static u8 sDtorSfx[0x010];
static SndSfxPlayer sSfxPlayers[32];
static SndEnvPlayer sEnvPlayers[10];
static SpsndWork sWork;
static u8 sDtorStrm[0x010];
static u8 sStrm[0x210];
static u8 sThread[0x318];
static u8 sThreadStack[0x1000];

extern u8 lbl_80532eb8[];
extern SndBgmPlayer lbl_80532fe0[3];
extern SndSfxPlayer lbl_80533068[32];
extern SndEnvPlayer lbl_805337e8[10];
extern u8 lbl_805339f0[];
extern void * lbl_805aea1c;
extern char * lbl_805aea24;

extern s32 spsndBGMOn_f_d(u32 flags, const char * name, s32 fadeMsec);
extern bool spsndBGMOff_f_d(s32 player, u32 fadeoutTime);
extern s32 func_8023cab4(s32 player, s32 fadeMsec);
extern s32 func_8023cc9c(s32 player, s32 fadeMsec);
extern s32 spsndENVOn_f_d(u32 a, const char * b, s32 c);
extern bool func_8023db5c(s32 player, s32 fadeMsec);
extern u32 _spsndSFXOn(const char * name, Vec3 * position, u32 param_3);
extern s32 __spsndSFXOn(const char * name, s8 volume, s8 pan, s32 delay, Vec3 * position, u32 param_6);
extern void __destroy_arr(void * arr, void (*dtor)(void *, s32), u32 elemSize, u32 count);
extern void * func_8023e2ac(void *, s32);
extern void * func_8023e334(void *, s32);
extern void * bsearch(const void * key, const void * base, u32 num, u32 size, s32 (*cmp)(const void *, const void *));
extern void func_8023b38c(u32 player, u32 fadeMsec);
extern void spsndBGMMain(void);
extern void spsndSFXMain(void);
extern void spsndENVMain(void);
extern void func_80304b68(void *);
extern void * func_802f4d0c(void);
extern void func_802f5d64(void);
extern void func_80307930(void);
extern s32 OSDisableInterrupts(void);
extern void AIRegisterDMACallback(void *);
extern void AXQuit(void);
extern void OSRestoreInterrupts(s32);
extern void * func_802ff5b8(void);
extern void * func_802ff650(void *, s32);
extern void func_802fecb8(void *, s32);
extern void func_802fed7c(void *, s32);
extern u8 lbl_80532d10[];
extern char lbl_80533c00[];
extern void * func_80304f00(void *, s32);
extern void func_803064c8(void *, s32, s32);
extern void func_802f58dc(void *, s32, s32);

/* Forward prototypes */
s32 spsndBGMOn_f_d_alt(u32 flags, const char * name, s32 fadeMsec);
bool spsndBGMOff_f_d_alt(s32 player, u32 fadeoutTime);
s32 func_8023cc98(s32 player, s32 fadeMsec);
s32 func_8023ce1c(s32 player, s32 fadeMsec);
s32 spsndENVOn(u32 a, const char * b, s32 c);
bool func_8023dc90(s32 player, s32 fadeMsec);
u32 spsndSFXOn_3D(const char * name, Vec3 * position);
s32 spsndBGMOn(u32 flags, const char * name);
bool spsndBGMOff(s32 player);
s32 func_8023cc90(s32 player);
bool func_8023dc88(s32 player);
void func_8023e2a0(SndBgmPlayer * p);
void spsndSetSFXReverbMode(u8 mode);
u16 spsndGetFlag(void);
void func_8023e324(SndSfxPlayer * p);
void spsndSetFlag(u16 flags);
void spsndClearFlag(u16 flags);
s32 spsndSFXOn(const char * name);
s32 spsndSFXOnVol(const char * name, s8 volume);
s32 spsndSFXOn_UnkEffect(const char * name, u32 param);
void func_8023e308(void);
void __arraydtor_spsndSfxPlayers(void);
s32 func_80237a10(const void * a, const void * b);
void * spsndGetSFXEntry(const char * name);
s32 spsndCheckBgmPlaying(s32 player);
void func_8023d1f8(s32 player, u8 val);
const char * spsndGetBgmName(s32 player);
s32 func_80237b94(const void * a, const void * b);
void spsndSetPosDirListener(Vec3 * pos, Vec3 * dir, f32 f);
void spsndSFX_vol(u32 handle, u8 vol);
void func_80238868(u32 fadeMsec);
void spsndMain(void);
void spsndSFX_flagOn(u32 handle, u16 flag);
void spsndSFX_flagOff(u32 handle, u16 flag);
void spsndExit(void);
void spsndSetSfxPlayerPos(u32 handle, Vec3 * pos);
void spsndSFX_pit(u32 handle, s32 pitch);
s32 spsndSFX_chk(u32 handle);
void func_8023824c(s32 a, s32 b);
void func_80238804(void);
s32 spsndSFX_chkName(const char * name);
void func_8023872c(void);
s32 spsndSFX_getIdPlayingName(const char * name);
void spsndSFX_delay(u32 handle, s32 delayMsec);
s32 func_80237ae8(void);
void spsndPause(void);
void func_8023cf14(s32 player, s32 fadeMsec);
void func_8023d0dc(s32 player, s32 fadeMsec);
void func_8023b77c(s32 fadeMsec);
void func_8023b974(u32 handle, s32 fadeMsec);
void func_8023dda4(u8 group, s32 fadeMsec);
void func_8023dfa0(u8 group, s32 fadeMsec);
void func_8023ce20(s32 player, s32 vol, s32 fadeMsec);
void func_8023cfe8(s32 player, s32 vol, s32 fadeMsec);
void func_8023b680(s32 vol, s32 fadeMsec);

s32 spsndBGMOn_f_d_alt(u32 flags, const char * name, s32 fadeMsec) {
    return spsndBGMOn_f_d(flags, name, fadeMsec);
}

bool spsndBGMOff_f_d_alt(s32 player, u32 fadeoutTime) {
    return spsndBGMOff_f_d(player, fadeoutTime);
}

s32 func_8023cc98(s32 player, s32 fadeMsec) {
    return func_8023cab4(player, fadeMsec);
}

s32 func_8023ce1c(s32 player, s32 fadeMsec) {
    return func_8023cc9c(player, fadeMsec);
}

s32 spsndENVOn(u32 a, const char * b, s32 c) {
    return spsndENVOn_f_d(a, b, c);
}

bool func_8023dc90(s32 player, s32 fadeMsec) {
    return func_8023db5c(player, fadeMsec);
}

u32 spsndSFXOn_3D(const char * name, Vec3 * position) {
    return _spsndSFXOn(name, position, 0);
}

s32 spsndBGMOn(u32 flags, const char * name) {
    return spsndBGMOn_f_d(flags, name, 100);
}

bool spsndBGMOff(s32 player) {
    return spsndBGMOff_f_d(player, 100);
}

s32 func_8023cc90(s32 player) {
    return func_8023cab4(player, 100);
}

bool func_8023dc88(s32 player) {
    return func_8023db5c(player, 100);
}

void func_8023e2a0(SndBgmPlayer * p) {
    p->soundHandle = NULL;
}

void spsndSetSFXReverbMode(u8 mode) {
    lbl_805339f0[0x6f] = mode;
}

u16 spsndGetFlag(void) {
    return *(u16 *)(lbl_805339f0 + 0x6c);
}

void func_8023e324(SndSfxPlayer * p) {
    p->soundHandle1 = NULL;
    p->soundHandle2 = NULL;
}

void spsndSetFlag(u16 flags) {
    *(u16 *)(lbl_805339f0 + 0x6c) |= flags;
}

void spsndClearFlag(u16 flags) {
    *(u16 *)(lbl_805339f0 + 0x6c) &= ~flags;
}

s32 spsndSFXOn(const char * name) {
    return __spsndSFXOn(name, -1, -1, 0, NULL, 0);
}

s32 spsndSFXOnVol(const char * name, s8 volume) {
    return __spsndSFXOn(name, volume, -1, 0, NULL, 0);
}

s32 spsndSFXOn_UnkEffect(const char * name, u32 param) {
    return __spsndSFXOn(name, -1, -1, 0, NULL, param);
}

void func_8023e308(void) {
    __destroy_arr(lbl_80532fe0, (void (*)(void *, s32))func_8023e2ac, sizeof(SndBgmPlayer), 3);
}

void __arraydtor_spsndSfxPlayers(void) {
    __destroy_arr(lbl_80533068, (void (*)(void *, s32))func_8023e334, sizeof(SndSfxPlayer), 32);
}

s32 func_80237a10(const void * a, const void * b) {
    s32 r = strcmp((const char *)a, *(const char * const *)b);
    if (r > 0) {
        return 1;
    }
    if (r < 0) {
        return -1;
    }
    return 0;
}

void * spsndGetSFXEntry(const char * name) {
    return bsearch(name, lbl_805aea1c, *(u16 *)(lbl_805339f0 + 0x62), 0x14, func_80237a10);
}

s32 spsndCheckBgmPlaying(s32 player) {
    return lbl_80532fe0[player].bgmEntry != NULL;
}

void func_8023d1f8(s32 player, u8 val) {
    SndBgmPlayer * p = &lbl_80532fe0[player];
    if (p->bgmEntry != NULL) {
        p->field_0x08 = val;
    }
}

const char * spsndGetBgmName(s32 player) {
    const char ** e = lbl_80532fe0[player].bgmEntry;
    if (e == NULL) {
        return NULL;
    }
    return *e;
}

s32 func_80237b94(const void * a, const void * b) {
    s32 r = strcmp(*(const char * const *)a, *(const char * const *)b);
    if (r > 0) {
        return 1;
    }
    if (r < 0) {
        return -1;
    }
    return 0;
}

void spsndSetPosDirListener(Vec3 * pos, Vec3 * dir, f32 f) {
    *(Vec3 *)(lbl_805339f0 + 0x18) = *pos;
    *(Vec3 *)(lbl_805339f0 + 0x0c) = *dir;
    *(f32 *)(lbl_805339f0 + 0x24) = f;
}

void spsndSFX_vol(u32 handle, u8 vol) {
    SndSfxPlayer * p;
    u32 hi;
    if (handle == 0xffffffffu) {
        return;
    }
    p = &lbl_80533068[handle & 0xffff];
    if (p->sfxEntry == NULL) {
        return;
    }
    hi = handle >> 16;
    if (hi != 0xffff && p->id != hi) {
        return;
    }
    p->vol = vol;
}

void func_80238868(u32 fadeMsec) {
    s32 i;
    for (i = 0; i < 32; i++) {
        func_8023b38c(i | 0xffff0000u, fadeMsec);
    }
}

void spsndMain(void) {
    u16 f = *(u16 *)(lbl_805339f0 + 0x6c);
    if (f & 8) {
        if (!(f & 0x800)) {
            spsndBGMMain();
            spsndSFXMain();
            spsndENVMain();
        }
        func_80304b68(lbl_80532eb8);
    }
}

void spsndSFX_flagOn(u32 handle, u16 flag) {
    SndSfxPlayer * p;
    u32 hi;
    if (handle == 0xffffffffu) {
        return;
    }
    p = &lbl_80533068[handle & 0xffff];
    if (p->sfxEntry == NULL) {
        return;
    }
    hi = handle >> 16;
    if (hi != 0xffff && p->id != hi) {
        return;
    }
    p->flags |= flag;
}

void spsndSFX_flagOff(u32 handle, u16 flag) {
    SndSfxPlayer * p;
    u32 hi;
    if (handle == 0xffffffffu) {
        return;
    }
    p = &lbl_80533068[handle & 0xffff];
    if (p->sfxEntry == NULL) {
        return;
    }
    hi = handle >> 16;
    if (hi != 0xffff && p->id != hi) {
        return;
    }
    p->flags &= ~flag;
}

void spsndExit(void) {
    s32 intr;
    func_802f4d0c();
    func_802f5d64();
    func_80307930();
    intr = OSDisableInterrupts() != 0;
    AIRegisterDMACallback(NULL);
    AXQuit();
    OSRestoreInterrupts(intr);
}

void spsndSetSfxPlayerPos(u32 handle, Vec3 * pos) {
    SndSfxPlayer * p;
    u32 hi;
    if (handle == 0xffffffffu) {
        return;
    }
    p = &lbl_80533068[handle & 0xffff];
    if (p->sfxEntry == NULL) {
        return;
    }
    hi = handle >> 16;
    if (hi != 0xffff && p->id != hi) {
        return;
    }
    p->pos = *pos;
}

void spsndSFX_pit(u32 handle, s32 pitch) {
    SndSfxPlayer * p;
    u32 hi;
    if (handle == 0xffffffffu) {
        return;
    }
    p = &lbl_80533068[handle & 0xffff];
    if (p->sfxEntry == NULL) {
        return;
    }
    hi = handle >> 16;
    if (hi != 0xffff && p->id != hi) {
        return;
    }
    if (pitch <= -0x2000) {
        pitch = -0x1fff;
    }
    if (pitch >= 0x2000) {
        pitch = 0x1fff;
    }
    p->pitch = (s16)pitch;
}

s32 spsndSFX_chk(u32 handle) {
    SndSfxPlayer * p;
    u32 hi;
    if (handle == 0xffffffffu) {
        return 0;
    }
    p = &lbl_80533068[handle & 0xffff];
    if (p->sfxEntry == NULL) {
        return 0;
    }
    hi = handle >> 16;
    if (hi != 0xffff && p->id != hi) {
        return 0;
    }
    return 1;
}

void func_8023824c(s32 a, s32 b) {
    if (b == 0) {
        func_802fecb8(func_802ff650(func_802ff5b8(), a), 0);
    } else if (b == -1) {
        func_802fed7c(func_802ff650(func_802ff5b8(), a), 0);
    }
}

void func_80238804(void) {
    lbl_805339f0[0x6f] = 0;
    func_8023db5c(0, 500);
    func_8023db5c(1, 500);
    func_8023db5c(2, 500);
    *(u16 *)(lbl_805339f0 + 0x6c) &= ~0x07f0;
}

s32 spsndSFX_chkName(const char * name) {
    SndSfxPlayer * p = lbl_80533068;
    s32 i;
    for (i = 0; i < 32; i++, p++) {
        if (p->sfxEntry != NULL && strcmp(name, *p->sfxEntry) == 0) {
            return 1;
        }
    }
    return 0;
}

void func_8023872c(void) {
    s32 i;
    spsndBGMOff_f_d(0, 500);
    spsndBGMOff_f_d(1, 500);
    spsndBGMOff_f_d(2, 500);
    func_8023db5c(0, 500);
    func_8023db5c(1, 500);
    func_8023db5c(2, 500);
    for (i = 0; i < 32; i++) {
        func_8023b38c(i | 0xffff0000u, 500);
    }
}

s32 spsndSFX_getIdPlayingName(const char * name) {
    SndSfxPlayer * p = lbl_80533068;
    s32 i;
    for (i = 0; i < 32; i++, p++) {
        if (p->sfxEntry != NULL && strcmp(name, *p->sfxEntry) == 0) {
            return (p->id << 16) | i;
        }
    }
    return -1;
}

void spsndSFX_delay(u32 handle, s32 delayMsec) {
    SndSfxPlayer * p;
    u32 hi;
    if (handle == 0xffffffffu) {
        return;
    }
    p = &lbl_80533068[handle & 0xffff];
    if (p->sfxEntry == NULL) {
        return;
    }
    hi = handle >> 16;
    if (hi != 0xffff && p->id != hi) {
        return;
    }
    p->delay = (s16)((f32)delayMsec / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4)));
}

s32 func_80237ae8(void) {
    s32 val;
    s32 sign;
    sign = 1;
    val = 0;
    while (*(u8 *)lbl_805aea24 == ' ' || *(u8 *)lbl_805aea24 == 0xdU || *(u8 *)lbl_805aea24 == 0xaU) {
        lbl_805aea24++;
    }
    if (*(u8 *)lbl_805aea24 == '-') {
        lbl_805aea24++;
        sign = -1;
    }
    while (*(u8 *)lbl_805aea24 != 0xaU && *(u8 *)lbl_805aea24 != 0x1a && *(u8 *)lbl_805aea24 != ',') {
        s32 d = (s32)*(u8 *)lbl_805aea24++ - '0';
        if (d >= 0 && d <= 9) {
            val = d + val * 10;
        }
    }
    lbl_805aea24++;
    return val * sign;
}

void spsndPause(void) {
    u32 i;
    for (i = 0; i < *(u32 *)(lbl_80532eb8 + 0x30); i++) {
        func_803064c8(func_80304f00(lbl_80532eb8, (s32)i), 1, 18);
    }
    func_802f58dc(func_802f4d0c(), 0, 250);
    func_802f58dc(func_802f4d0c(), 1, 250);
    func_802f58dc(func_802f4d0c(), 2, 250);
    *(u16 *)(lbl_805339f0 + 0x6c) |= 0x800;
}

void func_8023cf14(s32 player, s32 fadeMsec) {
    SndBgmPlayer * p = &lbl_80532fe0[player];
    if (p->bgmEntry == NULL) {
        return;
    }
    if (p->fadeState1 == 0) {
        return;
    }
    p->fadeState1 = 1;
    p->fadeTarget1 = 0x6400;
    p->fadeStep1 = (s16)((f32)(0x6400 - p->fadeCur1) / ((f32)(s32)fadeMsec / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
    if (p->fadeStep1 <= 0) {
        p->fadeStep1 = 0;
        p->fadeCur1 = p->fadeTarget1;
    }
}

void func_8023d0dc(s32 player, s32 fadeMsec) {
    SndBgmPlayer * p = &lbl_80532fe0[player];
    if (p->bgmEntry == NULL) {
        return;
    }
    if (p->fadeState2 == 0) {
        return;
    }
    p->fadeState2 = 1;
    p->fadeTarget2 = 0x6400;
    p->fadeStep2 = (s16)((f32)(0x6400 - p->fadeCur2) / ((f32)(s32)fadeMsec / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
    if (p->fadeStep2 <= 0) {
        p->fadeStep2 = 0;
        p->fadeCur2 = p->fadeTarget2;
    }
}

void func_8023b77c(s32 fadeMsec) {
    SndSfxPlayer * p = lbl_80533068;
    s32 i;
    for (i = 0; i < 32; i++, p++) {
        if (p->sfxEntry != NULL && p->fadeState != 0) {
            p->fadeState = 1;
            p->fadeTarget = 0x6400;
            p->fadeStep = (s16)((f32)(0x6400 - p->fadeCur) / ((f32)(s32)fadeMsec / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
            if (p->fadeStep <= 0) {
                p->fadeStep = 0;
                p->fadeCur = p->fadeTarget;
            }
        }
    }
}

void func_8023b974(u32 handle, s32 fadeMsec) {
    SndSfxPlayer * p;
    if (handle == 0xffffffffu) {
        return;
    }
    p = &lbl_80533068[handle & 0xffff];
    if (p->sfxEntry == NULL) {
        return;
    }
    if (p->fadeState == 0) {
        return;
    }
    p->fadeState = 1;
    p->fadeTarget = 0x6400;
    p->fadeStep = (s16)((f32)(0x6400 - p->fadeCur) / ((f32)(s32)fadeMsec / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
    if (p->fadeStep <= 0) {
        p->fadeStep = 0;
        p->fadeCur = p->fadeTarget;
    }
}

void func_8023dda4(u8 group, s32 fadeMsec) {
    SndEnvPlayer * p = lbl_805337e8;
    s32 i;
    for (i = 0; i < 10; i++, p++) {
        if (p->entry != NULL && p->group == group) {
            if (p->fadeState1 == 0) {
                p->fadeCur1 = 0;
            }
            p->fadeState1 = 1;
            p->fadeTarget1 = 0x6400;
            p->fadeStep1 = (s16)((f32)(0x6400 - p->fadeCur1) / ((f32)(s32)fadeMsec / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
            if (p->fadeStep1 <= 0) {
                p->fadeStep1 = 0;
                p->fadeCur1 = p->fadeTarget1;
            }
        }
    }
}

void func_8023dfa0(u8 group, s32 fadeMsec) {
    SndEnvPlayer * p = lbl_805337e8;
    s32 i;
    for (i = 0; i < 10; i++, p++) {
        if (p->entry != NULL && p->group == group) {
            if (p->fadeState2 == 0) {
                p->fadeCur2 = 0;
            }
            p->fadeState2 = 1;
            p->fadeTarget2 = 0x6400;
            p->fadeStep2 = (s16)((f32)(0x6400 - p->fadeCur2) / ((f32)(s32)fadeMsec / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
            if (p->fadeStep2 <= 0) {
                p->fadeStep2 = 0;
                p->fadeCur2 = p->fadeTarget2;
            }
        }
    }
}

void func_8023ce20(s32 player, s32 vol, s32 fadeMsec) {
    s32 target;
    SndBgmPlayer * p = &lbl_80532fe0[player];
    if (p->bgmEntry == NULL) {
        return;
    }
    if (p->fadeState1 == 0) {
        p->fadeCur1 = 0x6400;
    }
    target = vol << 8;
    if (p->fadeCur1 < (s16)target) {
        p->fadeCur1 = (s16)target;
    }
    p->fadeState1 = 2;
    p->fadeTarget1 = (s16)target;
    p->fadeStep1 = (s16)((f32)((s16)target - p->fadeCur1) / ((f32)(s32)fadeMsec / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
    if (p->fadeStep1 >= 0) {
        p->fadeStep1 = 0;
        p->fadeCur1 = p->fadeTarget1;
    }
}

void func_8023cfe8(s32 player, s32 vol, s32 fadeMsec) {
    s32 target;
    SndBgmPlayer * p = &lbl_80532fe0[player];
    if (p->bgmEntry == NULL) {
        return;
    }
    if (p->fadeState2 == 0) {
        p->fadeCur2 = 0x6400;
    }
    target = vol << 8;
    if (p->fadeCur2 < (s16)target) {
        p->fadeCur2 = (s16)target;
    }
    p->fadeState2 = 2;
    p->fadeTarget2 = (s16)target;
    p->fadeStep2 = (s16)((f32)((s16)target - p->fadeCur2) / ((f32)(s32)fadeMsec / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
    if (p->fadeStep2 >= 0) {
        p->fadeStep2 = 0;
        p->fadeCur2 = p->fadeTarget2;
    }
}

void func_8023b680(s32 vol, s32 fadeMsec) {
    SndSfxPlayer * p = lbl_80533068;
    s32 target = vol << 8;
    s32 i;
    for (i = 0; i < 32; i++, p++) {
        if (p->sfxEntry != NULL) {
            if (p->fadeState == 0) {
                p->fadeCur = 0x6400;
            }
            if (p->fadeCur < (s16)target) {
                p->fadeCur = (s16)target;
            }
            p->fadeState = 2;
            p->fadeTarget = (s16)target;
            p->fadeStep = (s16)((f32)((s16)target - p->fadeCur) / ((f32)(s32)fadeMsec / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
            if (p->fadeStep >= 0) {
                p->fadeStep = 0;
                p->fadeCur = p->fadeTarget;
            }
        }
    }
}


extern void func_802f56d8(void * a0, s32 a1, void * a2);

void spsndUnpause(void);
char * func_80237a48(void);
struct SndHandleVtable {
    virtual void v00() {}
    virtual void v01() {}
    virtual void v02() {}
    virtual void v03() {}
    virtual void stop(s32) {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07() {}
    virtual void v08() {}
    virtual void v09() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void setPitch(f32) {}
};
void spsndSFXOff(u32 id);
u8 func_8023d2b8(u8 * p);

void spsndUnpause(void) {
    u32 i;
    for (i = 0; i < *(u32 *)(sPlayer + 0x30); i++) {
        func_803064c8(func_80304f00(sPlayer, (s32)i), 0, 0x12);
    }
    func_802f56d8(func_802f4d0c(), 0, sStrm);
    sWork.flags &= ~0x800;
}

char * func_80237a48(void) {
    char * dst = lbl_80533c00;
    while (*(u8 *)lbl_805aea24 == ' ' || *(u8 *)lbl_805aea24 == 0x0dU || *(u8 *)lbl_805aea24 == 0x0aU) {
        lbl_805aea24++;
    }
    while (*(u8 *)lbl_805aea24 != 0x0aU && *(u8 *)lbl_805aea24 != 0x1aU) {
        if (*(u8 *)lbl_805aea24 != 0x0dU && *(u8 *)lbl_805aea24 != ' ') {
            *dst++ = (char)*lbl_805aea24++;
        } else {
            lbl_805aea24++;
        }
    }
    *dst = '\0';
    lbl_805aea24++;
    return lbl_80533c00;
}

typedef void (*SndVtableStopFn)(void * self, s32 frames);

void spsndSFXOff(u32 id) {
    if (id == 0xffffffffU) {
        return;
    }
    const char ** entry;
    SndSfxPlayer * p = &lbl_80533068[id & 0xffffU];
    entry = p->sfxEntry;
    if (entry == NULL) {
        return;
    }
    u32 upper = id >> 16;
    if (upper != 0xffffU && p->id != upper) {
        return;
    }
    if (p->flags & 0x0200U) {
        return;
    }
    if (p->flags & 1U) {
        p->sfxEntry = NULL;
        return;
    }
    if (p->soundHandle1 != NULL) {
        void * h = p->soundHandle1;
        if (h != NULL) {
            ((SndHandleVtable *)h)->stop(1);
        }
    }
    if (*(u16 *)((u8 *)entry + 6) != 0) {
        if (p->soundHandle2 != NULL) {
            void * h = p->soundHandle2;
            if (h != NULL) {
                ((SndHandleVtable *)h)->stop(1);
            }
        }
    }
    p->sfxEntry = NULL;
}

extern u8 *marioGetPtr(void);
static inline void spsndSFXSetVol_inline(u8 *sfxBase, u32 id, u8 vol) {
    if (id != 0xffffffffU) {
        u8 *sp = sfxBase + (id & 0xffffU) * 0x3c;
        if (*(u32 *)sp != 0) {
            u32 hi = id >> 16;
            if (hi == 0xffffU || *(u16 *)(sp + 0x1c) == hi) {
                sp[0xc] = vol;
            }
        }
    }
}

void spsndENVMain(void);
void spsndENVMain(void) {
    u8 *env = (u8 *)sEnvPlayers;
    s32 i;

    for (i = 0; i < 10; i++, env += 0x34) {
        if (*(s32 *)(env + 0) != 0) {
            s32 active;
            if (*(s32 *)(env + 0) == 0) {
                active = 0;
            } else {
                active = *(u32 *)(((u8 *)sSfxPlayers) + (*(u32 *)(env + 4) & 0xffffU) * 0x3c) != 0;
            }
            if (active == 0) {
                *(s32 *)(env + 0) = 0;
                continue;
            }
            {
                u8 *sp;
                u32 id;
                u8 vol = (u8)func_8023d2b8(env);
                vol = vol;
                id = *(u32 *)(env + 4);
                if (id != 0xffffffffU) {
                    sp = ((u8 *)sSfxPlayers) + (id & 0xffffU) * 0x3c;
                    if (*(u32 *)sp != 0) {
                        u32 hi = id >> 16;
                        if (hi == 0xffffU || *(u16 *)(sp + 0x1c) == hi) {
                            sp[0xc] = vol;
                        }
                    }
                }
            }

            if (*(s16 *)(env + 0xc) == 1) {
                *(s16 *)(env + 0xe) = (s16)(*(s16 *)(env + 0xe) + *(s16 *)(env + 0x12));
                if (*(s16 *)(env + 0xe) >= *(s16 *)(env + 0x10)) {
                    *(s16 *)(env + 0xe) = *(s16 *)(env + 0x10);
                    *(s16 *)(env + 0xc) = 0;
                }
            }
            if (*(s16 *)(env + 0xc) == 2) {
                *(s16 *)(env + 0xe) = (s16)(*(s16 *)(env + 0xe) + *(s16 *)(env + 0x12));
                if (*(s16 *)(env + 0xe) <= 0) {
                    *(s16 *)(env + 0xe) = 0;
                    spsndSFXOff(*(u32 *)(env + 4));
                }
            }
            if (*(s16 *)(env + 0xc) == 3) {
                *(s16 *)(env + 0xe) = (s16)(*(s16 *)(env + 0xe) + *(s16 *)(env + 0x12));
                if (*(s16 *)(env + 0xe) <= 0) {
                    *(s16 *)(env + 0xe) = 0;
                }
            }

            if (*(s16 *)(env + 0x14) == 1) {
                *(s16 *)(env + 0x16) = (s16)(*(s16 *)(env + 0x16) + *(s16 *)(env + 0x1a));
                if (*(s16 *)(env + 0x16) >= *(s16 *)(env + 0x18)) {
                    *(s16 *)(env + 0x16) = *(s16 *)(env + 0x18);
                }
            }
            if (*(s16 *)(env + 0x14) == 2) {
                *(s16 *)(env + 0x16) = (s16)(*(s16 *)(env + 0x16) + *(s16 *)(env + 0x1a));
                if (*(s16 *)(env + 0x16) <= *(s16 *)(env + 0x18)) {
                    *(s16 *)(env + 0x16) = *(s16 *)(env + 0x18);
                }
            }

            if (*(s16 *)(env + 0x1c) == 1) {
                *(s16 *)(env + 0x1e) = (s16)(*(s16 *)(env + 0x1e) + *(s16 *)(env + 0x22));
                if (*(s16 *)(env + 0x1e) >= *(s16 *)(env + 0x20)) {
                    *(s16 *)(env + 0x1e) = *(s16 *)(env + 0x20);
                }
            }
            if (*(s16 *)(env + 0x1c) == 2) {
                *(s16 *)(env + 0x1e) = (s16)(*(s16 *)(env + 0x1e) + *(s16 *)(env + 0x22));
                if (*(s16 *)(env + 0x1e) <= *(s16 *)(env + 0x20)) {
                    *(s16 *)(env + 0x1e) = *(s16 *)(env + 0x20);
                }
            }

            if (*(s16 *)(env + 0x2c) == 1) {
                *(s16 *)(env + 0x2e) = (s16)(*(s16 *)(env + 0x2e) + *(s16 *)(env + 0x32));
                if (*(s16 *)(env + 0x2e) >= *(s16 *)(env + 0x30)) {
                    *(s16 *)(env + 0x2e) = *(s16 *)(env + 0x30);
                }
            }
            if (*(s16 *)(env + 0x2c) == 2) {
                *(s16 *)(env + 0x2e) = (s16)(*(s16 *)(env + 0x2e) + *(s16 *)(env + 0x32));
                if (*(s16 *)(env + 0x2e) <= *(s16 *)(env + 0x30)) {
                    *(s16 *)(env + 0x2e) = *(s16 *)(env + 0x30);
                }
            }

            if (!(sWork.flags & 4U)) {
                {
                u32 id = *(u32 *)(env + 4);
                if (id != 0xffffffffU) {
                    u8 *sp = ((u8 *)sSfxPlayers) + (id & 0xffffU) * 0x3c;
                    if (*(u32 *)sp != 0) {
                        u32 hi = id >> 16;
                        if (hi == 0xffffU || *(u16 *)(sp + 0x1c) == hi) {
                            sp[0xc] = 0;
                        }
                    }
                }
            }
            }

            if (env[9] == 2 && (sWork.flags & 0x10U)) {
                if (*(u32 *)(marioGetPtr() + 4) & 0x100U) {
                    *(s16 *)(env + 0x26) = (s16)(*(s16 *)(env + 0x26) + 0x500);
                    if (*(s16 *)(env + 0x26) >= 0x6400) {
                        *(s16 *)(env + 0x26) = 0x6400;
                    }
                } else {
                    *(s16 *)(env + 0x26) = (s16)(*(s16 *)(env + 0x26) - 0x500);
                    if (*(s16 *)(env + 0x26) <= 0) {
                        *(s16 *)(env + 0x26) = 0;
                    }
                }
            }
        }
    }
}


#pragma dont_inline on
u8 func_8023d2b8(u8 * p) {
    u8 vol = (u8)((s32)(p[8] * *(s8 *)(*(u8 **)p + 8)) / 127);
    if (*(s16 *)(p + 0xc) != 0) {
        vol = (u8)((((s32)vol * *(s16 *)(p + 0xe)) / 100) >> 8);
    }
    if (*(s16 *)(p + 0x14) != 0) {
        vol = (u8)((((s32)vol * *(s16 *)(p + 0x16)) / 100) >> 8);
    }
    if (*(s16 *)(p + 0x1c) != 0) {
        vol = (u8)((((s32)vol * *(s16 *)(p + 0x1e)) / 100) >> 8);
    }
    if (p[9] == 2) {
        vol = (u8)((((s32)vol * *(s16 *)(p + 0x26)) / 100) >> 8);
    }
    if (*(s16 *)(p + 0x2c) != 0) {
        vol = (u8)((((s32)vol * *(s16 *)(p + 0x2e)) / 100) >> 8);
    }
    return vol;
}
#pragma dont_inline reset


extern void func_803076d4(void *, void *, u32, s32, s32, s32);

struct SndBgmHandle {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void stop(s32) = 0;
    virtual void pause(s32, s32) = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void setVol(f32, s32) = 0;
    virtual void v13() = 0;
    virtual void setPan(f32) = 0;
    virtual void setSurround(f32) = 0;
};
typedef void (*SndVtablePauseFn)(void *, s32, s32);
typedef void (*SndVtableVolFn)(void *, f32, s32);
typedef void (*SndVtableFloatFn)(void *, f32);

s32 spsndBGMOn_f_d(u32 flags, const char * name, s32 fadeTime) {
    u16 ctrlFlags = sWork.flags;
    u8 * tbl;
    u8 * bgm;
    u32 opt;
    s32 i;
    u32 ch;

    if (!(ctrlFlags & 8)) {
        return 0;
    }
    if (ctrlFlags & 0x400) {
        return 0;
    }

    opt = (u32)flags & 0xf0U;
    ch = (u32)flags & 0x0fU;
    if (name == NULL) {
        ((u32 *)((u8 *)&sWork + 0x34))[ch] = 0;
        ((u32 *)((u8 *)&sWork + 0x28))[ch] = 0;
        return 0;
    }

    tbl = (u8 *)lbl_805aea18;
    for (i = 0; i < 0x96; i++, tbl += 0xc) {
        if (*(const char **)tbl == NULL) {
            tbl = NULL;
            break;
        }
        if (strcmp(*(const char **)tbl, name) == 0) {
            break;
        }
    }
    if (i >= 0x96) {
        tbl = NULL;
    }
    if (tbl == NULL) {
        return 0;
    }

    bgm = (u8 *)sBgmPlayers + ch * 0x28;
    if (*(u8 **)bgm != NULL) {
        if (*(u8 **)bgm == tbl && (opt & 0x20) && *(s16 *)(bgm + 0x10) == 3) {
            func_8023cc9c((s32)ch, 1000);
            goto done;
        }
        if (*(u8 **)bgm == tbl && !(opt & 0x10)) {
            goto done;
        }
        {
            void * h = *(void **)(bgm + 4);
            s32 frames = (s32)(500.0f / (1000.0f / (f32)(*(s32 *)((u8 *)gp + 4))));
            if (h != NULL) {
                ((SndBgmHandle *)h)->stop(frames);
            }
        }
        ((u32 *)((u8 *)&sWork + 0x34))[ch] = *(u32 *)(*(u8 **)bgm);
    }

    *(u8 **)bgm = tbl;
    bgm[8] = 0x7f;
    bgm[9] = tbl[9];
    ((u32 *)((u8 *)&sWork + 0x28))[ch] = *(u32 *)tbl;
    *(u16 *)(bgm + 0xe) = 1;
    if (tbl[10] & 8) {
        *(u16 *)(bgm + 0xe) |= 0x800;
    }

    func_803076d4(sPlayer + 0xc, bgm + 4, *(u16 *)(tbl + 4), 0, 0, 0);
    if (*(void **)(bgm + 4) != NULL) {
        {
            void * h = *(void **)(bgm + 4);
            if (h != NULL) {
                ((SndBgmHandle *)h)->pause(1, 0);
            }
        }

        if (sWork.flags & 1) {
            s32 v = tbl[8];
            if (v < 0) v = 0;
            if (v > 0x7f) v = 0x7f;
            {
                void * h = *(void **)(bgm + 4);
                f32 vf = (f32)v / 127.0f;
                if (h != NULL) {
                    ((SndBgmHandle *)h)->setVol(vf, 0);
                }
            }
        } else {
            s32 zero = 0;
            void * h = *(void **)(bgm + 4);
            f32 vf = (f32)zero / 127.0f;
            if (h != NULL) {
                ((SndBgmHandle *)h)->setVol(vf, 0);
            }
        }

        {
            s32 pan = bgm[9];
            void * h;
            f32 pf;
            if (pan < 0) pan = 0;
            if (pan > 0x7f) pan = 0x7f;
            pf = (f32)(pan - 0x40) / 64.0f;
            h = *(void **)(bgm + 4);
            if (h != NULL) {
                ((SndBgmHandle *)h)->setPan(pf);
            }
        }

        {
            s32 zero = 0;
            f32 sf = (f32)(zero - 0x40) / 64.0f;
            void * h = *(void **)(bgm + 4);
            if (h != NULL) {
                ((SndBgmHandle *)h)->setSurround(sf);
            }
        }

        if (fadeTime != 0) {
            s32 target = 0x6400;
            *(s16 *)(bgm + 0x10) = 1;
            *(s16 *)(bgm + 0x12) = 0;
            *(s16 *)(bgm + 0x14) = (s16)target;
            *(s16 *)(bgm + 0x16) = (s16)((f32)target / ((f32)fadeTime / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
            if (*(s16 *)(bgm + 0x16) == 0) {
                *(s16 *)(bgm + 0x16) = (s16)(*(s16 *)(bgm + 0x14) - *(s16 *)(bgm + 0x12));
            }
        } else {
            *(s16 *)(bgm + 0x10) = 0;
        }

        *(s16 *)(bgm + 0x18) = 0;
        *(s16 *)(bgm + 0x20) = 0;
    } else {
        *(u32 *)bgm = 0;
        ((u32 *)((u8 *)&sWork + 0x28))[ch] = 0;
        return 0;
    }

done:
    return 1;
}


extern u8 lbl_80532d10[];
extern void *__memAlloc(s32 heap, u32 size);
extern void func_802fbf10(void *arc, const char *path);
extern void func_802fc1f8(void *arc, void *buf, u32 sz);
extern void func_802fc280(void *arc, void *buf, u32 sz);
extern u32 func_803045bc(void *player, void *arc);
extern u32 func_803046ec(void *player, void *arc);
extern void func_803044e4(void *player, void *arc, void *p1, u32 s1, void *p2, u32 s2);
extern void func_8030613c(void *heap, void *buf, u32 sz);
extern void func_80305c34(void *player, const char *group, void *heap, s32 flag);

extern const char lbl_80344238[];
s32 func_802380b8(void);
s32 func_802380b8(void) {
    u32 s3, s4, sz;
    void *p, *p3;

    func_802fbf10(sArc, (const char *)(lbl_80344238 + 0x10a));
    sz = *(u32 *)(sArc + 0x124);
    func_802fc1f8(sArc, __memAlloc(6, sz), sz);
    sz = *(u32 *)(sArc + 0x11c);
    func_802fc280(sArc, __memAlloc(6, sz), sz);
    s3 = func_803045bc(sPlayer, sArc);
    s4 = func_803046ec(sPlayer, sArc);
    p = __memAlloc(6, s4);
    p3 = __memAlloc(6, s3);
    func_803044e4(sPlayer, sArc, p3, s3, p, s4);
    func_8030613c(sHeap, __memAlloc(6, 0xea6000), 0xea6000);
    func_80305c34(sPlayer, (const char *)(lbl_80344238 + 0x124), sHeap, 0);
    sWork.flags |= 0x1008;
    func_80305c34(sPlayer, (const char *)(lbl_80344238 + 0x12e), sHeap, 0);
    func_80305c34(sPlayer, (const char *)(lbl_80344238 + 0x138), sHeap, 0);
    func_80305c34(sPlayer, (const char *)(lbl_80344238 + 0x142), sHeap, 0);
    func_80305c34(sPlayer, (const char *)(lbl_80344238 + 0x14c), sHeap, 0);
    func_80305c34(sPlayer, (const char *)(lbl_80344238 + 0x156), sHeap, 0);
    sWork.flags |= 8;
    return 0;
}


void func_8023dc94(u8 group, s32 vol, s32 fadeMsec);
void func_8023de90(u8 group, s32 vol, s32 fadeMsec);
void func_8023e08c(u8 group, s32 vol, s32 fadeMsec);
void func_8023b858(u32 handle, s32 vol, s32 fadeMsec);

void func_8023dc94(u8 group, s32 vol, s32 fadeMsec) {
    SndEnvPlayer * p = lbl_805337e8;
    s32 i;
    vol <<= 8;
    for (i = 0; i < 10; i++, p++) {
        if (p->entry != NULL && p->group == group) {
            if (p->fadeState1 == 0) {
                p->fadeCur1 = 0x6400;
            }
            if (p->fadeCur1 < (s16)vol) {
                p->fadeCur1 = (s16)vol;
            }
            p->fadeState1 = 2;
            p->fadeTarget1 = (s16)vol;
            p->fadeStep1 = (s16)((f32)((s16)vol - p->fadeCur1) / ((f32)(s32)fadeMsec / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
            if (p->fadeStep1 >= 0) {
                p->fadeStep1 = 0;
                p->fadeCur1 = p->fadeTarget1;
            }
        }
    }
}

void func_8023de90(u8 group, s32 vol, s32 fadeMsec) {
    SndEnvPlayer * p = lbl_805337e8;
    s32 i;
    vol <<= 8;
    for (i = 0; i < 10; i++, p++) {
        if (p->entry != NULL && p->group == group) {
            if (p->fadeState2 == 0) {
                p->fadeCur2 = 0x6400;
            }
            if (p->fadeCur2 < (s16)vol) {
                p->fadeCur2 = (s16)vol;
            }
            p->fadeState2 = 2;
            p->fadeTarget2 = (s16)vol;
            p->fadeStep2 = (s16)((f32)((s16)vol - p->fadeCur2) / ((f32)(s32)fadeMsec / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
            if (p->fadeStep2 >= 0) {
                p->fadeStep2 = 0;
                p->fadeCur2 = p->fadeTarget2;
            }
        }
    }
}

void func_8023e08c(u8 group, s32 vol, s32 fadeMsec) {
    SndEnvPlayer * p = lbl_805337e8;
    s32 i;
    vol <<= 8;
    for (i = 0; i < 10; i++, p++) {
        if (p->entry != NULL && p->group == group) {
            if (*(s16 *)((u8 *)p + 0x2c) == 0) {
                *(s16 *)((u8 *)p + 0x2e) = 0x6400;
            }
            if (*(s16 *)((u8 *)p + 0x2e) < (s16)vol) {
                *(s16 *)((u8 *)p + 0x2e) = (s16)vol;
            }
            *(s16 *)((u8 *)p + 0x2c) = 2;
            *(s16 *)((u8 *)p + 0x30) = (s16)vol;
            *(s16 *)((u8 *)p + 0x32) = (s16)((f32)((s16)vol - *(s16 *)((u8 *)p + 0x2e)) / ((f32)(s32)fadeMsec / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
            if (*(s16 *)((u8 *)p + 0x32) >= 0) {
                *(s16 *)((u8 *)p + 0x32) = 0;
                *(s16 *)((u8 *)p + 0x2e) = *(s16 *)((u8 *)p + 0x30);
            }
        }
    }
}

bool func_8023db5c(s32 player, s32 fadeMsec) {
    SndEnvPlayer * p = lbl_805337e8;
    s32 i;
    for (i = 0; i < 10; i++, p++) {
        if (p->entry != NULL && p->group == (u32)player) {
            if (fadeMsec != 0) {
                if (*(s16 *)((u8 *)p + 0xc) != 2) {
                    *(s16 *)((u8 *)p + 0xc) = 2;
                    *(s16 *)((u8 *)p + 0xe) = 0x6400;
                }
                *(s16 *)((u8 *)p + 0x10) = 0;
                *(s16 *)((u8 *)p + 0x12) = (s16)((f32)(0 - *(s16 *)((u8 *)p + 0xe)) / ((f32)(s32)fadeMsec / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
                if (*(s16 *)((u8 *)p + 0x12) >= 0) {
                    *(s16 *)((u8 *)p + 0x12) = 0;
                    *(s16 *)((u8 *)p + 0xe) = *(s16 *)((u8 *)p + 0x10);
                }
            } else {
                *(s16 *)((u8 *)p + 0xc) = 2;
                *(s16 *)((u8 *)p + 0xe) = 0x6400;
                *(s16 *)((u8 *)p + 0x10) = 0;
                *(s16 *)((u8 *)p + 0x12) = -0x6400;
                if (*(s16 *)((u8 *)p + 0x12) >= 0) {
                    *(s16 *)((u8 *)p + 0x12) = 0;
                    *(s16 *)((u8 *)p + 0xe) = *(s16 *)((u8 *)p + 0x10);
                }
            }
        }
    }
    return true;
}

void func_8023b858(u32 handle, s32 vol, s32 fadeMsec) {
    s32 target;
    SndSfxPlayer * p;
    u32 id;
    if (handle == 0xffffffffU) {
        return;
    }
    p = &lbl_80533068[handle & 0xffffU];
    if (p->sfxEntry == NULL) {
        return;
    }
    id = handle >> 16;
    if (id != 0xffffU && p->id != id) {
        return;
    }
    if (p->fadeState == 0) {
        p->fadeCur = 0x6400;
    }
    target = vol << 8;
    if (p->fadeCur < (s16)target) {
        p->fadeCur = (s16)target;
    }
    p->fadeState = 2;
    p->fadeTarget = (s16)target;
    p->fadeStep = (s16)((f32)((s16)target - p->fadeCur) / ((f32)(s32)fadeMsec / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
    if (p->fadeStep >= 0) {
        p->fadeStep = 0;
        p->fadeCur = p->fadeTarget;
    }
}

bool spsndBGMOff_f_d(s32 player, u32 fadeoutTime) {
    u16 flags = *(u16 *)(lbl_805339f0 + 0x6c);
    SndBgmPlayer * p;
    if (!(flags & 8)) {
        return false;
    }
    if (flags & 0x400) {
        return false;
    }
    p = &lbl_80532fe0[player];
    if (p->bgmEntry == NULL) {
        return false;
    }
    if (fadeoutTime != 0) {
        if (*(s16 *)((u8 *)p + 0x10) != 2) {
            *(s16 *)((u8 *)p + 0x12) = 0x6400;
        }
        *(s16 *)((u8 *)p + 0x10) = 2;
        *(s16 *)((u8 *)p + 0x14) = 0;
        *(s16 *)((u8 *)p + 0x16) = (s16)((f32)(0 - *(s16 *)((u8 *)p + 0x12)) / ((f32)(s32)fadeoutTime / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
        if (*(s16 *)((u8 *)p + 0x16) >= 0) {
            *(s16 *)((u8 *)p + 0x16) = 0;
            *(s16 *)((u8 *)p + 0x12) = *(s16 *)((u8 *)p + 0x14);
        }
    } else {
        if (*(s16 *)((u8 *)p + 0x10) != 2) {
            *(s16 *)((u8 *)p + 0x12) = 0x6400;
        }
        *(s16 *)((u8 *)p + 0x10) = 2;
        *(s16 *)((u8 *)p + 0x14) = 0;
        *(s16 *)((u8 *)p + 0x16) = (s16)(0 - *(s16 *)((u8 *)p + 0x12));
        if (*(s16 *)((u8 *)p + 0x16) >= 0) {
            *(s16 *)((u8 *)p + 0x16) = 0;
            *(s16 *)((u8 *)p + 0x12) = *(s16 *)((u8 *)p + 0x14);
        }
    }
    return true;
}


extern u8 *marioGetPtr(void);


extern s32 func_803026a4(void *a, u16 b);
extern void func_8030afec(void *outHandle, void *soundHandlePtr);
extern void func_80309160(void *strm, void *outInfo);
extern void func_8030b0f4(void *handle);

static inline s32 bgmIsPrepared(void *h) {
    s32 ret = 0;
    if (h != NULL && ((s32 (*)(void *))(*(void ***)h)[0x2c / 4])(h)) {
        ret = 1;
    }
    return ret;
}

static inline s32 bgmIsPaused(void *h) {
    s32 ret = 0;
    if (h != NULL && ((s32 (*)(void *))(*(void ***)h)[0x30 / 4])(h)) {
        ret = 1;
    }
    return ret;
}

static inline void bgmPause(void *h, s32 pause, s32 fade) {
    if (h != NULL) {
        ((void (*)(void *, s32, s32))(*(void ***)h)[0x1c / 4])(h, pause, fade);
    }
}

static inline void bgmStop(void *h, s32 fade) {
    if (h != NULL) {
        ((void (*)(void *, s32))(*(void ***)h)[0x18 / 4])(h, fade);
    }
}

static inline void bgmSetVolume(void *h, f32 vol, s32 frames) {
    if (h != NULL) {
        ((void (*)(void *, f32, s32))(*(void ***)h)[0x38 / 4])(h, vol, frames);
    }
}

static inline void bgmSetPitch(void *h, f32 pitch) {
    if (h != NULL) {
        ((void (*)(void *, f32))(*(void ***)h)[0x3c / 4])(h, pitch);
    }
}


typedef struct SndSubWork {
    u8 pad[0x68];
    u16 pitch;    /* 0x68 */
    u16 volScale; /* 0x6a */
    u16 flags;    /* 0x6c */
} SndSubWork;

typedef struct SndGlobalLayout {
    u8 pad0[0x2d0];
    u8 bgm[3 * 0x28];  /* 0x2d0 */
    u8 pad1[0x10];
    u8 sfx[32 * 0x3c]; /* 0x358 */
    u8 env[10 * 0x34]; /* 0xad8 */
    SndSubWork work;   /* 0xce0 */
} SndGlobalLayout;

void spsndBGMMain(void);
void spsndBGMMain(void) {
    u8 *base = lbl_80532d10;
    u8 *bgm;
    s32 i;
    u32 mFlags = *(u32 *)((u8 *)marioGetPtr() + 0x10);

    if (mFlags & 0x400U) {
        sWork.unk_68 += 500;
        if (sWork.unk_68 >= 0xac44U) {
            sWork.unk_68 = 0xac44U;
        }
    } else if (mFlags & 0x800U) {
        sWork.unk_68 -= 500;
        if (sWork.unk_68 < 0x2b11U) {
            sWork.unk_68 = 0x2b11U;
        }
        sWork.unk_6a += 1;
        if (sWork.unk_6a > 120U) {
            sWork.unk_6a = 120U;
        }
    } else {
        if (sWork.unk_68 < 0x5622U) {
            sWork.unk_68 += 500;
            if (sWork.unk_68 > 0x5622U) {
                sWork.unk_68 = 0x5622U;
            }
        }
        if (sWork.unk_68 > 0x5622U) {
            sWork.unk_68 -= 500;
            if (sWork.unk_68 < 0x5622U) {
                sWork.unk_68 = 0x5622U;
            }
        }
        if (sWork.unk_6a > 100U) {
            sWork.unk_6a -= 1;
            if (sWork.unk_6a < 100U) {
                sWork.unk_6a = 100U;
            }
        }
    }

    bgm = base + 0x2d0;
    for (i = 0; i < 3; i++, bgm += 0x28) {
        if (*(void **)bgm == NULL) {
            continue;
        }
        {
            s32 active;
            if (*(void **)bgm == NULL) {
                active = 0;
            } else {
                active = *(void **)(bgm + 4) != NULL;
            }
            if (!active) {
                *(void **)bgm = NULL;
                continue;
            }
        }
        if (!bgmIsPrepared(*(void **)(bgm + 4))) {
            continue;
        }
        if (*(u16 *)(bgm + 0xe) & 1U) {
            if (func_803026a4(base + 0xc, *(u16 *)(*(u8 **)bgm + 4)) == 2) {
                void *strmHandle;
                func_8030afec(&strmHandle, bgm + 4);
                u32 info[4];
                if (strmHandle != NULL) {
                    func_80309160((u8 *)strmHandle + 0xd8, info);
                }
                if (info[1] == 0xac44U) {
                    s32 defaultPitch = 0x5622;
                    { f32 pf = (0.5f * (f32)defaultPitch) / 22050.0f;
                      void *h = *(void **)(bgm + 4);
                      if (h != NULL) ((void (*)(void *, f32))(*(void ***)h)[0x3c / 4])(h, pf); }
                }
                func_8030b0f4(&strmHandle);
                *(u16 *)(bgm + 0xe) = (u16)(*(u16 *)(bgm + 0xe) & ~1U);
                func_8030b0f4(&strmHandle);
            } else {
                *(u16 *)(bgm + 0xe) = (u16)(*(u16 *)(bgm + 0xe) & ~1U);
            }
        }

        if (*(s16 *)(bgm + 0x10) != 3 && bgmIsPaused(*(void **)(bgm + 4))) {
            bgmPause(*(void **)(bgm + 4), 0, 0);
        }

        if (*(s16 *)(bgm + 0x10) == 1) {
            *(s16 *)(bgm + 0x12) = (s16)(*(s16 *)(bgm + 0x12) + *(s16 *)(bgm + 0x16));
            if (*(s16 *)(bgm + 0x12) >= *(s16 *)(bgm + 0x14)) {
                *(s16 *)(bgm + 0x12) = *(s16 *)(bgm + 0x14);
                *(s16 *)(bgm + 0x10) = 0;
            }
        }
        if (*(s16 *)(bgm + 0x10) == 2) {
            *(s16 *)(bgm + 0x12) = (s16)(*(s16 *)(bgm + 0x12) + *(s16 *)(bgm + 0x16));
            if (*(s16 *)(bgm + 0x12) <= 0) {
                *(s16 *)(bgm + 0x12) = 0;
                if (*(void **)bgm != NULL) {
                    bgmStop(*(void **)(bgm + 4), 1);
                    *(void **)bgm = NULL;
                }
                continue;
            }
        }
        if (*(s16 *)(bgm + 0x10) == 3) {
            *(s16 *)(bgm + 0x12) = (s16)(*(s16 *)(bgm + 0x12) + *(s16 *)(bgm + 0x16));
            if (*(s16 *)(bgm + 0x12) <= 0) {
                *(s16 *)(bgm + 0x12) = 0;
                bgmPause(*(void **)(bgm + 4), 1, 0);
                continue;
            }
        }
        if (*(s16 *)(bgm + 0x10) == 4) {
            if (bgmIsPaused(*(void **)(bgm + 4))) {
                bgmPause(*(void **)(bgm + 4), 0, 0);
            }
            *(s16 *)(bgm + 0x12) = (s16)(*(s16 *)(bgm + 0x12) + *(s16 *)(bgm + 0x16));
            if (*(s16 *)(bgm + 0x12) >= *(s16 *)(bgm + 0x14)) {
                *(s16 *)(bgm + 0x12) = *(s16 *)(bgm + 0x14);
                *(s16 *)(bgm + 0x10) = 0;
            }
        }

        if (*(s16 *)(bgm + 0x18) == 1) {
            *(s16 *)(bgm + 0x1a) = (s16)(*(s16 *)(bgm + 0x1a) + *(s16 *)(bgm + 0x1e));
            if (*(s16 *)(bgm + 0x1a) >= *(s16 *)(bgm + 0x1c)) {
                *(s16 *)(bgm + 0x1a) = *(s16 *)(bgm + 0x1c);
            }
        }
        if (*(s16 *)(bgm + 0x18) == 2) {
            *(s16 *)(bgm + 0x1a) = (s16)(*(s16 *)(bgm + 0x1a) + *(s16 *)(bgm + 0x1e));
            if (*(s16 *)(bgm + 0x1a) <= *(s16 *)(bgm + 0x1c)) {
                *(s16 *)(bgm + 0x1a) = *(s16 *)(bgm + 0x1c);
            }
        }

        if (*(s16 *)(bgm + 0x20) == 1) {
            *(s16 *)(bgm + 0x22) = (s16)(*(s16 *)(bgm + 0x22) + *(s16 *)(bgm + 0x26));
            if (*(s16 *)(bgm + 0x22) >= *(s16 *)(bgm + 0x24)) {
                *(s16 *)(bgm + 0x22) = *(s16 *)(bgm + 0x24);
            }
        }
        if (*(s16 *)(bgm + 0x20) == 2) {
            *(s16 *)(bgm + 0x22) = (s16)(*(s16 *)(bgm + 0x22) + *(s16 *)(bgm + 0x26));
            if (*(s16 *)(bgm + 0x22) <= *(s16 *)(bgm + 0x24)) {
                *(s16 *)(bgm + 0x22) = *(s16 *)(bgm + 0x24);
            }
        }

        {
            s32 volScale = 100;
            if (*(u16 *)(bgm + 0xe) & 0x800U) {
                s32 pitchVal = sWork.unk_68;
                if (pitchVal < 0x2b11) {
                    pitchVal = 0x2b11;
                }
                if (pitchVal > 0xac44) {
                    pitchVal = 0xac44;
                }
                { f32 pf = (0.5f * (f32)pitchVal) / 22050.0f;
                  void *h = *(void **)(bgm + 4);
                  if (h != NULL) ((void (*)(void *, f32))(*(void ***)h)[0x3c / 4])(h, pf); }
                volScale = sWork.unk_6a;
            }
            if (sWork.flags & 1U) {
                u8 vol = bgm[8];
                if (*(u8 **)bgm != NULL) {
                    vol = (u8)(((s32)vol * (*(u8 **)bgm)[8]) / 127);
                }
                if (*(s16 *)(bgm + 0x10) != 0) {
                    vol = (u8)((((s32)vol * *(s16 *)(bgm + 0x12)) / 100) >> 8);
                }
                if (*(s16 *)(bgm + 0x18) != 0) {
                    vol = (u8)((((s32)vol * *(s16 *)(bgm + 0x1a)) / 100) >> 8);
                }
                if (*(s16 *)(bgm + 0x20) != 0) {
                    vol = (u8)((((s32)vol * *(s16 *)(bgm + 0x22)) / 100) >> 8);
                }
                {
                    s32 finalVol = (volScale * (s32)vol) / 100;
                    s32 clamped = finalVol;
                    if (clamped < 0) clamped = 0;
                    if (clamped > 127) clamped = 127;
                    { f32 vf = (f32)clamped / 127.0f;
                      void *h = *(void **)(bgm + 4);
                      if (h != NULL) ((void (*)(void *, f32, s32))(*(void ***)h)[0x38 / 4])(h, vf, 0); }
                    if (finalVol == 0) {
                        bgmPause(*(void **)(bgm + 4), 1, 0);
                    } else if (bgmIsPaused(*(void **)(bgm + 4))) {
                        bgmPause(*(void **)(bgm + 4), 0, 0);
                    }
                }
            } else {
                s32 zero = 0;
                { f32 vf = (f32)zero / 127.0f;
                  void *h = *(void **)(bgm + 4);
                  if (h != NULL) ((void (*)(void *, f32, s32))(*(void ***)h)[0x38 / 4])(h, vf, 0); }
                bgmPause(*(void **)(bgm + 4), 1, 0);
            }
        }
    }
}


extern u8 WPADGetSpeakerVolume(void);
extern struct { const char *name; s32 vol; } lbl_80344148[];
extern u8 * lbl_805aea20;
extern u8 lbl_805aea28[4];
extern void * lbl_80508868[];
extern void * camGetPtr(s32);
extern s32 camCheck3d(s32);
extern double sqrt(double);
extern double sin(double);
extern double cos(double);
extern void func_80306034(void *);
extern void __dl__FPv(void *);

s8 func_802388f4(u8 *ch);
typedef struct SndVolPan { u8 vol; u8 pan; u8 surr; u8 pad; } SndVolPan;
SndVolPan func_80238b04(u8 *ch);
void func_8023b38c(u32 id, u32 fadeMs);
void * func_8023c484(void *p, s32 del);
s32 func_8023cab4(s32 idx, s32 fadeMs);
s32 func_8023cc9c(s32 idx, s32 fadeMs);
void func_8023d218(s32 idx, s32 rate);
s32 spsndENVOn_f_d(u32 id, const char *name, s32 fadeMs);
void * func_8023e2ac(void *p, s32 del);
void * func_8023e334(void *p, s32 del);
void * func_8023e3b8(void *p, s32 del);

s8 func_802388f4(u8 *ch) {
    u16 flags = *(u16 *)(ch + 0x1e);
    s32 vol = ((s32)ch[0xc] * (s32)*(s8 *)(*(u8 **)ch + 9)) / 127;
    vol = ((s32)ch[0xd] * vol) / 100;
    if (!(flags & 4) && *(s16 *)(ch + 0x2c) != 0) {
        vol = ((vol * (s32)*(s16 *)(ch + 0x2e)) / 100) >> 8;
    }
    if (!(flags & 0x80) && *(s16 *)(ch + 0x34) != 0) {
        vol = ((vol * (s32)*(s16 *)(ch + 0x36)) / 100) >> 8;
    }
    if (flags & 0x400) {
        vol = ((vol * (s32)*(s16 *)(((u8 *)lbl_805339f0) + 0x42)) / 100) >> 8;
    }
    if (flags & 0x4000) {
        vol = ((vol * (s32)*(s16 *)(((u8 *)lbl_805339f0) + 0x52)) / 100) >> 8;
    }
    if (flags & 0x8000) {
        vol = ((vol * (s32)*(s16 *)(((u8 *)lbl_805339f0) + 0x5a)) / 100) >> 8;
    }
    if (flags & 0x100) {
        vol = (vol * 0x73) / 100;
    }
    if ((flags & 8) && WPADGetSpeakerVolume() == 0) {
        u8 *ent;
        u32 i;
        for (i = 0; i < 0x1c; i++) {
            ent = *(u8 **)ch;
            if (strcmp(*(const char **)ent, lbl_80344148[i].name) == 0) {
                vol = (vol * lbl_80344148[i].vol) / (s32)*(s8 *)(ent + 9);
            }
        }
    }
    if (vol > 0x7f) {
        vol = 0x7f;
    }
    return (s8)vol;
}

SndVolPan func_80238b04(u8 *ch) {
    u8 *mp = (u8 *)marioGetPtr();
    u8 *cam = (u8 *)camGetPtr(5);
    Vec3 p2;
    Vec3 p1;
    Vec3 pos;
    f32 yaw;
    s32 vol, pan, surr;

    pos.x = *(f32 *)(ch + 0x20);
    pos.y = *(f32 *)(ch + 0x24);
    pos.z = *(f32 *)(ch + 0x28);
    p1 = sWork.listenerDir;
    p2 = sWork.listenerPos;
    yaw = sWork.listenerDist;

    if (*(u16 *)(ch + 0x1e) & 0x40) {
        pan = 0x40;
        surr = 0x40;
        vol = func_802388f4(ch);
    } else {
        f32 maxDist = (f32)*(s16 *)(ch + 0x1a);
        s32 useWide = 1;
        Vec3 mid;
        f32 d, panRange, rad, dx, dz, rx, rz, dist;

        if (!camCheck3d(5)) {
            maxDist = (60.0f * maxDist) / 100.0f;
            if ((s32)yaw < 2 || (s32)yaw > 0x166) {
                if (!(*(u16 *)(ch + 0x1e) & 0x1000)) {
                    pos.z = p1.z;
                }
            } else if ((s32)yaw < 0xb6 && (s32)yaw > 0xb2) {
                if (!(*(u16 *)(ch + 0x1e) & 0x1000)) {
                    pos.z = p1.z;
                }
            } else if ((s32)yaw < 0x5c && (s32)yaw > 0x58) {
                if (!(*(u16 *)(ch + 0x1e) & 0x1000)) {
                    pos.x = p1.x;
                }
            } else if ((s32)yaw < 0x110 && (s32)yaw > 0x10c) {
                if (!(*(u16 *)(ch + 0x1e) & 0x1000)) {
                    pos.x = p1.x;
                }
            }
            if (*(f32 *)(cam + 0xec) < 0.9f) {
                useWide = 0;
            }
        }

        mid.y = p1.y + (p2.y - p1.y) * 0.5f;
        mid.x = p1.x + (p2.x - p1.x) * 0.5f;
        mid.z = p1.z + (p2.z - p1.z) * 0.5f;
        d = (f32)sqrt((f32)((p1.y - p2.y) * (p1.y - p2.y) + (p1.x - p2.x) * (p1.x - p2.x) + (p1.z - p2.z) * (p1.z - p2.z)));
        if (d < 660.0f) {
            d = 660.0f;
        }
        panRange = (300.0f * d) / 660.0f;
        rad = 0.01745329238474369f * yaw;
        dx = pos.x - mid.x;
        dz = pos.z - mid.z;
        rx = dx * (f32)cos(rad) + dz * (f32)sin(rad);
        rz = -dx * (f32)sin(rad) + dz * (f32)cos(rad);
        pan = (s32)(64.0f + (64.0f * rx) / panRange);
        surr = (s32)(64.0f + (64.0f * rz) / panRange);
        if (pan < 0) pan = 0;
        if (pan > 0x7f) pan = 0x7f;
        if (surr < 0) surr = 0;
        if (surr > 0x7f) surr = 0x7f;

        if (*(u32 *)mp & 0x40000000U) {
            f32 scale;
            switch (*(s8 *)(mp + 0x38)) {
                case 0: scale = 200.0f; break;
                case 3: scale = 200.0f; break;
                case 1: scale = 300.0f; break;
                case 2: scale = 500.0f; break;
                default: scale = 100.0f; break;
            }
            maxDist = (maxDist * scale) / 100.0f;
        }

        vol = func_802388f4(ch);
        if (!camCheck3d(5) && useWide != 0) {
            dist = (f32)sqrt((f32)((pos.y - mid.y) * (pos.y - mid.y) + (pos.x - mid.x) * (pos.x - mid.x) + (pos.z - mid.z) * (pos.z - mid.z))) - 350.0f;
            if (dist < 0.0f && dist > -350.0f) {
                dist = 0.0f;
            }
            if (dist <= -350.0f) {
                dist += 350.0f;
            }
        } else {
            dist = (f32)sqrt((f32)((pos.y - mid.y) * (pos.y - mid.y) + (pos.x - mid.x) * (pos.x - mid.x) + (pos.z - mid.z) * (pos.z - mid.z))) - 150.0f;
            if (dist < 0.0f && dist > -150.0f) {
                dist = 0.0f;
            }
            if (dist <= -150.0f) {
                dist += 150.0f;
            }
        }

        if (*(s16 *)(ch + 0x1a) != 0) {
            if (dist < 0.0f) {
                dist = -dist;
            }
            if (dist > maxDist) {
                dist = maxDist;
            }
            vol = (s32)(((f32)vol * ((127.0f * (maxDist - dist)) / maxDist)) / 127.0f);
            if (vol > 0x7f) vol = 0x7f;
            if (vol < 0) vol = 0;
        }
    }
    lbl_805aea28[0] = (u8)vol;
    lbl_805aea28[1] = (u8)pan;
    lbl_805aea28[2] = (u8)surr;
    return *(SndVolPan *)lbl_805aea28;
}

void func_8023b38c(u32 id, u32 fadeMs) {
    u8 *ch;
    if (id == 0xffffffffU) {
        return;
    }
    ch = ((u8 *)lbl_80533068) + (id & 0xffffU) * 0x3c;
    if (*(void **)ch == NULL) {
        return;
    }
    if ((id >> 16) != 0xffffU && *(u16 *)(ch + 0x1c) != (id >> 16)) {
        return;
    }
    if (*(u16 *)(ch + 0x1e) & 0x200) {
        return;
    }
    if (*(u16 *)(ch + 0x1e) & 1) {
        *(void **)ch = NULL;
        return;
    }
    if (fadeMs != 0) {
        if (*(s16 *)(ch + 0x2c) != 2) {
            *(s16 *)(ch + 0x2e) = 0x6400;
        }
        *(s16 *)(ch + 0x2c) = 2;
        *(s16 *)(ch + 0x30) = 0;
        *(s16 *)(ch + 0x32) = (s16)((f32)(-(s32)*(s16 *)(ch + 0x2e)) / ((f32)(s32)fadeMs / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
        if (*(s16 *)(ch + 0x32) >= 0) {
            *(s16 *)(ch + 0x32) = 0;
            *(s16 *)(ch + 0x2e) = *(s16 *)(ch + 0x30);
        }
    } else {
        *(s16 *)(ch + 0x2c) = 2;
        *(s16 *)(ch + 0x2e) = 0x6400;
        *(s16 *)(ch + 0x30) = 0;
        *(s16 *)(ch + 0x32) = -0x6400;
    }
}

void * func_8023c484(void *p, s32 del) {
    if (p != NULL) {
        func_8030b0f4(p);
        if (del > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

s32 func_8023cab4(s32 idx, s32 fadeMs) {
    u16 fl = *(u16 *)(((u8 *)lbl_805339f0) + 0x6c);
    u8 *bgm;
    if (!(fl & 8)) return 0;
    if (fl & 0x400) return 0;
    bgm = ((u8 *)lbl_80532fe0) + idx * 0x28;
    if (*(void **)bgm == NULL) return 0;
    if (*(s16 *)(bgm + 0x10) == 2) {
        *(s16 *)(bgm + 0x14) = 0;
        *(s16 *)(bgm + 0x16) = (s16)((f32)(-(s32)*(s16 *)(bgm + 0x12)) / ((f32)(s32)fadeMs / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
        if (*(s16 *)(bgm + 0x16) >= 0) {
            *(s16 *)(bgm + 0x16) = 0;
            *(s16 *)(bgm + 0x12) = *(s16 *)(bgm + 0x14);
        }
        return 0;
    }
    if (fadeMs != 0) {
        if (*(s16 *)(bgm + 0x10) != 4) {
            *(s16 *)(bgm + 0x12) = 0x6400;
        }
        *(s16 *)(bgm + 0x10) = 3;
        *(s16 *)(bgm + 0x14) = 0;
        *(s16 *)(bgm + 0x16) = (s16)((f32)(-(s32)*(s16 *)(bgm + 0x12)) / ((f32)(s32)fadeMs / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
        if (*(s16 *)(bgm + 0x16) >= 0) {
            *(s16 *)(bgm + 0x16) = 0;
            *(s16 *)(bgm + 0x12) = *(s16 *)(bgm + 0x14);
        }
    } else {
        *(s16 *)(bgm + 0x10) = 3;
        *(s16 *)(bgm + 0x12) = 0x6400;
        *(s16 *)(bgm + 0x14) = 0;
        *(s16 *)(bgm + 0x16) = -0x6400;
        if (*(s16 *)(bgm + 0x16) >= 0) {
            *(s16 *)(bgm + 0x16) = 0;
            *(s16 *)(bgm + 0x12) = *(s16 *)(bgm + 0x14);
        }
    }
    return 1;
}

s32 func_8023cc9c(s32 idx, s32 fadeMs) {
    u16 fl = *(u16 *)(((u8 *)lbl_805339f0) + 0x6c);
    u8 *bgm;
    if (!(fl & 8)) return 0;
    if (fl & 0x400) return 0;
    bgm = ((u8 *)lbl_80532fe0) + idx * 0x28;
    if (*(void **)bgm == NULL) return 0;
    if (*(s16 *)(bgm + 0x10) == 2) return 0;
    if (fadeMs != 0) {
        if (*(s16 *)(bgm + 0x10) != 4 && *(s16 *)(bgm + 0x10) != 3) {
            *(s16 *)(bgm + 0x12) = 0;
        }
        *(s16 *)(bgm + 0x10) = 4;
        *(s16 *)(bgm + 0x14) = 0x6400;
        *(s16 *)(bgm + 0x16) = (s16)((f32)(0x6400 - (s32)*(s16 *)(bgm + 0x12)) / ((f32)(s32)fadeMs / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
        if (*(s16 *)(bgm + 0x16) <= 0) {
            *(s16 *)(bgm + 0x16) = 0;
            *(s16 *)(bgm + 0x12) = *(s16 *)(bgm + 0x14);
        }
    } else {
        if (*(s16 *)(bgm + 0x10) != 4 && *(s16 *)(bgm + 0x10) != 3) {
            *(s16 *)(bgm + 0x12) = 0;
        }
        *(s16 *)(bgm + 0x10) = 4;
        *(s16 *)(bgm + 0x14) = 0x6400;
        *(s16 *)(bgm + 0x16) = (s16)(0x6400 - (s32)*(s16 *)(bgm + 0x12));
        if (*(s16 *)(bgm + 0x16) <= 0) {
            *(s16 *)(bgm + 0x16) = 0;
            *(s16 *)(bgm + 0x12) = *(s16 *)(bgm + 0x14);
        }
    }
    return 1;
}

void func_8023d218(s32 idx, s32 rate) {
    u8 *bgm = ((u8 *)lbl_80532fe0) + idx * 0x28;
    if (*(void **)bgm != NULL) {
        void *obj;
        *(s16 *)(bgm + 0xc) = (s16)rate;
        if (rate < 0x2b11) rate = 0x2b11;
        if (rate > 0xac44) rate = 0xac44;
        f32 pitch = (f32)rate / 22050.0f;
        obj = *(void **)(bgm + 4);
        if (obj != NULL) {
            ((SndHandleVtable *)obj)->setPitch(pitch);
        }
    }
}

s32 spsndENVOn_f_d(u32 id, const char *name, s32 fadeMs) {
    const char *found = NULL;
    SndEnvPlayer *e = sEnvPlayers;
    s32 i;
    u8 *slot;
    for (i = 0; i < 10; i++, e++) {
        if (e->entry != NULL && e->group == id) {
            found = *(const char **)(e->entry);
            break;
        }
    }
    if (found != NULL && strcmp(name, found) == 0) {
        goto done;
    }
    func_8023db5c((s32)id, 100);
    {
        u8 *entry = lbl_805aea20;
        s32 k = 0;
        while (1) {
            if (k >= 400) break;
            if (*(const char **)entry != NULL && strcmp(*(const char **)entry, name) == 0) {
                s32 j;
                slot = (u8 *)sEnvPlayers;
                for (j = 0; j < 10; j++, slot += 0x34) {
                    if (*(void **)slot == NULL) {
                        break;
                    }
                }
                if (j < 10) {
                    Vec3 pos;
                    u32 sfxId;
                    pos.x = (f32)*(s16 *)(entry + 0xa);
                    pos.y = (f32)*(s16 *)(entry + 0xc);
                    pos.z = (f32)*(s16 *)(entry + 0xe);
                    *(u8 **)slot = entry;
                    slot[9] = (u8)id;
                    slot[8] = 0x7f;
                    sfxId = (u32)_spsndSFXOn(*(const char **)(entry + 4), &pos, 0);
                    *(u32 *)(slot + 4) = sfxId;
                    if (sfxId != 0xffffffffU) {
                        u8 *ch = (u8 *)&sSfxPlayers[sfxId & 0xffffU];
                        if (*(void **)ch != NULL) {
                            if ((sfxId >> 16) == 0xffffU || *(u16 *)(ch + 0x1c) == (sfxId >> 16)) {
                                ch[0xc] = 0;
                            }
                        }
                    }
                    {
                        u8 *ch = (u8 *)&sSfxPlayers[*(u32 *)(slot + 4) & 0xffffU];
                        if (*(void **)ch != NULL && *(s8 *)(entry + 9) == 0) {
                            *(u16 *)(ch + 0x1e) |= 0x40;
                        }
                    }
                    if (fadeMs != 0) {
                        s32 target = 0x6400;
                        *(s16 *)(slot + 0xc) = 1;
                        *(s16 *)(slot + 0xe) = 0;
                        *(s16 *)(slot + 0x10) = (s16)target;
                        *(s16 *)(slot + 0x12) = (s16)((f32)target / ((f32)(s32)fadeMs / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
                        if (*(s16 *)(slot + 0x12) <= 0) {
                            *(s16 *)(slot + 0x12) = 0;
                            *(s16 *)(slot + 0xe) = *(s16 *)(slot + 0x10);
                        }
                    } else {
                        *(s16 *)(slot + 0xc) = 0;
                    }
                    {
                        u16 gfl = sWork.flags;
                        if (gfl & 0x100) {
                            *(s16 *)(slot + 0x14) = 2;
                            *(s16 *)(slot + 0x16) = 0;
                            *(s16 *)(slot + 0x18) = 0;
                            *(s16 *)(slot + 0x1a) = 0;
                        } else if ((gfl & 0x200) && id == 1) {
                            *(s16 *)(slot + 0x14) = 2;
                            *(s16 *)(slot + 0x16) = 0;
                            *(s16 *)(slot + 0x18) = 0;
                            *(s16 *)(slot + 0x1a) = 0;
                        } else {
                            *(s16 *)(slot + 0x14) = 0;
                        }
                    }
                    *(s16 *)(slot + 0x1c) = 0;
                    *(s16 *)(slot + 0x24) = 0;
                    if (id == 2) {
                        *(s16 *)(slot + 0x24) = 8;
                        *(s16 *)(slot + 0x26) = 0;
                    }
                    *(s16 *)(slot + 0x2c) = 0;
                }
            }
            entry += 0x10;
            k++;
        }
    }
done:
    return 1;
}

void * func_8023e2ac(void *p, s32 del) {
    if (p != NULL) {
        if ((u8 *)p + 4 != NULL) {
            func_80306034((u8 *)p + 4);
        }
        if (del > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

void * func_8023e334(void *p, s32 del) {
    if (p != NULL) {
        if ((u8 *)p + 8 != NULL) {
            func_80306034((u8 *)p + 8);
        }
        if ((u8 *)p + 4 != NULL) {
            func_80306034((u8 *)p + 4);
        }
        if (del > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

void * func_8023e3b8(void *p, s32 del) {
    if (p != NULL) {
        *(void **)p = lbl_80508868;
        ((SndHandleVtable *)p)->v02();
        ((SndHandleVtable *)p)->v05();
        if (del > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}


extern const u8 lbl_80343ea0[];
extern const char lbl_80344238[];
extern void AIInit(void *stack);
extern void AXInit(void);
extern void WPADSetConnectCallback(s32 chan, void *cb);
extern u32 func_80307740(void *cfg);
extern void func_803077a4(void *cfg, void *buf, u32 size);
extern void OSCreateThread(void *thread, void *func, void *param, void *stack, u32 stackSize, s32 prio, u16 attr);
extern void OSResumeThread(void *thread);
extern void func_802fd018(void *obj, const void *cfg);
extern u32 func_802fcec0(void *obj);
extern void func_802fceec(void *obj, void *buf, u32 size);
extern void *memset(void *dst, int v, u32 n);
extern void __assert2(const char *file, s32 line, const char *cond, const char *msg, ...);
extern void func_80237bd0(void);

void spsndInit(void);

void spsndInit(void) {
    u32 cfg[4];
    u32 sz;
    void *buf;
    AIInit(NULL);
    AXInit();
    WPADSetConnectCallback(0, (void *)func_8023824c);
    cfg[0] = 4;
    cfg[1] = 0x8000;
    cfg[2] = 3;
    cfg[3] = 0x8000;
    sz = func_80307740(cfg);
    buf = __memAlloc(6, sz);
    func_803077a4(cfg, buf, sz);
    OSCreateThread(sThread, (void *)func_802380b8, NULL, sThreadStack + 0x1000, 0x1000, 0x10, 1);
    OSResumeThread(sThread);
    func_802fd018(sStrm, lbl_80343ea0);
    sz = func_802fcec0(sStrm);
    buf = __memAlloc(6, sz);
    func_802fceec(sStrm, buf, sz);
    func_802f56d8(func_802f4d0c(), 0, sStrm);
    memset(&sWork, 0, sizeof(sWork));
    memset(sBgmPlayers, 0, sizeof(sBgmPlayers));
    memset(sSfxPlayers, 0, sizeof(sSfxPlayers));
    memset(sEnvPlayers, 0, sizeof(sEnvPlayers));

    sWork.unk_40 = 0;
    sWork.flags |= 7;
    sWork.unk_42 = 0x6400;
    sWork.unk_4a = 0x6400;
    sWork.unk_4c = 0;
    sWork.unk_50 = 0;
    sWork.unk_52 = 0x6400;
    sWork.unk_58 = 0;
    sWork.unk_5a = 0x6400;
    sWork.unk_68 = 0x5622;
    sWork.unk_6a = 100;

    lbl_805aea18 = (u8 *)__memAlloc(6, 0x708);
    if (lbl_805aea18 == NULL) {
        __assert2(lbl_80344238 + 0x1a, 0x26f, lbl_80344238 + 0x28, lbl_80344238 + 0x160);
    }
    lbl_805aea1c = (u8 *)__memAlloc(6, 0xa000);
    if (lbl_805aea1c == NULL) {
        __assert2(lbl_80344238 + 0x1a, 0x273, lbl_80344238 + 0x28, lbl_80344238 + 0x187);
    }
    lbl_805aea20 = (u8 *)__memAlloc(6, 0x1900);
    if (lbl_805aea20 == NULL) {
        __assert2(lbl_80344238 + 0x1a, 0x277, lbl_80344238 + 0x28, lbl_80344238 + 0x1ae);
    }
    sWork.buf = __memAlloc(6, 0x10000);
    if (sWork.buf == NULL) {
        __assert2(lbl_80344238 + 0x1a, 0x27d, lbl_80344238 + 0x28, lbl_80344238 + 0x1d5);
    }
    sWork.bufCur = (char *)sWork.buf;
    sWork.bufEnd = (char *)sWork.buf + 0xffff;
    func_80237bd0();
}


extern const char *getSpmarioDVDRoot(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void *DVDMgrOpen(const char *path, s32 prio, s32 unused);
extern u32 DVDMgrGetLength(void *entry);
extern s32 DVDMgrRead(void *entry, void *buf, u32 len, u32 offset);
extern void DVDMgrClose(void *entry);
extern void __memFree(s32 heap, void *ptr);
extern int strncmp(const char *s1, const char *s2, u32 n);
extern void qqsort(void *base, u32 num, u32 size, s32 (*cmp)(const void *, const void *));

static inline char *sndPoolAppend(char *src) {
    char *start = *(char **)(lbl_805339f0 + 4);
    while (*src != '\0') {
        char *dst = *(char **)(lbl_805339f0 + 4);
        *dst++ = *src++;
        *(char **)(lbl_805339f0 + 4) = dst;
        if (dst >= *(char **)(lbl_805339f0 + 8)) {
            __assert2(lbl_80344238 + 0x1a, 0x129, lbl_80344238 + 0x28, lbl_80344238 + 0x5f);
        }
    }
    *(*(char **)(lbl_805339f0 + 4))++ = '\0';
    return start;
}

static inline char *sndPoolIntern(char *src) {
    char *p = *(char **)lbl_805339f0;
    char *end = *(char **)(lbl_805339f0 + 8);
    while (1) {
        if (p >= end) {
            break;
        }
        if (strcmp(p, src) == 0) {
            return p;
        }
        while (*p != '\0') {
            p++;
        }
        p++;
    }
    return sndPoolAppend(src);
}

void func_80237bd0(void) {
    char path[0x80];
    u8 *buf;
    u8 *bgm = (u8 *)lbl_805aea18;
    u8 *sfx = (u8 *)lbl_805aea1c;
    u8 *env = (u8 *)lbl_805aea20;
    void *dvd;
    u32 len;
    u32 alignedLen;

    sprintf(path, lbl_80344238, getSpmarioDVDRoot());
    dvd = DVDMgrOpen(path, 2, 0);
    if (dvd == NULL) {
        return;
    }
    len = DVDMgrGetLength(dvd);
    if (len == 0) {
        return;
    }
    alignedLen = (len + 0x1f) & ~0x1fU;
    buf = (u8 *)__memAlloc(6, alignedLen);
    if (buf == NULL) {
        __assert2(lbl_80344238 + 0x1a, 0x166, lbl_80344238 + 0x28, lbl_80344238 + 0x2a);
    }
    if (DVDMgrRead(dvd, buf, alignedLen, 0) <= 0) {
        return;
    }
    DVDMgrClose(dvd);

    lbl_805aea24 = (char *)buf;
    while (1) {
        if (strncmp(lbl_805aea24, lbl_80344238 + 0x5b, 3) == 0) {
            break;
        }
        switch ((s32)func_80237ae8()) {
            case 0: {
                char *str = func_80237a48();
                *(char **)bgm = sndPoolAppend(str);
                *(u16 *)(bgm + 6) = (u8)func_80237ae8();
                *(u8 *)(bgm + 8) = (u8)func_80237ae8();
                *(u8 *)(bgm + 9) = (u8)func_80237ae8();
                *(u8 *)(bgm + 10) = (u8)func_80237ae8();
                *(u8 *)(bgm + 11) = (u8)func_80237ae8();
                *(u16 *)(bgm + 4) = (u16)func_80237ae8();
                bgm += 0xc;
                *(u16 *)(lbl_805339f0 + 0x60) += 1;
                if (*(u16 *)(lbl_805339f0 + 0x60) >= 0x96U) {
                    __assert2(lbl_80344238 + 0x1a, 0x183, lbl_80344238 + 0x28, lbl_80344238 + 0x86);
                }
                break;
            }
            case 1: {
                char *str = func_80237a48();
                *(char **)sfx = sndPoolAppend(str);
                *(u8 *)(sfx + 8) = (u8)func_80237ae8();
                *(u8 *)(sfx + 9) = (u8)func_80237ae8();
                *(u8 *)(sfx + 10) = (u8)func_80237ae8();
                *(u16 *)(sfx + 4) = (u16)func_80237ae8();
                *(u16 *)(sfx + 6) = (u16)func_80237ae8();
                *(u8 *)(sfx + 11) = (u8)func_80237ae8();
                *(u8 *)(sfx + 12) = (u8)func_80237ae8();
                *(u16 *)(sfx + 14) = (u16)func_80237ae8();
                *(u16 *)(sfx + 16) = (u16)func_80237ae8();
                *(u16 *)(sfx + 18) = (u16)func_80237ae8();
                *(u8 *)(sfx + 13) = (u8)func_80237ae8();
                sfx += 0x14;
                *(u16 *)(lbl_805339f0 + 0x62) += 1;
                if (*(u16 *)(lbl_805339f0 + 0x62) >= 0x800U) {
                    __assert2(lbl_80344238 + 0x1a, 0x19a, lbl_80344238 + 0x28, lbl_80344238 + 0xb2);
                }
                break;
            }
            case 2: {
                char *str = func_80237a48();
                *(char **)env = sndPoolIntern(str);
                str = func_80237a48();
                *(char **)(env + 4) = sndPoolIntern(str);
                *(u8 *)(env + 8) = (u8)func_80237ae8();
                *(u8 *)(env + 9) = (u8)func_80237ae8();
                *(u16 *)(env + 10) = (u16)func_80237ae8();
                *(u16 *)(env + 12) = (u16)func_80237ae8();
                *(u16 *)(env + 14) = (u16)func_80237ae8();
                env += 0x10;
                *(u16 *)(lbl_805339f0 + 0x64) += 1;
                if (*(u16 *)(lbl_805339f0 + 0x64) >= 0x190U) {
                    __assert2(lbl_80344238 + 0x1a, 0x1ab, lbl_80344238 + 0x28, lbl_80344238 + 0xde);
                }
                break;
            }
            case 3:
            default:
                break;
        }
    }

    __memFree(6, buf);
    qqsort(lbl_805aea1c, *(u16 *)(lbl_805339f0 + 0x62), 0x14, func_80237b94);
}


extern s32 irand(s32);
u32 _spsndSFXOn(const char *name, Vec3 *position, u32 param_3) {
    f32 *pos = (f32 *)position;
    u32 arg2 = param_3;
    u8 *mp = marioGetPtr();
    u16 flags = *(u16 *)(lbl_805339f0 + 0x6c);
    s8 vol = -1;
    u32 ret;
    if (!(flags & 8)) {
        return (u32)-1;
    }
    if (flags & 0x400) {
        return (u32)-1;
    }
    if ((*(u32 *)mp & 0x02000000U) && pos[2] <= -164.0f) {
        vol = 0x59;
    }
    ret = (u32)__spsndSFXOn(name, vol, -1, 0, position, arg2);
    if (*(u32 *)(mp + 4) & 0x100U) {
        if (irand(100) < 50) {
            __spsndSFXOn(lbl_80344238 + 0x20c, -1, -1, 0, position, arg2);
        } else {
            __spsndSFXOn(lbl_80344238 + 0x21c, -1, -1, 0, position, arg2);
        }
        if (ret != 0xffffffffU) {
            u8 *entry = (u8 *)lbl_80533068 + (ret & 0xffffU) * 0x3c;
            if (*(s32 *)entry != 0) {
                *(u16 *)(entry + 0x1e) |= 0x100;
            }
        }
    }
    return ret;
}


extern f32 lbl_804e4fd0[];
extern u32 func_8030269c(void * mgr, u16 id);

static s16 spsndCalcPitch(s32 note) {
    if (note < 0x24) {
        note = 0x24;
    }
    if (note > 0x54) {
        note = 0x54;
    }
    if (note >= 0x48) {
        return (s16)(4096.0f * lbl_804e4fd0[(u32)(note - 0x48)] + 4096.0f);
    } else if (note >= 0x3c) {
        return (s16)(4096.0f * lbl_804e4fd0[(u32)(note - 0x3c)]);
    } else if (note >= 0x30) {
        return (s16)(-4096.0f * lbl_804e4fd0[-0x24 - note]);
    } else {
        return (s16)(-4096.0f - 4096.0f * lbl_804e4fd0[-0x18 - note]);
    }
}

static s32 spsndCheckPlayingName(const char * name) {
    u8 * p = (u8 *)sSfxPlayers;
    s32 i;
    for (i = 0; i < 0x20; i++, p += 0x3c) {
        u8 * ent = *(u8 **)p;
        if (ent != NULL && strcmp(name, *(const char **)ent) == 0) {
            return 1;
        }
    }
    return 0;
}

s32 __spsndSFXOn(const char * name, s8 volume, s8 pan, s32 delay, Vec3 * position, u32 param_6) {
    u16 gflags = *(u16 *)((u8 *)&sWork + 0x6c);
    u8 * slot = NULL;
    u8 * info;
    s32 i;
    s32 volScale;
    s32 delaySum;
    s32 absDelay;
    s32 slotIdx;
    u32 pitchInfo;

    if (!(gflags & 8U)) {
        return -1;
    }
    if (gflags & 0x0400U) {
        return -1;
    }
    if (strcmp(name, lbl_80344238 + 0x1f9) == 0) {
        if (spsndCheckPlayingName(lbl_80344238 + 0x1f9) != 0) {
            return -1;
        }
    }

    info = (u8 *)bsearch(name, lbl_805aea1c, *(u16 *)((u8 *)&sWork + 0x62), 0x14, func_80237a10);
    if (info == NULL) {
        return -1;
    }

    volScale = 100;
    delaySum = 0;
    {
        u8 * p = (u8 *)sSfxPlayers;
        for (i = 0; i < 0x20; i++, p += 0x3c) {
            if (*(u8 **)p == info && (*(u16 *)(p + 0x1e) & 1U) && *(s16 *)(p + 0x12) <= 5) {
                volScale -= 20;
                delaySum += 50;
                if (volScale < 0) {
                    volScale = 0;
                }
            }
        }
    }

    absDelay = (delaySum < 0) ? -delaySum : delaySum;
    if (absDelay >= 500) {
        return -1;
    }
    if (volScale <= 0) {
        return -1;
    }

    {
        u8 * p = (u8 *)sSfxPlayers;
        for (slotIdx = 0; slotIdx < 0x20; slotIdx++, p += 0x3c) {
            if (*(u8 **)p == NULL) {
                slot = p;
                break;
            }
        }
    }
    if (slot == NULL) {
        u8 * p = (u8 *)sSfxPlayers;
        for (i = 0; i < 0x20; i++, p += 0x3c) {
            if (*(u8 *)(p + 0x10) > *(s8 *)(info + 0xc)) {
                spsndSFXOff((u32)i);
                slot = p;
                slotIdx = i;
                break;
            }
        }
        if (slot == NULL) {
            return -1;
        }
    }

    if (volume < 0) {
        volume = 0x7f;
    }
    if (pan < 0) {
        pan = *(s8 *)(info + 0xa);
    }

    *(u8 **)slot = info;
    *(u16 *)(slot + 0x1e) = 3;
    if (*(u8 *)(info + 0xd) & 1U) {
        *(u16 *)(slot + 0x1e) |= 0x1000U;
    }
    if (*(u8 *)(info + 0xd) & 2U) {
        *(u16 *)(slot + 0x1e) |= 0x2000U;
    }
    if (*(u8 *)(info + 0xd) & 4U) {
        *(u16 *)(slot + 0x1e) |= 0x4000U;
    }
    if (*(u8 *)(info + 0xd) & 4U) {
        *(u16 *)(slot + 0x1e) |= 0x8000U;
    }
    if (*(u8 *)(info + 0xd) & 8U) {
        *(u16 *)(slot + 0x1e) |= 0x0800U;
    }
    if (*(u8 *)(info + 0xd) & 0x10U) {
        *(u16 *)(slot + 0x1e) |= 8U;
    }

    *(s8 *)(slot + 0xc) = volume;
    *(u8 *)(slot + 0xd) = (u8)volScale;
    *(s8 *)(slot + 0xe) = pan;
    *(s16 *)(slot + 0x12) = (s16)((f32)(*(s16 *)(info + 0xe) + (absDelay + delay)) / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4)));
    *(s16 *)(slot + 0x14) = *(s16 *)(info + 0x10);
    *(s16 *)(slot + 0x16) = 0;
    *(s16 *)(slot + 0x18) = 0;
    *(s16 *)(slot + 0x1a) = *(s16 *)(info + 0x12);

    if (position != NULL) {
        *(f32 *)(slot + 0x20) = position->x;
        *(f32 *)(slot + 0x24) = position->y;
        *(f32 *)(slot + 0x28) = position->z;
        *(u16 *)(slot + 0x1e) |= 0x10U;
    } else {
        *(u16 *)(slot + 0x1e) |= 0x20U;
    }

    *(u8 *)(slot + 0xf) = *(u8 *)(info + 0xb);
    pitchInfo = func_8030269c(sArc, *(u16 *)(*(u8 **)slot + 4));
    if (pitchInfo & 0x00010000U) {
        u32 lo = (pitchInfo >> 8) & 0xffU;
        u32 hi = pitchInfo & 0xffU;
        s32 r = irand((s32)(lo + hi));
        *(s16 *)(slot + 0x18) = spsndCalcPitch((r + 0x3c) - (s32)lo);
    }
    if (pitchInfo & 0x00020000U) {
        u32 lo = (pitchInfo >> 8) & 0xffU;
        u32 hi = pitchInfo & 0xffU;
        if (lo != 0) {
            *(s16 *)(slot + 0x18) = spsndCalcPitch(0x3c - (s32)lo);
        } else {
            *(s16 *)(slot + 0x18) = spsndCalcPitch(0x3c + (s32)hi);
        }
    }

    if (param_6 != 0) {
        s16 step;
        s32 maxVal = 0x6400;
        *(s16 *)(slot + 0x2c) = 1;
        *(s16 *)(slot + 0x2e) = 0;
        *(s16 *)(slot + 0x30) = (s16)maxVal;
        step = (s16)((f32)maxVal / ((f32)(s32)param_6 / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
        *(s16 *)(slot + 0x32) = step;
        if (step <= 0) {
            *(s16 *)(slot + 0x32) = 0;
            *(s16 *)(slot + 0x2e) = *(s16 *)(slot + 0x30);
        }
    } else {
        *(s16 *)(slot + 0x2c) = 0;
    }

    *(s16 *)(slot + 0x34) = 0;
    *(u16 *)((u8 *)&sWork + 0x66) += 1;
    if (*(u16 *)((u8 *)&sWork + 0x66) > 0x7fffU) {
        *(u16 *)((u8 *)&sWork + 0x66) = 1;
    }
    *(u16 *)(slot + 0x1c) = *(u16 *)((u8 *)&sWork + 0x66);
    return slotIdx | ((s32)*(u16 *)((u8 *)&sWork + 0x66) << 16);
}


extern s16 lbl_804e4fc8[];
extern s32 marioCheck3d(void);
extern void func_802fa928(void * h, f32 val, s32 frames);
extern void func_802fa8e4(void * h, s32 mode);
extern void func_802fa8f4(void * h, f32 vol, s32 frames);

static inline void sfxSetLpf(void * h, f32 freq) {
    if (h != NULL) {
        ((void (*)(void *, f32))(*(void ***)h)[0x48 / 4])(h, freq);
    }
}

static inline void sfxSetPan(void * h, f32 pan) {
    if (h != NULL) {
        ((void (*)(void *, f32))(*(void ***)h)[0x40 / 4])(h, pan);
    }
}

static inline void sfxSetSurroundPan(void * h, f32 pan) {
    if (h != NULL) {
        ((void (*)(void *, f32))(*(void ***)h)[0x44 / 4])(h, pan);
    }
}

static inline f32 sfxCalcPitchRatio(u8 * ch) {
    s32 pitch = *(s16 *)(ch + 0x14) + *(s16 *)(ch + 0x16) + *(s16 *)(ch + 0x18);
    if (pitch < -0x1fff) {
        pitch = -0x1fff;
    }
    if (pitch > 0x1fff) {
        pitch = 0x1fff;
    }
    if (pitch >= 0x1000) {
        return (4.0f * (f32)pitch) / 8192.0f;
    } else if (pitch >= 0) {
        return (2.0f * (f32)(pitch + 0x1000)) / 8192.0f;
    } else if (pitch <= -0x1000) {
        return (f32)(pitch + 0x3000) / 16384.0f;
    } else {
        return (f32)(pitch + 0x2000) / 8192.0f;
    }
}

static inline void sfxApplyReverb(u8 * ch, s32 handleOff, u8 * sub) {
    s32 rev = ch[0x0f] + lbl_804e4fc8[sub[0x6f]];
    f32 revF;
    void * h;
    if ((s16)rev > 0x7f) {
        rev = 0x7f;
    }
    if ((s16)rev < 0) {
        rev = 0;
    }
    if (rev > 0x7f) {
        rev = 0x7e;
    }
    revF = (0.2f * (f32)rev) / 127.0f;
    h = *(void **)(ch + handleOff);
    if (h != NULL) {
        func_802fa928(h, revF, 0);
    }
}

static inline s32 sfxFindSlotIndex(u8 * sfxBase, u8 * ch) {
    u8 * p = sfxBase;
    s32 i;
    for (i = 0; i < 32; p += 0x3c, i++) {
        if (ch == p) {
            break;
        }
    }
    return i;
}

static inline void sfxSetVolRaw(u8 * ch, s32 handleOff, f32 vf) {
    void * h = *(void **)(ch + handleOff);
    if (h != NULL) {
        ((void (*)(void *, f32, s32))(*(void ***)h)[0x38 / 4])(h, vf, 0);
    }
}

static inline void sfxSetPanRaw(u8 * ch, s32 handleOff, f32 pf) {
    void * h = *(void **)(ch + handleOff);
    if (h != NULL) {
        ((void (*)(void *, f32))(*(void ***)h)[0x40 / 4])(h, pf);
    }
}

static inline void sfxSetSurrRaw(u8 * ch, s32 handleOff, f32 sf) {
    void * h = *(void **)(ch + handleOff);
    if (h != NULL) {
        ((void (*)(void *, f32))(*(void ***)h)[0x44 / 4])(h, sf);
    }
}

static inline void sfxSetPitchRaw(u8 * ch, s32 handleOff, f32 pf) {
    void * h = *(void **)(ch + handleOff);
    if (h != NULL) {
        ((void (*)(void *, f32))(*(void ***)h)[0x3c / 4])(h, pf);
    }
}

static inline void sfxUpdateHandle(u8 * ch, s32 handleOff, u8 * sub, s16 volScale) {
    if (*(u16 *)(ch + 0x1e) & 0x10U) {
        SndVolPan vp = func_80238b04(ch);
        s32 v, pan, surr;
        f32 vf, pf, sf;
        pan = vp.pan;
        surr = vp.surr;
        v = ((s32)vp.vol * (s32)volScale) / 100;
        if (v < 0) {
            v = 0;
        }
        if (v > 0x7f) {
            v = 0x7f;
        }
        vf = (f32)v / 127.0f;
        sfxSetVolRaw(ch, handleOff, vf);
        if (pan < 0) {
            pan = 0;
        }
        if (pan > 0x7f) {
            pan = 0x7f;
        }
        pf = (f32)(pan - 0x40) / 64.0f;
        sfxSetPanRaw(ch, handleOff, pf);
        if (surr < 0) {
            surr = 0;
        }
        if (surr > 0x7f) {
            surr = 0x7f;
        }
        sf = (f32)(surr - 0x40) / 64.0f;
        sfxSetSurrRaw(ch, handleOff, sf);
        sfxSetPitchRaw(ch, handleOff, sfxCalcPitchRatio(ch));
        sfxApplyReverb(ch, handleOff, sub);
    } else {
        s32 v = ((s32)func_802388f4(ch) * (s32)volScale) / 100;
        s32 pan;
        s32 surr = 0;
        f32 vf, pf, sf;
        if (v < 0) {
            v = 0;
        }
        if (v > 0x7f) {
            v = 0x7f;
        }
        vf = (f32)v / 127.0f;
        sfxSetVolRaw(ch, handleOff, vf);
        pan = ch[0x0e];
        if (pan < 0) {
            pan = 0;
        }
        if (pan > 0x7f) {
            pan = 0x7f;
        }
        pf = (f32)(pan - 0x40) / 64.0f;
        sfxSetPanRaw(ch, handleOff, pf);
        sf = (f32)(surr - 0x40) / 64.0f;
        sfxSetSurrRaw(ch, handleOff, sf);
        sfxSetPitchRaw(ch, handleOff, sfxCalcPitchRatio(ch));
        if (ch[0x0f] != 0) {
            sfxApplyReverb(ch, handleOff, sub);
        }
    }
}

void spsndSFXMain(void) {

    u8 * mp = marioGetPtr();
    u8 * ch;
    SpsndWork * w = &sWork;
    s32 i;

    if (sWork.flags & 0x20U) {
        if (w->unk_40 != 2) {
            w->unk_40 = 2;
            w->unk_44 = 0x1e00;
            w->unk_46 = (s16)((f32)(0x1e00 - w->unk_42) / (500.0f / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
            if (w->unk_46 >= 0) {
                w->unk_42 = 0x1e00;
                w->unk_46 = 0;
            }
        }
    } else {
        if (w->unk_40 != 1) {
            w->unk_40 = 1;
            w->unk_44 = 0x6400;
            w->unk_46 = (s16)((f32)(0x6400 - w->unk_42) / (2000.0f / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
            if (w->unk_46 <= 0) {
                w->unk_42 = 0x6400;
                w->unk_46 = 0;
            }
        }
    }
    if (w->unk_40 == 1) {
        w->unk_42 = (s16)(w->unk_42 + w->unk_46);
        if (w->unk_42 >= w->unk_44) {
            w->unk_42 = w->unk_44;
        }
    }
    if (w->unk_40 == 2) {
        w->unk_42 = (s16)(w->unk_42 + w->unk_46);
        if (w->unk_42 <= 0) {
            w->unk_42 = 0;
        }
    }

    if (sWork.flags & 0x40U) {
        if (w->unk_50 != 2) {
            w->unk_50 = 2;
            w->unk_54 = 0;
            w->unk_56 = (s16)((f32)(0 - w->unk_52) / (500.0f / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
            if (w->unk_56 >= 0) {
                w->unk_56 = 0;
                w->unk_52 = 0;
            }
        }
    } else {
        if (w->unk_50 != 1) {
            w->unk_50 = 1;
            w->unk_54 = 0x6400;
            w->unk_56 = (s16)((f32)(0x6400 - w->unk_52) / (1000.0f / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
            if (w->unk_56 <= 0) {
                w->unk_52 = 0x6400;
                w->unk_56 = 0;
            }
        }
    }
    if (w->unk_50 == 1) {
        w->unk_52 = (s16)(w->unk_52 + w->unk_56);
        if (w->unk_52 >= w->unk_54) {
            w->unk_52 = w->unk_54;
        }
    }
    if (w->unk_50 == 2) {
        w->unk_52 = (s16)(w->unk_52 + w->unk_56);
        if (w->unk_52 <= 0) {
            w->unk_52 = 0;
        }
    }

    if (sWork.flags & 0x80U) {
        if (w->unk_58 != 2) {
            w->unk_58 = 2;
            w->unk_5c = 0;
            w->unk_5e = (s16)((f32)(0 - w->unk_5a) / (500.0f / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
            if (w->unk_5e >= 0) {
                w->unk_5e = 0;
                w->unk_5a = 0;
            }
        }
    } else {
        if (w->unk_58 != 1) {
            w->unk_58 = 1;
            w->unk_5c = 0x6400;
            w->unk_5e = (s16)((f32)(0x6400 - w->unk_5a) / (1000.0f / (1000.0f / (f32)*(s32 *)((u8 *)gp + 4))));
            if (w->unk_5e <= 0) {
                w->unk_5a = 0x6400;
                w->unk_5e = 0;
            }
        }
    }
    if (w->unk_58 == 1) {
        w->unk_5a = (s16)(w->unk_5a + w->unk_5e);
        if (w->unk_5a >= w->unk_5c) {
            w->unk_5a = w->unk_5c;
        }
    }
    if (w->unk_58 == 2) {
        w->unk_5a = (s16)(w->unk_5a + w->unk_5e);
        if (w->unk_5a <= 0) {
            w->unk_5a = 0;
        }
    }

    ch = (u8 *)sSfxPlayers;
    for (i = 0; i < 32; ch += 0x3c, i++) {
        if (*(void **)ch != NULL && !(*(u16 *)(ch + 0x1e) & 1U) && *(void **)(ch + 4) == NULL) {
            *(void **)ch = NULL;
        }
    }

    ch = (u8 *)sSfxPlayers;
    for (i = 0; i < 32; i++, ch += 0x3c) {
        u8 * entry = *(u8 **)ch;
        if (entry != NULL && (*(u16 *)(ch + 0x1e) & 1U)) {
            *(u16 *)(ch + 0x1e) &= ~2U;
            if (*(s16 *)(ch + 0x12) != 0) {
                *(s16 *)(ch + 0x12) = (s16)(*(s16 *)(ch + 0x12) - 1);
            } else {
                func_803076d4(sPlayer + 0xc, ch + 4, *(u16 *)(entry + 4), 0, 0, 0);
                if (*(void **)(ch + 4) == NULL) {
                    s32 idx = sfxFindSlotIndex((u8 *)sSfxPlayers, ch);
                    if (idx < 32) {
                        spsndSFXOff((u32)idx | 0xffff0000U);
                    }
                    *(void **)ch = NULL;
                } else {
                    if (*(u16 *)(entry + 6) != 0) {
                        func_803076d4(sPlayer + 0xc, ch + 8, *(u16 *)(entry + 6), 0, 0, 0);
                        if (*(void **)(ch + 8) == NULL) {
                            s32 idx = sfxFindSlotIndex((u8 *)sSfxPlayers, ch);
                            if (idx < 32) {
                                spsndSFXOff((u32)idx | 0xffff0000U);
                            }
                            *(void **)ch = NULL;
                            continue;
                        }
                    }
                    *(u16 *)(ch + 0x1e) &= ~1U;
                }
            }
        }
    }

    if (marioCheck3d() == 0) {
        sWork.unk_4a = (s16)(sWork.unk_4a + 0x1400);
        if (sWork.unk_4a >= 0x6400) {
            sWork.unk_4a = 0x6400;
        }
        sWork.unk_4c = (s16)(sWork.unk_4c - 0x1400);
        if (sWork.unk_4c < 0) {
            sWork.unk_4c = 0;
        }
    } else {
        sWork.unk_4c = (s16)(sWork.unk_4c + 0x1400);
        if (sWork.unk_4c >= 0x6400) {
            sWork.unk_4c = 0x6400;
        }
        sWork.unk_4a = (s16)(sWork.unk_4a - 0x1400);
        if (sWork.unk_4a < 0) {
            sWork.unk_4a = 0;
        }
    }

    ch = (u8 *)sSfxPlayers;
    for (i = 0; i < 32; i++, ch += 0x3c) {
        u8 * entry = *(u8 **)ch;
        s16 volScale1, volScale2;
        if (entry == NULL || (*(u16 *)(ch + 0x1e) & 1U)) {
            continue;
        }
        if (*(u16 *)(entry + 6) == 0) {
            volScale1 = 100;
            volScale2 = 0;
        } else {
            volScale1 = (s16)(sWork.unk_4a >> 8);
            volScale2 = (s16)(sWork.unk_4c >> 8);
        }

        *(s16 *)(ch + 0x16) = 0;
        if ((*(u32 *)(mp + 4) & 0x4000U) && (*(u16 *)(ch + 0x1e) & 0x2000U)) {
            if (!(entry[8] & 2U)) {
                *(s16 *)(ch + 0x16) = (s16)(*(s16 *)(ch + 0x16) + 0x1000);
            }
            if (*(u16 *)(entry + 6) != 0 && !(entry[8] & 2U)) {
                *(s16 *)(ch + 0x16) = (s16)(*(s16 *)(ch + 0x16) + 0x1000);
            }
        }
        if (*(u16 *)(ch + 0x1e) & 0x0800U) {
            u32 m10 = *(u32 *)(mp + 0x10);
            if (m10 & 0x0400U) {
                if (!(entry[8] & 2U)) {
                    *(s16 *)(ch + 0x16) = (s16)(*(s16 *)(ch + 0x16) + 0x1000);
                }
                if (*(u16 *)(entry + 6) != 0 && !(entry[8] & 2U)) {
                    *(s16 *)(ch + 0x16) = (s16)(*(s16 *)(ch + 0x16) + 0x1000);
                }
            } else if ((m10 & 0x0800U) || *(f32 *)((u8 *)gp + 0x1c) == 0.5f) {
                if (!(entry[8] & 2U)) {
                    *(s16 *)(ch + 0x16) = (s16)(*(s16 *)(ch + 0x16) - 0x1000);
                }
                if (*(u16 *)(entry + 6) != 0 && !(entry[8] & 2U)) {
                    *(s16 *)(ch + 0x16) = (s16)(*(s16 *)(ch + 0x16) - 0x1000);
                }
            }
        }

        sfxUpdateHandle(ch, 4, (u8 *)&sWork, (s16)volScale1);
        if (*(u16 *)(entry + 6) != 0) {
            sfxUpdateHandle(ch, 8, (u8 *)&sWork, (s16)volScale2);
        }

        if ((*(u32 *)(mp + 4) & 0x100U) && (*(u16 *)(ch + 0x1e) & 0x100U)) {
            sfxSetLpf(*(void **)(ch + 4), -0.6f);
            if (*(u16 *)(entry + 6) != 0) {
                sfxSetLpf(*(void **)(ch + 8), -0.6f);
            }
        }

        if (*(s16 *)(ch + 0x2c) == 1) {
            *(s16 *)(ch + 0x2e) = (s16)(*(s16 *)(ch + 0x2e) + *(s16 *)(ch + 0x32));
            if (*(s16 *)(ch + 0x2e) >= *(s16 *)(ch + 0x30)) {
                *(s16 *)(ch + 0x2e) = *(s16 *)(ch + 0x30);
                *(s16 *)(ch + 0x2c) = 0;
            }
        }
        if (*(s16 *)(ch + 0x2c) == 2) {
            *(s16 *)(ch + 0x2e) = (s16)(*(s16 *)(ch + 0x2e) + *(s16 *)(ch + 0x32));
            if (*(s16 *)(ch + 0x2e) <= 0) {
                s32 idx;
                *(s16 *)(ch + 0x2e) = 0;
                idx = sfxFindSlotIndex((u8 *)sSfxPlayers, ch);
                if (idx < 32) {
                    spsndSFXOff((u32)idx | 0xffff0000U);
                }
            }
        }
        if (*(s16 *)(ch + 0x2c) == 3) {
            *(s16 *)(ch + 0x2e) = (s16)(*(s16 *)(ch + 0x2e) + *(s16 *)(ch + 0x32));
            if (*(s16 *)(ch + 0x2e) <= 0) {
                *(s16 *)(ch + 0x2e) = 0;
            }
        }

        if (*(s16 *)(ch + 0x34) == 1) {
            *(s16 *)(ch + 0x36) = (s16)(*(s16 *)(ch + 0x36) + *(s16 *)(ch + 0x3a));
            if (*(s16 *)(ch + 0x36) >= *(s16 *)(ch + 0x38)) {
                *(s16 *)(ch + 0x36) = *(s16 *)(ch + 0x38);
                *(s16 *)(ch + 0x34) = 0;
            }
        }
        if (*(s16 *)(ch + 0x34) == 2) {
            *(s16 *)(ch + 0x36) = (s16)(*(s16 *)(ch + 0x36) + *(s16 *)(ch + 0x3a));
            if (*(s16 *)(ch + 0x36) <= *(s16 *)(ch + 0x38)) {
                *(s16 *)(ch + 0x36) = *(s16 *)(ch + 0x38);
            }
        }

        if (!(sWork.flags & 2U)) {
            s32 zero = 0;
            {
                void * h = *(void **)(ch + 4);
                f32 vf = (f32)zero / 127.0f;
                if (h != NULL) {
                    ((void (*)(void *, f32, s32))(*(void ***)h)[0x38 / 4])(h, vf, 0);
                }
            }
            if (*(u16 *)(entry + 6) != 0) {
                void * h = *(void **)(ch + 8);
                f32 vf = (f32)zero / 127.0f;
                if (h != NULL) {
                    ((void (*)(void *, f32, s32))(*(void ***)h)[0x38 / 4])(h, vf, 0);
                }
            }
        }

        if ((*(u16 *)(ch + 0x1e) & 8U) && WPADGetSpeakerVolume() != 0) {
            f32 spkVol;
            if (*(void **)(ch + 4) != NULL) {
                func_802fa8e4(*(void **)(ch + 4), 2);
            }
            spkVol = (f32)WPADGetSpeakerVolume() / 127.0f;
            if (*(void **)(ch + 4) != NULL) {
                func_802fa8f4(*(void **)(ch + 4), spkVol, 0);
            }
            if (*(u16 *)(entry + 6) != 0) {
                if (*(void **)(ch + 8) != NULL) {
                    func_802fa8e4(*(void **)(ch + 8), 2);
                }
                spkVol = (f32)WPADGetSpeakerVolume() / 127.0f;
                if (*(void **)(ch + 8) != NULL) {
                    func_802fa8f4(*(void **)(ch + 8), spkVol, 0);
                }
            }
        } else {
            if (*(void **)(ch + 4) != NULL) {
                func_802fa8e4(*(void **)(ch + 4), 1);
            }
            if (*(void **)(ch + 4) != NULL) {
                func_802fa8f4(*(void **)(ch + 4), 0.0f, 0);
            }
            if (*(u16 *)(entry + 6) != 0) {
                if (*(void **)(ch + 8) != NULL) {
                    func_802fa8e4(*(void **)(ch + 8), 1);
                }
                if (*(void **)(ch + 8) != NULL) {
                    func_802fa8f4(*(void **)(ch + 8), 0.0f, 0);
                }
            }
        }
    }
}

extern u8 lbl_80532d10[];
extern void func_802fbe44(void *);
extern void func_802fbe90(void *, s32);
extern void func_80304118(void *);
extern void func_8030442c(void *, s32);
extern void func_80306084(void *);
extern void func_803060cc(void *, s32);
extern void func_802fce34(void *);
extern void __register_global_object(void * obj, void * dtor, void * reg);
extern void __construct_array(void * ptr, void * ctor, void * dtor, u32 size, u32 count);

void __sinit_spmario_snd_c(void);
void __sinit_spmario_snd_c(void) {
    func_802fbe44(sArc);
    __register_global_object(sArc, (void *)func_802fbe90, sDtorArc);
    func_80304118(sPlayer);
    __register_global_object(sPlayer, (void *)func_8030442c, sDtorPlayer);
    func_80306084(sHeap);
    __register_global_object(sHeap, (void *)func_803060cc, sDtorHeap);
    __construct_array(sBgmPlayers, (void *)func_8023e2a0, (void *)func_8023e2ac, 0x28, 3);
    __register_global_object(NULL, (void *)func_8023e308, sDtorBgm);
    __construct_array(sSfxPlayers, (void *)func_8023e324, (void *)func_8023e334, 0x3c, 0x20);
    __register_global_object(NULL, (void *)__arraydtor_spsndSfxPlayers, sDtorSfx);
    func_802fce34(sStrm);
    __register_global_object(sStrm, (void *)func_8023e3b8, sDtorStrm);
}

#ifdef __cplusplus
}
#endif
