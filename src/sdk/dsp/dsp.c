#include <common.h>

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

typedef struct DSPTaskInfo DSPTaskInfo;
typedef void (*DSPCallback)(void *task);

struct DSPTaskInfo {
    volatile u32 state;
    volatile u32 priority;
    volatile u32 flags;
    u16 *iram_mmem_addr;
    u32 iram_length;
    u32 iram_addr;
    u16 *dram_mmem_addr;
    u32 dram_length;
    u32 dram_addr;
    u16 dsp_init_vector;
    u16 dsp_resume_vector;
    DSPCallback init_cb;
    DSPCallback res_cb;
    DSPCallback done_cb;
    DSPCallback req_cb;
    DSPTaskInfo *next;
    DSPTaskInfo *prev;
    s64 t_context;
    s64 t_task;
};

typedef struct OSContext {
    u8 pad[0x2C8];
} OSContext;

typedef void (*__OSInterruptHandler)(s16 interrupt, OSContext *context);

#define DSP_REG ((volatile u16 *)0xCC005000)

extern void OSRegisterVersion(const char *id);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern __OSInterruptHandler __OSSetInterruptHandler(s16 interrupt, __OSInterruptHandler handler);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern void __DSP_debug_printf(const char *fmt, ...);
extern void __DSPHandler(s16 interrupt, OSContext *context);
extern void __DSP_insert_task(DSPTaskInfo *task);
extern void __DSP_boot_task(DSPTaskInfo *task);

extern DSPTaskInfo *__DSP_curr_task;
extern DSPTaskInfo *__DSP_first_task;
extern DSPTaskInfo *__DSP_last_task;
extern DSPTaskInfo *__DSP_tmp_task;
extern DSPTaskInfo *__DSP_rude_task;
extern BOOL __DSP_rude_task_pending;

static const char *__DSPVersion = "<< RVL_SDK - DSP \trelease build: Nov 30 2006 03:26:46 (0x4199_60831) >>";
static BOOL __DSP_init_flag;

u32 DSPCheckMailToDSP(void);
u32 DSPCheckMailFromDSP(void);
u32 DSPReadMailFromDSP(void);
void DSPSendMailToDSP(u32 mail);
void DSPInit(void);
BOOL DSPCheckInit(void);
DSPTaskInfo *DSPAddTask(DSPTaskInfo *task);
DSPTaskInfo *DSPCancelTask(DSPTaskInfo *task);
DSPTaskInfo *DSPAssertTask(DSPTaskInfo *task);

u32 DSPCheckMailToDSP(void) {
    return (u32)((DSP_REG[0] & 0x8000) >> 15);
}

u32 DSPCheckMailFromDSP(void) {
    return (u32)((DSP_REG[2] & 0x8000) >> 15);
}

u32 DSPReadMailFromDSP(void) {
    u16 h = DSP_REG[2];
    u16 l = DSP_REG[3];
    return ((u32)h << 16) | l;
}

void DSPSendMailToDSP(u32 mail) {
    DSP_REG[0] = (u16)(mail >> 16);
    DSP_REG[1] = (u16)(mail & 0xFFFF);
}

void DSPInit(void) {
    BOOL old;
    u16 tmp;

    __DSP_debug_printf("DSPInit(): Build Date: %s %s\n", "Nov 30 2006", "03:26:46");

    if (__DSP_init_flag == TRUE) {
        return;
    }

    OSRegisterVersion(__DSPVersion);

    old = OSDisableInterrupts();
    __OSSetInterruptHandler(7, __DSPHandler);
    __OSUnmaskInterrupts(0x01000000);

    tmp = DSP_REG[5];
    tmp = (u16)((tmp & ~0xA8) | 0x800);
    DSP_REG[5] = tmp;

    tmp = DSP_REG[5];
    DSP_REG[5] = (u16)(tmp & ~0xAC);

    __DSP_tmp_task = NULL;
    __DSP_curr_task = NULL;
    __DSP_last_task = NULL;
    __DSP_first_task = NULL;
    __DSP_init_flag = TRUE;

    OSRestoreInterrupts(old);
}

BOOL DSPCheckInit(void) {
    return __DSP_init_flag;
}

DSPTaskInfo *DSPAddTask(DSPTaskInfo *task) {
    BOOL old;

    old = OSDisableInterrupts();
    __DSP_insert_task(task);
    task->state = 0;
    task->flags = 1;
    OSRestoreInterrupts(old);

    if (task == __DSP_first_task) {
        __DSP_boot_task(task);
    }

    return task;
}

DSPTaskInfo *DSPCancelTask(DSPTaskInfo *task) {
    BOOL old;

    old = OSDisableInterrupts();
    task->flags |= 2;
    OSRestoreInterrupts(old);
    return task;
}

static void DSPAssertInt(void) {
    BOOL old;
    u16 tmp;

    old = OSDisableInterrupts();
    tmp = DSP_REG[5];
    tmp = (u16)((tmp & ~0xA8) | 2);
    DSP_REG[5] = tmp;
    OSRestoreInterrupts(old);
}

DSPTaskInfo *DSPAssertTask(DSPTaskInfo *task) {
    BOOL old;

    old = OSDisableInterrupts();

    if (__DSP_curr_task == task) {
        __DSP_rude_task = task;
        __DSP_rude_task_pending = TRUE;
        OSRestoreInterrupts(old);
        return task;
    }

    if (task->priority < __DSP_curr_task->priority) {
        __DSP_rude_task = task;
        __DSP_rude_task_pending = TRUE;
        if (__DSP_curr_task->state == 1) {
            DSPAssertInt();
        }
        OSRestoreInterrupts(old);
        return task;
    }

    OSRestoreInterrupts(old);
    return NULL;
}
