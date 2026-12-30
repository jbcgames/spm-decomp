#include <common.h>

extern void OSRegisterVersion(const char *id);
extern void __AXAllocInit(void);
extern void __AXVPBInit(void);
extern void __AXSPBInit(void);
extern void __AXAuxInit(void);
extern void __AXClInit(void);
extern void __AXOutInit(u32 outputBufferMode);
extern void __AXOutQuit(void);
extern void __AXAllocQuit(void);
extern void __AXVPBQuit(void);
extern void __AXSPBQuit(void);
extern void __AXAuxQuit(void);
extern void __AXClQuit(void);

static const char *__AXVersion = "<< RVL_SDK - AX \trelease build: Dec 11 2006 16:08:25 (0x4199_60831) >>";
static s32 __init;

void AXInit(void);
void AXQuit(void);

void AXInit(void) {
    if (!__init) {
        OSRegisterVersion(__AXVersion);
        __AXAllocInit();
        __AXVPBInit();
        __AXSPBInit();
        __AXAuxInit();
        __AXClInit();
        __AXOutInit(0);
        __init = 1;
    }
}

void AXQuit(void) {
    if (__init) {
        __AXOutQuit();
        __AXAllocQuit();
        __AXVPBQuit();
        __AXSPBQuit();
        __AXAuxQuit();
        __AXClQuit();
        __init = 0;
    }
}
