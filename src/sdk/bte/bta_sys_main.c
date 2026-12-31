typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned char UINT8;
typedef signed char INT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef int INT32;
#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)

typedef UINT8 BOOLEAN;

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef BOOLEAN (*tBTA_SYS_EVT_HDLR)(BT_HDR *p_msg);
typedef void (*tBTA_SYS_DISABLE)(void);

typedef struct {
    tBTA_SYS_EVT_HDLR evt_hdlr;
    tBTA_SYS_DISABLE disable;
} tBTA_SYS_REG;

typedef struct {
    UINT16 mbox_evt;
    UINT8 mbox;
    UINT8 timer;
    UINT8 trace_level;
} tBTA_SYS_CFG;

typedef struct {
    u8 data[0x14];
} tPTIM_CB;

typedef struct {
    const tBTA_SYS_REG *reg[26];
    tPTIM_CB ptim_cb;
    BOOLEAN timers_disabled;
    UINT8 task_id;
    BOOLEAN is_vt_unloading;
    u8 pad;
    void *p_rm_cb;
    void *p_pm_cb;
    void *p_compress_cb;
} tBTA_SYS_CB;

extern tBTA_SYS_CB lbl_80599d78;
extern tBTA_SYS_CFG *lbl_805ae550;
extern UINT8 appl_trace_level;

extern void *memset(void *, int, unsigned long);
extern void ptim_init(tPTIM_CB *p_cb, UINT16 period, UINT8 timer_id);
extern UINT8 GKI_get_taskid(void);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void bta_dm_immediate_disable(void);
extern void GKI_freebuf(void *p_buf);
extern void ptim_timer_update(tPTIM_CB *p_cb);
extern void GKI_send_msg(UINT8 task_id, UINT8 mbox, void *msg);
extern void ptim_start_timer(tPTIM_CB *p_cb, void *p_tle, UINT16 type, INT32 timeout);
extern void ptim_stop_timer(tPTIM_CB *p_cb, void *p_tle);

void bta_sys_init(void);
void bta_sys_event(BT_HDR *p_msg);
void bta_sys_timer_update(void);
void bta_sys_register(UINT8 id, const tBTA_SYS_REG *p_reg);
void bta_sys_sendmsg(void *p_msg);
void bta_sys_start_timer(void *p_tle, UINT16 type, INT32 timeout);
void bta_sys_stop_timer(void *p_tle);
void bta_sys_disable(void);
void bta_sys_set_trace_level(UINT8 level);

void bta_sys_init(void) {
    memset(&lbl_80599d78, 0, sizeof(tBTA_SYS_CB));
    ptim_init(&lbl_80599d78.ptim_cb, 1000, lbl_805ae550->timer);
    lbl_80599d78.task_id = GKI_get_taskid();
    appl_trace_level = lbl_805ae550->trace_level;
}

void bta_sys_event(BT_HDR *p_msg) {
    UINT8 id;
    BOOLEAN freebuf = TRUE;

    if (appl_trace_level >= 4) {
        LogMsg_1(0x503, "BTA got event 0x%x", p_msg->event);
    }

    id = (UINT8)(p_msg->event >> 8);

    if (lbl_80599d78.is_vt_unloading) {
        if (p_msg->event == 0x101) {
            bta_dm_immediate_disable();
        }
        GKI_freebuf(p_msg);
        return;
    }

    if ((id < 26) && (lbl_80599d78.reg[id] != NULL)) {
        freebuf = lbl_80599d78.reg[id]->evt_hdlr(p_msg);
    } else {
        if (appl_trace_level >= 2) {
            LogMsg_1(0x501, "BTA got unregistered event id %d", id);
        }
    }

    if (freebuf) {
        GKI_freebuf(p_msg);
    }
}

void bta_sys_timer_update(void) {
    if (!lbl_80599d78.timers_disabled) {
        ptim_timer_update(&lbl_80599d78.ptim_cb);
    }
}

void bta_sys_register(UINT8 id, const tBTA_SYS_REG *p_reg) {
    lbl_80599d78.reg[id] = p_reg;
}

void bta_sys_sendmsg(void *p_msg) {
    GKI_send_msg(lbl_80599d78.task_id, lbl_805ae550->mbox, p_msg);
}

void bta_sys_start_timer(void *p_tle, UINT16 type, INT32 timeout) {
    ptim_start_timer(&lbl_80599d78.ptim_cb, p_tle, type, timeout);
}

void bta_sys_stop_timer(void *p_tle) {
    ptim_stop_timer(&lbl_80599d78.ptim_cb, p_tle);
}

void bta_sys_disable(void) {
    int i;

    for (i = 0; i < 26; i++) {
        if (lbl_80599d78.reg[i] != NULL) {
            if (lbl_80599d78.reg[i]->disable != NULL) {
                lbl_80599d78.reg[i]->disable();
            }
        }
    }
}

void bta_sys_set_trace_level(UINT8 level) {
    appl_trace_level = level;
}
