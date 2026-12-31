typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];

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
    TIMER_LIST_ENT tle;
    BUFFER_Q cmd_q;
    UINT8 port_inx[61];
    UINT8 pad0;
    BD_ADDR bd_addr;
    UINT16 lcid;
    UINT16 peer_l2cap_mtu;
    UINT8 state;
    BOOLEAN is_initiator;
    UINT8 pad1[4];
    UINT8 flow;
    BOOLEAN l2cap_congested;
    BOOLEAN restart_required;
    UINT8 pad2[3];
} tRFC_MCB;

typedef struct {
    UINT8 pad0;
    BOOLEAN in_use;
    UINT8 pad1[0x0B];
    UINT8 dlci;
    UINT8 pad2[0x24 - 0x0E];
    BOOLEAN peer_fc;
    UINT8 pad3[0x68 - 0x25];
    UINT8 state;
    UINT8 pad4[3];
    tRFC_MCB *p_mcb;
    TIMER_LIST_ENT tle;
    UINT8 pad5[0x98 - 0x88];
    UINT16 credit_tx;
} tPORT;

typedef struct {
    UINT8 pad0[0x65];
    UINT8 last_mux;
    UINT8 pad1[0x39C - 0x66];
    tRFC_MCB rfc_mcb[1];
    UINT8 trace_level;
} tRFCOMM_CB;

extern tRFCOMM_CB rfc_cb;

extern int memcmp(const void *s1, const void *s2, unsigned long n);
extern void *memset(void *s, int c, unsigned long n);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void GKI_init_q(BUFFER_Q *p_q);
extern void GKI_enqueue(BUFFER_Q *p_q, void *p_buf);
extern void *GKI_dequeue(BUFFER_Q *p_q);
extern void GKI_freebuf(void *memPtr);
extern void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout);
extern void btu_stop_timer(TIMER_LIST_ENT *p_tle);
extern void rfc_mx_sm_execute(tRFC_MCB *p_mcb, UINT16 event, void *p_data);
extern void rfc_port_sm_execute(tPORT *p_port, UINT16 event, void *p_data);
extern void port_rfc_closed(tPORT *p_port, UINT8 res);
extern void PORT_FlowInd(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN enable);
extern int L2CA_DataWrite(UINT16 cid, void *p_data);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);

#define RFCOMM_TRACE_EVENT0(m)     { if (rfc_cb.trace_level >= 4) LogMsg_0(0x00090003, m); }
#define RFCOMM_TRACE_EVENT1(m, p1) { if (rfc_cb.trace_level >= 4) LogMsg_1(0x00090003, m, (UINT32)(p1)); }
#define RFCOMM_TRACE_DEBUG0(m)     { if (rfc_cb.trace_level >= 5) LogMsg_0(0x00090004, m); }

static const UINT8 rfc_crctable[256] = {
    0x00, 0x91, 0xE3, 0x72, 0x07, 0x96, 0xE4, 0x75, 0x0E, 0x9F, 0xED, 0x7C, 0x09, 0x98, 0xEA, 0x7B,
    0x1C, 0x8D, 0xFF, 0x6E, 0x1B, 0x8A, 0xF8, 0x69, 0x12, 0x83, 0xF1, 0x60, 0x15, 0x84, 0xF6, 0x67,
    0x38, 0xA9, 0xDB, 0x4A, 0x3F, 0xAE, 0xDC, 0x4D, 0x36, 0xA7, 0xD5, 0x44, 0x31, 0xA0, 0xD2, 0x43,
    0x24, 0xB5, 0xC7, 0x56, 0x23, 0xB2, 0xC0, 0x51, 0x2A, 0xBB, 0xC9, 0x58, 0x2D, 0xBC, 0xCE, 0x5F,
    0x70, 0xE1, 0x93, 0x02, 0x77, 0xE6, 0x94, 0x05, 0x7E, 0xEF, 0x9D, 0x0C, 0x79, 0xE8, 0x9A, 0x0B,
    0x6C, 0xFD, 0x8F, 0x1E, 0x6B, 0xFA, 0x88, 0x19, 0x62, 0xF3, 0x81, 0x10, 0x65, 0xF4, 0x86, 0x17,
    0x48, 0xD9, 0xAB, 0x3A, 0x4F, 0xDE, 0xAC, 0x3D, 0x46, 0xD7, 0xA5, 0x34, 0x41, 0xD0, 0xA2, 0x33,
    0x54, 0xC5, 0xB7, 0x26, 0x53, 0xC2, 0xB0, 0x21, 0x5A, 0xCB, 0xB9, 0x28, 0x5D, 0xCC, 0xBE, 0x2F,
    0xE0, 0x71, 0x03, 0x92, 0xE7, 0x76, 0x04, 0x95, 0xEE, 0x7F, 0x0D, 0x9C, 0xE9, 0x78, 0x0A, 0x9B,
    0xFC, 0x6D, 0x1F, 0x8E, 0xFB, 0x6A, 0x18, 0x89, 0xF2, 0x63, 0x11, 0x80, 0xF5, 0x64, 0x16, 0x87,
    0xD8, 0x49, 0x3B, 0xAA, 0xDF, 0x4E, 0x3C, 0xAD, 0xD6, 0x47, 0x35, 0xA4, 0xD1, 0x40, 0x32, 0xA3,
    0xC4, 0x55, 0x27, 0xB6, 0xC3, 0x52, 0x20, 0xB1, 0xCA, 0x5B, 0x29, 0xB8, 0xCD, 0x5C, 0x2E, 0xBF,
    0x90, 0x01, 0x73, 0xE2, 0x97, 0x06, 0x74, 0xE5, 0x9E, 0x0F, 0x7D, 0xEC, 0x99, 0x08, 0x7A, 0xEB,
    0x8C, 0x1D, 0x6F, 0xFE, 0x8B, 0x1A, 0x68, 0xF9, 0x82, 0x13, 0x61, 0xF0, 0x85, 0x14, 0x66, 0xF7,
    0xA8, 0x39, 0x4B, 0xDA, 0xAF, 0x3E, 0x4C, 0xDD, 0xA6, 0x37, 0x45, 0xD4, 0xA1, 0x30, 0x42, 0xD3,
    0xB4, 0x25, 0x57, 0xC6, 0xB3, 0x22, 0x50, 0xC1, 0xBA, 0x2B, 0x59, 0xC8, 0xBD, 0x2C, 0x5E, 0xCF,
};

UINT8 rfc_calc_fcs(UINT16 len, UINT8 *p);
BOOLEAN rfc_check_fcs(UINT16 len, UINT8 *p, UINT8 received_fcs);
tRFC_MCB *rfc_alloc_multiplexer_channel(BD_ADDR bd_addr, BOOLEAN is_initiator);
void rfc_release_multiplexer_channel(tRFC_MCB *p_mcb);
void rfc_timer_start(tRFC_MCB *p_mcb, UINT16 tout);
void rfc_timer_stop(tRFC_MCB *p_mcb);
void rfc_port_timer_start(tPORT *p_port, UINT16 tout);
void rfc_port_timer_stop(tPORT *p_port);
void rfc_check_mcb_active(tRFC_MCB *p_mcb);
void rfcomm_process_timeout(TIMER_LIST_ENT *p_tle);
void rfc_sec_check_complete(BD_ADDR bd_addr, void *p_ref_data, UINT8 res);
void rfc_port_closed(tPORT *p_port);
void rfc_inc_credit(tPORT *p_port, UINT8 credit);
void rfc_dec_credit(tPORT *p_port);
void rfc_check_send_cmd(tRFC_MCB *p_mcb, void *p_buf);

UINT8 rfc_calc_fcs(UINT16 len, UINT8 *p) {
    UINT8 fcs = 0xFF;

    while (len--) {
        fcs = rfc_crctable[fcs ^ *p++];
    }

    return (UINT8)(0xFF - fcs);
}

BOOLEAN rfc_check_fcs(UINT16 len, UINT8 *p, UINT8 received_fcs) {
    UINT8 fcs = 0xFF;

    while (len--) {
        fcs = rfc_crctable[fcs ^ *p++];
    }

    fcs = rfc_crctable[fcs ^ received_fcs];

    return (BOOLEAN)(0xCF == fcs);
}

tRFC_MCB *rfc_alloc_multiplexer_channel(BD_ADDR bd_addr, BOOLEAN is_initiator) {
    int i, j;
    tRFC_MCB *p_mcb = 0;

    for (i = 0; i < 1; i++) {
        if ((rfc_cb.rfc_mcb[i].state != 0) &&
            !memcmp(rfc_cb.rfc_mcb[i].bd_addr, bd_addr, 6)) {
            rfc_timer_stop(&rfc_cb.rfc_mcb[i]);
            return (&rfc_cb.rfc_mcb[i]);
        }
    }

    for (i = 0, j = rfc_cb.last_mux + 1; i < 1; i++, j++) {
        if (j >= 1)
            j = 0;

        p_mcb = &rfc_cb.rfc_mcb[j];
        if (rfc_cb.rfc_mcb[j].state == 0) {
            memset(p_mcb, 0, sizeof(tRFC_MCB));
            memcpy(p_mcb->bd_addr, bd_addr, 6);
            GKI_init_q(&p_mcb->cmd_q);
            p_mcb->is_initiator = is_initiator;
            rfc_timer_start(p_mcb, 60);
            rfc_cb.last_mux = (UINT8)j;
            return (p_mcb);
        }
    }

    return 0;
}

void rfc_release_multiplexer_channel(tRFC_MCB *p_mcb) {
    void *p_buf;

    rfc_timer_stop(p_mcb);

    while ((p_buf = GKI_dequeue(&p_mcb->cmd_q)) != 0)
        GKI_freebuf(p_buf);

    memset(p_mcb, 0, sizeof(tRFC_MCB));
    p_mcb->state = 0;
}

void rfc_timer_start(tRFC_MCB *p_mcb, UINT16 tout) {
    TIMER_LIST_ENT *p_tle = &p_mcb->tle;

    RFCOMM_TRACE_EVENT1("rfc_timer_start - timeout:%d", tout);

    p_tle->param = (UINT32)p_mcb;
    btu_start_timer(p_tle, 11, tout);
}

void rfc_timer_stop(tRFC_MCB *p_mcb) {
    RFCOMM_TRACE_EVENT0("rfc_timer_stop");

    btu_stop_timer(&p_mcb->tle);
}

void rfc_port_timer_start(tPORT *p_port, UINT16 tout) {
    TIMER_LIST_ENT *p_tle = &p_port->tle;

    RFCOMM_TRACE_EVENT1("rfc_port_timer_start - timeout:%d", tout);

    p_tle->param = (UINT32)p_port;
    btu_start_timer(p_tle, 12, tout);
}

void rfc_port_timer_stop(tPORT *p_port) {
    RFCOMM_TRACE_EVENT0("rfc_port_timer_stop");

    btu_stop_timer(&p_port->tle);
}

void rfc_check_mcb_active(tRFC_MCB *p_mcb) {
    UINT16 i;

    for (i = 0; i < 61; i++) {
        if (p_mcb->port_inx[i] != 0) {
            p_mcb->restart_required = 0;
            return;
        }
    }

    if (p_mcb->restart_required) {
        p_mcb->restart_required = 0;
        rfc_mx_sm_execute(p_mcb, 8, 0);
    } else {
        rfc_timer_start(p_mcb, 2);
    }
}

void rfcomm_process_timeout(TIMER_LIST_ENT *p_tle) {
    switch (p_tle->event) {
    case 11:
        rfc_mx_sm_execute((tRFC_MCB *)p_tle->param, 5, 0);
        break;
    case 12:
        rfc_port_sm_execute((tPORT *)p_tle->param, 5, 0);
        break;
    default:
        break;
    }
}

void rfc_sec_check_complete(BD_ADDR bd_addr, void *p_ref_data, UINT8 res) {
    tPORT *p_port = (tPORT *)p_ref_data;
    (void)bd_addr;

    if (!p_port->in_use || ((p_port->state != 2) && (p_port->state != 3)))
        return;

    rfc_port_sm_execute(p_port, 15, &res);
}

void rfc_port_closed(tPORT *p_port) {
    tRFC_MCB *p_mcb = p_port->p_mcb;

    RFCOMM_TRACE_DEBUG0("rfc_port_closed");

    rfc_port_timer_stop(p_port);

    p_port->state = 0;

    if (p_mcb) {
        p_mcb->port_inx[p_port->dlci] = 0;
        p_port->dlci = 0;
        rfc_check_mcb_active(p_mcb);
    }

    port_rfc_closed(p_port, 19);
}

void rfc_inc_credit(tPORT *p_port, UINT8 credit) {
    if (p_port->p_mcb->flow == 2) {
        p_port->credit_tx += credit;

        RFCOMM_TRACE_EVENT1("rfc_inc_credit:%d", p_port->credit_tx);

        if (p_port->peer_fc == 1)
            PORT_FlowInd(p_port->p_mcb, p_port->dlci, 1);
    }
}

void rfc_dec_credit(tPORT *p_port) {
    if (p_port->p_mcb->flow == 2) {
        if (p_port->credit_tx > 0)
            p_port->credit_tx--;

        if (p_port->credit_tx == 0)
            p_port->peer_fc = 1;
    }
}

void rfc_check_send_cmd(tRFC_MCB *p_mcb, void *p_buf) {
    void *p;

    if (p_buf)
        GKI_enqueue(&p_mcb->cmd_q, p_buf);

    while (!p_mcb->l2cap_congested) {
        if ((p = GKI_dequeue(&p_mcb->cmd_q)) == 0)
            break;

        L2CA_DataWrite(p_mcb->lcid, p);
    }
}
