#include <common.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

extern BOOL __OSInIPL;

extern u32 OSGetTick(void);
extern void *OSGetArenaHi(void);
extern void *memcpy(void *dst, const void *src, u32 n);
extern void DCFlushRange(void *addr, u32 nBytes);

#define OS_BUS_CLOCK (*(u32 *)0x800000F8)
#define OSTicksToMicroseconds(ticks) (((ticks) * 8) / ((OS_BUS_CLOCK / 4) / 125000))

static u32 DSPInitCode[32] = {
    0x029F0010, 0x029F0033, 0x029F0034, 0x029F0035,
    0x029F0036, 0x029F0037, 0x029F0038, 0x029F0039,
    0x12061203, 0x12041205, 0x00808000, 0x0088FFFF,
    0x00841000, 0x0064001D, 0x02180000, 0x81001C1E,
    0x00441B1E, 0x00840800, 0x00640027, 0x191E0000,
    0x00DEFFFC, 0x02A08000, 0x029C0028, 0x16FC0054,
    0x16FD4348, 0x002102FF, 0x02FF02FF, 0x02FF02FF,
    0x02FF02FF, 0x00000000, 0x00000000, 0x00000000,
};

static void __AIClockInit(BOOL compat);
void __OSInitAudioSystem(void);
void __OSStopAudioSystem(void);

static void __AIClockInit(BOOL compat) {
    volatile u32 *acr = (volatile u32 *)0xCD800000;
    u32 reg;
    u32 start;

    reg = acr[0x180 / 4];
    reg &= ~0x00000100;
    reg |= (compat << 8);
    reg &= ~0x00000080;
    acr[0x180 / 4] = reg;

    reg = acr[0x1D0 / 4];
    reg &= ~0xC0000000;
    acr[0x1D0 / 4] = reg;

    start = OSGetTick();
    while (OSTicksToMicroseconds(OSGetTick() - start) < 100) {
    }

    if (compat == FALSE) {
        reg = acr[0x1CC / 4];
        reg = (reg & ~0x0003FFC0) | 0x00000FC0;
        reg = (reg & ~0x0000003F) | 0x00000000;
        reg = (reg & ~0x07FC0000) | 0x04640000;
        acr[0x1CC / 4] = reg;
    } else {
        reg = acr[0x1CC / 4];
        reg = (reg & ~0x0003FFC0) | 0x0000FFC0;
        reg = (reg & ~0x0000003F) | 0x0000000E;
        reg = (reg & ~0x07FC0000) | 0x04B00000;
        acr[0x1CC / 4] = reg;
    }

    start = OSGetTick();
    while (OSTicksToMicroseconds(OSGetTick() - start) < 100) {
    }

    reg = acr[0x1D0 / 4];
    reg &= ~0x10000000;
    acr[0x1D0 / 4] = reg;

    start = OSGetTick();
    while (OSTicksToMicroseconds(OSGetTick() - start) < 1000) {
    }

    reg = acr[0x1D0 / 4];
    reg = (reg & ~0x40000000) | 0x40000000;
    acr[0x1D0 / 4] = reg;

    start = OSGetTick();
    while (OSTicksToMicroseconds(OSGetTick() - start) < 1000) {
    }

    reg = acr[0x1D0 / 4];
    reg = (reg & ~0x80000000) | 0x80000000;
    acr[0x1D0 / 4] = reg;

    start = OSGetTick();
    while (OSTicksToMicroseconds(OSGetTick() - start) < 1000) {
    }
}

void __OSInitAudioSystem(void) {
    volatile u16 *dsp = (volatile u16 *)0xCC005000;
    u16 reg;
    u32 start;

    if (!__OSInIPL) {
        __AIClockInit(TRUE);
    }

    memcpy((u8 *)OSGetArenaHi() - 0x80, (void *)0x81000000, 0x80);
    memcpy((void *)0x81000000, DSPInitCode, 0x80);
    DCFlushRange((void *)0x81000000, 0x80);

    dsp[9] = 0x43;
    dsp[5] = 0x8AC;
    dsp[5] |= 0x1;
    while (dsp[5] & 0x1) {
    }

    dsp[0] = 0;
    while (((dsp[2] << 16) | dsp[3]) & 0x80000000) {
    }

    *(volatile u32 *)0xCC005020 = 0x01000000;
    *(volatile u32 *)0xCC005024 = 0;
    *(volatile u32 *)0xCC005028 = 0x20;

    reg = dsp[5];
    while (!(reg & 0x20)) {
        reg = dsp[5];
    }
    dsp[5] = reg;

    start = OSGetTick();
    while ((s32)(OSGetTick() - start) < 2194) {
    }

    *(volatile u32 *)0xCC005020 = 0x01000000;
    *(volatile u32 *)0xCC005024 = 0;
    *(volatile u32 *)0xCC005028 = 0x20;

    reg = dsp[5];
    while (!(reg & 0x20)) {
        reg = dsp[5];
    }
    dsp[5] = reg;

    dsp[5] &= ~0x800;
    while (dsp[5] & 0x400) {
    }

    dsp[5] &= ~0x4;
    reg = dsp[2];
    while (!(reg & 0x8000)) {
        reg = dsp[2];
    }

    (void)dsp[3];
    dsp[5] |= 0x4;
    dsp[5] = 0x8AC;
    dsp[5] |= 0x1;
    while (dsp[5] & 0x1) {
    }

    memcpy((void *)0x81000000, (u8 *)OSGetArenaHi() - 0x80, 0x80);
}

void __OSStopAudioSystem(void) {
    volatile u16 *dsp = (volatile u16 *)0xCC005000;
    u16 reg;
    u32 start;

    dsp[5] = 0x804;
    dsp[27] &= 0x7FFF;

    reg = dsp[5];
    while (reg & 0x400) {
        reg = dsp[5];
    }

    reg = dsp[5];
    while (reg & 0x200) {
        reg = dsp[5];
    }

    dsp[5] = 0x8AC;
    dsp[0] = 0;
    while (((dsp[2] << 16) | dsp[3]) & 0x80000000) {
    }

    start = OSGetTick();
    while ((s32)(OSGetTick() - start) < 44) {
    }

    dsp[5] |= 0x1;
    reg = dsp[5];
    while (reg & 0x1) {
        reg = dsp[5];
    }
}
