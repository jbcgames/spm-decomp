#include <common.h>

extern void *__AXGetStudio(void);
extern void *__AXGetPBs(void);
extern void __AXGetAuxAInput(void **p);
extern void __AXGetAuxAOutput(void **p);
extern void __AXGetAuxAInputDpl2(void **p);
extern void __AXGetAuxAOutputDpl2R(void **p);
extern void __AXGetAuxAOutputDpl2Ls(void **p);
extern void __AXGetAuxAOutputDpl2Rs(void **p);
extern void __AXGetAuxBInput(void **p);
extern void __AXGetAuxBOutput(void **p);
extern void __AXGetAuxBInputDpl2(void **p);
extern void __AXGetAuxBOutputDpl2R(void **p);
extern void __AXGetAuxBOutputDpl2Ls(void **p);
extern void __AXGetAuxBOutputDpl2Rs(void **p);
extern void __AXGetAuxCInput(void **p);
extern void __AXGetAuxCOutput(void **p);
extern void DCFlushRange(void *addr, u32 nBytes);
extern u16 __AXCompressorTable[];

static u16 __AXCommandList[2][64] __attribute__((aligned(32)));

static u32 __AXCommandListPosition;
static u16 *__AXClWrite;
u32 __AXClMode;
static u32 __AXCommandListCycles;
static u32 __AXCompressor;
static u16 __AXMasterVolume;
static u16 __AXAuxAReturnVolume;
static u16 __AXAuxBReturnVolume;
static u16 __AXAuxCReturnVolume;

u32 __AXGetCommandListCycles(void);
void *__AXGetCommandListAddress(void);
void __AXNextFrame(void *surround, void *lr, void **rmt);
void __AXClInit(void);
void __AXClQuit(void);
void AXSetMode(u32 mode);
u16 AXGetAuxAReturnVolume(void);
u16 AXGetAuxBReturnVolume(void);
u16 AXGetAuxCReturnVolume(void);
void AXSetMasterVolume(u16 volume);
void AXSetAuxAReturnVolume(u16 volume);
void AXSetAuxBReturnVolume(u16 volume);
void AXSetAuxCReturnVolume(u16 volume);

static void __AXWriteToCommandList(u16 data) {
    *__AXClWrite = data;
    __AXClWrite++;
}

u32 __AXGetCommandListCycles(void) {
    return __AXCommandListCycles;
}

void *__AXGetCommandListAddress(void) {
    void *rv = &__AXCommandList[__AXCommandListPosition][0];
    __AXCommandListPosition++;
    __AXCommandListPosition &= 1;
    __AXClWrite = &__AXCommandList[__AXCommandListPosition][0];
    return rv;
}

void __AXNextFrame(void *surround, void *lr, void **rmt) {
    void *p;
    void *cl;

    __AXCommandListCycles = 7811;
    cl = __AXClWrite;

    p = __AXGetStudio();
    __AXWriteToCommandList(0x0000);
    __AXWriteToCommandList((u16)((u32)p >> 16));
    __AXWriteToCommandList((u16)((u32)p & 0xFFFF));
    __AXCommandListCycles += 4126;

    switch (__AXClMode) {
        case 0:
            __AXWriteToCommandList(0x0001);
            __AXWriteToCommandList((u16)((u32)surround >> 16));
            __AXWriteToCommandList((u16)((u32)surround & 0xFFFF));
            __AXCommandListCycles += 733;
            break;
        case 1:
            __AXWriteToCommandList(0x0002);
            __AXWriteToCommandList((u16)((u32)surround >> 16));
            __AXWriteToCommandList((u16)((u32)surround & 0xFFFF));
            __AXCommandListCycles += 829;
            break;
        case 2:
            __AXWriteToCommandList(0x0003);
            __AXWriteToCommandList((u16)((u32)surround >> 16));
            __AXWriteToCommandList((u16)((u32)surround & 0xFFFF));
            __AXCommandListCycles += 925;
            break;
    }

    p = __AXGetPBs();
    __AXWriteToCommandList(0x0004);
    __AXWriteToCommandList((u16)((u32)p >> 16));
    __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

    if (__AXClMode == 2) {
        __AXGetAuxAInput(&p);
        if (p != NULL) {
            __AXWriteToCommandList(0x0008);
            __AXWriteToCommandList(__AXAuxAReturnVolume);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXGetAuxAInputDpl2(&p);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXGetAuxAOutput(&p);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXGetAuxAOutputDpl2R(&p);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXGetAuxAOutputDpl2Ls(&p);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXGetAuxAOutputDpl2Rs(&p);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXCommandListCycles += 3036;
        }

        __AXGetAuxBInput(&p);
        if (p != NULL) {
            __AXWriteToCommandList(0x0009);
            __AXWriteToCommandList(__AXAuxBReturnVolume);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXGetAuxBInputDpl2(&p);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXGetAuxBOutput(&p);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXGetAuxBOutputDpl2R(&p);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXGetAuxBOutputDpl2Ls(&p);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXGetAuxBOutputDpl2Rs(&p);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXCommandListCycles += 3036;
        }
    } else {
        __AXGetAuxAInput(&p);
        if (p != NULL) {
            __AXWriteToCommandList(0x0005);
            __AXWriteToCommandList(__AXAuxAReturnVolume);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXGetAuxAOutput(&p);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXCommandListCycles += 2235;
        }

        __AXGetAuxBInput(&p);
        if (p != NULL) {
            __AXWriteToCommandList(0x0006);
            __AXWriteToCommandList(__AXAuxBReturnVolume);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXGetAuxBOutput(&p);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXCommandListCycles += 2235;
        }

        __AXGetAuxCInput(&p);
        if (p != NULL) {
            __AXWriteToCommandList(0x0007);
            __AXWriteToCommandList(__AXAuxCReturnVolume);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXGetAuxCOutput(&p);
            __AXWriteToCommandList((u16)((u32)p >> 16));
            __AXWriteToCommandList((u16)((u32)p & 0xFFFF));

            __AXCommandListCycles += 2235;
        }
    }

    if (__AXCompressor != 0) {
        __AXWriteToCommandList(0x000A);
        __AXWriteToCommandList(0x8000);
        __AXWriteToCommandList(0x000A);
        __AXWriteToCommandList((u16)((u32)__AXCompressorTable >> 16));
        __AXWriteToCommandList((u16)((u32)__AXCompressorTable & 0xFFFF));
        __AXCommandListCycles += 1850;
    }

    __AXWriteToCommandList(0x000D);
    __AXWriteToCommandList((u16)((u32)rmt[0] >> 16));
    __AXWriteToCommandList((u16)((u32)rmt[0] & 0xFFFF));
    __AXWriteToCommandList((u16)((u32)rmt[1] >> 16));
    __AXWriteToCommandList((u16)((u32)rmt[1] & 0xFFFF));
    __AXWriteToCommandList((u16)((u32)rmt[2] >> 16));
    __AXWriteToCommandList((u16)((u32)rmt[2] & 0xFFFF));
    __AXWriteToCommandList((u16)((u32)rmt[3] >> 16));
    __AXWriteToCommandList((u16)((u32)rmt[3] & 0xFFFF));
    __AXCommandListCycles += 409;

    if (__AXClMode == 2) {
        __AXWriteToCommandList(0x000C);
        __AXWriteToCommandList(__AXMasterVolume);
        __AXWriteToCommandList((u16)((u32)surround >> 16));
        __AXWriteToCommandList((u16)((u32)surround & 0xFFFF));
        __AXWriteToCommandList((u16)((u32)lr >> 16));
        __AXWriteToCommandList((u16)((u32)lr & 0xFFFF));
        __AXCommandListCycles += 1195;
    } else {
        __AXWriteToCommandList(0x000B);
        __AXWriteToCommandList(__AXMasterVolume);
        __AXWriteToCommandList((u16)((u32)surround >> 16));
        __AXWriteToCommandList((u16)((u32)surround & 0xFFFF));
        __AXWriteToCommandList((u16)((u32)lr >> 16));
        __AXWriteToCommandList((u16)((u32)lr & 0xFFFF));
        __AXCommandListCycles += 1172;
    }

    __AXWriteToCommandList(0x000E);
    __AXCommandListCycles += 30;

    DCFlushRange(cl, 0x80);
}

void __AXClInit(void) {
    __AXClMode = 0;
    __AXCommandListPosition = 0;
    __AXClWrite = &__AXCommandList[0][0];
    __AXCompressor = 1;
    __AXAuxCReturnVolume = 0x8000;
    __AXAuxBReturnVolume = 0x8000;
    __AXAuxAReturnVolume = 0x8000;
    __AXMasterVolume = 0x8000;
}

void __AXClQuit(void) {
}

void AXSetMode(u32 mode) {
    __AXClMode = mode;
}

u16 AXGetAuxAReturnVolume(void) {
    return __AXAuxAReturnVolume;
}

u16 AXGetAuxBReturnVolume(void) {
    return __AXAuxBReturnVolume;
}

u16 AXGetAuxCReturnVolume(void) {
    return __AXAuxCReturnVolume;
}

void AXSetMasterVolume(u16 volume) {
    if (volume > 0x8000) {
        volume = 0x8000;
    }
    __AXMasterVolume = volume;
}

void AXSetAuxAReturnVolume(u16 volume) {
    __AXAuxAReturnVolume = volume;
}

void AXSetAuxBReturnVolume(u16 volume) {
    __AXAuxBReturnVolume = volume;
}

void AXSetAuxCReturnVolume(u16 volume) {
    __AXAuxCReturnVolume = volume;
}
