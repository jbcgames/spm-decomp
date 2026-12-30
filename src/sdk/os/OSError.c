#include <common.h>
#include <msl/stdarg.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

typedef s64 OSTime;
typedef u16 OSError;

typedef struct OSContext {
    u32 gpr[32];
    u32 cr;
    u32 lr;
    u32 ctr;
    u32 xer;
    f64 fpr[32];
    u32 fpscr_pad;
    u32 fpscr;
    u32 srr0;
    u32 srr1;
    u16 mode;
    u16 state;
    u32 gqr[8];
    u32 psf_pad;
    f64 psf[32];
} OSContext;

typedef struct OSThread OSThread;
typedef struct OSThreadLink {
    OSThread *next;
    OSThread *prev;
} OSThreadLink;

struct OSThread {
    OSContext context;
    u16 state;
    u16 attr;
    s32 suspend;
    s32 priority;
    s32 base;
    void *val;
    void *queue;
    OSThreadLink link;
    u8 pad[0x2FC - 0x2E8];
    OSThreadLink linkActive;
};

typedef void (*OSErrorHandler)(OSError error, OSContext *context, ...);

extern OSErrorHandler __OSErrorTable[17];
extern u32 lbl_805ae258; /* __OSFpscrEnableBits */
extern s16 __OSLastInterrupt;
extern u32 __OSLastInterruptSrr0;
extern OSTime __OSLastInterruptTime;

extern int vprintf(const char *format, va_list arg);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern u32 PPCMfmsr(void);
extern void PPCMtmsr(u32 newMSR);
extern u32 PPCMffpscr(void);
extern void PPCMtfpscr(u32 newFPSCR);
extern OSTime OSGetTime(void);
extern void OSSaveFPUContext(OSContext *context);
extern s32 OSDisableScheduler(void);
extern s32 OSEnableScheduler(void);
extern void __OSReschedule(void);
extern void OSLoadContext(OSContext *context);
extern void OSDumpContext(OSContext *context);
extern void PPCHalt(void);

__declspec(weak) void OSReport(const char *msg, ...);
void OSVReport(const char *msg, va_list list);
OSErrorHandler OSSetErrorHandler(OSError error, OSErrorHandler handler);
void __OSUnhandledException(u8 exception, OSContext *context, u32 dsisr, u32 dar);

__declspec(weak) void OSReport(const char *msg, ...) {
    va_list marker;
    va_start(marker, msg);
    vprintf(msg, marker);
    va_end(marker);
}

void OSVReport(const char *msg, va_list list) {
    vprintf(msg, list);
}

OSErrorHandler OSSetErrorHandler(OSError error, OSErrorHandler handler) {
    OSErrorHandler prevHandler;
    BOOL enabled;
    u32 msr;
    u32 fpscr;
    OSThread *thread;
    int i;

    enabled = OSDisableInterrupts();
    prevHandler = __OSErrorTable[error];
    __OSErrorTable[error] = handler;

    if (error == 16) {
        msr = PPCMfmsr();
        PPCMtmsr(msr | 0x2000);
        fpscr = PPCMffpscr();

        if (handler != NULL) {
            for (thread = *(OSThread **)0x800000DC; thread != NULL; thread = thread->linkActive.next) {
                thread->context.srr1 |= 0x900;
                if ((thread->context.state & 1) == 0) {
                    thread->context.state |= 1;
                    for (i = 0; i < 32; ++i) {
                        *(u64 *)&thread->context.fpr[i] = (u64)-1;
                        *(u64 *)&thread->context.psf[i] = (u64)-1;
                    }
                    thread->context.fpscr = 4;
                }
                thread->context.fpscr |= lbl_805ae258 & 0xF8;
                thread->context.fpscr &= ~0x9FFA0700;
            }
            fpscr |= lbl_805ae258 & 0xF8;
            msr |= 0x900;
        } else {
            for (thread = *(OSThread **)0x800000DC; thread != NULL; thread = thread->linkActive.next) {
                thread->context.srr1 &= ~0x900;
                thread->context.fpscr &= ~0xF8;
                thread->context.fpscr &= ~0x9FFA0700;
            }
            fpscr &= ~0xF8;
            msr &= ~0x900;
        }

        fpscr &= ~0x9FFA0700;
        PPCMtfpscr(fpscr);
        PPCMtmsr(msr);
    }

    OSRestoreInterrupts(enabled);
    return prevHandler;
}

void __OSUnhandledException(u8 exception, OSContext *context, u32 dsisr, u32 dar) {
    OSTime now;
    u32 msr;
    u32 fpscr;

    now = OSGetTime();
    if (!(context->srr1 & 2)) {
        OSReport("Non-recoverable Exception %d", exception);
    } else {
        if (exception == 6 && (context->srr1 & 0x100000) && __OSErrorTable[16] != NULL) {
            exception = 16;
            msr = PPCMfmsr();
            PPCMtmsr(msr | 0x2000);
            if (*(OSContext **)0x800000D8 != NULL) {
                OSSaveFPUContext(*(OSContext **)0x800000D8);
            }
            fpscr = PPCMffpscr();
            PPCMtfpscr(fpscr & ~0x9FFA0700);
            PPCMtmsr(msr);

            if (*(OSContext **)0x800000D8 == context) {
                OSDisableScheduler();
                __OSErrorTable[16](16, context, dsisr, dar);
                context->srr1 &= ~0x2000;
                *(OSContext **)0x800000D8 = NULL;
                context->fpscr &= ~0x9FFA0700;
                OSEnableScheduler();
                __OSReschedule();
            } else {
                context->srr1 &= ~0x2000;
                *(OSContext **)0x800000D8 = NULL;
            }
            OSLoadContext(context);
        }

        if (__OSErrorTable[exception] != NULL) {
            OSDisableScheduler();
            __OSErrorTable[exception](exception, context, dsisr, dar);
            OSEnableScheduler();
            __OSReschedule();
            OSLoadContext(context);
        }

        if (exception == 8) {
            OSLoadContext(context);
        }

        OSReport("Unhandled Exception %d", exception);
    }

    OSReport("\n");
    OSDumpContext(context);
    OSReport("\nDSISR = 0x%08x                   DAR  = 0x%08x\n", dsisr, dar);
    OSReport("TB = 0x%016llx\n", now);

    switch (exception) {
        case 2:
            OSReport("\nInstruction at 0x%x (read from SRR0) attempted to access invalid address 0x%x (read from DAR)\n",
                     context->srr0, dar);
            break;
        case 3:
            OSReport("\nAttempted to fetch instruction from invalid address 0x%x (read from SRR0)\n",
                     context->srr0);
            break;
        case 5:
            OSReport("\nInstruction at 0x%x (read from SRR0) attempted to access unaligned address 0x%x (read from DAR)\n",
                     context->srr0, dar);
            break;
        case 6:
            OSReport("\nProgram exception : Possible illegal instruction/operation at or around 0x%x (read from SRR0)\n",
                     context->srr0, dar);
            break;
        case 15:
            OSReport("\n");
            OSReport("AI DMA Address =   0x%04x%04x\n",
                     ((volatile u16 *)0xCC005000)[24], ((volatile u16 *)0xCC005000)[25]);
            OSReport("ARAM DMA Address = 0x%04x%04x\n",
                     ((volatile u16 *)0xCC005000)[16], ((volatile u16 *)0xCC005000)[17]);
            OSReport("DI DMA Address =   0x%08x\n",
                     ((volatile u32 *)0xCD006000)[5]);
            break;
    }

    OSReport("\nLast interrupt (%d): SRR0 = 0x%08x  TB = 0x%016llx\n",
             __OSLastInterrupt, __OSLastInterruptSrr0, __OSLastInterruptTime);
    PPCHalt();
}
