#include <common.h>

typedef struct AXSPB {
    u16 dpopLHi; u16 dpopLLo; s16 dpopLDelta;
    u16 dpopRHi; u16 dpopRLo; s16 dpopRDelta;
    u16 dpopSHi; u16 dpopSLo; s16 dpopSDelta;
    u16 dpopALHi; u16 dpopALLo; s16 dpopALDelta;
    u16 dpopARHi; u16 dpopARLo; s16 dpopARDelta;
    u16 dpopASHi; u16 dpopASLo; s16 dpopASDelta;
    u16 dpopBLHi; u16 dpopBLLo; s16 dpopBLDelta;
    u16 dpopBRHi; u16 dpopBRLo; s16 dpopBRDelta;
    u16 dpopBSHi; u16 dpopBSLo; s16 dpopBSDelta;
    u16 dpopCLHi; u16 dpopCLLo; s16 dpopCLDelta;
    u16 dpopCRHi; u16 dpopCRLo; s16 dpopCRDelta;
    u16 dpopCSHi; u16 dpopCSLo; s16 dpopCSDelta;
    u16 dpopMain0Hi; u16 dpopMain0Lo; s16 dpopMain0Delta;
    u16 dpopAux0Hi; u16 dpopAux0Lo; s16 dpopAux0Delta;
    u16 dpopMain1Hi; u16 dpopMain1Lo; s16 dpopMain1Delta;
    u16 dpopAux1Hi; u16 dpopAux1Lo; s16 dpopAux1Delta;
    u16 dpopMain2Hi; u16 dpopMain2Lo; s16 dpopMain2Delta;
    u16 dpopAux2Hi; u16 dpopAux2Lo; s16 dpopAux2Delta;
    u16 dpopMain3Hi; u16 dpopMain3Lo; s16 dpopMain3Delta;
    u16 dpopAux3Hi; u16 dpopAux3Lo; s16 dpopAux3Delta;
} AXSPB;

typedef struct AXPBDpop {
    s16 aL; s16 aAuxAL; s16 aAuxBL; s16 aAuxCL;
    s16 aR; s16 aAuxAR; s16 aAuxBR; s16 aAuxCR;
    s16 aS; s16 aAuxAS; s16 aAuxBS; s16 aAuxCS;
} AXPBDpop;

typedef struct AXPBRmtDpop {
    s16 aMain0; s16 aMain1; s16 aMain2; s16 aMain3;
    s16 aAux0; s16 aAux1; s16 aAux2; s16 aAux3;
} AXPBRmtDpop;

typedef struct AXPB {
    u8 pad0[0x52];
    AXPBDpop dpop;
    u8 pad6a[0xFA - 0x6A];
    AXPBRmtDpop rmtDpop;
} AXPB;

extern void DCFlushRange(void *addr, u32 nBytes);

static AXSPB __AXStudio __attribute__((aligned(32)));

static s32 __AXSPBDPOPAux3;
static s32 __AXSPBDPOPAux2;
static s32 __AXSPBDPOPAux1;
static s32 __AXSPBDPOPAux0;
static s32 __AXSPBDPOPMain3;
static s32 __AXSPBDPOPMain2;
static s32 __AXSPBDPOPMain1;
static s32 __AXSPBDPOPMain0;
static s32 __AXSPBDPOPCS;
static s32 __AXSPBDPOPCR;
static s32 __AXSPBDPOPCL;
static s32 __AXSPBDPOPBS;
static s32 __AXSPBDPOPBR;
static s32 __AXSPBDPOPBL;
static s32 __AXSPBDPOPAS;
static s32 __AXSPBDPOPAR;
static s32 __AXSPBDPOPAL;
static s32 __AXSPBDPOPS;
static s32 __AXSPBDPOPR;
static s32 __AXSPBDPOPL;

AXSPB *__AXGetStudio(void);
void __AXDepopFadeMain(s32 *all, s32 *value, s16 *delta);
void __AXDepopFadeRmt(s32 *all, s32 *value, s16 *delta);
void __AXPrintStudio(void);
void __AXSPBInit(void);
void __AXSPBQuit(void);
void __AXDepopVoice(AXPB *p);

AXSPB *__AXGetStudio(void) {
    return &__AXStudio;
}

#pragma dont_inline on
void __AXDepopFadeMain(s32 *all, s32 *value, s16 *delta) {
    s32 d = *all / 96;
    if (d != 0) {
        if (d > 20) d = 20;
        if (d < -20) d = -20;
        *value = *all;
        *all -= d * 96;
        *delta = (s16)-d;
    } else {
        *all = 0;
        *value = 0;
        *delta = 0;
    }
}

void __AXDepopFadeRmt(s32 *all, s32 *value, s16 *delta) {
    s32 d = *all / 18;
    if (d != 0) {
        if (d > 20) d = 20;
        if (d < -20) d = -20;
        *value = *all;
        *all -= d * 18;
        *delta = (s16)-d;
    } else {
        *all = 0;
        *value = 0;
        *delta = 0;
    }
}
#pragma dont_inline off

void __AXPrintStudio(void) {
    __AXDepopFadeMain(&__AXSPBDPOPL, (s32 *)&__AXStudio.dpopLHi, &__AXStudio.dpopLDelta);
    __AXDepopFadeMain(&__AXSPBDPOPR, (s32 *)&__AXStudio.dpopRHi, &__AXStudio.dpopRDelta);
    __AXDepopFadeMain(&__AXSPBDPOPS, (s32 *)&__AXStudio.dpopSHi, &__AXStudio.dpopSDelta);
    __AXDepopFadeMain(&__AXSPBDPOPAL, (s32 *)&__AXStudio.dpopALHi, &__AXStudio.dpopALDelta);
    __AXDepopFadeMain(&__AXSPBDPOPAR, (s32 *)&__AXStudio.dpopARHi, &__AXStudio.dpopARDelta);
    __AXDepopFadeMain(&__AXSPBDPOPAS, (s32 *)&__AXStudio.dpopASHi, &__AXStudio.dpopASDelta);
    __AXDepopFadeMain(&__AXSPBDPOPBL, (s32 *)&__AXStudio.dpopBLHi, &__AXStudio.dpopBLDelta);
    __AXDepopFadeMain(&__AXSPBDPOPBR, (s32 *)&__AXStudio.dpopBRHi, &__AXStudio.dpopBRDelta);
    __AXDepopFadeMain(&__AXSPBDPOPBS, (s32 *)&__AXStudio.dpopBSHi, &__AXStudio.dpopBSDelta);
    __AXDepopFadeMain(&__AXSPBDPOPCL, (s32 *)&__AXStudio.dpopCLHi, &__AXStudio.dpopCLDelta);
    __AXDepopFadeMain(&__AXSPBDPOPCR, (s32 *)&__AXStudio.dpopCRHi, &__AXStudio.dpopCRDelta);
    __AXDepopFadeMain(&__AXSPBDPOPCS, (s32 *)&__AXStudio.dpopCSHi, &__AXStudio.dpopCSDelta);
    __AXDepopFadeRmt(&__AXSPBDPOPMain0, (s32 *)&__AXStudio.dpopMain0Hi, &__AXStudio.dpopMain0Delta);
    __AXDepopFadeRmt(&__AXSPBDPOPMain1, (s32 *)&__AXStudio.dpopMain1Hi, &__AXStudio.dpopMain1Delta);
    __AXDepopFadeRmt(&__AXSPBDPOPMain2, (s32 *)&__AXStudio.dpopMain2Hi, &__AXStudio.dpopMain2Delta);
    __AXDepopFadeRmt(&__AXSPBDPOPMain3, (s32 *)&__AXStudio.dpopMain3Hi, &__AXStudio.dpopMain3Delta);
    __AXDepopFadeRmt(&__AXSPBDPOPAux0, (s32 *)&__AXStudio.dpopAux0Hi, &__AXStudio.dpopAux0Delta);
    __AXDepopFadeRmt(&__AXSPBDPOPAux1, (s32 *)&__AXStudio.dpopAux1Hi, &__AXStudio.dpopAux1Delta);
    __AXDepopFadeRmt(&__AXSPBDPOPAux2, (s32 *)&__AXStudio.dpopAux2Hi, &__AXStudio.dpopAux2Delta);
    __AXDepopFadeRmt(&__AXSPBDPOPAux3, (s32 *)&__AXStudio.dpopAux3Hi, &__AXStudio.dpopAux3Delta);
    DCFlushRange(&__AXStudio, sizeof(AXSPB));
}

void __AXSPBInit(void) {
    __AXSPBDPOPAux3 = 0;
    __AXSPBDPOPAux2 = 0;
    __AXSPBDPOPAux1 = 0;
    __AXSPBDPOPAux0 = 0;
    __AXSPBDPOPMain3 = 0;
    __AXSPBDPOPMain2 = 0;
    __AXSPBDPOPMain1 = 0;
    __AXSPBDPOPMain0 = 0;
    __AXSPBDPOPCS = 0;
    __AXSPBDPOPCR = 0;
    __AXSPBDPOPCL = 0;
    __AXSPBDPOPBS = 0;
    __AXSPBDPOPBR = 0;
    __AXSPBDPOPBL = 0;
    __AXSPBDPOPAS = 0;
    __AXSPBDPOPAR = 0;
    __AXSPBDPOPAL = 0;
    __AXSPBDPOPS = 0;
    __AXSPBDPOPR = 0;
    __AXSPBDPOPL = 0;
}

void __AXSPBQuit(void) {
}

void __AXDepopVoice(AXPB *p) {
    __AXSPBDPOPL += p->dpop.aL;
    __AXSPBDPOPAL += p->dpop.aAuxAL;
    __AXSPBDPOPBL += p->dpop.aAuxBL;
    __AXSPBDPOPCL += p->dpop.aAuxCL;
    __AXSPBDPOPR += p->dpop.aR;
    __AXSPBDPOPAR += p->dpop.aAuxAR;
    __AXSPBDPOPBR += p->dpop.aAuxBR;
    __AXSPBDPOPCR += p->dpop.aAuxCR;
    __AXSPBDPOPS += p->dpop.aS;
    __AXSPBDPOPAS += p->dpop.aAuxAS;
    __AXSPBDPOPBS += p->dpop.aAuxBS;
    __AXSPBDPOPCS += p->dpop.aAuxCS;
    __AXSPBDPOPMain0 += p->rmtDpop.aMain0;
    __AXSPBDPOPMain1 += p->rmtDpop.aMain1;
    __AXSPBDPOPMain2 += p->rmtDpop.aMain2;
    __AXSPBDPOPMain3 += p->rmtDpop.aMain3;
    __AXSPBDPOPAux0 += p->rmtDpop.aAux0;
    __AXSPBDPOPAux1 += p->rmtDpop.aAux1;
    __AXSPBDPOPAux2 += p->rmtDpop.aAux2;
    __AXSPBDPOPAux3 += p->rmtDpop.aAux3;
}
