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
    void *p_first;
    void *p_last;
    UINT16 count;
} BUFFER_Q;

typedef struct {
    BUFFER_Q queue;
    BOOLEAN peer_fc;
    BOOLEAN user_fc;
    UINT32 queue_size;
    void *p_data_callback;
} tPORT_DATA_Q;

typedef struct {
    UINT8 pad0[0x24];
    UINT8 port_inx[62];
    BD_ADDR bd_addr;
    UINT16 lcid;
    UINT16 peer_l2cap_mtu;
    UINT8 state;
    BOOLEAN is_initiator;
    UINT8 pad1[3];
    BOOLEAN peer_ready;
    UINT8 flow;
} tRFC_MCB;

typedef struct {
    UINT8 state;
    UINT8 pad0[3];
    tRFC_MCB *p_mcb;
} tPORT_RFC;

typedef struct {
    UINT8 inx;
    BOOLEAN in_use;
    UINT8 state;
    UINT8 scn;
    UINT16 uuid;
    BD_ADDR bd_addr;
    BOOLEAN is_server;
    UINT8 dlci;
    UINT8 error;
    UINT8 line_status;
    UINT8 default_signal_state;
    UINT8 pad1;
    UINT16 mtu;
    UINT16 peer_mtu;
    tPORT_DATA_Q tx;
    tPORT_DATA_Q rx;
    UINT8 pad2[0x4E - 0x48];
    UINT8 ev_char;
    UINT8 pad3[0x5F - 0x4F];
    UINT8 peer_modem_signal;
    UINT8 pad4[0x65 - 0x60];
    BOOLEAN rx_flag_ev_pending;
    UINT8 pad5[0x68 - 0x66];
    tPORT_RFC rfc;
    UINT8 pad6[0x88 - 0x70];
    UINT32 ev_mask;
    void (*p_callback)(UINT32 code, UINT16 port_handle);
    void (*p_mgmt_callback)(UINT32 code, UINT16 port_handle);
    int (*p_data_callback)(UINT16 port_handle, void *p_data, UINT16 len);
    UINT16 credit_tx;
    UINT16 credit_rx;
    UINT16 credit_rx_max;
    UINT16 credit_rx_low;
    UINT16 rx_buf_critical;
    UINT8 pad7[0xA4 - 0xA2];
} tPORT;

typedef struct {
    UINT8 pad0[0x68];
    tPORT port[5];
    UINT8 pad1[0x414 - (0x68 + 5 * 0xA4)];
    UINT8 trace_level;
} tRFC_CB;

extern tRFC_CB rfc_cb;

extern void *GKI_dequeue(BUFFER_Q *p_q);
extern void GKI_enqueue(BUFFER_Q *p_q, void *p_buf);
extern void GKI_freebuf(void *p_buf);
extern UINT16 btm_get_max_packet_size(BD_ADDR bd_addr);
extern void RFCOMM_LineStatusReq(tRFC_MCB *p_mcb, UINT8 dlci, UINT8 line_status);
extern void RFCOMM_DataReq(tRFC_MCB *p_mcb, UINT8 dlci, BT_HDR *p_buf);
extern void RFCOMM_FlowReq(tRFC_MCB *p_mcb, UINT8 dlci, UINT8 state);
extern void rfc_port_timer_stop(tPORT *p_port);
extern void rfc_check_mcb_active(tRFC_MCB *p_mcb);
extern void rfc_send_credit(tRFC_MCB *p_mcb, UINT8 dlci, UINT8 credit);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
extern void LogMsg_3(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3);

#define RFCOMM_TRACE_WARNING0(m)           { if (rfc_cb.trace_level >= 2) LogMsg_0(0x00090001, m); }
#define RFCOMM_TRACE_EVENT0(m)             { if (rfc_cb.trace_level >= 4) LogMsg_0(0x00090003, m); }
#define RFCOMM_TRACE_EVENT1(m, p1)         { if (rfc_cb.trace_level >= 4) LogMsg_1(0x00090003, m, (UINT32)(p1)); }
#define RFCOMM_TRACE_EVENT2(m, p1, p2)     { if (rfc_cb.trace_level >= 4) LogMsg_2(0x00090003, m, (UINT32)(p1), (UINT32)(p2)); }
#define RFCOMM_TRACE_DEBUG0(m)             { if (rfc_cb.trace_level >= 5) LogMsg_0(0x00090004, m); }
#define RFCOMM_TRACE_DEBUG1(m, p1)         { if (rfc_cb.trace_level >= 5) LogMsg_1(0x00090004, m, (UINT32)(p1)); }
#define RFCOMM_TRACE_DEBUG3(m, p1, p2, p3) { if (rfc_cb.trace_level >= 5) LogMsg_3(0x00090004, m, (UINT32)(p1), (UINT32)(p2), (UINT32)(p3)); }

void Port_TimeOutCloseMux(tRFC_MCB *p_mcb);
void PORT_DataInd(tRFC_MCB *p_mcb, UINT8 dlci, BT_HDR *p_buf);
void PORT_FlowInd(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN enable);
UINT32 port_rfc_send_tx_data(tPORT *p_port);
void port_rfc_closed(tPORT *p_port, UINT8 res);
void port_select_mtu(tPORT *p_port);
void port_release_port(tPORT *p_port);
tPORT *port_find_mcb_dlci_port(tRFC_MCB *p_mcb, UINT8 dlci);
tPORT *port_find_dlci_port(UINT8 dlci);
UINT32 port_flow_control_user(tPORT *p_port);
#pragma dont_inline reset
UINT32 port_get_signal_changes(tPORT *p_port, UINT8 old_signals, UINT8 signal);
void port_flow_control_peer(tPORT *p_port, BOOLEAN enable, UINT16 count);

void Port_TimeOutCloseMux(tRFC_MCB *p_mcb) {
    tPORT *p_port;
    int i;

    RFCOMM_TRACE_EVENT0("Port_TimeOutCloseMux");

    for (i = 0, p_port = &rfc_cb.port[0]; i < 5; i++, p_port++) {
        if (p_port->rfc.p_mcb == p_mcb) {
            port_rfc_closed(p_port, 18);
        }
    }
}

void PORT_DataInd(tRFC_MCB *p_mcb, UINT8 dlci, BT_HDR *p_buf) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);
    UINT32 events = 0;
    UINT8 *p;
    int i;

    RFCOMM_TRACE_EVENT1("PORT_DataInd with data length %d", p_buf->len);

    if (!p_port) {
        GKI_freebuf(p_buf);
        return;
    }

    if (p_port->p_data_callback) {
        port_flow_control_peer(p_port, 1, 1);
        p_port->p_data_callback(p_port->inx, (UINT8 *)(p_buf + 1) + p_buf->offset, p_buf->len);
        GKI_freebuf(p_buf);
        return;
    }

    if (((p_port->rx.queue_size + p_buf->len) > 0x2EE0) ||
        ((p_port->rx.queue.count + 1) > p_port->rx_buf_critical)) {
        RFCOMM_TRACE_EVENT0("PORT_DataInd. Buffer over run. Dropping the buffer");
        GKI_freebuf(p_buf);
        RFCOMM_LineStatusReq(p_mcb, dlci, 2);
        return;
    }

    if ((p_port->ev_char != 0) && (p_port->ev_mask & 0x00000002)) {
        for (i = 0, p = (UINT8 *)(p_buf + 1) + p_buf->offset; i < p_buf->len; i++) {
            if (*p++ == p_port->ev_char) {
                events |= 0x00000002;
                break;
            }
        }
    }

    GKI_enqueue(&p_port->rx.queue, p_buf);
    p_port->rx.queue_size += p_buf->len;

    port_flow_control_peer(p_port, 0, 0);

    if (p_port->rx.user_fc) {
        if (events & 0x00000002) {
            p_port->rx_flag_ev_pending = 1;
        }
        return;
    }

    events |= 0x00000001;
    events &= p_port->ev_mask;

    if (p_port->p_callback && events) {
        p_port->p_callback(events, p_port->inx);
    }
}

void PORT_FlowInd(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN enable) {
    tPORT *p_port = (tPORT *)0;
    UINT32 events;
    int i;

    RFCOMM_TRACE_EVENT1("PORT_FlowInd fc:%d", enable);

    if (dlci == 0) {
        p_mcb->peer_ready = enable;
    } else {
        if ((p_port = port_find_mcb_dlci_port(p_mcb, dlci)) == (tPORT *)0) {
            return;
        }
        p_port->tx.peer_fc = (BOOLEAN)(!enable);
    }

    for (i = 0; i < 5; i++) {
        if (dlci == 0) {
            p_port = &rfc_cb.port[i];
            if (!p_port->in_use || (p_port->rfc.p_mcb != p_mcb) || (p_port->rfc.state != 4)) {
                continue;
            }
        }

        events = port_flow_control_user(p_port);
        events |= port_rfc_send_tx_data(p_port);
        events &= p_port->ev_mask;

        if (p_port->p_callback && events) {
            p_port->p_callback(events, p_port->inx);
        }

        if (dlci != 0) {
            break;
        }
    }
}

UINT32 port_rfc_send_tx_data(tPORT *p_port) {
    UINT32 events = 0;
    BT_HDR *p_buf;

    if (p_port->tx.queue_size > 0) {
        while (!p_port->tx.peer_fc && p_port->rfc.p_mcb && p_port->rfc.p_mcb->peer_ready) {
            if ((p_buf = (BT_HDR *)GKI_dequeue(&p_port->tx.queue)) != (BT_HDR *)0) {
                RFCOMM_TRACE_EVENT0("Sending RFCOMM_DataReq");
                p_port->tx.queue_size -= p_buf->len;
                RFCOMM_DataReq(p_port->rfc.p_mcb, p_port->dlci, p_buf);
                events |= 0x00004000;
                if (p_port->tx.queue_size == 0) {
                    events |= 0x00000004;
                    break;
                }
            } else {
                events |= 0x00000004;
                break;
            }
        }
        events |= port_flow_control_user(p_port);
    }

    return (events & p_port->ev_mask);
}

void port_rfc_closed(tPORT *p_port, UINT8 res) {
    UINT8 old_signals;
    UINT32 events = 0;
    tRFC_MCB *p_mcb = p_port->rfc.p_mcb;

    if ((p_port->state == 1) && p_port->is_server) {
        RFCOMM_TRACE_EVENT0("port_rfc_closed in OPENING state ignored");
        rfc_port_timer_stop(p_port);
        p_port->rfc.state = 0;

        if (p_mcb) {
            p_mcb->port_inx[p_port->dlci] = 0;
            rfc_check_mcb_active(p_mcb);
            p_port->rfc.p_mcb = (tRFC_MCB *)0;
        }

        p_port->dlci &= 0xFE;
        return;
    }

    if ((p_port->state != 3) && (p_port->state != 0)) {
        p_port->line_status |= 0x10;
        old_signals = p_port->peer_modem_signal;
        p_port->peer_modem_signal &= ~(0x01 | 0x02 | 0x08);
        events |= port_get_signal_changes(p_port, old_signals, p_port->peer_modem_signal);
        if (p_port->ev_mask & 0x00008000) {
            events |= 0x00008000;
        }
    }

    RFCOMM_TRACE_EVENT2("port_rfc_closed state:%d sending events:%x", p_port->state, events);

    if (p_port->p_callback && events) {
        p_port->p_callback(events, p_port->inx);
    }

    if (p_port->p_mgmt_callback) {
        p_port->p_mgmt_callback(res, p_port->inx);
    }

    p_port->rfc.state = 0;
    port_release_port(p_port);
}

void port_select_mtu(tPORT *p_port) {
    UINT16 packet_size;

    if (p_port->mtu == 0) {
        packet_size = btm_get_max_packet_size(p_port->bd_addr);
        if (packet_size == 0) {
            RFCOMM_TRACE_WARNING0("port_select_mtu bad packet size");
            p_port->mtu = 127;
        } else if (0x69F >= packet_size) {
            p_port->mtu = (UINT16)((0x69F / packet_size) * packet_size - 10);
            RFCOMM_TRACE_DEBUG1("port_select_mtu selected %d based on connection speed", p_port->mtu);
        } else {
            p_port->mtu = 0x695;
            RFCOMM_TRACE_DEBUG1("port_select_mtu selected %d based on l2cap PDU size", p_port->mtu);
        }
    } else {
        RFCOMM_TRACE_DEBUG1("port_select_mtu application selected %d", p_port->mtu);
    }

    p_port->credit_rx_max = (UINT16)(0x1F40 / p_port->mtu);
    p_port->credit_rx_low = (UINT16)(0x1388 / p_port->mtu);
    p_port->rx_buf_critical = (UINT16)(0x2EE0 / p_port->mtu);

    RFCOMM_TRACE_DEBUG3("port_select_mtu credit_rx_max %d, credit_rx_low %d, rx_buf_critical %d",
                        p_port->credit_rx_max, p_port->credit_rx_low, p_port->rx_buf_critical);
}

void port_release_port(tPORT *p_port) {
    BT_HDR *p_buf;

    while ((p_buf = (BT_HDR *)GKI_dequeue(&p_port->rx.queue)) != (BT_HDR *)0) {
        GKI_freebuf(p_buf);
    }
    p_port->rx.queue_size = 0;

    while ((p_buf = (BT_HDR *)GKI_dequeue(&p_port->tx.queue)) != (BT_HDR *)0) {
        GKI_freebuf(p_buf);
    }
    p_port->tx.queue_size = 0;

    p_port->state = 0;

    if (p_port->rfc.state == 0) {
        RFCOMM_TRACE_DEBUG0("rfc_port_closed DONE");
        if (p_port->rfc.p_mcb) {
            p_port->rfc.p_mcb->port_inx[p_port->dlci] = 0;
            rfc_check_mcb_active(p_port->rfc.p_mcb);
        }
        rfc_port_timer_stop(p_port);
        memset(p_port, 0, sizeof(tPORT));
    }
}

#pragma dont_inline on
tPORT *port_find_mcb_dlci_port(tRFC_MCB *p_mcb, UINT8 dlci) {
    UINT8 inx;

    if (!p_mcb) {
        return (tPORT *)0;
    }

    if (dlci > 61) {
        return (tPORT *)0;
    }

    inx = p_mcb->port_inx[dlci];
    if (inx == 0) {
        return (tPORT *)0;
    }

    return &rfc_cb.port[inx - 1];
}

#pragma dont_inline reset
tPORT *port_find_dlci_port(UINT8 dlci) {
    UINT16 xx;
    tPORT *p_port;

    for (xx = 0; xx < 5; xx++) {
        p_port = &rfc_cb.port[xx];
        if (p_port->in_use && (p_port->rfc.p_mcb == (tRFC_MCB *)0)) {
            if (p_port->dlci == dlci) {
                return p_port;
            } else if ((dlci & 0x01) && (p_port->dlci == (dlci - 1))) {
                p_port->dlci++;
                return p_port;
            }
        }
    }

    return (tPORT *)0;
}

#pragma dont_inline on
UINT32 port_flow_control_user(tPORT *p_port) {
    UINT32 event = 0;
    BOOLEAN fc;

    fc = (BOOLEAN)(p_port->tx.peer_fc || !p_port->rfc.p_mcb || !p_port->rfc.p_mcb->peer_ready ||
                   (p_port->tx.queue_size > 0x1F40) || (p_port->tx.queue.count > 16));

    if (p_port->tx.user_fc == fc) {
        return 0;
    }

    p_port->tx.user_fc = fc;

    if (fc) {
        event = 0x00010000;
    } else {
        event = 0x00030000;
    }

    return event;
}

#pragma dont_inline reset
UINT32 port_get_signal_changes(tPORT *p_port, UINT8 old_signals, UINT8 signal) {
    UINT8 chg_mask = (UINT8)(signal ^ old_signals);
    UINT32 events = 0;

    if (chg_mask & 0x01) {
        events |= 0x00000010;
        if (signal & 0x01) {
            events |= 0x00000800;
        }
    }

    if (chg_mask & 0x02) {
        events |= 0x00000008;
        if (signal & 0x02) {
            events |= 0x00000400;
        }
    }

    if (chg_mask & 0x04) {
        events |= 0x00000100;
    }

    if (chg_mask & 0x08) {
        events |= 0x00000020;
        if (signal & 0x08) {
            events |= 0x00001000;
        }
    }

    return (p_port->ev_mask & events);
}

void port_flow_control_peer(tPORT *p_port, BOOLEAN enable, UINT16 count) {
    if (!p_port->rfc.p_mcb) {
        return;
    }

    if (p_port->rfc.p_mcb->flow == 2) {
        if (enable) {
            if (count > p_port->credit_rx) {
                p_port->credit_rx = 0;
            } else {
                p_port->credit_rx -= count;
            }

            if ((p_port->credit_rx <= p_port->credit_rx_low) && !p_port->rx.user_fc &&
                (p_port->credit_rx_max > p_port->credit_rx)) {
                rfc_send_credit(p_port->rfc.p_mcb, p_port->dlci,
                                (UINT8)(p_port->credit_rx_max - p_port->credit_rx));
                p_port->credit_rx = p_port->credit_rx_max;
                p_port->rx.peer_fc = 0;
            }
        } else {
            if (p_port->p_data_callback) {
                p_port->rx.peer_fc = 1;
            } else if (p_port->rx.queue.count >= p_port->credit_rx_max) {
                p_port->rx.peer_fc = 1;
            }
        }
    } else {
        if (enable) {
            if (p_port->rx.peer_fc && (p_port->rx.queue_size < 0x1388) && (p_port->rx.queue.count < 8)) {
                p_port->rx.peer_fc = 0;
                if (!p_port->rx.user_fc) {
                    RFCOMM_FlowReq(p_port->rfc.p_mcb, p_port->dlci, 1);
                }
            }
        } else if (p_port->p_data_callback) {
            p_port->rx.peer_fc = 1;
            RFCOMM_FlowReq(p_port->rfc.p_mcb, p_port->dlci, 0);
        } else if (((p_port->rx.queue_size > 0x1F40) || (p_port->rx.queue.count > 16)) &&
                   !p_port->rx.peer_fc) {
            RFCOMM_TRACE_EVENT0("PORT_DataInd Data reached HW. Sending FC set.");
            p_port->rx.peer_fc = 1;
            RFCOMM_FlowReq(p_port->rfc.p_mcb, p_port->dlci, 0);
        }
    }
}
