extern void *memset(void *s, int c, unsigned long n);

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
    UINT8 baud_rate;
    UINT8 byte_size;
    UINT8 stop_bits;
    UINT8 parity;
    UINT8 parity_type;
    UINT8 fc_type;
    UINT8 rx_char1;
    UINT8 xon_char;
    UINT8 xoff_char;
} tPORT_STATE;

typedef struct {
    UINT8 modem_signal;
    UINT8 break_signal;
    UINT8 discard_buffers;
    UINT8 break_signal_seq;
    BOOLEAN fc;
} tPORT_CTRL;

typedef struct {
    UINT8 pad0[0x62];
    BD_ADDR bd_addr;
    UINT16 lcid;
    UINT16 peer_l2cap_mtu;
    UINT8 state;
    UINT8 is_initiator;
    UINT8 pad1[0x72 - 0x6E];
    UINT8 flow;
    BOOLEAN l2cap_congested;
    BOOLEAN is_disc_initiator;
} tRFC_MCB;

typedef struct {
    UINT8 pad0[0x0D];
    UINT8 dlci;
    UINT8 pad1[0x14 - 0x0E];
    UINT16 peer_mtu;
    UINT8 pad2[0x24 - 0x16];
    BOOLEAN tx_peer_fc;
    UINT8 pad3[0x3D - 0x25];
    BOOLEAN rx_user_fc;
    UINT8 pad4[0x51 - 0x3E];
    tPORT_STATE peer_port_pars;
    UINT8 pad5[0x63 - 0x5A];
    BOOLEAN peer_ctrl_fc;
    UINT8 pad6[0x68 - 0x64];
    UINT8 rfc_state;
    UINT8 rfc_expected_rsp;
    UINT8 pad7[0x6C - 0x6A];
    tRFC_MCB *rfc_p_mcb;
    UINT8 pad8[0x9A - 0x70];
    UINT16 credit_rx;
    UINT16 credit_rx_max;
} tPORT;

typedef struct {
    UINT8 dlci;
    UINT8 type;
    UINT8 cr;
    UINT8 ea;
    UINT8 pf;
    UINT8 credit;
    UINT8 pad0[2];
    union {
        struct {
            UINT8 dlci;
            UINT8 frame_type;
            UINT8 conv_layer;
            UINT8 priority;
            UINT8 t1;
            UINT8 pad;
            UINT16 mtu;
            UINT8 n2;
            UINT8 k;
        } pn;
        struct {
            UINT8 pad;
            UINT8 signals;
            UINT8 break_present;
            UINT8 break_duration;
        } msc;
        struct {
            UINT8 pad;
            UINT8 line_status;
        } rls;
        struct {
            UINT8 pad0[2];
            UINT8 baud_rate;
            UINT8 byte_size;
            UINT8 stop_bits;
            UINT8 parity;
            UINT8 parity_type;
            UINT8 fc_type;
            UINT8 xon_char;
            UINT8 xoff_char;
            UINT16 param_mask;
        } rpn;
    } u;
} MX_FRAME;

typedef struct {
    UINT8 pad0[0x64];
    BOOLEAN peer_rx_disabled;
    UINT8 pad1[0x414 - 0x65];
    UINT8 trace_level;
} tRFC_CB;

extern tRFC_CB rfc_cb;

extern UINT8 btm_sec_mx_access_request(BD_ADDR bd_addr, UINT16 psm, BOOLEAN is_originator,
                                       UINT32 mx_proto_id, UINT32 mx_chan_id,
                                       void (*p_callback)(BD_ADDR, void *, UINT8), void *p_ref_data);
extern UINT8 btm_sec_abort_access_req(BD_ADDR bd_addr);
extern void rfc_sec_check_complete(BD_ADDR bd_addr, void *p_ref_data, UINT8 res);
extern void GKI_freebuf(void *p_buf);
extern void rfc_port_closed(tPORT *p_port);
extern void rfc_send_dm(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN pf);
extern void rfc_send_sabme(tRFC_MCB *p_mcb, UINT8 dlci);
extern void rfc_send_ua(tRFC_MCB *p_mcb, UINT8 dlci);
extern void rfc_send_disc(tRFC_MCB *p_mcb, UINT8 dlci);
extern void rfc_send_buf_uih(tRFC_MCB *p_mcb, UINT8 dlci, BT_HDR *p_buf);
extern void rfc_send_rpn(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, tPORT_STATE *p_pars, UINT16 mask);
extern void rfc_send_msc(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, tPORT_CTRL *p_pars);
extern void rfc_send_rls(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, UINT8 status);
extern void rfc_send_fcon(tRFC_MCB *p_mcb, BOOLEAN is_command);
extern void rfc_send_fcoff(tRFC_MCB *p_mcb, BOOLEAN is_command);
extern void rfc_port_timer_start(tPORT *p_port, UINT16 tout);
extern void rfc_port_timer_stop(tPORT *p_port);
extern void rfc_dec_credit(tPORT *p_port);
extern void rfc_check_send_cmd(tRFC_MCB *p_mcb, BT_HDR *p_buf);
extern tPORT *port_find_mcb_dlci_port(tRFC_MCB *p_mcb, UINT8 dlci);
extern void Port_TimeOutCloseMux(tRFC_MCB *p_mcb);
extern void port_rfc_closed(tPORT *p_port, UINT8 res);
extern void PORT_DlcEstablishCnf(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT16 result);
extern void PORT_DlcEstablishInd(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu);
extern void PORT_DlcReleaseInd(tRFC_MCB *p_mcb, UINT8 dlci);
extern void PORT_DataInd(tRFC_MCB *p_mcb, UINT8 dlci, BT_HDR *p_buf);
extern void PORT_ParNegInd(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT8 cl, UINT8 k);
extern void PORT_ParNegCnf(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT8 cl, UINT8 k);
extern void PORT_PortNegInd(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars, UINT16 param_mask);
extern void PORT_PortNegCnf(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars, UINT16 result);
extern void PORT_ControlInd(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_CTRL *p_pars);
extern void PORT_ControlCnf(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_CTRL *p_pars);
extern void PORT_FlowInd(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN enable);
extern void PORT_LineStatusInd(tRFC_MCB *p_mcb, UINT8 dlci, UINT8 line_status);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);

#define RFCOMM_TRACE_ERROR0(m)         { if (rfc_cb.trace_level >= 1) LogMsg_0(0x00090000, m); }
#define RFCOMM_TRACE_ERROR2(m, p1, p2) { if (rfc_cb.trace_level >= 1) LogMsg_2(0x00090000, m, (UINT32)(p1), (UINT32)(p2)); }
#define RFCOMM_TRACE_WARNING0(m)       { if (rfc_cb.trace_level >= 2) LogMsg_0(0x00090001, m); }
#define RFCOMM_TRACE_WARNING1(m, p1)   { if (rfc_cb.trace_level >= 2) LogMsg_1(0x00090001, m, (UINT32)(p1)); }

void rfc_port_sm_execute(tPORT *p_port, UINT16 event, void *p_data);
void rfc_port_sm_state_closed(tPORT *p_port, UINT16 event, void *p_data);
void rfc_port_sm_sabme_wait_ua(tPORT *p_port, UINT16 event, void *p_data);
void rfc_port_sm_term_wait_sec_check(tPORT *p_port, UINT16 event, void *p_data);
void rfc_port_sm_orig_wait_sec_check(tPORT *p_port, UINT16 event, void *p_data);
void rfc_port_sm_opened(tPORT *p_port, UINT16 event, void *p_data);
void rfc_port_sm_disc_wait_ua(tPORT *p_port, UINT16 event, void *p_data);
void rfc_process_pn(tRFC_MCB *p_mcb, BOOLEAN is_command, MX_FRAME *p_frame);
void rfc_process_rpn(tRFC_MCB *p_mcb, BOOLEAN is_command, BOOLEAN is_request, MX_FRAME *p_frame);
void rfc_process_msc(tRFC_MCB *p_mcb, BOOLEAN is_command, MX_FRAME *p_frame);
void rfc_process_rls(tRFC_MCB *p_mcb, BOOLEAN is_command, MX_FRAME *p_frame);
void rfc_process_nsc(tRFC_MCB *p_mcb, MX_FRAME *p_frame);
void rfc_process_test_rsp(tRFC_MCB *p_mcb, BT_HDR *p_buf);
void rfc_process_fcon(tRFC_MCB *p_mcb, BOOLEAN is_command);
void rfc_process_fcoff(tRFC_MCB *p_mcb, BOOLEAN is_command);
void rfc_process_l2cap_congestion(tRFC_MCB *p_mcb, BOOLEAN is_congested);
void rfc_set_port_state(tPORT_STATE *port_pars, MX_FRAME *p_frame);

void rfc_port_sm_execute(tPORT *p_port, UINT16 event, void *p_data) {
    if (!p_port) {
        RFCOMM_TRACE_WARNING1("NULL port event %d", event);
        return;
    }

    switch (p_port->rfc_state) {
        case 0:
            rfc_port_sm_state_closed(p_port, event, p_data);
            break;
        case 1:
            rfc_port_sm_sabme_wait_ua(p_port, event, p_data);
            break;
        case 2:
            rfc_port_sm_orig_wait_sec_check(p_port, event, p_data);
            break;
        case 3:
            rfc_port_sm_term_wait_sec_check(p_port, event, p_data);
            break;
        case 4:
            rfc_port_sm_opened(p_port, event, p_data);
            break;
        case 5:
            rfc_port_sm_disc_wait_ua(p_port, event, p_data);
            break;
    }
}

void rfc_port_sm_state_closed(tPORT *p_port, UINT16 event, void *p_data) {
    switch (event) {
        case 9:
            p_port->rfc_state = 2;
            btm_sec_mx_access_request(p_port->rfc_p_mcb->bd_addr, 3, 1, 3,
                                      (UINT32)(p_port->dlci / 2),
                                      rfc_sec_check_complete, p_port);
            return;

        case 13:
            return;

        case 14:
            GKI_freebuf(p_data);
            break;

        case 0:
            p_port->rfc_state = 3;
            btm_sec_mx_access_request(p_port->rfc_p_mcb->bd_addr, 3, 0, 3,
                                      (UINT32)(p_port->dlci / 2),
                                      rfc_sec_check_complete, p_port);
            return;

        case 1:
            return;

        case 2:
            rfc_port_closed(p_port);
            return;

        case 4:
            GKI_freebuf(p_data);
            rfc_send_dm(p_port->rfc_p_mcb, p_port->dlci, 0);
            return;

        case 3:
            rfc_send_dm(p_port->rfc_p_mcb, p_port->dlci, 0);
            return;

        case 5:
            Port_TimeOutCloseMux(p_port->rfc_p_mcb);
            RFCOMM_TRACE_ERROR2("Port error state %d event %d", p_port->rfc_state, event);
            return;
    }

    RFCOMM_TRACE_WARNING1("Port state closed Event ignored %d", event);
}

void rfc_port_sm_sabme_wait_ua(tPORT *p_port, UINT16 event, void *p_data) {
    switch (event) {
        case 9:
        case 11:
            RFCOMM_TRACE_ERROR2("Port error state %d event %d", p_port->rfc_state, event);
            return;

        case 12:
            rfc_port_timer_start(p_port, 3);
            rfc_send_disc(p_port->rfc_p_mcb, p_port->dlci);
            p_port->rfc_expected_rsp = 0;
            p_port->rfc_state = 5;
            return;

        case 13:
            rfc_port_closed(p_port);
            return;

        case 14:
            GKI_freebuf(p_data);
            break;

        case 1:
            rfc_port_timer_stop(p_port);
            p_port->rfc_state = 4;
            PORT_DlcEstablishCnf(p_port->rfc_p_mcb, p_port->dlci, p_port->rfc_p_mcb->peer_l2cap_mtu, 0);
            return;

        case 2:
            PORT_DlcEstablishCnf(p_port->rfc_p_mcb, p_port->dlci, p_port->rfc_p_mcb->peer_l2cap_mtu, 1);
            rfc_port_closed(p_port);
            return;

        case 3:
            rfc_send_ua(p_port->rfc_p_mcb, p_port->dlci);
            PORT_DlcEstablishCnf(p_port->rfc_p_mcb, p_port->dlci, p_port->rfc_p_mcb->peer_l2cap_mtu, 1);
            rfc_port_closed(p_port);
            return;

        case 0:
            rfc_send_ua(p_port->rfc_p_mcb, p_port->dlci);
            return;

        case 4:
            GKI_freebuf(p_data);
            return;

        case 5:
            p_port->rfc_state = 0;
            PORT_DlcEstablishCnf(p_port->rfc_p_mcb, p_port->dlci, p_port->rfc_p_mcb->peer_l2cap_mtu, 1);
            return;
    }

    RFCOMM_TRACE_WARNING1("Port state sabme_wait_ua Event ignored %d", event);
}

void rfc_port_sm_term_wait_sec_check(tPORT *p_port, UINT16 event, void *p_data) {
    switch (event) {
        case 15:
            if (*((UINT8 *)p_data) != 0) {
                if (p_port->rfc_p_mcb) {
                    rfc_send_dm(p_port->rfc_p_mcb, p_port->dlci, 1);
                    port_rfc_closed(p_port, 15);
                }
            } else {
                PORT_DlcEstablishInd(p_port->rfc_p_mcb, p_port->dlci, p_port->rfc_p_mcb->peer_l2cap_mtu);
            }
            return;

        case 9:
        case 12:
            RFCOMM_TRACE_ERROR2("Port error state %d event %d", p_port->rfc_state, event);
            return;

        case 13:
            btm_sec_abort_access_req(p_port->rfc_p_mcb->bd_addr);
            rfc_port_closed(p_port);
            return;

        case 14:
            RFCOMM_TRACE_ERROR0("Port error state Term Wait Sec event Data");
            GKI_freebuf(p_data);
            return;

        case 0:
            return;

        case 3:
            btm_sec_abort_access_req(p_port->rfc_p_mcb->bd_addr);
            p_port->rfc_state = 0;
            rfc_send_ua(p_port->rfc_p_mcb, p_port->dlci);
            PORT_DlcReleaseInd(p_port->rfc_p_mcb, p_port->dlci);
            return;

        case 4:
            GKI_freebuf(p_data);
            return;

        case 11:
            if (*((UINT8 *)p_data) != 0) {
                if (p_port->rfc_p_mcb) {
                    rfc_send_dm(p_port->rfc_p_mcb, p_port->dlci, 1);
                }
            } else {
                rfc_send_ua(p_port->rfc_p_mcb, p_port->dlci);
                p_port->rfc_state = 4;
            }
            return;
    }

    RFCOMM_TRACE_WARNING1("Port state term_wait_sec_check Event ignored %d", event);
}

void rfc_port_sm_orig_wait_sec_check(tPORT *p_port, UINT16 event, void *p_data) {
    switch (event) {
        case 15:
            if (*((UINT8 *)p_data) != 0) {
                PORT_DlcEstablishCnf(p_port->rfc_p_mcb, p_port->dlci, 0, 0x0070);
                rfc_port_closed(p_port);
                return;
            }
            rfc_send_sabme(p_port->rfc_p_mcb, p_port->dlci);
            rfc_port_timer_start(p_port, 60);
            p_port->rfc_state = 1;
            return;

        case 9:
        case 0:
            RFCOMM_TRACE_ERROR2("Port error state %d event %d", p_port->rfc_state, event);
            return;

        case 12:
            btm_sec_abort_access_req(p_port->rfc_p_mcb->bd_addr);
            rfc_port_closed(p_port);
            return;

        case 14:
            RFCOMM_TRACE_ERROR0("Port error state Orig Wait Sec event Data");
            GKI_freebuf(p_data);
            return;

        case 4:
            GKI_freebuf(p_data);
            return;
    }

    RFCOMM_TRACE_WARNING1("Port state orig_wait_sec_check Event ignored %d", event);
}

void rfc_port_sm_opened(tPORT *p_port, UINT16 event, void *p_data) {
    switch (event) {
        case 9:
            RFCOMM_TRACE_ERROR2("Port error state %d event %d", p_port->rfc_state, event);
            return;

        case 12:
            rfc_port_timer_start(p_port, 3);
            rfc_send_disc(p_port->rfc_p_mcb, p_port->dlci);
            p_port->rfc_expected_rsp = 0;
            p_port->rfc_state = 5;
            return;

        case 13:
            rfc_port_closed(p_port);
            return;

        case 14:
            if ((p_port->rfc_p_mcb->flow == 2) &&
                (((BT_HDR *)p_data)->len < p_port->peer_mtu) &&
                (!p_port->rx_user_fc) &&
                (p_port->credit_rx_max > p_port->credit_rx)) {
                ((BT_HDR *)p_data)->layer_specific = (UINT8)(p_port->credit_rx_max - p_port->credit_rx);
                p_port->credit_rx = p_port->credit_rx_max;
            } else {
                ((BT_HDR *)p_data)->layer_specific = 0;
            }
            rfc_send_buf_uih(p_port->rfc_p_mcb, p_port->dlci, (BT_HDR *)p_data);
            rfc_dec_credit(p_port);
            return;

        case 1:
            return;

        case 0:
            rfc_send_ua(p_port->rfc_p_mcb, p_port->dlci);
            return;

        case 2:
            PORT_DlcReleaseInd(p_port->rfc_p_mcb, p_port->dlci);
            rfc_port_closed(p_port);
            return;

        case 3:
            p_port->rfc_state = 0;
            rfc_send_ua(p_port->rfc_p_mcb, p_port->dlci);
            PORT_DlcReleaseInd(p_port->rfc_p_mcb, p_port->dlci);
            return;

        case 4:
            PORT_DataInd(p_port->rfc_p_mcb, p_port->dlci, (BT_HDR *)p_data);
            return;

        case 5:
            Port_TimeOutCloseMux(p_port->rfc_p_mcb);
            RFCOMM_TRACE_ERROR2("Port error state %d event %d", p_port->rfc_state, event);
            return;
    }

    RFCOMM_TRACE_WARNING1("Port state opened Event ignored %d", event);
}

void rfc_port_sm_disc_wait_ua(tPORT *p_port, UINT16 event, void *p_data) {
    switch (event) {
        case 9:
        case 11:
            RFCOMM_TRACE_ERROR2("Port error state %d event %d", p_port->rfc_state, event);
            return;

        case 13:
            rfc_port_closed(p_port);
            return;

        case 14:
            GKI_freebuf(p_data);
            return;

        case 1:
            p_port->rfc_p_mcb->is_disc_initiator = 1;
            /* fall through */
        case 2:
            rfc_port_closed(p_port);
            return;

        case 0:
            rfc_send_dm(p_port->rfc_p_mcb, p_port->dlci, 1);
            return;

        case 3:
            rfc_send_dm(p_port->rfc_p_mcb, p_port->dlci, 1);
            return;

        case 4:
            GKI_freebuf(p_data);
            rfc_send_dm(p_port->rfc_p_mcb, p_port->dlci, 0);
            return;

        case 5:
            rfc_port_closed(p_port);
            return;
    }

    RFCOMM_TRACE_WARNING1("Port state disc_wait_ua Event ignored %d", event);
}

void rfc_process_pn(tRFC_MCB *p_mcb, BOOLEAN is_command, MX_FRAME *p_frame) {
    tPORT *p_port;
    UINT8 dlci = p_frame->dlci;

    if (is_command) {
        if (p_mcb->state != 6) {
            PORT_ParNegInd(p_mcb, dlci, p_frame->u.pn.mtu, p_frame->u.pn.conv_layer, p_frame->u.pn.k);
        } else {
            rfc_send_dm(p_mcb, dlci, 0);
            RFCOMM_TRACE_WARNING0("***** MX PN while disconnecting *****");
        }
        return;
    }

    p_port = port_find_mcb_dlci_port(p_mcb, dlci);
    if ((p_port == (tPORT *)0) || !(p_port->rfc_expected_rsp & 0x01)) {
        return;
    }

    p_port->rfc_expected_rsp &= ~0x01;
    rfc_port_timer_stop(p_port);

    PORT_ParNegCnf(p_mcb, dlci, p_frame->u.pn.mtu, p_frame->u.pn.conv_layer, p_frame->u.pn.k);
}

void rfc_process_rpn(tRFC_MCB *p_mcb, BOOLEAN is_command, BOOLEAN is_request, MX_FRAME *p_frame) {
    tPORT_STATE port_pars;
    tPORT *p_port;

    if ((p_port = port_find_mcb_dlci_port(p_mcb, p_frame->dlci)) == (tPORT *)0) {
        if (is_command) {
            memset(&port_pars, 0, sizeof(tPORT_STATE));
            rfc_set_port_state(&port_pars, p_frame);
            PORT_PortNegInd(p_mcb, p_frame->dlci, &port_pars, p_frame->u.rpn.param_mask);
        }
        return;
    }

    if (is_command && is_request) {
        port_pars = p_port->peer_port_pars;
        rfc_send_rpn(p_mcb, p_frame->dlci, 0, &p_port->peer_port_pars, 0);
        return;
    }

    port_pars = p_port->peer_port_pars;
    rfc_set_port_state(&port_pars, p_frame);

    if (is_command) {
        PORT_PortNegInd(p_mcb, p_frame->dlci, &port_pars, p_frame->u.rpn.param_mask);
        return;
    }

    p_port = port_find_mcb_dlci_port(p_mcb, p_frame->dlci);
    if ((p_port == (tPORT *)0) || !(p_port->rfc_expected_rsp & (0x02 | 0x04))) {
        return;
    }

    rfc_port_timer_stop(p_port);

    if (p_port->rfc_expected_rsp & 0x02) {
        p_port->rfc_expected_rsp &= ~0x02;
        p_port->peer_port_pars = port_pars;

        if ((port_pars.fc_type == 0x0C) || (port_pars.fc_type == 0x30)) {
            p_frame->u.rpn.param_mask = 0x3F7F;
        } else {
            p_port->peer_port_pars.fc_type = 0x0C;
            p_port->rfc_expected_rsp |= 0x04;
            rfc_send_rpn(p_mcb, p_frame->dlci, 1, &p_port->peer_port_pars, 0x0C00);
            rfc_port_timer_start(p_port, 60);
            return;
        }
    } else {
        p_port->rfc_expected_rsp &= ~0x04;
    }

    if (((p_frame->u.rpn.param_mask & 0x0C00) == 0x0C00) ||
        ((p_frame->u.rpn.param_mask & 0x3000) == 0x3000)) {
        PORT_PortNegCnf(p_mcb, p_port->dlci, &port_pars, 0);
        return;
    }

    if (p_port->peer_port_pars.fc_type == 0x0C) {
        p_port->peer_port_pars.fc_type = 0x30;
        p_port->rfc_expected_rsp |= 0x04;
        rfc_send_rpn(p_mcb, p_frame->dlci, 1, &p_port->peer_port_pars, 0x3000);
        rfc_port_timer_start(p_port, 60);
        return;
    }

    if (p_port->peer_port_pars.fc_type == 0x30) {
        p_port->peer_port_pars.fc_type = 0;
        PORT_PortNegCnf(p_mcb, p_port->dlci, &port_pars, 0);
    }
}

void rfc_process_msc(tRFC_MCB *p_mcb, BOOLEAN is_command, MX_FRAME *p_frame) {
    tPORT_CTRL pars;
    tPORT *p_port;
    UINT8 modem_signals = p_frame->u.msc.signals;
    BOOLEAN new_peer_fc = 0;

    if ((p_port = port_find_mcb_dlci_port(p_mcb, p_frame->dlci)) == (tPORT *)0) {
        return;
    }

    pars.modem_signal = 0;

    if (modem_signals & 0x04) {
        pars.modem_signal |= 0x01;
    }
    if (modem_signals & 0x08) {
        pars.modem_signal |= 0x02;
    }
    if (modem_signals & 0x40) {
        pars.modem_signal |= 0x04;
    }
    if (modem_signals & 0x80) {
        pars.modem_signal |= 0x08;
    }

    pars.fc = (BOOLEAN)((modem_signals & 0x02) >> 1);
    pars.break_signal = (UINT8)((p_frame->u.msc.break_present) ? p_frame->u.msc.break_duration : 0);
    pars.discard_buffers = 0;
    pars.break_signal_seq = 1;

    if (is_command) {
        rfc_send_msc(p_mcb, p_frame->dlci, 0, &pars);

        if (p_port->rfc_p_mcb->flow != 2) {
            p_port->peer_ctrl_fc = new_peer_fc = pars.fc;

            if (new_peer_fc != p_port->tx_peer_fc) {
                PORT_FlowInd(p_mcb, p_frame->dlci, (BOOLEAN)!new_peer_fc);
            }
        }

        PORT_ControlInd(p_mcb, p_frame->dlci, &pars);
    } else {
        if (!(p_port->rfc_expected_rsp & 0x08)) {
            return;
        }

        p_port->rfc_expected_rsp &= ~0x08;
        rfc_port_timer_stop(p_port);

        PORT_ControlCnf(p_port->rfc_p_mcb, p_port->dlci, &pars);
    }
}

void rfc_process_rls(tRFC_MCB *p_mcb, BOOLEAN is_command, MX_FRAME *p_frame) {
    tPORT *p_port;

    if (is_command) {
        PORT_LineStatusInd(p_mcb, p_frame->dlci, p_frame->u.rls.line_status);
        rfc_send_rls(p_mcb, p_frame->dlci, 0, p_frame->u.rls.line_status);
    } else {
        p_port = port_find_mcb_dlci_port(p_mcb, p_frame->dlci);

        if (!p_port || !(p_port->rfc_expected_rsp & 0x10)) {
            return;
        }

        p_port->rfc_expected_rsp &= ~0x10;
        rfc_port_timer_stop(p_port);
    }
}

void rfc_process_nsc(tRFC_MCB *p_mcb, MX_FRAME *p_frame) {
    (void)p_mcb;
    (void)p_frame;
}

void rfc_process_test_rsp(tRFC_MCB *p_mcb, BT_HDR *p_buf) {
    (void)p_mcb;
    GKI_freebuf(p_buf);
}

void rfc_process_fcon(tRFC_MCB *p_mcb, BOOLEAN is_command) {
    if (is_command) {
        rfc_cb.peer_rx_disabled = 0;

        rfc_send_fcon(p_mcb, 0);

        if (!p_mcb->l2cap_congested) {
            PORT_FlowInd(p_mcb, 0, 1);
        }
    }
}

void rfc_process_fcoff(tRFC_MCB *p_mcb, BOOLEAN is_command) {
    if (is_command) {
        rfc_cb.peer_rx_disabled = 1;

        if (!p_mcb->l2cap_congested) {
            PORT_FlowInd(p_mcb, 0, 0);
        }

        rfc_send_fcoff(p_mcb, 0);
    }
}

void rfc_process_l2cap_congestion(tRFC_MCB *p_mcb, BOOLEAN is_congested) {
    p_mcb->l2cap_congested = is_congested;

    if (!is_congested) {
        rfc_check_send_cmd(p_mcb, (BT_HDR *)0);
    }

    if (!rfc_cb.peer_rx_disabled) {
        if (!is_congested) {
            PORT_FlowInd(p_mcb, 0, 1);
        } else {
            PORT_FlowInd(p_mcb, 0, 0);
        }
    }
}

void rfc_set_port_state(tPORT_STATE *port_pars, MX_FRAME *p_frame) {
    if (p_frame->u.rpn.param_mask & 0x0001) {
        port_pars->baud_rate = p_frame->u.rpn.baud_rate;
    }
    if (p_frame->u.rpn.param_mask & 0x0002) {
        port_pars->byte_size = p_frame->u.rpn.byte_size;
    }
    if (p_frame->u.rpn.param_mask & 0x0004) {
        port_pars->stop_bits = p_frame->u.rpn.stop_bits;
    }
    if (p_frame->u.rpn.param_mask & 0x0008) {
        port_pars->parity = p_frame->u.rpn.parity;
    }
    if (p_frame->u.rpn.param_mask & 0x0010) {
        port_pars->parity_type = p_frame->u.rpn.parity_type;
    }
    if (p_frame->u.rpn.param_mask & 0x3F00) {
        port_pars->fc_type = p_frame->u.rpn.fc_type;
    }
    if (p_frame->u.rpn.param_mask & 0x0020) {
        port_pars->xon_char = p_frame->u.rpn.xon_char;
    }
    if (p_frame->u.rpn.param_mask & 0x0040) {
        port_pars->xoff_char = p_frame->u.rpn.xoff_char;
    }
}
