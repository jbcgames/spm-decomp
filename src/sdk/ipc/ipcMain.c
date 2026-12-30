#include <common.h>

extern void *__OSGetIPCBufferHi(void);
extern void *__OSGetIPCBufferLo(void);

static u8 Initialized;
static void *IPCBufferLo;
static void *IPCBufferHi;
static void *IPCBufferLoOrig;
static void *IPCBufferHiOrig;

void IPCInit(void);
u32 IPCReadReg(s32 index);
void IPCWriteReg(s32 index, u32 data);
void *IPCGetBufferHi(void);
void *IPCGetBufferLo(void);
void IPCSetBufferLo(void *newLo);

void IPCInit(void) {
    if (!Initialized) {
        IPCBufferHiOrig = __OSGetIPCBufferHi();
        IPCBufferLoOrig = __OSGetIPCBufferLo();
        IPCBufferHi = IPCBufferHiOrig;
        IPCBufferLo = IPCBufferLoOrig;
        Initialized = 1;
    }
}

u32 IPCReadReg(s32 index) {
    return ((volatile u32 *)0xCD000000)[index];
}

void IPCWriteReg(s32 index, u32 data) {
    ((volatile u32 *)0xCD000000)[index] = data;
}

void *IPCGetBufferHi(void) {
    return IPCBufferHi;
}

void *IPCGetBufferLo(void) {
    return IPCBufferLo;
}

void IPCSetBufferLo(void *newLo) {
    IPCBufferLo = newLo;
}
