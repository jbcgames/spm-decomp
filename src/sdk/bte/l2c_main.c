typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef int INT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)

#define STREAM_TO_UINT8(u8v, p)  {u8v = (UINT8)(*(p)); (p) += 1;}
#define STREAM_TO_UINT16(u16v, p) {u16v = (UINT16)(((UINT16)(*(p))) + (((UINT16)(*((p) + 1))) << 8)); (p) += 2;}
#define STREAM_TO_UINT32(u32v, p) {u32v = (((UINT32)(*(p))) + ((((UINT32)(*((p) + 1)))) << 8) + ((((UINT32)(*((p) + 2)))) << 16) + ((((UINT32)(*((p) + 3)))) << 24)); (p) += 4;}

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct _tle {
    struct _tle *p_next;
    struct _tle *p_prev;
    INT32 ticks;
    UINT32 pad0;
    UINT32 param;
    UINT16 event;
    UINT16 in_use;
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
    u8 pad0[2];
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
    u8 pad0;
    UINT16 rtrans_tout;
    UINT16 mon_tout;
    UINT16 mps;
} tL2CAP_FCR_OPTS;

typedef struct {
    UINT16 result;
    BOOLEAN mtu_present;
    u8 pad0;
    UINT16 mtu;
    BOOLEAN qos_present;
    u8 pad1;
    FLOW_SPEC qos;
    BOOLEAN flush_to_present;
    u8 pad2;
    UINT16 flush_to;
    BOOLEAN fcr_present;
    u8 pad3;
    tL2CAP_FCR_OPTS fcr;
    u8 pad4[8];
    UINT16 flags;
} tL2CAP_CFG_INFO;

typedef struct {
    BD_ADDR bd_addr;
    UINT8 status;
    u8 pad0;
    UINT16 psm;
    UINT16 l2cap_result;
    UINT16 l2cap_status;
    UINT16 remote_cid;
} tL2C_CONN_INFO;

typedef struct t_l2c_rcb tL2C_RCB;

typedef struct t_l2c_ccb {
    u8 pad0[0x08];
    struct t_l2c_ccb *p_next_ccb;
    struct t_l2c_ccb *p_prev_ccb;
    u8 pad1[0x16 - 0x10];
    UINT16 remote_cid;
    u8 pad2[0x30 - 0x18];
    tL2C_RCB *p_rcb;
    u8 pad3;
    UINT8 local_id;
    UINT8 remote_id;
    u8 pad4[0x7C - 0x37];
} tL2C_CCB;

typedef void tL2CA_ECHO_RSP_CB(UINT16 p);

typedef struct t_l2c_lcb {
    u8 pad0[0x28];
    UINT16 handle;
    u8 pad1[0x54 - 0x2A];
    tL2CA_ECHO_RSP_CB *p_echo_rsp_cb;
} tL2C_LCB;

typedef struct {
    UINT8 l2cap_trace_level;
    UINT8 controller_role;
    u8 pad0[0x178 - 0x02];
    tL2C_CCB ccb_pool[10];
    u8 pad1[0x7B0 - (0x178 + 10 * 0x7C)];
    tL2C_CCB *p_free_ccb_first;
    tL2C_CCB *p_free_ccb_last;
    u8 pad2[0x7BA - 0x7B8];
    UINT16 idle_timeout;
    u8 pad3[0x7C0 - 0x7BC];
    BUFFER_Q rcv_pending_q;
    TIMER_LIST_ENT rcv_hold_tle;
    u8 pad4[0x7E8 - (0x7CC + 0x18)];
} tL2C_CB;

typedef struct {
    u8 pad0[0x7E];
    UINT16 hci_acl_data_size;
} tBTU_CB;

extern tL2C_CB lbl_8059d2e0;
extern tBTU_CB btu_cb;

extern void *memset(void *s, int c, unsigned long n);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
extern void LogMsg_3(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3);
extern void LogMsg_5(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4, UINT32 p5);
extern void GKI_freebuf(void *p_buf);
extern void GKI_enqueue(BUFFER_Q *p_q, void *p_buf);
extern void *GKI_getfirst(BUFFER_Q *p_q);
extern void *GKI_getnext(void *p_buf);
extern void *GKI_remove_from_queue(BUFFER_Q *p_q, void *p_buf);
extern void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout);
extern void btu_stop_timer(TIMER_LIST_ENT *p_tle);
extern BOOLEAN btm_sec_is_bonding(UINT16 handle);
extern tL2C_LCB *l2cu_find_lcb_by_handle(UINT16 handle);
extern tL2C_CCB *l2cu_find_ccb_by_cid(tL2C_LCB *p_lcb, UINT16 local_cid);
extern tL2C_RCB *l2cu_find_rcb_by_psm(UINT16 psm);
extern tL2C_CCB *l2cu_allocate_ccb(tL2C_LCB *p_lcb);
extern void l2cu_reject_connection(tL2C_LCB *p_lcb, UINT16 remote_cid, UINT8 rem_id, UINT16 result);
extern void l2cu_send_peer_config_rej(tL2C_CCB *p_ccb, UINT8 *p_data, UINT16 data_len, UINT16 rej_len);
extern void l2cu_send_peer_cmd_reject(tL2C_LCB *p_lcb, UINT16 reason, UINT8 rem_id, UINT16 p1, UINT16 p2);
extern void l2cu_send_peer_disc_rsp(tL2C_LCB *p_lcb, UINT8 remote_id, UINT16 local_cid, UINT16 remote_cid);
extern void l2cu_send_peer_echo_rsp(tL2C_LCB *p_lcb, UINT8 id, UINT8 *p_data, UINT16 data_len);
extern void l2cu_send_peer_info_rsp(tL2C_LCB *p_lcb, UINT8 id, UINT16 info_type);
extern void l2c_csm_execute(tL2C_CCB *p_ccb, UINT16 event, void *p_data);
extern void l2c_link_timeout(tL2C_LCB *p_lcb);

void l2c_init(void);
void l2c_rcv_acl_data(BT_HDR *p_msg);
void process_l2cap_cmd(tL2C_LCB *p_lcb, UINT8 *p, UINT16 pkt_len);
void l2c_process_timeout(TIMER_LIST_ENT *p_tle);
void l2c_process_held_packets(BOOLEAN timed_out);

void l2c_init(void) {
    INT32 xx;

    memset(&lbl_8059d2e0, 0, sizeof(tL2C_CB));

    for (xx = 0; xx < 9; xx++) {
        lbl_8059d2e0.ccb_pool[xx].p_next_ccb = &lbl_8059d2e0.ccb_pool[xx + 1];
    }

    lbl_8059d2e0.p_free_ccb_first = &lbl_8059d2e0.ccb_pool[0];
    lbl_8059d2e0.p_free_ccb_last = &lbl_8059d2e0.ccb_pool[9];
    lbl_8059d2e0.controller_role = 0;
    lbl_8059d2e0.idle_timeout = 2;
    lbl_8059d2e0.l2cap_trace_level = 0;
}

void l2c_rcv_acl_data(BT_HDR *p_msg) {
    UINT8 *p = (UINT8 *)(p_msg + 1) + p_msg->offset;
    UINT16 handle;
    tL2C_CCB *p_ccb = NULL;
    tL2C_LCB *p_lcb;
    UINT16 hci_len;
    UINT8 pkt_type;
    UINT16 l2cap_len;
    UINT16 rcv_cid;
    UINT16 psm;

    STREAM_TO_UINT16(handle, p);

    pkt_type = (UINT8)((handle >> 12) & 0x03);
    handle = (UINT16)(handle & 0x0FFF);

    if (pkt_type != 2) {
        if (lbl_8059d2e0.l2cap_trace_level >= 2) {
            LogMsg_1(0x00080001, "L2CAP - expected pkt start, got: %d", pkt_type);
        }
        GKI_freebuf(p_msg);
        return;
    }

    if ((p_lcb = l2cu_find_lcb_by_handle(handle)) == NULL) {
        UINT8 cmd_code;

        p += 4;
        STREAM_TO_UINT16(rcv_cid, p);
        cmd_code = *p;

        if (p_msg->layer_specific == 0 && rcv_cid == 1 && (cmd_code == 10 || cmd_code == 2) &&
            !btm_sec_is_bonding(handle)) {
            if (lbl_8059d2e0.l2cap_trace_level >= 2) {
                LogMsg_5(0x00080001,
                         "L2CAP - holding ACL for unknown handle:%d ls:%d cid:%d opcode:%d cur count:%d",
                         handle, p_msg->layer_specific, rcv_cid, cmd_code,
                         lbl_8059d2e0.rcv_pending_q.count);
            }
            p_msg->layer_specific = 2;
            GKI_enqueue(&lbl_8059d2e0.rcv_pending_q, p_msg);
            if (lbl_8059d2e0.rcv_pending_q.count == 1) {
                btu_start_timer(&lbl_8059d2e0.rcv_hold_tle, 4, 1);
            }
            return;
        }

        GKI_freebuf(p_msg);
        return;
    }

    p_msg->offset += 4;

    STREAM_TO_UINT16(hci_len, p);
    STREAM_TO_UINT16(l2cap_len, p);
    STREAM_TO_UINT16(rcv_cid, p);

    if (rcv_cid > 2) {
        if ((p_ccb = l2cu_find_ccb_by_cid(p_lcb, rcv_cid)) == NULL) {
            if (lbl_8059d2e0.l2cap_trace_level >= 2) {
                LogMsg_1(0x00080001, "L2CAP - unknown CID: %d", rcv_cid);
            }
            GKI_freebuf(p_msg);
            return;
        }
    }

    if (hci_len >= 4) {
        p_msg->len = (UINT16)(hci_len - 4);
        p_msg->offset += 4;
    } else {
        if (lbl_8059d2e0.l2cap_trace_level >= 2) {
            LogMsg_0(0x00080001, "L2CAP - got incorrect hci header");
        }
        GKI_freebuf(p_msg);
        return;
    }

    if (l2cap_len != p_msg->len) {
        if (lbl_8059d2e0.l2cap_trace_level >= 2) {
            LogMsg_2(0x00080001, "L2CAP - bad length in pkt. Exp: %d  Act: %d", l2cap_len,
                     p_msg->len);
        }
        GKI_freebuf(p_msg);
        return;
    }

    if (rcv_cid == 1) {
        process_l2cap_cmd(p_lcb, p, l2cap_len);
        GKI_freebuf(p_msg);
    } else if (rcv_cid == 2) {
        STREAM_TO_UINT16(psm, p);
        p_msg->offset += 2;
        p_msg->len -= 2;

        if (lbl_8059d2e0.l2cap_trace_level >= 5) {
            LogMsg_1(0x00080004, "GOT CONNECTIONLESS DATA PSM:%d", psm);
        }
        GKI_freebuf(p_msg);
    } else {
        if (!p_ccb) {
            GKI_freebuf(p_msg);
        } else {
            l2c_csm_execute(p_ccb, 19, p_msg);
        }
    }
}

void process_l2cap_cmd(tL2C_LCB *p_lcb, UINT8 *p, UINT16 pkt_len) {
    UINT8 *p_pkt_end;
    UINT8 *p_next_cmd;
    UINT8 *p_cfg_end;
    UINT8 *p_cfg_start;
    tL2C_CONN_INFO con_info;
    tL2CAP_CFG_INFO cfg_info;
    UINT16 rej_reason;
    UINT16 rej_mtu;
    UINT16 lcid;
    UINT16 rcid;
    UINT16 info_type;
    tL2C_CCB *p_ccb;
    tL2C_RCB *p_rcb;
    BOOLEAN cfg_rej;
    UINT16 cfg_rej_len;
    UINT16 cmd_len;
    UINT8 cmd_code;
    UINT8 id;

    cfg_rej = FALSE;
    cfg_rej_len = 0;
    p_pkt_end = p + pkt_len;

    p_next_cmd = p;

    while (TRUE) {
        if ((p = p_next_cmd) > (p_pkt_end - 4)) {
            break;
        }
        STREAM_TO_UINT8(cmd_code, p);
        STREAM_TO_UINT8(id, p);
        STREAM_TO_UINT16(cmd_len, p);

        p_next_cmd = p + cmd_len;
        if (p_next_cmd > p_pkt_end) {
            if (lbl_8059d2e0.l2cap_trace_level >= 2) {
                LogMsg_3(0x00080001, "Command len bad  pkt_len: %d  cmd_len: %d  code: %d",
                         pkt_len, cmd_len, cmd_code);
            }
            break;
        }

        switch (cmd_code) {
        case 1:
            STREAM_TO_UINT16(rej_reason, p);
            if (rej_reason == 1) {
                STREAM_TO_UINT16(rej_mtu, p);
                if (lbl_8059d2e0.l2cap_trace_level >= 2) {
                    LogMsg_2(0x00080001, "L2CAP - MTU rej Handle: %d MTU: %d", p_lcb->handle,
                             rej_mtu);
                }
            }
            if (rej_reason == 2) {
                STREAM_TO_UINT16(rcid, p);
                STREAM_TO_UINT16(lcid, p);
                if (lbl_8059d2e0.l2cap_trace_level >= 2) {
                    LogMsg_2(0x00080001, "L2CAP - rej with CID invalid, LCID: %d RCID: %d", lcid,
                             rcid);
                }
                if (((p_ccb = l2cu_find_ccb_by_cid(p_lcb, lcid)) != NULL) &&
                    (p_ccb->remote_cid == rcid)) {
                    l2c_csm_execute(p_ccb, 3, NULL);
                }
            }
            break;

        case 2:
            STREAM_TO_UINT16(con_info.psm, p);
            STREAM_TO_UINT16(rcid, p);
            if ((p_rcb = l2cu_find_rcb_by_psm(con_info.psm)) == NULL) {
                if (lbl_8059d2e0.l2cap_trace_level >= 2) {
                    LogMsg_1(0x00080001, "L2CAP - rcvd conn req for unknown PSM: %d",
                             con_info.psm);
                }
                l2cu_reject_connection(p_lcb, rcid, id, 2);
                break;
            }
            if ((p_ccb = l2cu_allocate_ccb(p_lcb)) == NULL) {
                if (lbl_8059d2e0.l2cap_trace_level >= 1) {
                    LogMsg_0(0x00080000, "L2CAP - unable to allocate CCB");
                }
                l2cu_reject_connection(p_lcb, rcid, id, 4);
                break;
            }
            p_ccb->remote_id = id;
            p_ccb->p_rcb = p_rcb;
            p_ccb->remote_cid = rcid;
            l2c_csm_execute(p_ccb, 10, &con_info);
            break;

        case 3:
            STREAM_TO_UINT16(con_info.remote_cid, p);
            STREAM_TO_UINT16(lcid, p);
            STREAM_TO_UINT16(con_info.l2cap_result, p);
            STREAM_TO_UINT16(con_info.l2cap_status, p);

            if ((p_ccb = l2cu_find_ccb_by_cid(p_lcb, lcid)) == NULL) {
                if (lbl_8059d2e0.l2cap_trace_level >= 2) {
                    LogMsg_2(0x00080001, "L2CAP - no CCB for conn rsp, LCID: %d RCID: %d", lcid,
                             con_info.remote_cid);
                }
                break;
            }
            if (p_ccb->local_id != id) {
                if (lbl_8059d2e0.l2cap_trace_level >= 2) {
                    LogMsg_2(0x00080001, "L2CAP - con rsp - bad ID. Exp: %d Got: %d",
                             p_ccb->local_id, id);
                }
                break;
            }

            if (con_info.l2cap_result == 0) {
                l2c_csm_execute(p_ccb, 11, &con_info);
            } else if (con_info.l2cap_result == 1) {
                l2c_csm_execute(p_ccb, 12, &con_info);
            } else {
                l2c_csm_execute(p_ccb, 13, &con_info);
            }
            break;

        case 4:
            p_cfg_end = p + cmd_len;
            cfg_rej = FALSE;
            cfg_rej_len = 0;

            STREAM_TO_UINT16(lcid, p);
            STREAM_TO_UINT16(cfg_info.flags, p);

            p_cfg_start = p;

            cfg_info.flush_to_present = cfg_info.mtu_present = cfg_info.qos_present =
                cfg_info.fcr_present = FALSE;

            while (p < p_cfg_end) {
                UINT8 cfg_code = *p++;
                UINT8 cfg_len = *p++;

                switch (cfg_code & 0x7F) {
                case 1:
                    cfg_info.mtu_present = TRUE;
                    STREAM_TO_UINT16(cfg_info.mtu, p);
                    break;

                case 2:
                    cfg_info.flush_to_present = TRUE;
                    STREAM_TO_UINT16(cfg_info.flush_to, p);
                    break;

                case 3:
                    cfg_info.qos_present = TRUE;
                    STREAM_TO_UINT8(cfg_info.qos.qos_flags, p);
                    STREAM_TO_UINT8(cfg_info.qos.service_type, p);
                    STREAM_TO_UINT32(cfg_info.qos.token_rate, p);
                    STREAM_TO_UINT32(cfg_info.qos.token_bucket_size, p);
                    STREAM_TO_UINT32(cfg_info.qos.peak_bandwidth, p);
                    STREAM_TO_UINT32(cfg_info.qos.latency, p);
                    STREAM_TO_UINT32(cfg_info.qos.delay_variation, p);
                    break;

                case 4:
                    cfg_info.fcr_present = TRUE;
                    STREAM_TO_UINT8(cfg_info.fcr.mode, p);
                    STREAM_TO_UINT8(cfg_info.fcr.tx_win_sz, p);
                    STREAM_TO_UINT8(cfg_info.fcr.max_transmit, p);
                    STREAM_TO_UINT16(cfg_info.fcr.rtrans_tout, p);
                    STREAM_TO_UINT16(cfg_info.fcr.mon_tout, p);
                    STREAM_TO_UINT16(cfg_info.fcr.mps, p);
                    break;

                default:
                    if ((cfg_len + 2) <= cmd_len) {
                        p += cfg_len;
                        if ((cfg_code & 0x80) == 0) {
                            cfg_rej_len += (cfg_len + 2);
                            cfg_rej = TRUE;
                        }
                    } else {
                        p = p_cfg_end;
                    }
                    break;
                }
            }

            if ((p_ccb = l2cu_find_ccb_by_cid(p_lcb, lcid)) != NULL) {
                p_ccb->remote_id = id;
                if (cfg_rej) {
                    l2cu_send_peer_config_rej(p_ccb, p_cfg_start, (UINT16)(cmd_len - 4),
                                              cfg_rej_len);
                } else {
                    l2c_csm_execute(p_ccb, 14, &cfg_info);
                }
            } else {
                l2cu_send_peer_cmd_reject(p_lcb, 2, id, 0, 0);
            }
            break;

        case 5:
            p_cfg_end = p + cmd_len;
            STREAM_TO_UINT16(lcid, p);
            STREAM_TO_UINT16(cfg_info.flags, p);
            STREAM_TO_UINT16(cfg_info.result, p);

            cfg_info.fcr_present = cfg_info.flush_to_present = cfg_info.mtu_present =
                cfg_info.qos_present = FALSE;

            while (p < p_cfg_end) {
                UINT8 cfg_code = *p++;
                UINT8 cfg_len = *p++;

                switch (cfg_code & 0x7F) {
                case 1:
                    cfg_info.mtu_present = TRUE;
                    STREAM_TO_UINT16(cfg_info.mtu, p);
                    break;

                case 2:
                    cfg_info.flush_to_present = TRUE;
                    STREAM_TO_UINT16(cfg_info.flush_to, p);
                    break;

                case 3:
                    cfg_info.qos_present = TRUE;
                    STREAM_TO_UINT8(cfg_info.qos.qos_flags, p);
                    STREAM_TO_UINT8(cfg_info.qos.service_type, p);
                    STREAM_TO_UINT32(cfg_info.qos.token_rate, p);
                    STREAM_TO_UINT32(cfg_info.qos.token_bucket_size, p);
                    STREAM_TO_UINT32(cfg_info.qos.peak_bandwidth, p);
                    STREAM_TO_UINT32(cfg_info.qos.latency, p);
                    STREAM_TO_UINT32(cfg_info.qos.delay_variation, p);
                    break;

                case 4:
                    cfg_info.fcr_present = TRUE;
                    STREAM_TO_UINT8(cfg_info.fcr.mode, p);
                    STREAM_TO_UINT8(cfg_info.fcr.tx_win_sz, p);
                    STREAM_TO_UINT8(cfg_info.fcr.max_transmit, p);
                    STREAM_TO_UINT16(cfg_info.fcr.rtrans_tout, p);
                    STREAM_TO_UINT16(cfg_info.fcr.mon_tout, p);
                    STREAM_TO_UINT16(cfg_info.fcr.mps, p);
                    break;
                }
            }

            if ((p_ccb = l2cu_find_ccb_by_cid(p_lcb, lcid)) != NULL) {
                if (p_ccb->local_id != id) {
                    if (lbl_8059d2e0.l2cap_trace_level >= 2) {
                        LogMsg_2(0x00080001, "L2CAP - cfg rsp - bad ID. Exp: %d Got: %d",
                                 p_ccb->local_id, id);
                    }
                    break;
                }
                if (cfg_info.result == 0) {
                    l2c_csm_execute(p_ccb, 15, &cfg_info);
                } else {
                    l2c_csm_execute(p_ccb, 16, &cfg_info);
                }
            } else {
                if (lbl_8059d2e0.l2cap_trace_level >= 2) {
                    LogMsg_1(0x00080001, "L2CAP - rcvd cfg rsp for unknown CID: %d", lcid);
                }
            }
            break;

        case 6:
            STREAM_TO_UINT16(lcid, p);
            STREAM_TO_UINT16(rcid, p);

            if ((p_ccb = l2cu_find_ccb_by_cid(p_lcb, lcid)) != NULL) {
                if (p_ccb->remote_cid == rcid) {
                    p_ccb->remote_id = id;
                    l2c_csm_execute(p_ccb, 17, &con_info);
                }
            } else {
                l2cu_send_peer_disc_rsp(p_lcb, id, lcid, rcid);
            }
            break;

        case 7:
            STREAM_TO_UINT16(rcid, p);
            STREAM_TO_UINT16(lcid, p);

            if ((p_ccb = l2cu_find_ccb_by_cid(p_lcb, lcid)) != NULL) {
                if ((p_ccb->remote_cid == rcid) && (p_ccb->local_id == id)) {
                    l2c_csm_execute(p_ccb, 18, &con_info);
                }
            }
            break;

        case 8:
            if (cmd_len < btu_cb.hci_acl_data_size - 12) {
                l2cu_send_peer_echo_rsp(p_lcb, id, p, cmd_len);
            } else {
                l2cu_send_peer_echo_rsp(p_lcb, id, NULL, 0);
            }
            break;

        case 9:
            if (p_lcb->p_echo_rsp_cb != NULL) {
                tL2CA_ECHO_RSP_CB *p_cb = p_lcb->p_echo_rsp_cb;
                p_lcb->p_echo_rsp_cb = NULL;
                (*p_cb)(0);
            }
            break;

        case 10:
            STREAM_TO_UINT16(info_type, p);
            l2cu_send_peer_info_rsp(p_lcb, id, info_type);
            break;

        case 11:
            break;

        default:
            if (lbl_8059d2e0.l2cap_trace_level >= 2) {
                LogMsg_1(0x00080001, "L2CAP - bad cmd code: %d", cmd_code);
            }
            l2cu_send_peer_cmd_reject(p_lcb, 0, id, 0, 0);
            return;
        }
    }
}

void l2c_process_timeout(TIMER_LIST_ENT *p_tle) {
    switch (p_tle->event) {
    case 2:
        l2c_link_timeout((tL2C_LCB *)p_tle->param);
        break;

    case 3:
        l2c_csm_execute((tL2C_CCB *)p_tle->param, 30, NULL);
        break;

    case 4:
        l2c_process_held_packets(TRUE);
        break;

    case 73:
        break;
    }
}

void l2c_process_held_packets(BOOLEAN timed_out) {
    BT_HDR *p_buf;
    BT_HDR *p_next;
    BUFFER_Q *p_q = &lbl_8059d2e0.rcv_pending_q;

    if (p_q->count == 0) {
        return;
    }

    if (!timed_out) {
        btu_stop_timer(&lbl_8059d2e0.rcv_hold_tle);
        if (lbl_8059d2e0.l2cap_trace_level >= 2) {
            LogMsg_0(0x00080001, "L2CAP HOLD CONTINUE");
        }
    } else {
        if (lbl_8059d2e0.l2cap_trace_level >= 2) {
            LogMsg_0(0x00080001, "L2CAP HOLD TIMEOUT");
        }
    }

    for (p_buf = (BT_HDR *)GKI_getfirst(p_q); p_buf != NULL; p_buf = p_next) {
        p_next = (BT_HDR *)GKI_getnext(p_buf);

        if (!timed_out || (p_buf->layer_specific == 0) || (--p_buf->layer_specific == 0)) {
            GKI_remove_from_queue(p_q, p_buf);
            p_buf->layer_specific = 0xFFFF;
            l2c_rcv_acl_data(p_buf);
        }
    }

    if (p_q->count != 0) {
        btu_start_timer(&lbl_8059d2e0.rcv_hold_tle, 4, 1);
    }
}
