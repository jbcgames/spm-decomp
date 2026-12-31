typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct {
    UINT8 pad0[0x6C];
    UINT8 state;
    UINT8 pad1[0x72 - 0x6D];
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

typedef struct {
    UINT8 state;
    UINT8 expected_rsp;
} tRFC_PORT;

typedef struct {
    UINT8 inx;
    UINT8 pad0;
    UINT8 state;
    UINT8 pad1[0x0E - 0x03];
    UINT8 error;
    UINT8 pad2[0x5A - 0x0F];
    tPORT_CTRL local_ctrl;
    tPORT_CTRL peer_ctrl;
    UINT8 port_ctrl;
    UINT8 pad3[0x68 - 0x65];
    tRFC_PORT rfc;
    UINT8 pad4[0x9A - 0x6A];
    UINT16 credit_rx;
    UINT16 credit_rx_max;
} tPORT;

extern tPORT *port_find_mcb_dlci_port(tRFC_MCB *p_mcb, UINT8 dlci);
extern void rfc_mx_sm_execute(tRFC_MCB *p_mcb, UINT16 event, void *p_data);
extern void rfc_port_sm_execute(tPORT *p_port, UINT16 event, void *p_data);
extern void PORT_DlcEstablishCnf(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT16 result);
extern void PORT_DlcReleaseInd(tRFC_MCB *p_mcb, UINT8 dlci);
extern void PORT_PortNegCnf(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars, UINT16 result);
extern void rfc_send_pn(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, UINT16 mtu, UINT8 cl, UINT8 k);
extern void rfc_send_rpn(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, tPORT_STATE *p_pars, UINT16 param_mask);
extern void rfc_send_msc(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, tPORT_CTRL *p_pars);
extern void rfc_send_rls(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, UINT8 status);
extern void rfc_port_timer_start(tPORT *p_port, UINT16 tout);

void RFCOMM_StartRsp(tRFC_MCB *p_mcb, UINT16 result);
void RFCOMM_DlcEstablishReq(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu);
void RFCOMM_DlcEstablishRsp(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT16 result);
void RFCOMM_ParNegReq(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu);
void RFCOMM_ParNegRsp(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT8 cl, UINT8 k);
void RFCOMM_PortNegReq(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars);
void RFCOMM_PortNegRsp(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars, UINT16 param_mask);
void RFCOMM_ControlReq(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_CTRL *p_pars);
void RFCOMM_FlowReq(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN enable);
void RFCOMM_LineStatusReq(tRFC_MCB *p_mcb, UINT8 dlci, UINT8 status);
void RFCOMM_DlcReleaseReq(tRFC_MCB *p_mcb, UINT8 dlci);
void RFCOMM_DataReq(tRFC_MCB *p_mcb, UINT8 dlci, BT_HDR *p_buf);

void RFCOMM_StartRsp(tRFC_MCB *p_mcb, UINT16 result) {
    rfc_mx_sm_execute(p_mcb, 7, &result);
}

void RFCOMM_DlcEstablishReq(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);
    (void)mtu;

    if (p_mcb->state != 5) {
        PORT_DlcEstablishCnf(p_mcb, dlci, 0, 1);
        return;
    }

    rfc_port_sm_execute(p_port, 9, 0);
}

void RFCOMM_DlcEstablishRsp(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT16 result) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);
    (void)mtu;

    if ((p_mcb->state != 5) && (result == 0)) {
        PORT_DlcReleaseInd(p_mcb, dlci);
        return;
    }

    rfc_port_sm_execute(p_port, 11, &result);
}

void RFCOMM_ParNegReq(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu) {
    UINT8 flow;
    UINT8 cl;
    UINT8 k;
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

    if (p_mcb->state != 5) {
        p_port->error = 13;
        return;
    }

    flow = (UINT8)((p_mcb->flow == 0) ? 2 : p_mcb->flow);

    if (flow == 2) {
        cl = 0xF0;
        k = (UINT8)((p_port->credit_rx_max < 7) ? p_port->credit_rx_max : 7);
        p_port->credit_rx = k;
    } else {
        cl = 0;
        k = 0;
    }

    p_port->rfc.expected_rsp |= 1;
    rfc_send_pn(p_mcb, dlci, 1, mtu, cl, k);
    rfc_port_timer_start(p_port, 60);
}

void RFCOMM_ParNegRsp(tRFC_MCB *p_mcb, UINT8 dlci, UINT16 mtu, UINT8 cl, UINT8 k) {
    if (p_mcb->state != 5)
        return;

    rfc_send_pn(p_mcb, dlci, 0, mtu, cl, k);
}

void RFCOMM_PortNegReq(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

    if (p_mcb->state != 5) {
        PORT_PortNegCnf(p_mcb, dlci, 0, 1);
        return;
    }

    if (!p_pars)
        p_port->rfc.expected_rsp |= 2;
    else
        p_port->rfc.expected_rsp |= 4;

    rfc_send_rpn(p_mcb, dlci, 1, p_pars, 0x3F7F);
    rfc_port_timer_start(p_port, 60);
}

void RFCOMM_PortNegRsp(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_STATE *p_pars, UINT16 param_mask) {
    if (p_mcb->state != 5)
        return;

    rfc_send_rpn(p_mcb, dlci, 0, p_pars, param_mask);
}

void RFCOMM_ControlReq(tRFC_MCB *p_mcb, UINT8 dlci, tPORT_CTRL *p_pars) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

    if ((p_port->state != 2) || (p_port->rfc.state != 4))
        return;

    p_port->port_ctrl |= 1;
    p_port->rfc.expected_rsp |= 8;

    rfc_send_msc(p_mcb, dlci, 1, p_pars);
    rfc_port_timer_start(p_port, 60);
}

void RFCOMM_FlowReq(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN enable) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

    if ((p_port->state != 2) || (p_port->rfc.state != 4))
        return;

    p_port->local_ctrl.fc = (BOOLEAN)!enable;

    p_port->rfc.expected_rsp |= 8;

    rfc_send_msc(p_mcb, dlci, 1, &p_port->local_ctrl);
    rfc_port_timer_start(p_port, 60);
}

void RFCOMM_LineStatusReq(tRFC_MCB *p_mcb, UINT8 dlci, UINT8 status) {
    tPORT *p_port = port_find_mcb_dlci_port(p_mcb, dlci);

    if ((p_port->state != 2) || (p_port->rfc.state != 4))
        return;

    p_port->rfc.expected_rsp |= 0x10;

    rfc_send_rls(p_mcb, dlci, 1, status);
    rfc_port_timer_start(p_port, 60);
}

void RFCOMM_DlcReleaseReq(tRFC_MCB *p_mcb, UINT8 dlci) {
    rfc_port_sm_execute(port_find_mcb_dlci_port(p_mcb, dlci), 12, 0);
}

void RFCOMM_DataReq(tRFC_MCB *p_mcb, UINT8 dlci, BT_HDR *p_buf) {
    rfc_port_sm_execute(port_find_mcb_dlci_port(p_mcb, dlci), 14, p_buf);
}
