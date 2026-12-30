#include <common.h>

typedef struct {
    u8 int_index;
    s32 int_state[8];
    u8 pad0[0x287E8 - 0x24];
    u32 task_state_pad[6];
    u8 OSRdyTbl[8];
    u16 OSWaitEvt[8];
    u8 pad1[0x28848 - 0x28818];
    u32 OSWaitTmr2;
    u8 pad2[0x28AE0 - 0x2884C];
} tGKI_CB_PPC;

extern tGKI_CB_PPC gki_cb;
extern void *memset(void *dst, int c, u32 n);
extern void gki_buffer_init(void);
extern void gki_timers_init(void);
extern s32 OSEnableInterrupts(void);
extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern void *App_MEMAlloc(u32 size);

void GKI_init(void);
void GKI_shutdown(void);
void GKI_run(void *p_task_id);
void GKI_sched_lock(void);
void GKI_sched_unlock(void);
void GKI_delay(u32 timeout);
u8 GKI_send_event(u8 task_id, u16 event);
u8 GKI_get_taskid(void);
void GKI_enable(void);
void GKI_disable(void);
void GKI_exception(u16 code, char *msg);
void *GKI_os_malloc(u32 size);

void GKI_init(void) {
    memset(&gki_cb, 0, sizeof(gki_cb));
    gki_buffer_init();
    gki_timers_init();

    gki_cb.OSRdyTbl[2] = 1;
    gki_cb.task_state_pad[0] = 0;
    gki_cb.OSWaitTmr2 = 0;
    gki_cb.OSWaitEvt[2] = 0;

    gki_cb.int_index = 0;
    gki_cb.int_state[gki_cb.int_index] = OSEnableInterrupts();
    gki_cb.int_index++;
}

void GKI_shutdown(void) {
    GKI_disable();
    gki_cb.OSRdyTbl[2] = 0;
    GKI_enable();

    while (gki_cb.int_index != 0) {
        GKI_enable();
    }
}

void GKI_run(void *p_task_id) {
    (void)p_task_id;
}

void GKI_sched_lock(void) {
}

void GKI_sched_unlock(void) {
}

void GKI_delay(u32 timeout) {
    (void)timeout;
}

u8 GKI_send_event(u8 task_id, u16 event) {
    if (task_id >= 8) {
        return 1;
    }

    GKI_disable();
    gki_cb.OSWaitEvt[task_id] |= event;
    GKI_enable();
    return 0;
}

u8 GKI_get_taskid(void) {
    return 2;
}

void GKI_enable(void) {
    gki_cb.int_index--;
    OSRestoreInterrupts(gki_cb.int_state[gki_cb.int_index]);
}

void GKI_disable(void) {
    gki_cb.int_state[gki_cb.int_index] = OSDisableInterrupts();
    gki_cb.int_index++;
}

void GKI_exception(u16 code, char *msg) {
    (void)code;
    (void)msg;
}

void *GKI_os_malloc(u32 size) {
    void *p = App_MEMAlloc(size);
    if (p == NULL) {
        return NULL;
    }
    return p;
}
