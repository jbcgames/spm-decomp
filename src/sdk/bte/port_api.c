typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];

typedef struct {
    UINT8 pad0[0x24];
    UINT8 port_inx[62];
    BD_ADDR bd_addr;
    UINT8 pad1[0x72 - 0x68];
    UINT8 flow;
} tRFC_MCB;

typedef struct {
    UINT8 baud_rate;
    UINT8 byte_size;
    UINT8 stop_bits;
    UINT8 parity;
    UINT8 parity_type;
    UINT8 fc_type;
    UINT8 xon_char;
    UINT8 xoff_char;
    UINT8 pad0;
} tPORT_STATE;

typedef struct {
    UINT8 modem_signal;
    UINT8 break_signal;
    UINT8 discard_buffers;
    UINT8 break_signal_seq;
    BOOLEAN fc;
} tPORT_CTRL;

typedef void (*tPORT_CALLBACK)(UINT32 code, UINT16 port_handle);

typedef struct {
    UINT8 inx;
    UINT8 pad0;
    UINT8 state;
    UINT8 pad1;
    UINT16 uuid;
    BD_ADDR bd_addr;
    UINT8 pad2;
    UINT8 dlci;
    UINT8 error;
    UINT8 line_status;
    UINT8 pad3[2];
    UINT16 mtu;
    UINT16 peer_mtu;
    UINT8 pad4[0x24 - 0x16];
    BOOLEAN tx_peer_fc;
    UINT8 pad5[0x51 - 0x25];
    tPORT_STATE peer_port_pars;
    tPORT_CTRL local_ctrl;
    tPORT_CTRL peer_ctrl;
    UINT8 port_ctrl;
    UINT8 pad6[0x6C - 0x65];
    tRFC_MCB *p_mcb;
    UINT8 pad7[0x88 - 0x70];
    UINT32 ev_mask;
    tPORT_CALLBACK p_callback;
    tPORT_CALLBACK p_mgmt_callback;
    UINT8 pad8[0x98 - 0x94];
    UINT16 credit_tx;
    UINT16 credit_rx;
    UINT16 credit_rx_max;
    UINT8 pad9[0xA4 - 0x9E];
} tPORT;

typedef struct {
    UINT8 pad0[0x68];
    tPORT port[5];
    UINT8 pad1[0x414 - (0x68 + 5 * 0xA4)];
    UINT8 trace_level;
} tRFC_CB;

extern tRFC_CB rfc_cb;

extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void RFCOMM_StartRsp(tRFC_MCB *p_mcb, UINT16 result);
extern void RFCOMM_ParNegReq(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu);
extern void RFCOMM_ParNegRsp(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT8 cl, UINT8 k);
extern void RFCOMM_DlcEstablishReq(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu);
extern void RFCOMM_DlcEstablishRsp(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT16 result);
extern void RFCOMM_PortNegReq(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars);
extern void RFCOMM_PortNegRsp(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars, UINT16 param_mask);
extern void RFCOMM_ControlReq(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_CTRL *p_pars);
extern void RFCOMM_DlcReleaseReq(tRFC_MCB *p_mcb, UINT8 dlci);
extern void rfc_release_multiplexer_channel(tRFC_MCB *p_mcb);
extern void rfc_check_mcb_active(tRFC_MCB *p_mcb);
extern void rfc_send_dm(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN pf);
extern void rfc_timer_stop(tRFC_MCB *p_mcb);
extern void port_release_port(tPORT *p_port);
extern tPORT *port_find_mcb_dlci_port(tRFC_MCB *p_mcb, UINT8 dlci);
extern tPORT *port_find_dlci_port(UINT8 dlci);
extern void port_select_mtu(tPORT *p_port);
extern void port_rfc_closed(tPORT *p_port, UINT8 res);
extern UINT32 port_get_signal_changes(tPORT *p_port, UINT8 old_signals, UINT8 signal);
extern UINT32 port_rfc_send_tx_data(tPORT *p_port);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
extern void LogMsg_3(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3);
extern void LogMsg_4(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4);

#define RFCOMM_TRACE_WARNING0(m)       { if (rfc_cb.trace_level >= 2) LogMsg_0(0x00090001, m); }
#define RFCOMM_TRACE_WARNING1(m, p1)   { if (rfc_cb.trace_level >= 2) LogMsg_1(0x00090001, m, (UINT32)(p1)); }
#define RFCOMM_TRACE_EVENT0(m)         { if (rfc_cb.trace_level >= 4) LogMsg_0(0x00090003, m); }
#define RFCOMM_TRACE_EVENT1(m, p1)     { if (rfc_cb.trace_level >= 4) LogMsg_1(0x00090003, m, (UINT32)(p1)); }
#define RFCOMM_TRACE_EVENT2(m, p1, p2) { if (rfc_cb.trace_level >= 4) LogMsg_2(0x00090003, m, (UINT32)(p1), (UINT32)(p2)); }
#define RFCOMM_TRACE_EVENT3(m, p1, p2, p3) { if (rfc_cb.trace_level >= 4) LogMsg_3(0x00090003, m, (UINT32)(p1), (UINT32)(p2), (UINT32)(p3)); }
#define RFCOMM_TRACE_EVENT4(m, p1, p2, p3, p4) { if (rfc_cb.trace_level >= 4) LogMsg_4(0x00090003, m, (UINT32)(p1), (UINT32)(p2), (UINT32)(p3), (UINT32)(p4)); }

void PORT_StartCnf(tRFC_MCB *p_mcb, UINT16 result);
void PORT_StartInd(tRFC_MCB *p_mcb);
void PORT_ParNegInd(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT8 cl, UINT8 k);
void PORT_ParNegCnf(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT8 cl, UINT8 k);
void PORT_DlcEstablishInd(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu);
void PORT_DlcEstablishCnf(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT16 result);
void PORT_PortNegInd(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars, UINT16 param_mask);
void PORT_PortNegCnf(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars, UINT16 result);
void PORT_ControlInd(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_CTRL *p_pars);
void PORT_ControlCnf(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_CTRL *p_pars);
void PORT_LineStatusInd(tRFC_MCB *p_mcb, UINT8 dlci, UINT8 line_status);
void PORT_DlcReleaseInd(tRFC_MCB *p_mcb, UINT8 dlci);
void PORT_CloseInd(tRFC_MCB *p_mcb);

void PORT_StartCnf(tRFC_MCB *p_mcb, UINT16 result) {
    tPORT *p_port;
    int i;
    BOOLEAN no_ports_up = 1;

    RFCOMM_TRACE_EVENT1("PORT_StartCnf result:%d", result);

    p_port = &rfc_cb.port[0];

    for (i = 0; i < 5; i++, p_port++) {
        if (p_port->p_mcb == p_mcb) {
            no_ports_up = 0;

            if (result == 0) {
                RFCOMM_ParNegReq(p_mcb, p_port->dlci, p_port->mtu);
            } else {
                RFCOMM_TRACE_WARNING1("PORT_StartCnf failed result:%d", result);

                if (result == 4)
                    p_port->error = 24;
                else
                    p_port->error = 12;

                rfc_release_multiplexer_channel(p_mcb);
                p_port->p_mcb = 0;

                if (p_port->p_callback && (p_port->ev_mask & 0x8000))
                    p_port->p_callback(0x8000, p_port->inx);

                if (p_port->p_mgmt_callback)
                    p_port->p_mgmt_callback(12, p_port->inx);

                port_release_port(p_port);
            }
        }
    }

    if (no_ports_up) {
        rfc_check_mcb_active(p_mcb);
    }
}

void PORT_StartInd(tRFC_MCB *p_mcb) {
    tPORT *p_port;
    int i;

    RFCOMM_TRACE_EVENT0("PORT_StartInd");

    p_port = &rfc_cb.port[0];

    for (i = 0; i < 5; i++, p_port++) {
        if ((p_port->p_mcb == 0) || (p_port->p_mcb == p_mcb)) {
            RFCOMM_StartRsp(p_mcb, 0);
            return;
        }
    }
    RFCOMM_StartRsp(p_mcb, 1);
}

void PORT_ParNegInd(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT8 cl, UINT8 k) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);
    UINT8 our_cl;
    UINT8 our_k;

    RFCOMM_TRACE_EVENT2("PORT_ParNegInd dlci:%d mtu:%d", dlci, mtu);

    if (!p_port) {
        p_port = port_find_dlci_port(dlci);
        if (!p_port) {
            rfc_send_dm(p_mcb, dlci, 0);
            rfc_check_mcb_active(p_mcb);
            RFCOMM_TRACE_EVENT0("PORT_ParNegInd: port not found");
            return;
        }
        p_mcb->port_inx[dlci] = p_port->inx;
    }

    memcpy(p_port->bd_addr, p_mcb->bd_addr, 6);

    port_select_mtu(p_port);

    p_port->p_mcb = p_mcb;
    p_port->mtu = (UINT16)((p_port->mtu < mtu) ? p_port->mtu : mtu);
    p_port->peer_mtu = p_port->mtu;

    if (p_mcb->flow == 0) {
        if (cl == 0) {
            p_mcb->flow = 1;
        } else {
            p_mcb->flow = 2;
        }
    }

    if (cl == 0) {
        our_cl = 0;
        our_k = 0;
    } else if (p_mcb->flow == 2) {
        p_port->credit_tx = k;
        if (p_port->credit_tx == 0) {
            p_port->tx_peer_fc = 1;
        }
        our_cl = 0xE0;
        our_k = (UINT8)((p_port->credit_rx_max < 7) ? p_port->credit_rx_max : 7);
        p_port->credit_rx = our_k;
    } else {
        our_cl = 0;
        our_k = 0;
    }

    RFCOMM_ParNegRsp(p_mcb, dlci, p_port->mtu, our_cl, our_k);
}

void PORT_ParNegCnf(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT8 cl, UINT8 k) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

    RFCOMM_TRACE_EVENT4("PORT_ParNegCnf dlci:%d mtu:%d cl: %d k: %d", dlci, mtu, cl, k);

    if (!p_port)
        return;

    if (p_mcb->flow == 0) {
        if (cl == 0xE0) {
            p_mcb->flow = 2;
        } else {
            p_mcb->flow = 1;
        }
    }

    p_port->mtu = (UINT16)((p_port->mtu < mtu) ? p_port->mtu : mtu);
    p_port->peer_mtu = p_port->mtu;

    if (p_mcb->flow == 2) {
        p_port->credit_tx = k;
        if (p_port->credit_tx == 0) {
            p_port->tx_peer_fc = 1;
        }
    }

    if (p_port->state == 1) {
        RFCOMM_DlcEstablishReq(p_mcb, p_port->dlci, p_port->mtu);
    }
}

void PORT_DlcEstablishInd(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

    RFCOMM_TRACE_EVENT2("PORT_DlcEstablishInd dlci:%d mtu:%d", dlci, mtu);

    if (!p_port) {
        p_port = port_find_dlci_port(dlci);
        if (!p_port) {
            RFCOMM_DlcEstablishRsp(p_mcb, dlci, 0, 1);
            return;
        }
        p_mcb->port_inx[dlci] = p_port->inx;
    }

    if (mtu && (mtu < p_port->peer_mtu))
        p_port->peer_mtu = mtu;

    rfc_timer_stop(p_mcb);

    RFCOMM_DlcEstablishRsp(p_mcb, dlci, p_port->mtu, 0);

    if (p_port->p_callback && (p_port->ev_mask & 0x0200))
        p_port->p_callback(0x0200, p_port->inx);

    if (p_port->p_mgmt_callback)
        p_port->p_mgmt_callback(0, p_port->inx);

    p_port->state = 2;
}

void PORT_DlcEstablishCnf(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT16 result) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

    RFCOMM_TRACE_EVENT3("PORT_DlcEstablishCnf dlci:%d mtu:%d result:%d", dlci, mtu, result);

    if (!p_port)
        return;

    if (result != 0) {
        p_port->error = 12;
        port_rfc_closed(p_port, 12);
        return;
    }

    if (mtu && (mtu < p_port->peer_mtu))
        p_port->peer_mtu = mtu;

    rfc_timer_stop(p_mcb);

    if (p_port->p_callback && (p_port->ev_mask & 0x0200))
        p_port->p_callback(0x0200, p_port->inx);

    if (p_port->p_mgmt_callback)
        p_port->p_mgmt_callback(0, p_port->inx);

    p_port->state = 2;

    if ((p_port->uuid == 0x1103) || (p_port->uuid == 0x1111)) {
        RFCOMM_PortNegReq(p_port->p_mcb, p_port->dlci, 0);
    } else {
        RFCOMM_ControlReq(p_port->p_mcb, p_port->dlci, &p_port->local_ctrl);
    }
}

void PORT_PortNegInd(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars, UINT16 param_mask) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

    RFCOMM_TRACE_EVENT0("PORT_PortNegInd");

    if (!p_port) {
        p_port = port_find_dlci_port(dlci);
        if (!p_port) {
            p_port->peer_port_pars = *p_pars;
            RFCOMM_PortNegRsp(p_mcb, dlci, p_pars, 0);
            return;
        }
        p_mcb->port_inx[dlci] = p_port->inx;
    }

    p_port->peer_port_pars = *p_pars;
    RFCOMM_PortNegRsp(p_mcb, dlci, p_pars, param_mask);
}

void PORT_PortNegCnf(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars, UINT16 result) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);
    (void)p_pars;

    RFCOMM_TRACE_EVENT0("PORT_PortNegCnf");

    if (!p_port) {
        RFCOMM_TRACE_WARNING0("PORT_PortNegCnf no port");
        return;
    }

    if (result != 0) {
        p_port->error = 14;
        RFCOMM_DlcReleaseReq(p_mcb, p_port->dlci);
        port_rfc_closed(p_port, 14);
        return;
    }

    if (!(p_port->port_ctrl & 1)) {
        RFCOMM_ControlReq(p_port->p_mcb, p_port->dlci, &p_port->local_ctrl);
    } else {
        RFCOMM_TRACE_WARNING0("PORT_PortNegCnf Control Already sent");
    }
}

void PORT_ControlInd(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_CTRL *p_pars) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);
    UINT32 event;
    UINT8 old_signals;

    RFCOMM_TRACE_EVENT0("PORT_ControlInd");

    if (!p_port)
        return;

    old_signals = p_port->peer_ctrl.modem_signal;

    event = port_get_signal_changes(p_port, old_signals, p_pars->modem_signal);

    p_port->peer_ctrl = *p_pars;

    if (!(p_port->port_ctrl & 1)) {
        RFCOMM_ControlReq(p_port->p_mcb, p_port->dlci, &p_port->local_ctrl);
    } else {
        if (!(p_port->port_ctrl & 4)) {
            event |= (p_port->ev_mask & 0x0200);
        }

        if (p_port->port_ctrl & 2) {
            event |= port_rfc_send_tx_data(p_port);
        }
    }

    p_port->port_ctrl |= (4 | 8);

    if (p_pars->break_signal)
        event |= (p_port->ev_mask & 0x0040);

    if (event && p_port->p_callback)
        p_port->p_callback(event, p_port->inx);

    RFCOMM_TRACE_EVENT4("PORT_ControlInd DTR_DSR : %d, RTS_CTS : %d, RI : %d, DCD : %d",
        ((p_port->peer_ctrl.modem_signal & 1) ? 1 : 0),
        ((p_port->peer_ctrl.modem_signal & 2) ? 1 : 0),
        ((p_port->peer_ctrl.modem_signal & 4) ? 1 : 0),
        ((p_port->peer_ctrl.modem_signal & 8) ? 1 : 0));
}

void PORT_ControlCnf(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_CTRL *p_pars) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);
    UINT32 event = 0;
    (void)p_pars;

    RFCOMM_TRACE_EVENT0("PORT_ControlCnf");

    if (!p_port)
        return;

    if (!(p_port->port_ctrl & 2)) {
        p_port->port_ctrl |= 2;

        if (p_port->port_ctrl & 4) {
            event |= (p_port->ev_mask & 0x0200);
        }
    }

    if (p_port->port_ctrl & 4) {
        event |= port_rfc_send_tx_data(p_port);
    }

    if (event && p_port->p_callback)
        p_port->p_callback(event, p_port->inx);
}

void PORT_LineStatusInd(tRFC_MCB *p_mcb, UINT8 dlci, UINT8 line_status) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);
    UINT32 event = 0;

    RFCOMM_TRACE_EVENT0("PORT_LineStatusInd");

    if (!p_port)
        return;

    p_port->line_status |= line_status;

    if (line_status & 2)
        event |= 0x2000;

    if (line_status & 1)
        event |= 0x0040;

    if (line_status & 0xFC)
        event |= 0x0080;

    if (p_port->p_callback && (p_port->ev_mask & event))
        p_port->p_callback((p_port->ev_mask & event), p_port->inx);
}

void PORT_DlcReleaseInd(tRFC_MCB *p_mcb, UINT8 dlci) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

    RFCOMM_TRACE_EVENT0("PORT_DlcReleaseInd");

    if (!p_port)
        return;

    port_rfc_closed(p_port, 19);
}

void PORT_CloseInd(tRFC_MCB *p_mcb) {
    tPORT *p_port;
    int i;

    RFCOMM_TRACE_EVENT0("PORT_CloseInd");

    p_port = &rfc_cb.port[0];

    for (i = 0; i < 5; i++, p_port++) {
        if (p_port->p_mcb == p_mcb) {
            port_rfc_closed(p_port, 16);
        }
    }
    rfc_release_multiplexer_channel(p_mcb);
}
