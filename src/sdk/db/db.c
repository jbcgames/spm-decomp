#include <common.h>

typedef struct DBInterface {
    u32 bPresent;
    u32 exceptionMask;
    void (*ExceptionDestination)(void);
    void *exceptionReturn;
} DBInterface;

extern void OSReport(const char *msg, ...);
extern void OSDumpContext(void *context);
extern void PPCHalt(void);

DBInterface *__DBInterface;
s32 DBVerbose;

void DBInit(void);
void __DBExceptionDestinationAux(void);
void __DBExceptionDestination(void);
s32 __DBIsExceptionMarked(u8 exc);
void DBPrintf(const char *msg, ...);

void DBInit(void) {
    __DBInterface = (DBInterface *)0x80000040;
    __DBInterface->ExceptionDestination = (void (*)(void))((u32)__DBExceptionDestination - 0x80000000);
    DBVerbose = 1;
}

void __DBExceptionDestinationAux(void) {
    void *context = (void *)(*(u32 *)0x000000C0 + 0x80000000);
    OSReport("DBExceptionDestination\n");
    OSDumpContext(context);
    PPCHalt();
}

asm void __DBExceptionDestination(void) {
    nofralloc
    mfmsr r3
    ori r3, r3, 0x30
    mtmsr r3
    b __DBExceptionDestinationAux
}

s32 __DBIsExceptionMarked(u8 exc) {
    u32 mask = 1u << exc;
    return (s32)(__DBInterface->exceptionMask & mask);
}

void DBPrintf(const char *msg, ...) {
    (void)msg;
}
