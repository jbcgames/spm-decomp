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

typedef void tL2CA_CONNECT_IND_CB(BD_ADDR bd_addr, UINT16 lcid, UINT16 psm, UINT8 id);
typedef void tL2CA_CONNECT_CFM_CB(UINT16 lcid, UINT16 result);
typedef void tL2CA_CONNECT_PND_CB(UINT16 lcid);
typedef void tL2CA_CONFIG_IND_CB(UINT16 lcid, void *p_cfg);
typedef void tL2CA_CONFIG_CFM_CB(UINT16 lcid, void *p_cfg);
typedef void tL2CA_DISCONNECT_IND_CB(UINT16 lcid, BOOLEAN ack_needed);
typedef void tL2CA_DISCONNECT_CFM_CB(UINT16 lcid, UINT16 result);
typedef void tL2CA_QOS_VIOLATION_IND_CB(BD_ADDR bd_addr);
typedef void tL2CA_DATA_IND_CB(UINT16 lcid, BT_HDR *p_buf);
typedef void tL2CA_CONGESTION_STATUS_CB(UINT16 lcid, BOOLEAN is_congested);

typedef struct {
    tL2CA_CONNECT_IND_CB *pL2CA_ConnectInd_Cb;
    tL2CA_CONNECT_CFM_CB *pL2CA_ConnectCfm_Cb;
    tL2CA_CONNECT_PND_CB *pL2CA_ConnectPnd_Cb;
    tL2CA_CONFIG_IND_CB *pL2CA_ConfigInd_Cb;
    tL2CA_CONFIG_CFM_CB *pL2CA_ConfigCfm_Cb;
    tL2CA_DISCONNECT_IND_CB *pL2CA_DisconnectInd_Cb;
    tL2CA_DISCONNECT_CFM_CB *pL2CA_DisconnectCfm_Cb;
    tL2CA_QOS_VIOLATION_IND_CB *pL2CA_QoSViolationInd_Cb;
    tL2CA_DATA_IND_CB *pL2CA_DataInd_Cb;
    tL2CA_CONGESTION_STATUS_CB *pL2CA_CongestionStatus_Cb;
} tL2CAP_APPL_INFO;

typedef struct {
    UINT8 pad0[0x24];
    UINT8 port_inx[62];
    BD_ADDR bd_addr;
    UINT16 lcid;
    UINT16 peer_l2cap_mtu;
    UINT8 state;
    BOOLEAN is_initiator;
} tRFC_MCB;

typedef struct {
    UINT8 inx;
    UINT8 pad0[0x6C - 0x01];
    tRFC_MCB *p_mcb;
} tPORT;

typedef struct {
    UINT8 dlci;
    UINT8 type;
    UINT8 cr;
    UINT8 ea;
    UINT8 pf;
    UINT8 credit;
    UINT8 pad0[0x14 - 0x06];
} MX_FRAME;

typedef struct {
    MX_FRAME rx_frame;
    tL2CAP_APPL_INFO reg_info;
    tRFC_MCB *p_rfc_lcid_mcb[10];
    UINT8 pad0[0x414 - (0x14 + 0x28 + 10 * 4)];
    UINT8 trace_level;
} tRFC_CB;

extern tRFC_CB rfc_cb;

extern UINT16 L2CA_Register(UINT16 psm, tL2CAP_APPL_INFO *p_cb_info);
extern BOOLEAN L2CA_ConnectRsp(BD_ADDR bd_addr, UINT8 id, UINT16 lcid, UINT16 result, UINT16 status);
extern BOOLEAN L2CA_DisconnectRsp(UINT16 lcid);
extern void GKI_freebuf(void *p_buf);
extern tRFC_MCB *rfc_alloc_multiplexer_channel(BD_ADDR bd_addr, BOOLEAN is_initiator);
extern void rfc_mx_sm_execute(tRFC_MCB *p_mcb, UINT16 event, void *p_data);
extern void rfc_port_sm_execute(tPORT *p_port, UINT16 event, void *p_data);
extern UINT8 rfc_parse_data(tRFC_MCB *p_mcb, MX_FRAME *p_frame, BT_HDR *p_buf);
extern void rfc_process_mx_message(tRFC_MCB *p_mcb, BT_HDR *p_buf);
extern tPORT *port_find_mcb_dlci_port(tRFC_MCB *p_mcb, UINT8 dlci);
extern tPORT *port_find_dlci_port(UINT8 dlci);
extern void rfc_send_dm(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN pf);
extern void rfc_inc_credit(tPORT *p_port, UINT8 credit);
extern void rfc_process_l2cap_congestion(tRFC_MCB *p_mcb, BOOLEAN is_congested);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);

#define RFCOMM_TRACE_ERROR1(m, p1)     { if (rfc_cb.trace_level >= 1) LogMsg_1(0x00090000, m, (UINT32)(p1)); }
#define RFCOMM_TRACE_WARNING1(m, p1)   { if (rfc_cb.trace_level >= 2) LogMsg_1(0x00090001, m, (UINT32)(p1)); }
#define RFCOMM_TRACE_WARNING2(m, p1, p2) { if (rfc_cb.trace_level >= 2) LogMsg_2(0x00090001, m, (UINT32)(p1), (UINT32)(p2)); }
#define RFCOMM_TRACE_EVENT1(m, p1)     { if (rfc_cb.trace_level >= 4) LogMsg_1(0x00090003, m, (UINT32)(p1)); }

void rfcomm_l2cap_if_init(void);
void RFCOMM_ConnectInd(BD_ADDR bd_addr, UINT16 lcid, UINT16 psm, UINT8 id);
void RFCOMM_ConnectCnf(UINT16 lcid, UINT16 result);
void RFCOMM_ConfigInd(UINT16 lcid, void *p_cfg);
void RFCOMM_ConfigCnf(UINT16 lcid, void *p_cfg);
void RFCOMM_QoSViolationInd(BD_ADDR bd_addr);
void RFCOMM_DisconnectInd(UINT16 lcid, BOOLEAN is_clear);
void RFCOMM_BufDataInd(UINT16 lcid, BT_HDR *p_buf);
void RFCOMM_CongestionStatusInd(UINT16 lcid, BOOLEAN is_congested);

static tRFC_MCB *rfc_find_lcid_mcb(UINT16 lcid) {
    tRFC_MCB *p_mcb;

    if (lcid - 0x40 >= 10) {
        RFCOMM_TRACE_ERROR1("rfc_find_lcid_mcb LCID:0x%x", lcid);
        return 0;
    } else {
        if ((p_mcb = rfc_cb.p_rfc_lcid_mcb[lcid - 0x40]) != 0) {
            if (p_mcb->lcid != lcid) {
                RFCOMM_TRACE_WARNING2("rfc_find_lcid_mcb LCID reused LCID:0x%x current:0x%x", lcid, p_mcb->lcid);
                return 0;
            }
        }
    }
    return p_mcb;
}

void rfcomm_l2cap_if_init(void) {
    tL2CAP_APPL_INFO *p_l2c = &rfc_cb.reg_info;

    p_l2c->pL2CA_ConnectInd_Cb = RFCOMM_ConnectInd;
    p_l2c->pL2CA_ConnectCfm_Cb = RFCOMM_ConnectCnf;
    p_l2c->pL2CA_ConnectPnd_Cb = 0;
    p_l2c->pL2CA_ConfigInd_Cb = RFCOMM_ConfigInd;
    p_l2c->pL2CA_ConfigCfm_Cb = RFCOMM_ConfigCnf;
    p_l2c->pL2CA_DisconnectInd_Cb = RFCOMM_DisconnectInd;
    p_l2c->pL2CA_DisconnectCfm_Cb = 0;
    p_l2c->pL2CA_QoSViolationInd_Cb = RFCOMM_QoSViolationInd;
    p_l2c->pL2CA_DataInd_Cb = RFCOMM_BufDataInd;
    p_l2c->pL2CA_CongestionStatus_Cb = RFCOMM_CongestionStatusInd;

    L2CA_Register(3, p_l2c);
}

void RFCOMM_ConnectInd(BD_ADDR bd_addr, UINT16 lcid, UINT16 psm, UINT8 id) {
    tRFC_MCB *p_mcb = rfc_alloc_multiplexer_channel(bd_addr, 0);
    (void)psm;

    rfc_cb.p_rfc_lcid_mcb[lcid - 0x40] = p_mcb;

    if (!p_mcb) {
        L2CA_ConnectRsp(bd_addr, id, lcid, 4, 0);
        return;
    }

    p_mcb->lcid = lcid;
    rfc_mx_sm_execute(p_mcb, 10, &id);
}

void RFCOMM_ConnectCnf(UINT16 lcid, UINT16 result) {
    tRFC_MCB *p_mcb = rfc_find_lcid_mcb(lcid);

    if (!p_mcb) {
        RFCOMM_TRACE_ERROR1("RFCOMM_ConnectCnf LCID:0x%x", lcid);
        return;
    }

    p_mcb->lcid = lcid;
    rfc_mx_sm_execute(p_mcb, 9, &result);
}

void RFCOMM_ConfigInd(UINT16 lcid, void *p_cfg) {
    tRFC_MCB *p_mcb = rfc_find_lcid_mcb(lcid);

    if (!p_mcb) {
        RFCOMM_TRACE_ERROR1("RFCOMM_ConfigInd LCID:0x%x", lcid);
        return;
    }

    rfc_mx_sm_execute(p_mcb, 12, p_cfg);
}

void RFCOMM_ConfigCnf(UINT16 lcid, void *p_cfg) {
    tRFC_MCB *p_mcb = rfc_find_lcid_mcb(lcid);

    if (!p_mcb) {
        RFCOMM_TRACE_ERROR1("RFCOMM_ConfigCnf LCID:0x%x", lcid);
        return;
    }

    rfc_mx_sm_execute(p_mcb, 11, p_cfg);
}

void RFCOMM_QoSViolationInd(BD_ADDR bd_addr) {
    (void)bd_addr;
}

void RFCOMM_DisconnectInd(UINT16 lcid, BOOLEAN is_clear) {
    tRFC_MCB *p_mcb = rfc_find_lcid_mcb(lcid);

    if (is_clear) {
        L2CA_DisconnectRsp(lcid);
    }

    if (!p_mcb) {
        RFCOMM_TRACE_WARNING1("RFCOMM_DisconnectInd LCID:0x%x", lcid);
        return;
    }

    rfc_mx_sm_execute(p_mcb, 14, 0);
}

void RFCOMM_BufDataInd(UINT16 lcid, BT_HDR *p_buf) {
    tRFC_MCB *p_mcb = rfc_find_lcid_mcb(lcid);
    tPORT *p_port;
    UINT8 event;

    if (!p_mcb) {
        RFCOMM_TRACE_WARNING1("RFCOMM_BufDataInd LCID:0x%x", lcid);
        GKI_freebuf(p_buf);
        return;
    }

    event = rfc_parse_data(p_mcb, &rfc_cb.rx_frame, p_buf);

    if (event == 50) {
        GKI_freebuf(p_buf);
        return;
    }

    if (rfc_cb.rx_frame.dlci == 0) {
        if (event == 4) {
            rfc_process_mx_message(p_mcb, p_buf);
            return;
        }

        rfc_mx_sm_execute(p_mcb, event, 0);
        GKI_freebuf(p_buf);
        return;
    }

    if (((p_port = port_find_mcb_dlci_port(p_mcb, rfc_cb.rx_frame.dlci)) == 0) ||
        (!p_port->p_mcb)) {
        if (event != 0) {
            if ((p_mcb->is_initiator && !rfc_cb.rx_frame.cr) ||
                (!p_mcb->is_initiator && rfc_cb.rx_frame.cr)) {
                rfc_send_dm(p_mcb, rfc_cb.rx_frame.dlci, rfc_cb.rx_frame.pf);
            }
            GKI_freebuf(p_buf);
            return;
        }

        if ((p_port = port_find_dlci_port(rfc_cb.rx_frame.dlci)) == 0) {
            rfc_send_dm(p_mcb, rfc_cb.rx_frame.dlci, 1);
            GKI_freebuf(p_buf);
            return;
        }
        p_mcb->port_inx[rfc_cb.rx_frame.dlci] = p_port->inx;
        p_port->p_mcb = p_mcb;
    }

    if (event == 4) {
        if (p_buf->len)
            rfc_port_sm_execute(p_port, event, p_buf);
        else
            GKI_freebuf(p_buf);

        if (rfc_cb.rx_frame.credit)
            rfc_inc_credit(p_port, rfc_cb.rx_frame.credit);

        return;
    }

    rfc_port_sm_execute(p_port, event, 0);
    GKI_freebuf(p_buf);
}

void RFCOMM_CongestionStatusInd(UINT16 lcid, BOOLEAN is_congested) {
    tRFC_MCB *p_mcb = rfc_find_lcid_mcb(lcid);

    if (!p_mcb) {
        RFCOMM_TRACE_ERROR1("RFCOMM_CongestionStatusInd dropped LCID:0x%x", lcid);
        return;
    } else {
        RFCOMM_TRACE_EVENT1("RFCOMM_CongestionStatusInd LCID:0x%x", lcid);
    }

    rfc_process_l2cap_congestion(p_mcb, is_congested);
}
