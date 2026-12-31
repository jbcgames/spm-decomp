typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct {
    void *p_next;
    void *p_prev;
    UINT32 ticks;
    UINT32 pad_t;
    UINT32 param;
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

typedef struct {
    UINT8 qos_flags;
    UINT8 service_type;
    UINT32 token_rate;
    UINT32 token_bucket_size;
    UINT32 peak_bandwidth;
    UINT32 latency;
    UINT32 delay_variation;
} FLOW_SPEC;

typedef struct {
    UINT8 mode;
    UINT8 tx_win_sz;
    UINT8 max_transmit;
    UINT16 rtrans_tout;
    UINT16 mon_tout;
    UINT16 mps;
} tL2CAP_FCR_OPTS;

typedef struct {
    UINT16 result;
    BOOLEAN mtu_present;
    UINT8 pad0;
    UINT16 mtu;
    BOOLEAN qos_present;
    UINT8 pad1;
    FLOW_SPEC qos;
    BOOLEAN flush_to_present;
    UINT8 pad2;
    UINT16 flush_to;
    BOOLEAN fcr_present;
    UINT8 pad3;
    tL2CAP_FCR_OPTS fcr;
} tL2CAP_CFG_INFO;

typedef struct {
    void *p_cb[10];
} tL2CAP_APPL_INFO;

typedef struct {
    BOOLEAN in_use;
    UINT8 pad0;
    UINT16 psm;
    tL2CAP_APPL_INFO api;
} tL2C_RCB;

typedef struct t_l2c_ccb tL2C_CCB;
typedef struct t_l2c_lcb tL2C_LCB;

typedef struct {
    tL2C_CCB *p_first_ccb;
    tL2C_CCB *p_last_ccb;
} tL2C_CCB_Q;

struct t_l2c_ccb {
    BOOLEAN in_use;
    UINT8 pad0[3];
    int chnl_state;
    tL2C_CCB *p_next_ccb;
    tL2C_CCB *p_prev_ccb;
    tL2C_LCB *p_lcb;
    UINT16 local_cid;
    UINT16 remote_cid;
    TIMER_LIST_ENT timer_entry;
    tL2C_RCB *p_rcb;
    UINT8 config_done;
    UINT8 local_id;
    UINT8 remote_id;
    BOOLEAN flags;
    UINT16 in_mtu;
    UINT16 out_mtu;
    UINT16 our_flush_to;
    UINT8 pad1[2];
    FLOW_SPEC in_qos;
    FLOW_SPEC out_qos;
    BUFFER_Q xmit_data_q;
};

struct t_l2c_lcb {
    BOOLEAN in_use;
    UINT8 pad0[3];
    int link_state;
    tL2C_CCB_Q ccb_queue;
    TIMER_LIST_ENT timer_entry;
    UINT16 handle;
    BD_ADDR remote_bd_addr;
    UINT8 link_role;
    UINT8 id;
    UINT16 link_flush_tout;
    UINT8 pad1[4];
    UINT16 sent_not_acked;
    UINT8 pad2[7];
    BOOLEAN cong_sent;
    UINT8 pad3[2];
    BUFFER_Q link_xmit_data_q;
    BT_HDR *p_hcit_rcv_acl;
    void (*p_echo_rsp_cb)(UINT16);
    UINT16 idle_timeout;
    UINT8 pad4[2];
};

typedef struct {
    UINT8 l2cap_trace_level;
    UINT8 desidered_role;
    UINT8 pad0[2];
    UINT16 controller_xmit_window;
    UINT8 pad1[2];
    tL2C_LCB lcb_pool[4];
    tL2C_CCB ccb_pool[10];
    tL2C_RCB rcb_pool[8];
    tL2C_CCB *p_free_ccb_first;
    tL2C_CCB *p_free_ccb_last;
    UINT16 num_links_active;
    UINT16 idle_timeout;
} tL2C_CB;

typedef struct {
    UINT8 pad0[0x7C];
    UINT16 hci_acl_data_size;
    UINT16 hci_acl_total_bufs;
} tBTU_CB;

typedef struct {
    UINT8 pad0[0x640];
    UINT8 dev_features_byte;
} tBTM_CB;

typedef struct {
    UINT16 clock_offset;
    UINT8 pad0[9];
    UINT8 page_scan_rep_mode;
    UINT8 pad1;
    UINT8 page_scan_mode;
} tBTM_INQ_INFO;

extern tL2C_CB l2cb;
extern tBTU_CB btu_cb;
extern tBTM_CB btm_cb;

extern void *memset(void *s, int c, unsigned long n);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern int memcmp(const void *s1, const void *s2, unsigned long n);
extern void *GKI_getpoolbuf(UINT8 pool_id);
extern void GKI_freebuf(void *memPtr);
extern void GKI_enqueue(BUFFER_Q *p_q, void *p_buf);
extern void *GKI_dequeue(BUFFER_Q *p_q);
extern void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout);
extern void btu_stop_timer(TIMER_LIST_ENT *p_tle);
extern void l2c_link_adjust_allocation(void);
extern void l2c_link_check_send_pkts(tL2C_LCB *p_lcb, tL2C_CCB *p_ccb, BT_HDR *p_buf);
extern void l2c_link_hci_disc_comp(UINT16 handle, UINT8 reason);
extern void btm_remove_sco_links(BD_ADDR bda);
extern void btm_acl_removed(BD_ADDR bda);
extern UINT8 btm_sec_disconnect(UINT16 handle, UINT8 reason);
extern void btsnd_hcic_write_auto_flush_tout(void *buffer, UINT16 handle, UINT16 tout);
extern BOOLEAN btsnd_hcic_create_conn(BD_ADDR dest, UINT16 packet_types, UINT8 page_scan_rep_mode, UINT8 page_scan_mode, UINT16 clock_offset, UINT8 allow_switch);
extern BOOLEAN btm_is_sco_active_by_bdaddr(BD_ADDR remote_bda);
extern UINT8 BTM_SwitchRole(BD_ADDR remote_bd_addr, UINT8 new_role, void *p_cb);
extern UINT8 *BTM_ReadLocalFeatures(void);
extern tBTM_INQ_INFO *BTM_InqDbRead(BD_ADDR p_bd_addr);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);

#define L2CAP_TRACE_ERROR0(m)   { if (l2cb.l2cap_trace_level >= 1) LogMsg_0(0x00080000, m); }
#define L2CAP_TRACE_WARNING0(m) { if (l2cb.l2cap_trace_level >= 2) LogMsg_0(0x00080001, m); }
#define L2CAP_TRACE_API1(m, p1) { if (l2cb.l2cap_trace_level >= 3) LogMsg_1(0x00080002, m, (UINT32)(p1)); }

#define UINT8_TO_STREAM(p, u8)   { *(p)++ = (UINT8)(u8); }
#define UINT16_TO_STREAM(p, u16) { *(p)++ = (UINT8)(u16); *(p)++ = (UINT8)((u16) >> 8); }
#define UINT32_TO_STREAM(p, u32) { *(p)++ = (UINT8)(u32); *(p)++ = (UINT8)((u32) >> 8); *(p)++ = (UINT8)((u32) >> 16); *(p)++ = (UINT8)((u32) >> 24); }
#define ARRAY_TO_STREAM(p, a, len) { int ijk; for (ijk = 0; ijk < (len); ijk++) *(p)++ = (UINT8)(a)[ijk]; }

tL2C_LCB *l2cu_allocate_lcb(BD_ADDR p_bd_addr);
void l2cu_release_lcb(tL2C_LCB *p_lcb);
tL2C_LCB *l2cu_find_lcb_by_bd_addr(BD_ADDR p_bd_addr);
tL2C_LCB *l2cu_find_lcb_by_handle(UINT16 handle);
UINT8 l2cu_get_conn_role(void);
BT_HDR *l2cu_build_header(UINT16 hci_handle, UINT16 len, UINT8 cmd, UINT8 id);
void l2cu_send_peer_cmd_reject(tL2C_LCB *p_lcb, UINT16 reason, UINT8 rem_id, UINT16 p1, UINT16 p2);
void l2cu_send_peer_connect_req(tL2C_CCB *p_ccb);
void l2cu_send_peer_connect_rsp(tL2C_CCB *p_ccb, UINT16 result, UINT16 status);
void l2cu_reject_connection(tL2C_LCB *p_lcb, UINT16 remote_cid, UINT8 rem_id, UINT16 result);
void l2cu_send_peer_config_req(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg);
void l2cu_send_peer_config_rsp(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg);
void l2cu_send_peer_config_rej(tL2C_CCB *p_ccb, UINT8 *p_data, UINT16 data_len, UINT16 rej_len);
void l2cu_send_peer_disc_req(tL2C_CCB *p_ccb);
void l2cu_send_peer_disc_rsp(tL2C_LCB *p_lcb, UINT8 remote_id, UINT16 local_cid, UINT16 remote_cid);
void l2cu_send_peer_echo_req(tL2C_LCB *p_lcb, UINT8 *p_data, UINT16 data_len);
void l2cu_send_peer_echo_rsp(tL2C_LCB *p_lcb, UINT8 id, UINT8 *p_data, UINT16 data_len);
void l2cu_send_peer_info_rsp(tL2C_LCB *p_lcb, UINT8 remote_id, UINT16 info_type);
tL2C_CCB *l2cu_allocate_ccb(tL2C_LCB *p_lcb);
void l2cu_release_ccb(tL2C_CCB *p_ccb);
tL2C_CCB *l2cu_find_ccb_by_cid(tL2C_LCB *p_lcb, UINT16 local_cid);
tL2C_RCB *l2cu_allocate_rcb(UINT16 psm);
void l2cu_release_rcb(tL2C_RCB *p_rcb);
tL2C_RCB *l2cu_find_rcb_by_psm(UINT16 psm);
UINT8 l2cu_process_peer_cfg_req(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg);
void l2cu_process_peer_cfg_rsp(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg);
void l2cu_process_our_cfg_req(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg);
void l2cu_process_our_cfg_rsp(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg);
void l2cu_device_reset(void);
BOOLEAN l2cu_create_conn(tL2C_LCB *p_lcb);
BOOLEAN l2cu_create_conn_after_switch(tL2C_LCB *p_lcb);
tL2C_LCB *l2cu_find_lcb_by_state(int state);
BOOLEAN l2cu_lcb_disconnecting(void);

tL2C_LCB *l2cu_allocate_lcb(BD_ADDR p_bd_addr) {
    int xx;
    tL2C_LCB *p_lcb = &l2cb.lcb_pool[0];

    for (xx = 0; xx < 4; xx++, p_lcb++) {
        if (!p_lcb->in_use) {
            memset(p_lcb, 0, sizeof(tL2C_LCB));
            p_lcb->in_use = 1;
            memcpy(p_lcb->remote_bd_addr, p_bd_addr, 6);
            p_lcb->link_state = 0;
            p_lcb->handle = 0xFFFF;
            p_lcb->p_hcit_rcv_acl = 0;
            p_lcb->link_flush_tout = 0xFFFF;
            p_lcb->timer_entry.param = (UINT32)p_lcb;
            p_lcb->sent_not_acked = 0;
            p_lcb->idle_timeout = l2cb.idle_timeout;
            p_lcb->id = 0;
            l2cb.num_links_active++;
            l2c_link_adjust_allocation();
            return p_lcb;
        }
    }
    return 0;
}

void l2cu_release_lcb(tL2C_LCB *p_lcb) {
    tL2C_CCB *p_ccb;

    p_lcb->in_use = 0;
    btu_stop_timer(&p_lcb->timer_entry);

    if (p_lcb->p_hcit_rcv_acl) {
        GKI_freebuf(p_lcb->p_hcit_rcv_acl);
        p_lcb->p_hcit_rcv_acl = 0;
    }

    btm_remove_sco_links(p_lcb->remote_bd_addr);

    for (p_ccb = p_lcb->ccb_queue.p_first_ccb; p_ccb; p_ccb = p_lcb->ccb_queue.p_first_ccb) {
        l2cu_release_ccb(p_ccb);
    }

    if ((p_lcb->link_state == 4) || (p_lcb->link_state == 5)) {
        btm_acl_removed(p_lcb->remote_bd_addr);
    }

    while (p_lcb->link_xmit_data_q.p_first) {
        GKI_freebuf(GKI_dequeue(&p_lcb->link_xmit_data_q));
    }

    if (l2cb.num_links_active >= 1)
        l2cb.num_links_active--;

    l2cb.controller_xmit_window += p_lcb->sent_not_acked;
    l2c_link_adjust_allocation();

    if (p_lcb->p_echo_rsp_cb) {
        void (*p_cb)(UINT16) = p_lcb->p_echo_rsp_cb;
        p_lcb->p_echo_rsp_cb = 0;
        (*p_cb)(1);
    }
}

tL2C_LCB *l2cu_find_lcb_by_bd_addr(BD_ADDR p_bd_addr) {
    int xx;
    tL2C_LCB *p_lcb = &l2cb.lcb_pool[0];

    for (xx = 0; xx < 4; xx++, p_lcb++) {
        if ((p_lcb->in_use) && (!memcmp(p_lcb->remote_bd_addr, p_bd_addr, 6))) {
            return p_lcb;
        }
    }
    return 0;
}

tL2C_LCB *l2cu_find_lcb_by_handle(UINT16 handle) {
    int xx;
    tL2C_LCB *p_lcb = &l2cb.lcb_pool[0];

    for (xx = 0; xx < 4; xx++, p_lcb++) {
        if ((p_lcb->in_use) && (p_lcb->handle == handle)) {
            return p_lcb;
        }
    }
    return 0;
}

UINT8 l2cu_get_conn_role(void) {
    return l2cb.desidered_role;
}

BT_HDR *l2cu_build_header(UINT16 hci_handle, UINT16 len, UINT8 cmd, UINT8 id) {
    BT_HDR *p_buf = (BT_HDR *)GKI_getpoolbuf(2);
    UINT8 *p;

    if (!p_buf)
        return 0;

    p_buf->offset = 0;
    p_buf->len = (UINT16)(len + 12);
    p = (UINT8 *)(p_buf + 1);

    UINT16_TO_STREAM(p, hci_handle | 0x2000);
    UINT16_TO_STREAM(p, len + 8);
    UINT16_TO_STREAM(p, len + 4);
    UINT16_TO_STREAM(p, 1);

    UINT8_TO_STREAM(p, cmd);
    UINT8_TO_STREAM(p, id);
    UINT16_TO_STREAM(p, len);

    return p_buf;
}

void l2cu_send_peer_cmd_reject(tL2C_LCB *p_lcb, UINT16 reason, UINT8 rem_id, UINT16 p1, UINT16 p2) {
    UINT16 param_len;
    BT_HDR *p_buf;
    UINT8 *p;

    if (reason == 1)
        param_len = 2;
    else if (reason == 2)
        param_len = 4;
    else
        param_len = 0;

    if ((p_buf = l2cu_build_header(p_lcb->handle, (UINT16)(2 + param_len), 1, rem_id)) == 0) {
        L2CAP_TRACE_WARNING0("L2CAP - no buffer cmd_rej");
        return;
    }

    p = (UINT8 *)(p_buf + 1) + 12;

    UINT16_TO_STREAM(p, reason);

    if (param_len >= 2)
        UINT16_TO_STREAM(p, p1);

    if (param_len >= 4)
        UINT16_TO_STREAM(p, p2);

    l2c_link_check_send_pkts(p_lcb, 0, p_buf);
}

void l2cu_send_peer_connect_req(tL2C_CCB *p_ccb) {
    BT_HDR *p_buf;
    UINT8 *p;

    p_ccb->local_id = ++p_ccb->p_lcb->id;

    if ((p_buf = l2cu_build_header(p_ccb->p_lcb->handle, 4, 2, p_ccb->local_id)) == 0) {
        L2CAP_TRACE_WARNING0("L2CAP - no buffer for conn_req");
        return;
    }

    p = (UINT8 *)(p_buf + 1) + 12;

    UINT16_TO_STREAM(p, p_ccb->p_rcb->psm);
    UINT16_TO_STREAM(p, p_ccb->local_cid);

    l2c_link_check_send_pkts(p_ccb->p_lcb, 0, p_buf);
}

void l2cu_send_peer_connect_rsp(tL2C_CCB *p_ccb, UINT16 result, UINT16 status) {
    BT_HDR *p_buf;
    UINT8 *p;

    if ((p_buf = l2cu_build_header(p_ccb->p_lcb->handle, 8, 3, p_ccb->remote_id)) == 0) {
        L2CAP_TRACE_WARNING0("L2CAP - no buffer for conn_req");
        return;
    }

    p = (UINT8 *)(p_buf + 1) + 12;

    UINT16_TO_STREAM(p, p_ccb->local_cid);
    UINT16_TO_STREAM(p, p_ccb->remote_cid);
    UINT16_TO_STREAM(p, result);
    UINT16_TO_STREAM(p, status);

    l2c_link_check_send_pkts(p_ccb->p_lcb, 0, p_buf);
}

void l2cu_reject_connection(tL2C_LCB *p_lcb, UINT16 remote_cid, UINT8 rem_id, UINT16 result) {
    BT_HDR *p_buf;
    UINT8 *p;

    if ((p_buf = l2cu_build_header(p_lcb->handle, 8, 3, rem_id)) == 0) {
        L2CAP_TRACE_WARNING0("L2CAP - no buffer for conn_req");
        return;
    }

    p = (UINT8 *)(p_buf + 1) + 12;

    UINT16_TO_STREAM(p, 0);
    UINT16_TO_STREAM(p, remote_cid);
    UINT16_TO_STREAM(p, result);
    UINT16_TO_STREAM(p, 0);

    l2c_link_check_send_pkts(p_lcb, 0, p_buf);
}

void l2cu_send_peer_config_req(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg) {
    BT_HDR *p_buf;
    UINT16 cfg_len = 0;
    UINT8 *p;

    p_ccb->local_id = ++p_ccb->p_lcb->id;

    if (p_cfg->mtu_present)
        cfg_len += 4;
    if (p_cfg->flush_to_present)
        cfg_len += 4;
    if (p_cfg->qos_present)
        cfg_len += 24;
    if (p_cfg->fcr_present)
        cfg_len += 11;

    if ((p_buf = l2cu_build_header(p_ccb->p_lcb->handle, (UINT16)(4 + cfg_len), 4, p_ccb->local_id)) == 0) {
        L2CAP_TRACE_WARNING0("L2CAP - no buffer for conn_req");
        return;
    }

    p = (UINT8 *)(p_buf + 1) + 12;

    UINT16_TO_STREAM(p, p_ccb->remote_cid);
    UINT16_TO_STREAM(p, 0);

    if (p_cfg->mtu_present) {
        UINT8_TO_STREAM(p, 1);
        UINT8_TO_STREAM(p, 2);
        UINT16_TO_STREAM(p, p_cfg->mtu);
    }

    if (p_cfg->flush_to_present) {
        UINT8_TO_STREAM(p, 2);
        UINT8_TO_STREAM(p, 2);
        UINT16_TO_STREAM(p, p_cfg->flush_to);
    }

    if (p_cfg->qos_present) {
        UINT8_TO_STREAM(p, 3);
        UINT8_TO_STREAM(p, 22);
        UINT8_TO_STREAM(p, p_cfg->qos.qos_flags);
        UINT8_TO_STREAM(p, p_cfg->qos.service_type);
        UINT32_TO_STREAM(p, p_cfg->qos.token_rate);
        UINT32_TO_STREAM(p, p_cfg->qos.token_bucket_size);
        UINT32_TO_STREAM(p, p_cfg->qos.peak_bandwidth);
        UINT32_TO_STREAM(p, p_cfg->qos.latency);
        UINT32_TO_STREAM(p, p_cfg->qos.delay_variation);
    }

    if (p_cfg->fcr_present) {
        UINT8_TO_STREAM(p, 4);
        UINT8_TO_STREAM(p, 9);
        UINT8_TO_STREAM(p, p_cfg->fcr.mode);
        UINT8_TO_STREAM(p, p_cfg->fcr.tx_win_sz);
        UINT8_TO_STREAM(p, p_cfg->fcr.max_transmit);
        UINT16_TO_STREAM(p, p_cfg->fcr.rtrans_tout);
        UINT16_TO_STREAM(p, p_cfg->fcr.mon_tout);
        UINT16_TO_STREAM(p, p_cfg->fcr.mps);
    }

    l2c_link_check_send_pkts(p_ccb->p_lcb, 0, p_buf);
}

void l2cu_send_peer_config_rsp(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg) {
    BT_HDR *p_buf;
    UINT16 cfg_len = 0;
    UINT8 *p;

    if (p_cfg->mtu_present)
        cfg_len += 4;
    if (p_cfg->flush_to_present)
        cfg_len += 4;
    if (p_cfg->qos_present)
        cfg_len += 24;
    if (p_cfg->fcr_present)
        cfg_len += 11;

    if ((p_buf = l2cu_build_header(p_ccb->p_lcb->handle, (UINT16)(6 + cfg_len), 5, p_ccb->remote_id)) == 0) {
        L2CAP_TRACE_WARNING0("L2CAP - no buffer for conn_req");
        return;
    }

    p = (UINT8 *)(p_buf + 1) + 12;

    UINT16_TO_STREAM(p, p_ccb->remote_cid);
    UINT16_TO_STREAM(p, 0);
    UINT16_TO_STREAM(p, p_cfg->result);

    if (p_cfg->mtu_present) {
        UINT8_TO_STREAM(p, 1);
        UINT8_TO_STREAM(p, 2);
        UINT16_TO_STREAM(p, p_cfg->mtu);
    }

    if (p_cfg->flush_to_present) {
        UINT8_TO_STREAM(p, 2);
        UINT8_TO_STREAM(p, 2);
        UINT16_TO_STREAM(p, p_cfg->flush_to);
    }

    if (p_cfg->qos_present) {
        UINT8_TO_STREAM(p, 3);
        UINT8_TO_STREAM(p, 22);
        UINT8_TO_STREAM(p, p_cfg->qos.qos_flags);
        UINT8_TO_STREAM(p, p_cfg->qos.service_type);
        UINT32_TO_STREAM(p, p_cfg->qos.token_rate);
        UINT32_TO_STREAM(p, p_cfg->qos.token_bucket_size);
        UINT32_TO_STREAM(p, p_cfg->qos.peak_bandwidth);
        UINT32_TO_STREAM(p, p_cfg->qos.latency);
        UINT32_TO_STREAM(p, p_cfg->qos.delay_variation);
    }

    if (p_cfg->fcr_present) {
        UINT8_TO_STREAM(p, 4);
        UINT8_TO_STREAM(p, 9);
        UINT8_TO_STREAM(p, p_cfg->fcr.mode);
        UINT8_TO_STREAM(p, p_cfg->fcr.tx_win_sz);
        UINT8_TO_STREAM(p, p_cfg->fcr.max_transmit);
        UINT16_TO_STREAM(p, p_cfg->fcr.rtrans_tout);
        UINT16_TO_STREAM(p, p_cfg->fcr.mon_tout);
        UINT16_TO_STREAM(p, p_cfg->fcr.mps);
    }

    l2c_link_check_send_pkts(p_ccb->p_lcb, 0, p_buf);
}

void l2cu_send_peer_config_rej(tL2C_CCB *p_ccb, UINT8 *p_data, UINT16 data_len, UINT16 rej_len) {
    BT_HDR *p_buf;
    UINT16 len, cfg_len, buf_space, len1;
    UINT8 *p, *p_hci_len, *p_data_end;
    UINT8 cfg_code;

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(2)) == 0) {
        L2CAP_TRACE_WARNING0("L2CAP - no buffer for cfg_rej");
        return;
    }

    p_buf->offset = 0;
    p = (UINT8 *)(p_buf + 1);

    UINT16_TO_STREAM(p, p_ccb->p_lcb->handle | 0x2000);
    p_hci_len = p;
    p += 2;

    UINT16_TO_STREAM(p, 10 + rej_len);
    UINT16_TO_STREAM(p, 1);
    UINT8_TO_STREAM(p, 5);
    UINT8_TO_STREAM(p, p_ccb->remote_id);
    UINT16_TO_STREAM(p, 6 + rej_len);
    UINT16_TO_STREAM(p, p_ccb->remote_cid);
    UINT16_TO_STREAM(p, 0);
    UINT16_TO_STREAM(p, 3);

    buf_space = data_len;
    p_data_end = p_data + data_len;

    while (p_data < p_data_end) {
        cfg_code = *p_data;
        cfg_len = *(p_data + 1);

        switch (cfg_code & 0x7F) {
        case 1:
        case 2:
        case 3:
            p_data += cfg_len + 2;
            break;
        default:
            if ((cfg_len + 2) <= buf_space) {
                if ((cfg_code & 0x80) == 0) {
                    memcpy(p, p_data, (unsigned long)(cfg_len + 2));
                    p += cfg_len + 2;
                }
                p_data += cfg_len + 2;
            } else {
                p_data = p_data_end;
            }
            break;
        }
    }

    len = (UINT16)(p - p_hci_len - 2);
    UINT16_TO_STREAM(p_hci_len, len);
    len1 = (UINT16)(len + 4);
    p_buf->len = len1;

    l2c_link_check_send_pkts(p_ccb->p_lcb, p_ccb, p_buf);
}

void l2cu_send_peer_disc_req(tL2C_CCB *p_ccb) {
    BT_HDR *p_buf;
    UINT8 *p;

    p_ccb->local_id = ++p_ccb->p_lcb->id;

    if ((p_buf = l2cu_build_header(p_ccb->p_lcb->handle, 4, 6, p_ccb->local_id)) == 0) {
        L2CAP_TRACE_WARNING0("L2CAP - no buffer for conn_req");
        return;
    }

    p = (UINT8 *)(p_buf + 1) + 12;

    UINT16_TO_STREAM(p, p_ccb->remote_cid);
    UINT16_TO_STREAM(p, p_ccb->local_cid);

    p_buf->layer_specific = 0;
    GKI_enqueue(&p_ccb->p_lcb->link_xmit_data_q, p_buf);
    l2c_link_check_send_pkts(p_ccb->p_lcb, 0, 0);
}

void l2cu_send_peer_disc_rsp(tL2C_LCB *p_lcb, UINT8 remote_id, UINT16 local_cid, UINT16 remote_cid) {
    BT_HDR *p_buf;
    UINT8 *p;

    if ((p_buf = l2cu_build_header(p_lcb->handle, 4, 7, remote_id)) == 0) {
        L2CAP_TRACE_WARNING0("L2CAP - no buffer for conn_req");
        return;
    }

    p = (UINT8 *)(p_buf + 1) + 12;

    UINT16_TO_STREAM(p, local_cid);
    UINT16_TO_STREAM(p, remote_cid);

    p_buf->layer_specific = 0;
    GKI_enqueue(&p_lcb->link_xmit_data_q, p_buf);
    l2c_link_check_send_pkts(p_lcb, 0, 0);
}

void l2cu_send_peer_echo_req(tL2C_LCB *p_lcb, UINT8 *p_data, UINT16 data_len) {
    BT_HDR *p_buf;
    UINT8 *p;

    if ((p_buf = l2cu_build_header(p_lcb->handle, data_len, 8, ++p_lcb->id)) == 0) {
        L2CAP_TRACE_WARNING0("L2CAP - no buffer for echo_req");
        return;
    }

    p = (UINT8 *)(p_buf + 1) + 12;

    if (data_len) {
        ARRAY_TO_STREAM(p, p_data, data_len);
    }

    l2c_link_check_send_pkts(p_lcb, 0, p_buf);
}

void l2cu_send_peer_echo_rsp(tL2C_LCB *p_lcb, UINT8 id, UINT8 *p_data, UINT16 data_len) {
    BT_HDR *p_buf;
    UINT8 *p;
    UINT16 maxlen;

    maxlen = (UINT16)((btu_cb.hci_acl_total_bufs < 660 ? btu_cb.hci_acl_data_size : 660) - 12);
    if (data_len > maxlen)
        data_len = 0;

    if ((p_buf = l2cu_build_header(p_lcb->handle, data_len, 9, id)) == 0) {
        L2CAP_TRACE_WARNING0("L2CAP - no buffer for conn_req");
        return;
    }

    p = (UINT8 *)(p_buf + 1) + 12;

    if (data_len) {
        ARRAY_TO_STREAM(p, p_data, data_len);
    }

    l2c_link_check_send_pkts(p_lcb, 0, p_buf);
}

void l2cu_send_peer_info_rsp(tL2C_LCB *p_lcb, UINT8 remote_id, UINT16 info_type) {
    BT_HDR *p_buf;
    UINT8 *p;

    if ((p_buf = l2cu_build_header(p_lcb->handle, 4, 11, remote_id)) == 0) {
        L2CAP_TRACE_WARNING0("L2CAP - no buffer for conn_req");
        return;
    }

    p = (UINT8 *)(p_buf + 1) + 12;

    UINT16_TO_STREAM(p, info_type);
    UINT16_TO_STREAM(p, 1);

    l2c_link_check_send_pkts(p_lcb, 0, p_buf);
}

tL2C_CCB *l2cu_allocate_ccb(tL2C_LCB *p_lcb) {
    tL2C_CCB *p_ccb;

    if (!l2cb.p_free_ccb_first)
        return 0;

    p_ccb = l2cb.p_free_ccb_first;
    l2cb.p_free_ccb_first = p_ccb->p_next_ccb;

    p_ccb->in_use = 1;
    p_ccb->local_cid = (UINT16)(0x40 + (UINT16)(p_ccb - l2cb.ccb_pool));
    p_ccb->p_lcb = p_lcb;

    if (!p_lcb->ccb_queue.p_first_ccb) {
        p_lcb->ccb_queue.p_first_ccb = p_lcb->ccb_queue.p_last_ccb = p_ccb;
        p_ccb->p_next_ccb = 0;
        p_ccb->p_prev_ccb = 0;
    } else {
        p_ccb->p_next_ccb = 0;
        p_ccb->p_prev_ccb = p_lcb->ccb_queue.p_last_ccb;
        p_lcb->ccb_queue.p_last_ccb->p_next_ccb = p_ccb;
        p_lcb->ccb_queue.p_last_ccb = p_ccb;
    }

    p_ccb->our_flush_to = 0xFFFF;
    p_ccb->in_mtu = p_ccb->out_mtu = 672;
    p_ccb->in_qos.service_type = p_ccb->out_qos.service_type = 1;
    p_ccb->in_qos.token_rate = p_ccb->out_qos.token_rate = 0;
    p_ccb->in_qos.token_bucket_size = p_ccb->out_qos.token_bucket_size = 0;
    p_ccb->in_qos.peak_bandwidth = p_ccb->out_qos.peak_bandwidth = 0;
    p_ccb->in_qos.latency = p_ccb->out_qos.latency = 0xFFFFFFFF;
    p_ccb->in_qos.delay_variation = p_ccb->out_qos.delay_variation = 0xFFFFFFFF;

    p_ccb->config_done = 0;
    p_ccb->chnl_state = 0;
    p_ccb->flags = 1;
    p_ccb->timer_entry.param = (UINT32)p_ccb;

    return p_ccb;
}

void l2cu_release_ccb(tL2C_CCB *p_ccb) {
    tL2C_LCB *p_lcb = p_ccb->p_lcb;

    if (!p_ccb->in_use)
        return;

    p_ccb->in_use = 0;
    btu_stop_timer(&p_ccb->timer_entry);

    while (p_ccb->xmit_data_q.p_first) {
        GKI_freebuf(GKI_dequeue(&p_ccb->xmit_data_q));
    }

    p_ccb->p_lcb = 0;

    if (p_lcb->ccb_queue.p_first_ccb == p_ccb) {
        p_lcb->ccb_queue.p_first_ccb = p_ccb->p_next_ccb;
        if (p_lcb->ccb_queue.p_first_ccb)
            p_lcb->ccb_queue.p_first_ccb->p_prev_ccb = 0;
    } else if (p_lcb->ccb_queue.p_last_ccb == p_ccb) {
        p_lcb->ccb_queue.p_last_ccb = p_ccb->p_prev_ccb;
        p_lcb->ccb_queue.p_last_ccb->p_next_ccb = 0;
    } else {
        p_ccb->p_prev_ccb->p_next_ccb = p_ccb->p_next_ccb;
        p_ccb->p_next_ccb->p_prev_ccb = p_ccb->p_prev_ccb;
    }

    if (!l2cb.p_free_ccb_first) {
        l2cb.p_free_ccb_first = p_ccb;
        l2cb.p_free_ccb_last = p_ccb;
        p_ccb->p_next_ccb = 0;
        p_ccb->p_prev_ccb = 0;
    } else {
        p_ccb->p_next_ccb = 0;
        p_ccb->p_prev_ccb = l2cb.p_free_ccb_last;
        l2cb.p_free_ccb_last->p_next_ccb = p_ccb;
        l2cb.p_free_ccb_last = p_ccb;
    }

    if ((p_lcb->in_use) && (p_lcb->link_state == 4) && (!p_lcb->ccb_queue.p_first_ccb)) {
        UINT16 timeout = p_lcb->idle_timeout;
        if (timeout == 0) {
            UINT8 status = btm_sec_disconnect(p_lcb->handle, 0x13);
            if (status == 1) {
                p_lcb->link_state = 5;
                timeout = 30;
            } else if (status == 0) {
                p_lcb->link_state = 5;
                timeout = 0xFFFF;
            } else {
                timeout = 1;
            }
        }
        if (timeout != 0xFFFF) {
            btu_start_timer(&p_lcb->timer_entry, 2, timeout);
        }
    }
}

tL2C_CCB *l2cu_find_ccb_by_cid(tL2C_LCB *p_lcb, UINT16 local_cid) {
    tL2C_CCB *p_ccb = 0;

    if (local_cid >= 0x40) {
        local_cid -= 0x40;
        p_ccb = &l2cb.ccb_pool[local_cid];

        if (!p_ccb->in_use) {
            p_ccb = 0;
        } else if (p_lcb && p_lcb != p_ccb->p_lcb) {
            p_ccb = 0;
        }
    }

    return p_ccb;
}

tL2C_RCB *l2cu_allocate_rcb(UINT16 psm) {
    tL2C_RCB *p_rcb = &l2cb.rcb_pool[0];
    UINT16 xx;

    for (xx = 0; xx < 8; xx++, p_rcb++) {
        if (!p_rcb->in_use) {
            p_rcb->in_use = 1;
            p_rcb->psm = psm;
            return p_rcb;
        }
    }
    return 0;
}

void l2cu_release_rcb(tL2C_RCB *p_rcb) {
    p_rcb->in_use = 0;
    p_rcb->psm = 0;
}

tL2C_RCB *l2cu_find_rcb_by_psm(UINT16 psm) {
    tL2C_RCB *p_rcb = &l2cb.rcb_pool[0];
    UINT16 xx;

    for (xx = 0; xx < 8; xx++, p_rcb++) {
        if ((p_rcb->in_use) && (p_rcb->psm == psm))
            return p_rcb;
    }
    return 0;
}

UINT8 l2cu_process_peer_cfg_req(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg) {
    BOOLEAN mtu_ok = 1;
    BOOLEAN qos_type_ok = 1;
    BOOLEAN flush_to_ok = 1;

    if (p_cfg->mtu_present) {
        if (p_cfg->mtu >= 48) {
            if ((p_ccb->out_mtu = p_cfg->mtu) > 1691) {
                p_ccb->out_mtu = p_cfg->mtu = 1691;
            }
        } else {
            p_cfg->mtu = 48;
            mtu_ok = 0;
        }
    }

    if (p_cfg->flush_to_present) {
        if (!p_cfg->flush_to) {
            p_cfg->flush_to = 0xFFFF;
            flush_to_ok = 0;
        }
    }

    if (p_cfg->qos_present) {
        if (p_cfg->qos.service_type <= 2) {
            p_ccb->in_qos = p_cfg->qos;
        } else {
            p_cfg->qos.service_type = 1;
            qos_type_ok = 0;
        }
    }

    if (mtu_ok && flush_to_ok && qos_type_ok) {
        return 1;
    } else {
        p_cfg->result = 1;
        if (mtu_ok)
            p_cfg->mtu_present = 0;
        if (flush_to_ok)
            p_cfg->flush_to_present = 0;
        if (qos_type_ok)
            p_cfg->qos_present = 0;
        p_cfg->fcr_present = 0;
        return 0;
    }
}

void l2cu_process_peer_cfg_rsp(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg) {
    if (p_cfg->qos_present) {
        p_ccb->out_qos = p_cfg->qos;
    }
}

void l2cu_process_our_cfg_req(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg) {
    tL2C_LCB *p_lcb;
    UINT16 hci_flush_to;
    void *p_buf;

    if (p_cfg->mtu_present) {
        if ((p_ccb->in_mtu = p_cfg->mtu) > 1691)
            p_ccb->in_mtu = p_cfg->mtu = 1691;
    }

    if (p_cfg->qos_present) {
        p_ccb->out_qos = p_cfg->qos;
    }

    if (p_cfg->flush_to_present) {
        if (p_cfg->flush_to == 0)
            return;

        p_ccb->our_flush_to = p_cfg->flush_to;
        p_lcb = p_ccb->p_lcb;

        if (p_cfg->flush_to < p_lcb->link_flush_tout) {
            p_lcb->link_flush_tout = p_cfg->flush_to;

            if (p_cfg->flush_to <= 0x4FF) {
                hci_flush_to = (UINT16)(((p_cfg->flush_to * 8) + 3) / 5);
                if ((p_buf = GKI_getpoolbuf(2)) != 0) {
                    btsnd_hcic_write_auto_flush_tout(p_buf, p_lcb->handle, hci_flush_to);
                }
            }
        }
    }
}

void l2cu_process_our_cfg_rsp(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg) {
    if (p_cfg->qos_present) {
        p_ccb->in_qos = p_cfg->qos;
    }
}

void l2cu_device_reset(void) {
    int xx;
    tL2C_LCB *p_lcb = &l2cb.lcb_pool[0];

    for (xx = 0; xx < 4; xx++, p_lcb++) {
        if ((p_lcb->in_use) && (p_lcb->handle != 0xFFFF)) {
            l2c_link_hci_disc_comp(p_lcb->handle, 0xFF);
        }
    }
}

BOOLEAN l2cu_create_conn(tL2C_LCB *p_lcb) {
    int xx;
    tL2C_LCB *p_lcb_cur = &l2cb.lcb_pool[0];
    BOOLEAN is_sco_active;

    p_lcb->link_state = 3;

    for (xx = 0, p_lcb_cur = &l2cb.lcb_pool[0]; xx < 4; xx++, p_lcb_cur++) {
        if (p_lcb_cur == p_lcb)
            continue;

        if ((p_lcb_cur->in_use) && (p_lcb_cur->link_role == 1)) {
            is_sco_active = btm_is_sco_active_by_bdaddr(p_lcb_cur->remote_bd_addr);
            L2CAP_TRACE_API1("l2cu_create_conn - btm_is_sco_active_by_bdaddr() is_sco_active = %s",
                             (is_sco_active == 1) ? "TRUE" : "FALSE");

            if (is_sco_active == 1)
                continue;

            if (btm_cb.dev_features_byte & 0x20) {
                p_lcb->link_state = 2;
                p_lcb->link_role = 0;
                BTM_SwitchRole(p_lcb_cur->remote_bd_addr, 0, 0);
                btu_start_timer(&p_lcb->timer_entry, 2, 10);
                return 1;
            }
        }
    }

    return l2cu_create_conn_after_switch(p_lcb);
}

BOOLEAN l2cu_create_conn_after_switch(tL2C_LCB *p_lcb) {
    UINT8 allow_switch = (UINT8)((*BTM_ReadLocalFeatures() & 0x20) ? 1 : 0);
    tBTM_INQ_INFO *p_inq_info;
    UINT8 page_scan_rep_mode;
    UINT8 page_scan_mode;
    UINT16 clock_offset;

    p_lcb->link_state = 3;

    if ((p_inq_info = BTM_InqDbRead(p_lcb->remote_bd_addr)) != 0) {
        page_scan_rep_mode = p_inq_info->page_scan_rep_mode;
        page_scan_mode = p_inq_info->page_scan_mode;
        clock_offset = (UINT16)(p_inq_info->clock_offset | 0x8000);
    } else {
        page_scan_rep_mode = 1;
        page_scan_mode = 0;
        clock_offset = 0;
    }

    if (!btsnd_hcic_create_conn(p_lcb->remote_bd_addr, 0x18, page_scan_rep_mode, page_scan_mode, clock_offset, allow_switch)) {
        L2CAP_TRACE_ERROR0("L2CAP - no buffer for l2cu_create_conn");
        l2cu_release_lcb(p_lcb);
        return 0;
    }

    btu_start_timer(&p_lcb->timer_entry, 2, 60);
    return 1;
}

tL2C_LCB *l2cu_find_lcb_by_state(int state) {
    UINT16 i;
    tL2C_LCB *p_lcb = &l2cb.lcb_pool[0];

    for (i = 0; i < 4; i++, p_lcb++) {
        if ((p_lcb->in_use) && (p_lcb->link_state == state)) {
            return p_lcb;
        }
    }
    return 0;
}

BOOLEAN l2cu_lcb_disconnecting(void) {
    tL2C_LCB *p_lcb;
    tL2C_CCB *p_ccb;
    UINT16 i;
    BOOLEAN status = 0;

    p_lcb = &l2cb.lcb_pool[0];

    for (i = 0; i < 4; i++, p_lcb++) {
        if (p_lcb->in_use) {
            if ((!p_lcb->ccb_queue.p_first_ccb) || (p_lcb->link_state == 5)) {
                status = 1;
                break;
            } else if (p_lcb->ccb_queue.p_first_ccb == p_lcb->ccb_queue.p_last_ccb) {
                p_ccb = p_lcb->ccb_queue.p_first_ccb;
                if ((p_ccb->in_use) &&
                    ((p_ccb->chnl_state == 7) || (p_ccb->chnl_state == 8))) {
                    status = 1;
                    break;
                }
            }
        }
    }
    return status;
}
