#include <common.h>

static void *IpcBufferHi;
static void *IpcBufferLo;

void *__OSGetIPCBufferHi(void);
void *__OSGetIPCBufferLo(void);
void __OSInitIPCBuffer(void);

void *__OSGetIPCBufferHi(void) {
    return IpcBufferHi;
}

void *__OSGetIPCBufferLo(void) {
    return IpcBufferLo;
}

void __OSInitIPCBuffer(void) {
    IpcBufferLo = *(void **)0x80003130;
    IpcBufferHi = *(void **)0x80003134;
}
