extern void *memset(void *s, int c, unsigned long n);

typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];

typedef struct {
    UINT16 result;
    BOOLEAN mtu_present;
    UINT8 pad0;
    UINT16 mtu;
    BOOLEAN qos_present;
    UINT8 pad1[0x20 - 0x07];
    BOOLEAN flush_to_present;
    UINT8 pad2[0x3C - 0x21];
} tL2CAP_CFG_INFO;

typedef struct {
    UINT8 pad0[0x62];
    BD_ADDR bd_addr;
    UINT16 lcid;
    UINT16 peer_l2cap_mtu;
    UINT8 state;
    BOOLEAN is_initiator;
    BOOLEAN local_cfg_sent;
    BOOLEAN peer_cfg_rcvd;
    BOOLEAN restart_required;
    BOOLEAN peer_ready;
} tRFC_MCB;

typedef struct {
    UINT8 pad0[0x3C];
    tRFC_MCB *p_rfc_lcid_mcb[10];
    UINT8 pad1[0x414 - (0x3C + 10 * 4)];
    UINT8 trace_level;
} tRFC_CB;

extern tRFC_CB rfc_cb;

extern UINT16 L2CA_ConnectReq(UINT16 psm, BD_ADDR bd_addr);
extern BOOLEAN L2CA_ConnectRsp(BD_ADDR bd_addr, UINT8 id, UINT16 lcid, UINT16 result, UINT16 status);
extern BOOLEAN L2CA_ConfigReq(UINT16 lcid, tL2CAP_CFG_INFO *p_cfg);
extern BOOLEAN L2CA_ConfigRsp(UINT16 lcid, tL2CAP_CFG_INFO *p_cfg);
extern BOOLEAN L2CA_DisconnectReq(UINT16 lcid);
extern void GKI_freebuf(void *p_buf);
extern void PORT_StartCnf(tRFC_MCB *p_mcb, UINT16 result);
extern void PORT_StartInd(tRFC_MCB *p_mcb);
extern void PORT_CloseInd(tRFC_MCB *p_mcb);
extern void rfc_timer_start(tRFC_MCB *p_mcb, UINT16 tout);
extern void rfc_timer_stop(tRFC_MCB *p_mcb);
extern void rfc_send_sabme(tRFC_MCB *p_mcb, UINT8 dlci);
extern void rfc_send_ua(tRFC_MCB *p_mcb, UINT8 dlci);
extern void rfc_send_dm(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN pf);
extern void rfc_send_disc(tRFC_MCB *p_mcb, UINT8 dlci);
extern void rfc_release_multiplexer_channel(tRFC_MCB *p_mcb);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);

#define RFCOMM_TRACE_ERROR2(m, p1, p2) { if (rfc_cb.trace_level >= 1) LogMsg_2(0x00090000, m, (UINT32)(p1), (UINT32)(p2)); }
#define RFCOMM_TRACE_EVENT0(m)         { if (rfc_cb.trace_level >= 4) LogMsg_0(0x00090003, m); }
#define RFCOMM_TRACE_EVENT1(m, p1)     { if (rfc_cb.trace_level >= 4) LogMsg_1(0x00090003, m, (UINT32)(p1)); }
#define RFCOMM_TRACE_EVENT2(m, p1, p2) { if (rfc_cb.trace_level >= 4) LogMsg_2(0x00090003, m, (UINT32)(p1), (UINT32)(p2)); }

void rfc_save_lcid_mcb(tRFC_MCB *p_mcb, UINT16 lcid);
#pragma dont_inline reset
void rfc_mx_sm_execute(tRFC_MCB *p_mcb, UINT16 event, void *p_data);
void rfc_mx_sm_state_idle(tRFC_MCB *p_mcb, UINT16 event, void *p_data);
void rfc_mx_sm_state_wait_conn_cnf(tRFC_MCB *p_mcb, UINT16 event, void *p_data);
void rfc_mx_sm_state_configure(tRFC_MCB *p_mcb, UINT16 event, void *p_data);
void rfc_mx_sm_sabme_wait_ua(tRFC_MCB *p_mcb, UINT16 event, void *p_data);
void rfc_mx_sm_state_wait_sabme(tRFC_MCB *p_mcb, UINT16 event, void *p_data);
void rfc_mx_sm_state_connected(tRFC_MCB *p_mcb, UINT16 event, void *p_data);
void rfc_mx_sm_state_disc_wait_ua(tRFC_MCB *p_mcb, UINT16 event, void *p_data);
void rfc_mx_conf_cnf(tRFC_MCB *p_mcb, tL2CAP_CFG_INFO *p_cfg);
void rfc_mx_conf_ind(tRFC_MCB *p_mcb, tL2CAP_CFG_INFO *p_cfg);

static void rfc_mx_send_config_req(tRFC_MCB *p_mcb) {
    tL2CAP_CFG_INFO cfg;

    RFCOMM_TRACE_EVENT0("rfc_mx_send_config_req");

    memset(&cfg, 0, sizeof(tL2CAP_CFG_INFO));
    cfg.mtu_present = 1;
    cfg.mtu = 0x069B;
    cfg.flush_to_present = 0;
    cfg.qos_present = 0;

    L2CA_ConfigReq(p_mcb->lcid, &cfg);
}

#pragma dont_inline on
void rfc_save_lcid_mcb(tRFC_MCB *p_mcb, UINT16 lcid) {
    rfc_cb.p_rfc_lcid_mcb[lcid - 0x0040] = p_mcb;
}

#pragma dont_inline reset
void rfc_mx_sm_execute(tRFC_MCB *p_mcb, UINT16 event, void *p_data) {
    switch (p_mcb->state) {
        case 0:
            rfc_mx_sm_state_idle(p_mcb, event, p_data);
            break;
        case 1:
            rfc_mx_sm_state_wait_conn_cnf(p_mcb, event, p_data);
            break;
        case 2:
            rfc_mx_sm_state_configure(p_mcb, event, p_data);
            break;
        case 3:
            rfc_mx_sm_sabme_wait_ua(p_mcb, event, p_data);
            break;
        case 4:
            rfc_mx_sm_state_wait_sabme(p_mcb, event, p_data);
            break;
        case 5:
            rfc_mx_sm_state_connected(p_mcb, event, p_data);
            break;
        case 6:
            rfc_mx_sm_state_disc_wait_ua(p_mcb, event, p_data);
            break;
    }
}

void rfc_mx_sm_state_idle(tRFC_MCB *p_mcb, UINT16 event, void *p_data) {
    RFCOMM_TRACE_EVENT1("rfc_mx_sm_state_idle - evt:%d", event);

    switch (event) {
        case 6:
            p_mcb->peer_l2cap_mtu = 0x029A;
            if ((p_mcb->lcid = L2CA_ConnectReq(3, p_mcb->bd_addr)) == 0) {
                PORT_StartCnf(p_mcb, 1);
                return;
            }
            rfc_save_lcid_mcb(p_mcb, p_mcb->lcid);
            p_mcb->state = 1;
            return;

        case 7:
        case 9:
        case 11:
        case 12:
            RFCOMM_TRACE_ERROR2("Mx error state %d event %d", p_mcb->state, event);
            return;

        case 10:
            if (p_mcb->is_initiator) {
                L2CA_ConnectRsp(p_mcb->bd_addr, *(UINT8 *)p_data, p_mcb->lcid, 1, 0);
                return;
            }
            rfc_timer_start(p_mcb, 120);
            L2CA_ConnectRsp(p_mcb->bd_addr, *(UINT8 *)p_data, p_mcb->lcid, 0, 0);
            rfc_mx_send_config_req(p_mcb);
            p_mcb->state = 2;
            return;

        case 1:
        case 2:
            return;

        case 3:
            rfc_send_dm(p_mcb, 0, 1);
            return;

        case 4:
            rfc_send_dm(p_mcb, 0, 0);
            return;
    }

    RFCOMM_TRACE_EVENT2("RFCOMM MX ignored - evt:%d in state:%d", event, p_mcb->state);
}

void rfc_mx_sm_state_wait_conn_cnf(tRFC_MCB *p_mcb, UINT16 event, void *p_data) {
    RFCOMM_TRACE_EVENT1("rfc_mx_sm_state_wait_conn_cnf - evt:%d", event);

    switch (event) {
        case 6:
            RFCOMM_TRACE_ERROR2("Mx error state %d event %d", p_mcb->state, event);
            return;

        case 9:
            if (*((UINT16 *)p_data) != 0) {
                p_mcb->state = 0;
                PORT_StartCnf(p_mcb, *((UINT16 *)p_data));
                return;
            }
            p_mcb->state = 2;
            rfc_mx_send_config_req(p_mcb);
            return;

        case 14:
            p_mcb->state = 0;
            PORT_CloseInd(p_mcb);
            return;

        case 5:
            p_mcb->state = 0;
            L2CA_DisconnectReq(p_mcb->lcid);
            PORT_CloseInd(p_mcb);
            return;
    }

    RFCOMM_TRACE_EVENT2("RFCOMM MX ignored - evt:%d in state:%d", event, p_mcb->state);
}

void rfc_mx_sm_state_configure(tRFC_MCB *p_mcb, UINT16 event, void *p_data) {
    RFCOMM_TRACE_EVENT1("rfc_mx_sm_state_configure - evt:%d", event);

    switch (event) {
        case 6:
        case 9:
            RFCOMM_TRACE_ERROR2("Mx error state %d event %d", p_mcb->state, event);
            return;

        case 12:
            rfc_mx_conf_ind(p_mcb, (tL2CAP_CFG_INFO *)p_data);
            return;

        case 11:
            rfc_mx_conf_cnf(p_mcb, (tL2CAP_CFG_INFO *)p_data);
            return;

        case 14:
            p_mcb->state = 0;
            PORT_CloseInd(p_mcb);
            return;
    }

    RFCOMM_TRACE_EVENT2("RFCOMM MX ignored - evt:%d in state:%d", event, p_mcb->state);
}

void rfc_mx_sm_sabme_wait_ua(tRFC_MCB *p_mcb, UINT16 event, void *p_data) {
    RFCOMM_TRACE_EVENT1("rfc_mx_sm_sabme_wait_ua - evt:%d", event);

    switch (event) {
        case 6:
        case 9:
            RFCOMM_TRACE_ERROR2("Mx error state %d event %d", p_mcb->state, event);
            return;

        case 12:
            rfc_mx_conf_ind(p_mcb, (tL2CAP_CFG_INFO *)p_data);
            return;

        case 11:
            rfc_mx_conf_cnf(p_mcb, (tL2CAP_CFG_INFO *)p_data);
            return;

        case 14:
            p_mcb->state = 0;
            PORT_CloseInd(p_mcb);
            return;

        case 1:
            rfc_timer_stop(p_mcb);
            p_mcb->state = 5;
            p_mcb->peer_ready = 1;
            PORT_StartCnf(p_mcb, 0);
            return;

        case 2:
            rfc_timer_stop(p_mcb);
        case 5:
            p_mcb->state = 0;
            L2CA_DisconnectReq(p_mcb->lcid);
            PORT_StartCnf(p_mcb, 1);
            return;
    }

    RFCOMM_TRACE_EVENT2("RFCOMM MX ignored - evt:%d in state:%d", event, p_mcb->state);
}

void rfc_mx_sm_state_wait_sabme(tRFC_MCB *p_mcb, UINT16 event, void *p_data) {
    RFCOMM_TRACE_EVENT1("rfc_mx_sm_state_wait_sabme - evt:%d", event);

    switch (event) {
        case 14:
            p_mcb->state = 0;
            PORT_CloseInd(p_mcb);
            return;

        case 0:
            PORT_StartInd(p_mcb);
            return;

        case 7:
            if (*((UINT16 *)p_data) != 0) {
                rfc_send_dm(p_mcb, 0, 1);
            } else {
                rfc_send_ua(p_mcb, 0);
                p_mcb->state = 5;
                p_mcb->peer_ready = 1;
            }
            return;
    }

    RFCOMM_TRACE_EVENT2("RFCOMM MX ignored - evt:%d in state:%d", event, p_mcb->state);
}

void rfc_mx_sm_state_connected(tRFC_MCB *p_mcb, UINT16 event, void *p_data) {
    (void)p_data;

    RFCOMM_TRACE_EVENT1("rfc_mx_sm_state_connected - evt:%d", event);

    switch (event) {
        case 5:
        case 8:
            rfc_timer_start(p_mcb, 3);
            p_mcb->state = 6;
            rfc_send_disc(p_mcb, 0);
            return;

        case 14:
            p_mcb->state = 0;
            PORT_CloseInd(p_mcb);
            return;

        case 3:
            rfc_send_ua(p_mcb, 0);
            if (p_mcb->is_initiator) {
                L2CA_DisconnectReq(p_mcb->lcid);
            }
            PORT_CloseInd(p_mcb);
            return;
    }

    RFCOMM_TRACE_EVENT2("RFCOMM MX ignored - evt:%d in state:%d", event, p_mcb->state);
}

void rfc_mx_sm_state_disc_wait_ua(tRFC_MCB *p_mcb, UINT16 event, void *p_data) {
    RFCOMM_TRACE_EVENT1("rfc_mx_sm_state_disc_wait_ua - evt:%d", event);

    switch (event) {
        case 1:
        case 2:
        case 5:
            L2CA_DisconnectReq(p_mcb->lcid);
            if (p_mcb->restart_required) {
                if ((p_mcb->lcid = L2CA_ConnectReq(3, p_mcb->bd_addr)) == 0) {
                    PORT_StartCnf(p_mcb, 1);
                    return;
                }
                rfc_save_lcid_mcb(p_mcb, p_mcb->lcid);
                p_mcb->restart_required = 0;
                p_mcb->local_cfg_sent = 0;
                p_mcb->peer_cfg_rcvd = 0;
                p_mcb->state = 1;
                return;
            }
            rfc_release_multiplexer_channel(p_mcb);
            return;

        case 3:
            rfc_send_ua(p_mcb, 0);
            return;

        case 4:
            GKI_freebuf(p_data);
            rfc_send_dm(p_mcb, 0, 0);
            return;

        case 6:
            p_mcb->restart_required = 1;
            return;

        case 14:
            p_mcb->state = 0;
            PORT_CloseInd(p_mcb);
            return;

        case 8:
            return;
    }

    RFCOMM_TRACE_EVENT2("RFCOMM MX ignored - evt:%d in state:%d", event, p_mcb->state);
}

void rfc_mx_conf_cnf(tRFC_MCB *p_mcb, tL2CAP_CFG_INFO *p_cfg) {
    RFCOMM_TRACE_EVENT2("rfc_mx_conf_cnf p_cfg:%08x res:%d ", p_cfg, p_cfg ? p_cfg->result : 0);

    if (p_cfg->result != 0) {
        if (p_mcb->is_initiator) {
            PORT_StartCnf(p_mcb, p_cfg->result);
            L2CA_DisconnectReq(p_mcb->lcid);
        }
        rfc_release_multiplexer_channel(p_mcb);
        return;
    }

    p_mcb->local_cfg_sent = 1;
    if ((p_mcb->state == 2) && p_mcb->peer_cfg_rcvd) {
        if (p_mcb->is_initiator) {
            p_mcb->state = 3;
            rfc_send_sabme(p_mcb, 0);
        } else {
            p_mcb->state = 4;
        }
    }
}

void rfc_mx_conf_ind(tRFC_MCB *p_mcb, tL2CAP_CFG_INFO *p_cfg) {
    RFCOMM_TRACE_EVENT1("rfc_mx_conf_ind p_cfg:%0x", p_cfg);

    if (p_cfg->mtu_present) {
        p_mcb->peer_l2cap_mtu = (UINT16)(p_cfg->mtu - 6);
    } else {
        p_mcb->peer_l2cap_mtu = 0x029A;
    }

    p_cfg->mtu_present = 0;
    p_cfg->flush_to_present = 0;
    p_cfg->qos_present = 0;
    p_cfg->result = 0;

    L2CA_ConfigRsp(p_mcb->lcid, p_cfg);

    p_mcb->peer_cfg_rcvd = 1;
    if ((p_mcb->state == 2) && p_mcb->local_cfg_sent) {
        if (p_mcb->is_initiator) {
            p_mcb->state = 3;
            rfc_send_sabme(p_mcb, 0);
        } else {
            p_mcb->state = 4;
        }
    }
}
