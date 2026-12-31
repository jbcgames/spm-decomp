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
typedef UINT8 BD_ADDR[6];

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct _tle {
    struct _tle *p_next;
    struct _tle *p_prev;
    UINT32 pad;
    INT32 ticks;
    UINT32 param;
    UINT16 event;
    UINT8 in_use;
} TIMER_LIST_ENT;

typedef struct {
    TIMER_LIST_ENT *p_first;
    TIMER_LIST_ENT *p_last;
    INT32 last_ticks;
} TIMER_LIST_Q;

typedef struct {
    TIMER_LIST_ENT *p_tle;
    void (*timer_cb)(TIMER_LIST_ENT *p_tle);
} tBTU_TIMER_REG;

typedef struct {
    UINT16 event_range;
    void (*event_cb)(BT_HDR *p_msg);
} tBTU_EVENT_REG;

typedef struct {
    tBTU_TIMER_REG timer_reg[2];
    tBTU_EVENT_REG event_reg[6];
    TIMER_LIST_Q timer_queue;
} tBTU_CB;

extern void (*lbl_805af054)(int);
extern UINT8 lbl_805ae568;
extern UINT32 lbl_805ae56c;
extern UINT32 lbl_805af058;
extern UINT32 lbl_805af05c;
extern tBTU_CB btu_cb;

extern void btu_init_core(void);
extern void BTE_InitStack(void);
extern void bta_sys_init(void);
extern s64 OSGetTime(void);
extern void GKI_disable(void);
extern void GKI_enable(void);
extern void *GKI_read_mbox(UINT8 mbox);
extern void l2c_rcv_acl_data(BT_HDR *p_msg);
extern void l2c_link_segments_xmitted(BT_HDR *p_msg);
extern void btm_route_sco_data(BT_HDR *p_msg);
extern void btu_hcif_process_event(BT_HDR *p_msg);
extern void GKI_freebuf(void *p_buf);
extern void btu_hcif_send_cmd(BT_HDR *p_msg);
extern UINT16 GKI_update_timer_list(TIMER_LIST_Q *p_timer_listq, INT32 num_units_since_last_update);
extern void GKI_remove_from_timer_list(TIMER_LIST_Q *p_timer_listq, TIMER_LIST_ENT *p_tle);
extern void GKI_add_to_timer_list(TIMER_LIST_Q *p_timer_listq, TIMER_LIST_ENT *p_tle);
extern void btm_dev_timeout(TIMER_LIST_ENT *p_tle);
extern void btm_acl_timeout(TIMER_LIST_ENT *p_tle);
extern void l2c_process_timeout(TIMER_LIST_ENT *p_tle);
extern void sdp_conn_timeout(void *p_ccb);
extern void btm_inq_rmt_name_failed(void);
extern void btm_discovery_timeout(void);
extern void rfcomm_process_timeout(TIMER_LIST_ENT *p_tle);
extern void btu_hcif_cmd_timeout(void);
extern void hidh_proc_repage_timeout(TIMER_LIST_ENT *p_tle);
extern void bta_sys_event(BT_HDR *p_msg);
extern void bta_sys_timer_update(void);

void func_802a2310(INT8 status);
void btu_task_init(void);
void btu_task_msg_handler(void);
void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout);
void btu_stop_timer(TIMER_LIST_ENT *p_tle);
void bdcpy(BD_ADDR a, const BD_ADDR b);
int bdcmp(const BD_ADDR a, const BD_ADDR b);

void func_802a2310(INT8 status) {
    if (lbl_805af054 != NULL) {
        if (status >= 0) {
            lbl_805af054(0);
        } else {
            lbl_805af054(1);
        }
    }
}

void btu_task_init(void) {
    lbl_805ae568 = 1;
    lbl_805ae56c = 1;
    lbl_805af058 = 0;
    lbl_805af05c = 0;
    btu_init_core();
    BTE_InitStack();
    bta_sys_init();
}

void btu_task_msg_handler(void) {
    UINT16 event;
    BT_HDR *p_msg;
    UINT16 mask;
    UINT8 i;
    BOOLEAN handled;
    BOOLEAN done = FALSE;

    OSGetTime();
    lbl_805af058++;

    GKI_disable();
    if (lbl_805ae56c != 0) {
        lbl_805ae56c = 0;
        lbl_805ae568 = 1;
    } else {
        lbl_805ae568++;
        GKI_enable();
        return;
    }
    GKI_enable();

    event = 5;
    if (lbl_805af058 > lbl_805af05c + 500) {
        lbl_805af05c = lbl_805af058;
        event |= 0x30;
    }

    while (!done) {
        done = TRUE;

        if (event & 1) {
            while ((p_msg = (BT_HDR *)GKI_read_mbox(0)) != NULL) {
                done = FALSE;
                mask = (UINT16)(p_msg->event & 0xFF00);
                switch (mask) {
                    case 0x1100:
                        l2c_rcv_acl_data(p_msg);
                        break;
                    case 0x1900:
                        l2c_link_segments_xmitted(p_msg);
                        break;
                    case 0x1200:
                        btm_route_sco_data(p_msg);
                        break;
                    case 0x1000:
                        btu_hcif_process_event(p_msg);
                        GKI_freebuf(p_msg);
                        break;
                    case 0x1600:
                        btu_hcif_send_cmd(p_msg);
                        break;
                    default:
                        i = 0;
                        handled = FALSE;
                        for (; !handled && i < 6; i++) {
                            if (btu_cb.event_reg[i].event_cb == NULL) {
                                continue;
                            }
                            if (mask == btu_cb.event_reg[i].event_range) {
                                if (btu_cb.event_reg[i].event_cb != NULL) {
                                    btu_cb.event_reg[i].event_cb(p_msg);
                                    handled = TRUE;
                                }
                            }
                        }
                        if (!handled) {
                            GKI_freebuf(p_msg);
                        }
                        break;
                }
            }
        }

        if (event & 0x10) {
            TIMER_LIST_ENT *p_tle;
            GKI_update_timer_list(&btu_cb.timer_queue, 1);
            event &= ~0x10;

            while ((btu_cb.timer_queue.p_first != NULL) && (btu_cb.timer_queue.p_first->ticks == 0)) {
                p_tle = btu_cb.timer_queue.p_first;
                done = FALSE;
                GKI_remove_from_timer_list(&btu_cb.timer_queue, p_tle);

                switch (p_tle->event) {
                    case 1:
                        btm_dev_timeout(p_tle);
                        break;
                    case 9:
                        btm_acl_timeout(p_tle);
                        break;
                    case 2:
                    case 3:
                    case 4:
                        l2c_process_timeout(p_tle);
                        break;
                    case 5:
                        sdp_conn_timeout((void *)p_tle->param);
                        break;
                    case 10:
                        btm_inq_rmt_name_failed();
                        break;
                    case 8:
                        btm_discovery_timeout();
                        break;
                    case 11:
                    case 12:
                        rfcomm_process_timeout(p_tle);
                        break;
                    case 60:
                        btu_hcif_cmd_timeout();
                        break;
                    case 66:
                        hidh_proc_repage_timeout(p_tle);
                        break;
                    case 22:
                        ((void (*)(TIMER_LIST_ENT *))p_tle->param)(p_tle);
                        break;
                    default:
                        i = 0;
                        handled = FALSE;
                        for (; !handled && i < 2; i++) {
                            if (btu_cb.timer_reg[i].timer_cb == NULL) {
                                continue;
                            }
                            if (btu_cb.timer_reg[i].p_tle == p_tle) {
                                btu_cb.timer_reg[i].timer_cb(p_tle);
                                handled = TRUE;
                            }
                        }
                        break;
                }
            }
        }

        if (event & 4) {
            while ((p_msg = (BT_HDR *)GKI_read_mbox(2)) != NULL) {
                done = FALSE;
                bta_sys_event(p_msg);
            }
        }

        if (event & 0x20) {
            event &= ~0x20;
            bta_sys_timer_update();
        }

        if (event & 0x8000) {
            break;
        }
    }

    lbl_805ae56c = 1;
}

void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout) {
    GKI_remove_from_timer_list(&btu_cb.timer_queue, p_tle);
    p_tle->event = type;
    p_tle->ticks = (INT32)timeout;
    GKI_add_to_timer_list(&btu_cb.timer_queue, p_tle);
}

void btu_stop_timer(TIMER_LIST_ENT *p_tle) {
    GKI_remove_from_timer_list(&btu_cb.timer_queue, p_tle);
}

void bdcpy(BD_ADDR a, const BD_ADDR b) {
    int i;
    for (i = 0; i < 6; i++) {
        a[i] = b[i];
    }
}

int bdcmp(const BD_ADDR a, const BD_ADDR b) {
    int i;
    for (i = 0; i < 6; i++) {
        if (*a++ != *b++) {
            return -1;
        }
    }
    return 0;
}
