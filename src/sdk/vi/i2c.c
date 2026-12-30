#include <common.h>

extern s64 __OSGetSystemTime(void);
extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);

extern u32 lbl_805aed74;
extern u32 lbl_805aed70;
extern s32 lbl_805aed90;
static volatile u32 lbl_805ae300 = 1;

#define GPIO_OUT (*(volatile u32*)0xCD8000C0)
#define GPIO_DIR (*(volatile u32*)0xCD8000C4)
#define GPIO_IN  (*(volatile u32*)0xCD8000C8)
#define OS_BUS_CLOCK (*(u32*)0x800000F8)
#define OSTicksToMicroseconds(ticks) (((s64)(ticks) * 8) / (u32)((OS_BUS_CLOCK / 4) / 125000))

s32 __VIResetRFIdle(void);
s32 __VIResetSIIdle(void);
void WaitMicroTime(s32 usec);
s32 sendSlaveAddr(u8 slaveAddr);
s32 __VISendI2CData(u8 slaveAddr, u8* pData, s32 nBytes);

static inline void setI2CSdaDir(s32 out) {
    u32 val = GPIO_DIR;
    val = (val & ~0x8000) | (out ? 0x8000 : 0) | 0x4000;
    GPIO_DIR = val;
}

static inline void setI2CScl(s32 high) {
    u32 val = GPIO_OUT;
    val = (val & ~0x4000) | (high ? 0x4000 : 0);
    GPIO_OUT = val;
}

static inline void setI2CSda(s32 high) {
    u32 val;
    if (lbl_805ae300 == 0) {
        val = GPIO_OUT;
        val = (val & ~0x8000) | (high ? 0 : 0x8000);
        GPIO_OUT = val;
    } else {
        val = GPIO_OUT;
        val = (val & ~0x8000) | (high ? 0x8000 : 0);
        GPIO_OUT = val;
    }
}

static inline s32 getI2CSda(void) {
    return (s32)((GPIO_IN & 0x8000) >> 15);
}

s32 __VIResetRFIdle(void) {
    lbl_805aed74 = 0;
    return 1;
}

s32 __VIResetSIIdle(void) {
    lbl_805aed70 = 0;
    return 1;
}

void WaitMicroTime(s32 usec) {
    s64 start = __OSGetSystemTime();
    while (OSTicksToMicroseconds(__OSGetSystemTime() - start) < usec) {
    }
}

s32 sendSlaveAddr(u8 slaveAddr) {
    s32 i;

    setI2CSda(0);
    WaitMicroTime(2);
    setI2CScl(0);

    for (i = 0; i < 8; i++) {
        if (slaveAddr & 0x80) {
            setI2CSda(1);
        } else {
            setI2CSda(0);
        }
        WaitMicroTime(2);
        setI2CScl(1);
        WaitMicroTime(2);
        setI2CScl(0);
        slaveAddr <<= 1;
    }

    setI2CSdaDir(0);
    WaitMicroTime(2);
    setI2CScl(1);
    WaitMicroTime(2);

    if (lbl_805ae300 == 1 && getI2CSda() != 0) {
        return 0;
    }

    setI2CSda(0);
    setI2CSdaDir(1);
    setI2CScl(0);
    return 1;
}

s32 __VISendI2CData(u8 slaveAddr, u8* pData, s32 nBytes) {
    s32 enabled;
    s32 i;
    u8 data;

    if (lbl_805aed90 == 0) {
        lbl_805ae300 = 1;
        lbl_805aed90 = 1;
    }

    enabled = OSDisableInterrupts();

    setI2CSdaDir(1);
    setI2CScl(1);
    setI2CSda(1);
    WaitMicroTime(2);
    WaitMicroTime(2);

    if (sendSlaveAddr(slaveAddr) == 0) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    setI2CSdaDir(1);

    while (nBytes != 0) {
        data = *pData++;
        for (i = 0; i < 8; i++) {
            if (data & 0x80) {
                setI2CSda(1);
            } else {
                setI2CSda(0);
            }
            WaitMicroTime(2);
            setI2CScl(1);
            WaitMicroTime(2);
            setI2CScl(0);
            data <<= 1;
        }

        setI2CSdaDir(0);
        WaitMicroTime(2);
        setI2CScl(1);
        WaitMicroTime(2);

        if (lbl_805ae300 == 1 && getI2CSda() != 0) {
            OSRestoreInterrupts(enabled);
            return 0;
        }

        setI2CSda(0);
        setI2CSdaDir(1);
        setI2CScl(0);
        nBytes--;
    }

    setI2CSdaDir(1);
    setI2CSda(0);
    WaitMicroTime(2);
    setI2CScl(1);
    WaitMicroTime(2);
    setI2CSda(1);

    OSRestoreInterrupts(enabled);
    return 1;
}
