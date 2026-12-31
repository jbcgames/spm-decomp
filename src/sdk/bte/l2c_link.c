
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];
typedef UINT8 DEV_CLASS[3];

#define TRUE 1
#define FALSE 0
#define NULL 0

#define MAX_L2CAP_LINKS 4
#define L2CAP_MIN_OFFSET 9
#define L2CAP_PKT_OVERHEAD 4
#define HCI_DATA_PREAMBLE_SIZE 4
#define L2CAP_PKT_START 2
#define L2CAP_MTU_SIZE 1691
#define L2CAP_LINK_CONNECT_TOUT 60
#define L2CAP_LINK_CONNECT_TOUT_EXT 120
#define L2CAP_ECHO_RSP_TOUT 30
#define L2CAP_LINK_DISCONNECT_TOUT 30
#define L2CAP_LINK_FLOW_CONTROL_TOUT 2
#define L2CAP_LINK_UNPARK_TOUT 1
#define BTU_TTYPE_L2CAP_LINK 2
#define L2CAP_CMD_POOL_ID 2
#define HCI_ERR_MAX_NUM_OF_CONNECTIONS 0x09
#define HCI_ERR_PEER_USER 0x13
#define HCI_ERR_HOST_REJECT_RESOURCES 0x14
#define HCI_ERR_HOST_REJECT_SECURITY 0x15
#define HCI_ERR_HOST_TIMEOUT 0x10
#define HCI_SUCCESS 0x00
#define HCI_ERR_CONN_CAUSE_LOCAL_HOST 0x16
#define BTM_SUCCESS 0
#define BTM_CMD_STARTED 1
#define BTM_PM_STS_PARK 3
#define BTM_PM_MD_ACTIVE 0
#define BTM_PM_SET_ONLY_ID 0x80
#define L2CAP_PING_RESULT_NO_RESP 2
#define L2CAP_FCR_CHAN_OPT_BASIC 0
#define L2CAP_ACL_PRIORITY_HIGH 1
#define L2CAP_HIGH_PRI_MIN_XMIT_QUOTA 3
#define L2CAP_INVALID_HANDLE 0xFFFF

#define STREAM_TO_UINT16(u16, p) { u16 = (UINT16)((UINT16)(*(p)) + ((UINT16)(*((p) + 1)) << 8)); (p) += 2; }
#define UINT16_TO_STREAM(p, u16) { *(p)++ = (UINT8)(u16); *(p)++ = (UINT8)((u16) >> 8); }

typedef enum {
    LST_DISCONNECTED,
    LST_CONNECT_HOLDING,
    LST_CONNECTING_WAIT_SWITCH,
    LST_CONNECTING,
    LST_CONNECTED,
    LST_DISCONNECTING
} tL2C_LINK_STATE;

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct _tle {
    struct _tle *p_next;
    struct _tle *p_prev;
    void *p_cback;
    UINT32 param;
    UINT32 ticks;
    UINT16 event;
    UINT8 in_use;
    UINT8 pad;
} TIMER_LIST_ENT;

typedef struct {
    void *p_first;
    void *p_last;
    UINT16 count;
    UINT16 pad;
} BUFFER_Q;

typedef void (tL2CA_ECHO_RSP_CB)(UINT16 result);
typedef void (tL2CA_CONGESTION_STATUS_CB)(UINT16 cid, BOOLEAN is_congested);
typedef void (tL2CA_QOS_VIOLATION_IND_CB)(BD_ADDR bd_addr);

typedef struct {
    UINT8 pad_00[0x20];
    tL2CA_QOS_VIOLATION_IND_CB *pL2CA_QoSViolationInd_Cb;
    void *pL2CA_DataInd_Cb;
    tL2CA_CONGESTION_STATUS_CB *pL2CA_CongestionStatus_Cb;
} tL2C_RCB;

typedef struct t_l2c_ccb tL2C_CCB;
typedef struct t_l2c_lcb tL2C_LCB;

struct t_l2c_ccb {
    BOOLEAN in_use;
    UINT8 pad_01[3];
    UINT32 chnl_state;
    tL2C_CCB *p_next_ccb;
    tL2C_CCB *p_prev_ccb;
    tL2C_LCB *p_lcb;
    UINT16 local_cid;
    UINT16 remote_cid;
    TIMER_LIST_ENT timer_entry;
    tL2C_RCB *p_rcb;
    UINT8 pad_34[0x70 - 0x34];
    BUFFER_Q xmit_hold_q;
};

struct t_l2c_lcb {
    BOOLEAN in_use;
    UINT8 pad_01[3];
    tL2C_LINK_STATE link_state;
    tL2C_CCB *p_first_ccb;
    tL2C_CCB *p_last_ccb;
    TIMER_LIST_ENT timer_entry;
    UINT16 handle;
    BD_ADDR remote_bd_addr;
    UINT8 link_role;
    UINT8 pad_31[3];
    UINT16 link_xmit_quota;
    UINT16 link_xmit_window;
    UINT16 sent_not_acked;
    UINT16 cong_start;
    UINT16 cong_end;
    UINT16 cong_discard;
    BOOLEAN partial_segment_being_sent;
    BOOLEAN cong_sent;
    UINT8 pad_42[2];
    BUFFER_Q link_xmit_data_q;
    BT_HDR *p_hcit_rcv_acl;
    tL2CA_ECHO_RSP_CB *p_echo_rsp_cb;
    UINT16 idle_timeout;
    UINT8 acl_priority;
    UINT8 pad_5b;
};

typedef struct {
    BD_ADDR bd_addr;
    UINT8 status;
    UINT8 pad_07[3];
    UINT16 l2cap_result;
    UINT16 l2cap_status;
    UINT16 remote_cid;
} tL2C_CONN_INFO;

typedef struct {
    UINT8 l2cap_trace_level;
    UINT8 pad_01;
    UINT16 num_lm_acl_bufs;
    UINT16 controller_xmit_window;
    UINT16 pad_06;
    tL2C_LCB lcb_pool[MAX_L2CAP_LINKS];
    UINT8 pad_178[0x7b8 - 0x178];
    UINT16 num_links_active;
    UINT16 pad_7ba;
    tL2C_LCB *p_cur_hcit_lcb;
} tL2C_CB;

typedef struct {
    UINT8 pad_00[0x7c];
    UINT16 hcit_acl_data_size;
    UINT16 hcit_acl_pkt_size;
} tBTU_CB;

typedef struct {
    UINT8 pad_00[0x27bf];
    UINT8 acl_disc_reason;
} tBTM_CB;

typedef struct {
    UINT8 pad_00[0x22];
    DEV_CLASS dev_class;
    UINT8 pad_25[0x35 - 0x25];
    UINT8 sec_bd_name[1];
} tBTM_SEC_DEV_REC;

typedef struct {
    UINT16 max;
    UINT16 min;
    UINT16 attempt;
    UINT16 timeout;
    UINT8 mode;
} tBTM_PM_PWR_MD;

extern tL2C_CB l2cb;
extern tBTU_CB btu_cb;
extern tBTM_CB btm_cb;

extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void *GKI_getpoolbuf(UINT8 pool_id);
extern void GKI_freebuf(void *p_buf);
extern void GKI_enqueue(BUFFER_Q *p_q, void *p_buf);
extern void GKI_enqueue_head(BUFFER_Q *p_q, void *p_buf);
extern void *GKI_dequeue(BUFFER_Q *p_q);
extern void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout);
extern void btu_stop_timer(TIMER_LIST_ENT *p_tle);
extern void bte_hcisu_send(BT_HDR *p_msg, UINT16 event);
extern tL2C_LCB *l2cu_find_lcb_by_bd_addr(BD_ADDR p_bd_addr);
extern tL2C_LCB *l2cu_find_lcb_by_handle(UINT16 handle);
extern tL2C_LCB *l2cu_find_lcb_by_state(tL2C_LINK_STATE state);
extern tL2C_LCB *l2cu_allocate_lcb(BD_ADDR p_bd_addr);
extern void l2cu_release_lcb(tL2C_LCB *p_lcb);
extern UINT8 l2cu_get_conn_role(tL2C_LCB *p_this_lcb);
extern BOOLEAN l2cu_lcb_disconnecting(void);
extern BOOLEAN l2cu_create_conn(tL2C_LCB *p_lcb);
extern BOOLEAN l2cu_create_conn_after_switch(tL2C_LCB *p_lcb);
extern void l2cu_send_peer_echo_req(tL2C_LCB *p_lcb, UINT8 *p_data, UINT16 data_len);
extern void l2c_csm_execute(tL2C_CCB *p_ccb, UINT16 event, void *p_data);
extern void l2c_process_held_packets(BOOLEAN timed_out);
extern void btsnd_hcic_accept_conn(void *buffer, BD_ADDR bd_addr, UINT8 role);
extern void btsnd_hcic_reject_conn(void *buffer, BD_ADDR bd_addr, UINT8 reason);
extern BOOLEAN btm_sec_is_bonding(UINT16 handle);
extern tBTM_SEC_DEV_REC *btm_find_dev(BD_ADDR bd_addr);
extern void btm_acl_created(BD_ADDR bda, DEV_CLASS dc, UINT8 *bdn, UINT16 hci_handle, UINT8 link_role);
extern void btm_sco_acl_removed(BD_ADDR bda);
extern UINT8 btm_sec_disconnect(UINT16 handle, UINT8 reason);
extern UINT8 BTM_ReadPowerMode(BD_ADDR remote_bda, UINT8 *p_mode);
extern UINT8 BTM_SetPowerMode(UINT8 pm_id, BD_ADDR remote_bda, tBTM_PM_PWR_MD *p_mode);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
extern void LogMsg_6(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4, UINT32 p5, UINT32 p6);

void forward_peer_data(tL2C_CCB *p_ccb, BT_HDR *p_buf);
void l2c_link_hci_conn_req(BD_ADDR bd_addr);
BOOLEAN l2c_link_hci_conn_comp(UINT8 status, UINT16 handle, BD_ADDR p_bda);
void l2c_link_sec_comp(BD_ADDR p_bda, void *p_ref_data, UINT8 status);
BOOLEAN l2c_link_hci_disc_comp(UINT16 handle, UINT8 reason);
BOOLEAN l2c_link_hci_qos_violation(UINT16 handle);
void l2c_link_timeout(tL2C_LCB *p_lcb);
BOOLEAN l2c_link_send_to_lower(tL2C_LCB *p_lcb, BT_HDR *p_buf);
void l2c_link_check_send_pkts(tL2C_LCB *p_lcb, tL2C_CCB *p_ccb, BT_HDR *p_buf);
void l2c_link_adjust_allocation(void);
void l2c_link_process_num_completed_pkts(UINT8 *p);
void l2c_link_processs_num_bufs(UINT16 num_lm_acl_bufs);
BT_HDR *l2cap_link_chk_pkt_start(BT_HDR *p_msg);
BOOLEAN l2cap_link_chk_pkt_end(void);
void l2c_link_role_changed(BD_ADDR bd_addr, UINT8 new_role);
void l2c_link_role_change_failed(void);
void l2c_link_segments_xmitted(BT_HDR *p_msg);
void l2c_pin_code_request(BD_ADDR bd_addr);

void forward_peer_data(tL2C_CCB *p_ccb, BT_HDR *p_buf) {
    UINT8 *p;

    if (p_buf && p_ccb->xmit_hold_q.count) {
        GKI_enqueue(&p_ccb->xmit_hold_q, p_buf);
        p_buf = (BT_HDR *)GKI_dequeue(&p_ccb->xmit_hold_q);
    } else if (!p_buf) {
        p_buf = (BT_HDR *)GKI_dequeue(&p_ccb->xmit_hold_q);
    }

    while (p_buf) {
        if (p_buf->offset < L2CAP_MIN_OFFSET) {
            if (l2cb.l2cap_trace_level >= 1) {
                LogMsg_1(0x00080000, "L2CAP - cannot send buffer, offset: %d", p_buf->offset);
            }
            GKI_freebuf(p_buf);
            p_buf = (BT_HDR *)GKI_dequeue(&p_ccb->xmit_hold_q);
            continue;
        }

        p_buf->offset -= (L2CAP_PKT_OVERHEAD + HCI_DATA_PREAMBLE_SIZE);
        p_buf->len += L2CAP_PKT_OVERHEAD;

        p = (UINT8 *)(p_buf + 1) + p_buf->offset;

        UINT16_TO_STREAM(p, p_ccb->p_lcb->handle | (L2CAP_PKT_START << 12));

        if (p_buf->len > btu_cb.hcit_acl_data_size) {
            UINT16_TO_STREAM(p, btu_cb.hcit_acl_data_size);
        } else {
            UINT16_TO_STREAM(p, p_buf->len);
        }

        UINT16_TO_STREAM(p, p_buf->len - L2CAP_PKT_OVERHEAD);
        UINT16_TO_STREAM(p, p_ccb->remote_cid);

        p_buf->len += HCI_DATA_PREAMBLE_SIZE;

        l2c_link_check_send_pkts(p_ccb->p_lcb, NULL, p_buf);

        p_buf = (BT_HDR *)GKI_dequeue(&p_ccb->xmit_hold_q);
    }
}

void l2c_link_hci_conn_req(BD_ADDR bd_addr) {
    tL2C_LCB *p_lcb;
    void *p_buf;

    if ((p_buf = GKI_getpoolbuf(L2CAP_CMD_POOL_ID)) == NULL) {
        return;
    }

    p_lcb = l2cu_find_lcb_by_bd_addr(bd_addr);

    if (!p_lcb) {
        p_lcb = l2cu_allocate_lcb(bd_addr);
        if (!p_lcb) {
            btsnd_hcic_reject_conn(p_buf, bd_addr, HCI_ERR_HOST_REJECT_RESOURCES);
            if (l2cb.l2cap_trace_level >= 1) {
                LogMsg_0(0x00080000, "L2CAP failed to allocate LCB");
            }
            return;
        }

        p_lcb->link_role = l2cu_get_conn_role(p_lcb);
        btsnd_hcic_accept_conn(p_buf, bd_addr, p_lcb->link_role);
        p_lcb->link_state = LST_CONNECTING;
        btu_start_timer(&p_lcb->timer_entry, BTU_TTYPE_L2CAP_LINK, L2CAP_LINK_CONNECT_TOUT);
        return;
    }

    if ((p_lcb->link_state == LST_CONNECTING) || (p_lcb->link_state == LST_CONNECT_HOLDING)) {
        btsnd_hcic_accept_conn(p_buf, bd_addr, p_lcb->link_role);
        p_lcb->link_state = LST_CONNECTING;
    } else if (p_lcb->link_state == LST_DISCONNECTING) {
        btsnd_hcic_reject_conn(p_buf, bd_addr, HCI_ERR_HOST_REJECT_SECURITY);
    } else {
        if (l2cb.l2cap_trace_level >= 1) {
            LogMsg_0(0x00080000, "L2CAP got conn_req while connected");
        }
        GKI_freebuf(p_buf);
    }
}

BOOLEAN l2c_link_hci_conn_comp(UINT8 status, UINT16 handle, BD_ADDR p_bda) {
    tL2C_CONN_INFO ci;
    tL2C_LCB *p_lcb;
    tL2C_CCB *p_ccb;
    tBTM_SEC_DEV_REC *p_dev_rec;

    ci.status = status;
    memcpy(ci.bd_addr, p_bda, 6);

    p_lcb = l2cu_find_lcb_by_bd_addr(ci.bd_addr);

    if (!p_lcb) {
        if (!btm_sec_is_bonding(handle)) {
            if (l2cb.l2cap_trace_level >= 2) {
                LogMsg_0(0x00080001, "L2CAP got conn_comp for unknown BD_ADDR");
            }
        }
        return FALSE;
    }

    if (p_lcb->link_state != LST_CONNECTING) {
        if (l2cb.l2cap_trace_level >= 1) {
            LogMsg_2(0x00080000, "L2CAP got conn_comp in bad state: %d  status: 0x%d", p_lcb->link_state, status);
        }
        if (status != HCI_SUCCESS) {
            l2c_link_hci_disc_comp(p_lcb->handle, status);
        }
        return FALSE;
    }

    p_lcb->handle = handle;

    if (ci.status == HCI_SUCCESS) {
        p_lcb->link_state = LST_CONNECTED;

        if ((p_dev_rec = btm_find_dev(p_bda)) != NULL) {
            btm_acl_created(ci.bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name, handle, p_lcb->link_role);
        } else {
            btm_acl_created(ci.bd_addr, NULL, NULL, handle, p_lcb->link_role);
        }

        l2c_process_held_packets(FALSE);
        btu_stop_timer(&p_lcb->timer_entry);

        for (p_ccb = p_lcb->p_first_ccb; p_ccb; p_ccb = p_ccb->p_next_ccb) {
            l2c_csm_execute(p_ccb, 0, &ci);
        }

        if (p_lcb->p_echo_rsp_cb) {
            l2cu_send_peer_echo_req(p_lcb, NULL, 0);
            btu_start_timer(&p_lcb->timer_entry, BTU_TTYPE_L2CAP_LINK, L2CAP_ECHO_RSP_TOUT);
        } else if (!p_lcb->p_first_ccb) {
            btu_start_timer(&p_lcb->timer_entry, BTU_TTYPE_L2CAP_LINK, L2CAP_LINK_CONNECT_TOUT);
        }
    } else {
        if ((ci.status == HCI_ERR_MAX_NUM_OF_CONNECTIONS) && l2cu_lcb_disconnecting()) {
            p_lcb->link_state = LST_CONNECT_HOLDING;
            p_lcb->handle = L2CAP_INVALID_HANDLE;
        } else {
            for (p_ccb = p_lcb->p_first_ccb; p_ccb; ) {
                tL2C_CCB *pn = p_ccb->p_next_ccb;
                l2c_csm_execute(p_ccb, 1, &ci);
                p_ccb = pn;
            }
            l2cu_release_lcb(p_lcb);
        }
    }

    return TRUE;
}

void l2c_link_sec_comp(BD_ADDR p_bda, void *p_ref_data, UINT8 status) {
    tL2C_CONN_INFO ci;
    tL2C_LCB *p_lcb;
    tL2C_CCB *p_ccb;
    tL2C_CCB *p_next_ccb;

    (void)p_ref_data;

    ci.status = status;
    memcpy(ci.bd_addr, p_bda, 6);

    p_lcb = l2cu_find_lcb_by_bd_addr(p_bda);

    if (!p_lcb) {
        if (l2cb.l2cap_trace_level >= 2) {
            LogMsg_0(0x00080001, "L2CAP got sec_comp for unknown BD_ADDR");
        }
        return;
    }

    for (p_ccb = p_lcb->p_first_ccb; p_ccb; p_ccb = p_next_ccb) {
        p_next_ccb = p_ccb->p_next_ccb;
        l2c_csm_execute(p_ccb, (UINT8)((status == BTM_SUCCESS) ? 7 : 8), &ci);
    }
}

BOOLEAN l2c_link_hci_disc_comp(UINT16 handle, UINT8 reason) {
    tL2C_LCB *p_lcb;
    tL2C_CCB *p_ccb;
    BOOLEAN status = TRUE;

    p_lcb = l2cu_find_lcb_by_handle(handle);

    if (!p_lcb) {
        status = FALSE;
    } else {
        if (btm_cb.acl_disc_reason != 0x0E) {
            btm_cb.acl_disc_reason = reason;
        }

        for (p_ccb = p_lcb->p_first_ccb; p_ccb; ) {
            tL2C_CCB *pn = p_ccb->p_next_ccb;
            l2c_csm_execute(p_ccb, 3, &reason);
            p_ccb = pn;
        }

        btm_sco_acl_removed(p_lcb->remote_bd_addr);
        l2cu_release_lcb(p_lcb);
    }

    if ((p_lcb = l2cu_find_lcb_by_state(LST_CONNECT_HOLDING)) != NULL) {
        l2cu_create_conn(p_lcb);
    }

    return status;
}

BOOLEAN l2c_link_hci_qos_violation(UINT16 handle) {
    tL2C_LCB *p_lcb;
    tL2C_CCB *p_ccb;

    p_lcb = l2cu_find_lcb_by_handle(handle);

    if (!p_lcb) {
        return FALSE;
    }

    for (p_ccb = p_lcb->p_first_ccb; p_ccb; p_ccb = p_ccb->p_next_ccb) {
        if (p_ccb->p_rcb->pL2CA_QoSViolationInd_Cb) {
            l2c_csm_execute(p_ccb, 6, NULL);
        }
    }

    return TRUE;
}

void l2c_link_timeout(tL2C_LCB *p_lcb) {
    tL2C_CCB *p_ccb;
    UINT16 timeout;
    UINT8 rc;

    if ((p_lcb->link_state == LST_CONNECTING_WAIT_SWITCH) ||
        (p_lcb->link_state == LST_CONNECTING) ||
        (p_lcb->link_state == LST_CONNECT_HOLDING) ||
        (p_lcb->link_state == LST_DISCONNECTING)) {
        for (p_ccb = p_lcb->p_first_ccb; p_ccb; ) {
            tL2C_CCB *pn = p_ccb->p_next_ccb;
            l2c_csm_execute(p_ccb, 3, NULL);
            p_ccb = pn;
        }
        l2cu_release_lcb(p_lcb);
    }

    if (p_lcb->link_state == LST_CONNECTED) {
        if (p_lcb->p_echo_rsp_cb) {
            tL2CA_ECHO_RSP_CB *p_cb = p_lcb->p_echo_rsp_cb;
            p_lcb->p_echo_rsp_cb = NULL;
            (*p_cb)(L2CAP_PING_RESULT_NO_RESP);

            if (l2cb.l2cap_trace_level >= 2) {
                LogMsg_0(0x00080001, "L2CAP - ping timeout");
            }

            for (p_ccb = p_lcb->p_first_ccb; p_ccb; ) {
                tL2C_CCB *pn = p_ccb->p_next_ccb;
                l2c_csm_execute(p_ccb, 3, NULL);
                p_ccb = pn;
            }
        }

        if (!p_lcb->p_first_ccb) {
            rc = btm_sec_disconnect(p_lcb->handle, HCI_ERR_PEER_USER);

            if (rc == BTM_CMD_STARTED) {
                p_lcb->link_state = LST_DISCONNECTING;
                timeout = L2CAP_LINK_DISCONNECT_TOUT;
            } else if (rc == BTM_SUCCESS) {
                p_lcb->link_state = LST_DISCONNECTING;
                timeout = 0xFFFF;
            } else {
                timeout = 1;
            }

            if (timeout != 0xFFFF) {
                btu_start_timer(&p_lcb->timer_entry, BTU_TTYPE_L2CAP_LINK, timeout);
            }
        } else {
            l2c_link_check_send_pkts(p_lcb, NULL, NULL);
        }
    }
}

BOOLEAN l2c_link_send_to_lower(tL2C_LCB *p_lcb, BT_HDR *p_buf) {
    UINT16 num_segs;
    UINT16 xmit_window_size;

    if (p_buf->len <= btu_cb.hcit_acl_pkt_size) {
        p_lcb->link_xmit_window--;
        p_lcb->sent_not_acked++;
        l2cb.controller_xmit_window--;
        bte_hcisu_send(p_buf, 0x2100);
    } else {
        num_segs = (UINT16)((p_buf->len - HCI_DATA_PREAMBLE_SIZE + btu_cb.hcit_acl_data_size - 1) / btu_cb.hcit_acl_data_size);

        if (num_segs > l2cb.controller_xmit_window) {
            num_segs = l2cb.controller_xmit_window;
            p_buf->layer_specific = num_segs;
            p_lcb->partial_segment_being_sent = TRUE;
        }

        if (num_segs > p_lcb->link_xmit_window) {
            num_segs = p_lcb->link_xmit_window;
            p_buf->layer_specific = num_segs;
            p_lcb->partial_segment_being_sent = TRUE;
        }

        l2cb.controller_xmit_window -= num_segs;
        p_lcb->link_xmit_window -= num_segs;
        p_lcb->sent_not_acked += num_segs;

        bte_hcisu_send(p_buf, 0x2100);
    }

    (void)xmit_window_size;
    return TRUE;
}

void l2c_link_check_send_pkts(tL2C_LCB *p_lcb, tL2C_CCB *p_ccb, BT_HDR *p_buf) {
    UINT8 mode;
    tBTM_PM_PWR_MD settings;

    if (p_buf) {
        if ((p_lcb->link_xmit_data_q.count >= p_lcb->cong_start) && (!p_lcb->cong_sent)) {
            for (p_ccb = p_lcb->p_first_ccb; p_ccb; p_ccb = p_ccb->p_next_ccb) {
                if (l2cb.l2cap_trace_level >= 2) {
                    LogMsg_1(0x00080001, "L2CAP - Congested(), CID: 0x%04x, Congested", p_ccb->local_cid);
                }
                if (p_ccb->p_rcb->pL2CA_CongestionStatus_Cb) {
                    if (l2cb.l2cap_trace_level >= 3) {
                        LogMsg_1(0x00080002, "L2CAP - Calling CongestionStatus_Cb(), CID: 0x%04x, Congested", p_ccb->local_cid);
                    }
                    (*p_ccb->p_rcb->pL2CA_CongestionStatus_Cb)(p_ccb->local_cid, TRUE);
                }
            }
            p_lcb->cong_sent = TRUE;
        }

        if (p_lcb->link_xmit_data_q.count <= p_lcb->cong_discard) {
            p_buf->layer_specific = 0;
            GKI_enqueue(&p_lcb->link_xmit_data_q, p_buf);
        } else {
            GKI_freebuf(p_buf);
            if (l2cb.l2cap_trace_level >= 2) {
                LogMsg_0(0x00080001, "!!! L2CAP - buffer dropped");
            }
        }
    }

    if (p_lcb->partial_segment_being_sent) {
        return;
    }

    if ((BTM_ReadPowerMode(p_lcb->remote_bd_addr, &mode) == BTM_SUCCESS) &&
        (mode == BTM_PM_STS_PARK) &&
        (p_lcb->link_xmit_data_q.count != 0)) {
        settings.mode = BTM_PM_MD_ACTIVE;
        BTM_SetPowerMode(BTM_PM_SET_ONLY_ID, p_lcb->remote_bd_addr, &settings);
        btu_start_timer(&p_lcb->timer_entry, BTU_TTYPE_L2CAP_LINK, L2CAP_LINK_UNPARK_TOUT);
        return;
    }

    while ((l2cb.controller_xmit_window != 0) && (p_lcb->link_xmit_window != 0)) {
        BT_HDR *p_first = (BT_HDR *)p_lcb->link_xmit_data_q.p_first;
        if (!p_first || p_first->layer_specific != 0) {
            break;
        }
        if (p_lcb->partial_segment_being_sent) {
            return;
        }
        if ((p_buf = (BT_HDR *)GKI_dequeue(&p_lcb->link_xmit_data_q)) == NULL) {
            break;
        }
        if (!l2c_link_send_to_lower(p_lcb, p_buf)) {
            break;
        }
    }

    if (p_lcb->partial_segment_being_sent) {
        return;
    }

    if ((p_lcb->link_xmit_data_q.count != 0) && (p_lcb->link_xmit_window != 0)) {
        btu_start_timer(&p_lcb->timer_entry, BTU_TTYPE_L2CAP_LINK, L2CAP_LINK_FLOW_CONTROL_TOUT);
    }

    if ((p_lcb->cong_sent) && (p_lcb->link_xmit_data_q.count <= p_lcb->cong_end)) {
        p_lcb->cong_sent = FALSE;
        for (p_ccb = p_lcb->p_first_ccb; p_ccb; p_ccb = p_ccb->p_next_ccb) {
            if (p_ccb->p_rcb->pL2CA_CongestionStatus_Cb) {
                if (l2cb.l2cap_trace_level >= 3) {
                    LogMsg_1(0x00080002, "L2CAP - Calling CongestionStatus_Cb(), CID: 0x%04x, Uncongested", p_ccb->local_cid);
                }
                (*p_ccb->p_rcb->pL2CA_CongestionStatus_Cb)(p_ccb->local_cid, FALSE);
                if (p_lcb->cong_sent) {
                    break;
                }
            }
        }
    }
}

void l2c_link_adjust_allocation(void) {
    UINT16 qq;
    UINT16 yy;
    tL2C_LCB *p_lcb;
    int num_hipri = 0;

    if (l2cb.num_links_active == 0) {
        return;
    }

    for (yy = 0, p_lcb = &l2cb.lcb_pool[0]; yy < MAX_L2CAP_LINKS; yy++, p_lcb++) {
        if (p_lcb->in_use && (p_lcb->acl_priority == L2CAP_ACL_PRIORITY_HIGH)) {
            num_hipri++;
        }
    }

    qq = (UINT16)((l2cb.num_lm_acl_bufs / l2cb.num_links_active) + 1);

    for (yy = 0, p_lcb = &l2cb.lcb_pool[0]; yy < MAX_L2CAP_LINKS; yy++, p_lcb++) {
        if (p_lcb->in_use) {
            if ((num_hipri == 0) || (p_lcb->acl_priority == L2CAP_ACL_PRIORITY_HIGH)) {
                p_lcb->link_xmit_quota = qq;
                p_lcb->link_xmit_window = qq;
            } else {
                p_lcb->link_xmit_quota = L2CAP_HIGH_PRI_MIN_XMIT_QUOTA;
                p_lcb->link_xmit_window = L2CAP_HIGH_PRI_MIN_XMIT_QUOTA;
            }

            p_lcb->cong_start = (UINT16)((p_lcb->link_xmit_quota * 120) / 100);
            p_lcb->cong_end = (UINT16)((p_lcb->cong_start > 3) ? (p_lcb->cong_start - 3) : 0);
            p_lcb->cong_discard = (UINT16)(p_lcb->cong_start + 2);

            if (l2cb.l2cap_trace_level >= 5) {
                LogMsg_6(0x00080004, "LCB %d Priority:%d XmitWindow:%d Congestion Start:%d End:%d Discard:%d",
                         yy, p_lcb->acl_priority, p_lcb->link_xmit_window,
                         p_lcb->cong_start, p_lcb->cong_end, p_lcb->cong_discard);
            }
        }
    }
}

void l2c_link_process_num_completed_pkts(UINT8 *p) {
    UINT8 num_handles;
    UINT8 xx;
    UINT16 handle;
    UINT16 num_sent;
    tL2C_LCB *p_lcb;

    num_handles = *p++;

    for (xx = 0; xx < num_handles; xx++) {
        STREAM_TO_UINT16(handle, p);
        STREAM_TO_UINT16(num_sent, p);

        p_lcb = l2cu_find_lcb_by_handle(handle);

        if (p_lcb) {
            p_lcb->link_xmit_window += num_sent;
            if (p_lcb->link_xmit_window > p_lcb->link_xmit_quota) {
                p_lcb->link_xmit_window = p_lcb->link_xmit_quota;
            }

            if (p_lcb->sent_not_acked > num_sent) {
                p_lcb->sent_not_acked -= num_sent;
            } else {
                p_lcb->sent_not_acked = 0;
            }

            l2cb.controller_xmit_window += num_sent;
            l2c_link_check_send_pkts(p_lcb, NULL, NULL);
        }
    }
}

void l2c_link_processs_num_bufs(UINT16 num_lm_acl_bufs) {
    l2cb.num_lm_acl_bufs = num_lm_acl_bufs;
    l2cb.controller_xmit_window = num_lm_acl_bufs;
}

BT_HDR *l2cap_link_chk_pkt_start(BT_HDR *p_msg) {
    UINT8 *p = (UINT8 *)(p_msg + 1) + p_msg->offset;
    UINT16 handle;
    UINT16 hci_len;
    UINT16 pkt_type;
    tL2C_LCB *p_lcb;
    BT_HDR *p_ret;

    p_msg->layer_specific = 0;
    l2cb.p_cur_hcit_lcb = NULL;

    STREAM_TO_UINT16(handle, p);
    STREAM_TO_UINT16(hci_len, p);

    pkt_type = (UINT16)((handle >> 12) & 0x0003);
    handle &= 0x0FFF;

    p_lcb = l2cu_find_lcb_by_handle(handle);
    if (!p_lcb) {
        return p_msg;
    }

    if (pkt_type == L2CAP_PKT_START) {
        if (p_lcb->p_hcit_rcv_acl != NULL) {
            if (l2cb.l2cap_trace_level >= 2) {
                LogMsg_0(0x00080001, "L2CAP - dropping incomplete pkt");
            }
            GKI_freebuf(p_lcb->p_hcit_rcv_acl);
        }
        p_lcb->p_hcit_rcv_acl = p_msg;
        p_ret = p_msg;
        l2cb.p_cur_hcit_lcb = p_lcb;
    } else {
        if ((p_ret = p_lcb->p_hcit_rcv_acl) != NULL) {
            UINT8 *p_f = (UINT8 *)(p_ret + 1) + p_ret->offset + 2;
            UINT16 rcv_len;

            STREAM_TO_UINT16(rcv_len, p_f);

            if ((rcv_len + hci_len) <= (L2CAP_MTU_SIZE + L2CAP_PKT_OVERHEAD)) {
                l2cb.p_cur_hcit_lcb = p_lcb;

                if (p_msg->len > HCI_DATA_PREAMBLE_SIZE) {
                    memcpy((UINT8 *)(p_ret + 1) + p_ret->offset + p_ret->len,
                           (UINT8 *)(p_msg + 1) + p_msg->offset + HCI_DATA_PREAMBLE_SIZE,
                           (unsigned long)(p_msg->len - HCI_DATA_PREAMBLE_SIZE));
                    p_ret->len += (UINT16)(p_msg->len - HCI_DATA_PREAMBLE_SIZE);
                }

                GKI_freebuf(p_msg);

                rcv_len += hci_len;
                p_f -= 2;
                UINT16_TO_STREAM(p_f, rcv_len);
            } else {
                if (l2cb.l2cap_trace_level >= 2) {
                    LogMsg_0(0x00080001, "L2CAP - dropping too long pkt");
                }
                GKI_freebuf(p_lcb->p_hcit_rcv_acl);
                p_lcb->p_hcit_rcv_acl = NULL;
                p_ret = NULL;
            }
        }
    }

    if (!p_ret) {
        GKI_freebuf(p_msg);
    }

    return p_ret;
}

BOOLEAN l2cap_link_chk_pkt_end(void) {
    tL2C_LCB *p_lcb = l2cb.p_cur_hcit_lcb;
    BT_HDR *p_buf;
    UINT8 *p;
    UINT16 l2cap_len;

    if (!p_lcb || ((p_buf = p_lcb->p_hcit_rcv_acl) == NULL)) {
        return TRUE;
    }

    p = (UINT8 *)(p_buf + 1) + p_buf->offset + HCI_DATA_PREAMBLE_SIZE;
    STREAM_TO_UINT16(l2cap_len, p);

    if (l2cap_len > (p_buf->len - HCI_DATA_PREAMBLE_SIZE - L2CAP_PKT_OVERHEAD)) {
        return FALSE;
    }

    p_lcb->p_hcit_rcv_acl = NULL;
    return TRUE;
}

void l2c_link_role_changed(BD_ADDR bd_addr, UINT8 new_role) {
    tL2C_LCB *p_lcb;
    int xx;

    p_lcb = l2cu_find_lcb_by_bd_addr(bd_addr);
    if (p_lcb) {
        p_lcb->link_role = new_role;
    }

    for (xx = 0, p_lcb = &l2cb.lcb_pool[0]; xx < MAX_L2CAP_LINKS; xx++, p_lcb++) {
        if ((p_lcb->in_use) && (p_lcb->link_state == LST_CONNECTING_WAIT_SWITCH)) {
            l2cu_create_conn_after_switch(p_lcb);
        }
    }
}

void l2c_link_role_change_failed(void) {
    tL2C_LCB *p_lcb;
    int xx;

    for (xx = 0, p_lcb = &l2cb.lcb_pool[0]; xx < MAX_L2CAP_LINKS; xx++, p_lcb++) {
        if ((p_lcb->in_use) && (p_lcb->link_state == LST_CONNECTING_WAIT_SWITCH)) {
            l2cu_create_conn_after_switch(p_lcb);
        }
    }
}

void l2c_link_segments_xmitted(BT_HDR *p_msg) {
    UINT8 *p = (UINT8 *)(p_msg + 1) + p_msg->offset;
    UINT16 handle;
    tL2C_LCB *p_lcb;

    STREAM_TO_UINT16(handle, p);
    handle &= 0x0FFF;

    if ((p_lcb = l2cu_find_lcb_by_handle(handle)) == NULL) {
        if (l2cb.l2cap_trace_level >= 2) {
            LogMsg_1(0x00080001, "L2CAP - rcvd segment complete, unknown handle: %d", handle);
        }
        GKI_freebuf(p_msg);
        return;
    }

    if (p_lcb->link_state == LST_CONNECTED) {
        p_msg->layer_specific = 0;
        GKI_enqueue_head(&p_lcb->link_xmit_data_q, p_msg);
        p_lcb->partial_segment_being_sent = FALSE;
        l2c_link_check_send_pkts(p_lcb, NULL, NULL);
    } else {
        GKI_freebuf(p_msg);
    }
}

void l2c_pin_code_request(BD_ADDR bd_addr) {
    tL2C_LCB *p_lcb = l2cu_find_lcb_by_bd_addr(bd_addr);

    if ((p_lcb) && (!p_lcb->p_first_ccb)) {
        btu_start_timer(&p_lcb->timer_entry, BTU_TTYPE_L2CAP_LINK, L2CAP_LINK_CONNECT_TOUT_EXT);
    }
}
