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
    void *pL2CA_ConnectInd_Cb;
    void *pL2CA_ConnectCfm_Cb;
    void *pL2CA_ConnectPnd_Cb;
    void *pL2CA_ConfigInd_Cb;
    void *pL2CA_ConfigCfm_Cb;
    void *pL2CA_DisconnectInd_Cb;
    void *pL2CA_DisconnectCfm_Cb;
    void *pL2CA_QoSViolationInd_Cb;
    void *pL2CA_DataInd_Cb;
    void *pL2CA_CongestionStatus_Cb;
} tL2CAP_APPL_INFO;

typedef struct {
    UINT16 result;
    UINT8 pad[0x22];
    UINT8 flags;
} tL2CAP_CFG_INFO;

typedef struct {
    UINT8 pad0[0x04];
    tL2CAP_APPL_INFO api;
} tL2C_RCB;

typedef struct {
    BOOLEAN in_use;
    UINT8 pad1[3];
    int link_state;
    UINT8 pad2[0x39];
    BOOLEAN cong_sent;
    UINT8 pad3[0x16];
    UINT16 idle_timeout;
    UINT8 pad4[2];
} tL2C_LCB;

typedef struct {
    UINT8 pad0[0x10];
    tL2C_LCB *p_lcb;
    UINT16 local_cid;
    UINT8 pad1[0x1A];
    tL2C_RCB *p_rcb;
    UINT8 pad2[2];
    UINT8 remote_id;
    UINT8 pad3[3];
    UINT16 out_mtu;
} tL2C_CCB;

typedef struct {
    UINT8 pad0[0x0A];
    UINT16 l2cap_result;
    UINT16 l2cap_status;
    UINT8 pad1[2];
} tL2C_CONN_INFO;

typedef struct {
    UINT8 l2cap_trace_level;
    UINT8 pad0[7];
    tL2C_LCB lcb_pool[4];
    UINT8 pad1[0x7BA - 8 - 4 * 0x5C];
    UINT16 idle_timeout;
} tL2C_CB;

extern tL2C_CB l2cb;

extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
extern void LogMsg_3(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3);
extern void LogMsg_6(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4, UINT32 p5, UINT32 p6);

extern tL2C_RCB *l2cu_find_rcb_by_psm(UINT16 psm);
extern tL2C_RCB *l2cu_allocate_rcb(UINT16 psm);
extern void l2cu_release_rcb(tL2C_RCB *p_rcb);
extern tL2C_LCB *l2cu_find_lcb_by_bd_addr(BD_ADDR p_bd_addr);
extern tL2C_LCB *l2cu_allocate_lcb(BD_ADDR p_bd_addr);
extern BOOLEAN l2cu_create_conn(tL2C_LCB *p_lcb);
extern tL2C_CCB *l2cu_allocate_ccb(tL2C_LCB *p_lcb);
extern tL2C_CCB *l2cu_find_ccb_by_cid(tL2C_LCB *p_lcb, UINT16 local_cid);
extern void l2c_csm_execute(tL2C_CCB *p_ccb, UINT16 event, void *p_data);
extern BOOLEAN BTM_IsDeviceUp(void);
extern void GKI_freebuf(void *memPtr);
extern int memcmp(const void *s1, const void *s2, unsigned long n);

#define L2CAP_TRACE_ERROR1(m, p1)     { if (l2cb.l2cap_trace_level >= 1) LogMsg_1(0x00080000, m, (UINT32)(p1)); }
#define L2CAP_TRACE_WARNING0(m)       { if (l2cb.l2cap_trace_level >= 2) LogMsg_0(0x00080001, m); }
#define L2CAP_TRACE_WARNING1(m, p1)   { if (l2cb.l2cap_trace_level >= 2) LogMsg_1(0x00080001, m, (UINT32)(p1)); }
#define L2CAP_TRACE_WARNING2(m, p1, p2) { if (l2cb.l2cap_trace_level >= 2) LogMsg_2(0x00080001, m, (UINT32)(p1), (UINT32)(p2)); }
#define L2CAP_TRACE_API0(m)           { if (l2cb.l2cap_trace_level >= 3) LogMsg_0(0x00080002, m); }
#define L2CAP_TRACE_API1(m, p1)       { if (l2cb.l2cap_trace_level >= 3) LogMsg_1(0x00080002, m, (UINT32)(p1)); }
#define L2CAP_TRACE_API2(m, p1, p2)   { if (l2cb.l2cap_trace_level >= 3) LogMsg_2(0x00080002, m, (UINT32)(p1), (UINT32)(p2)); }
#define L2CAP_TRACE_API3(m, p1, p2, p3) { if (l2cb.l2cap_trace_level >= 3) LogMsg_3(0x00080002, m, (UINT32)(p1), (UINT32)(p2), (UINT32)(p3)); }
#define L2CAP_TRACE_API6(m, p1, p2, p3, p4, p5, p6) { if (l2cb.l2cap_trace_level >= 3) LogMsg_6(0x00080002, m, (UINT32)(p1), (UINT32)(p2), (UINT32)(p3), (UINT32)(p4), (UINT32)(p5), (UINT32)(p6)); }

BOOLEAN L2CA_Register(UINT16 psm, tL2CAP_APPL_INFO *p_cb_info);
void L2CA_Deregister(UINT16 psm);
UINT16 L2CA_ConnectReq(UINT16 psm, BD_ADDR p_bd_addr);
BOOLEAN L2CA_ConnectRsp(BD_ADDR p_bd_addr, UINT8 id, UINT16 lcid, UINT16 result, UINT16 status);
BOOLEAN L2CA_ConfigReq(UINT16 cid, tL2CAP_CFG_INFO *p_cfg);
BOOLEAN L2CA_ConfigRsp(UINT16 cid, tL2CAP_CFG_INFO *p_cfg);
BOOLEAN L2CA_DisconnectReq(UINT16 cid);
BOOLEAN L2CA_DisconnectRsp(UINT16 cid);
int L2CA_DataWrite(UINT16 cid, BT_HDR *p_data);
BOOLEAN L2CA_SetIdleTimeout(UINT16 cid, UINT16 timeout, BOOLEAN is_global);
BOOLEAN L2CA_SetIdleTimeoutByBdAddr(BD_ADDR bd_addr, UINT16 timeout);
UINT8 L2CA_SetTraceLevel(UINT8 new_level);
void L2CA_RegisterCompression(void);

BOOLEAN L2CA_Register(UINT16 psm, tL2CAP_APPL_INFO *p_cb_info) {
    tL2C_RCB *p_rcb;

    L2CAP_TRACE_API1("L2CAP - L2CA_Register() called for PSM: 0x%04x", psm);

    if (!p_cb_info->pL2CA_ConfigCfm_Cb ||
        !p_cb_info->pL2CA_ConfigInd_Cb ||
        !p_cb_info->pL2CA_DataInd_Cb ||
        !p_cb_info->pL2CA_DisconnectInd_Cb) {
        L2CAP_TRACE_ERROR1("L2CAP - no cb registering PSM: 0x%04x", psm);
        return 0;
    }

    if ((psm & 0x0101) != 0x0001) {
        L2CAP_TRACE_ERROR1("L2CAP - invalid PSM value, PSM: 0x%04x", psm);
        return 0;
    }

    if ((p_rcb = l2cu_find_rcb_by_psm(psm)) == 0) {
        if ((p_rcb = l2cu_allocate_rcb(psm)) == 0) {
            L2CAP_TRACE_WARNING1("L2CAP - no RCB available, PSM: 0x%04x", psm);
            return 0;
        }
    }

    p_rcb->api = *p_cb_info;
    return 1;
}

void L2CA_Deregister(UINT16 psm) {
    tL2C_RCB *p_rcb;

    L2CAP_TRACE_API1("L2CAP - L2CA_Deregister() called for PSM: 0x%04x", psm);

    if ((p_rcb = l2cu_find_rcb_by_psm(psm)) != 0) {
        l2cu_release_rcb(p_rcb);
    } else {
        L2CAP_TRACE_WARNING1("L2CAP - PSM: 0x%04x not found for deregistration", psm);
    }
}

UINT16 L2CA_ConnectReq(UINT16 psm, BD_ADDR p_bd_addr) {
    tL2C_LCB *p_lcb;
    tL2C_CCB *p_ccb;
    tL2C_RCB *p_rcb;

    L2CAP_TRACE_API1("L2CA_ConnectReq()  PSM: 0x%04x", psm);
    L2CAP_TRACE_API6("L2CA_ConnectReq()  BDA: %02x-%02x-%02x-%02x-%02x-%02x",
                     p_bd_addr[0], p_bd_addr[1], p_bd_addr[2],
                     p_bd_addr[3], p_bd_addr[4], p_bd_addr[5]);

    if (!BTM_IsDeviceUp()) {
        L2CAP_TRACE_WARNING0("L2CAP connect req - BTU not ready");
        return 0;
    }

    if ((p_rcb = l2cu_find_rcb_by_psm(psm)) == 0) {
        L2CAP_TRACE_WARNING1("L2CAP - no RCB for L2CA_conn_req, PSM: 0x%04x", psm);
        return 0;
    }

    if ((p_lcb = l2cu_find_lcb_by_bd_addr(p_bd_addr)) == 0) {
        if ((p_lcb = l2cu_allocate_lcb(p_bd_addr)) == 0) {
            L2CAP_TRACE_WARNING0("L2CAP - no LCB for L2CA_conn_req");
            return 0;
        }
        if (l2cu_create_conn(p_lcb) == 0) {
            return 0;
        }
    }

    if (p_lcb->link_state == 5) {
        L2CAP_TRACE_API0("L2CAP API - L2CA_conn_req rejected - link disconnecting");
        return 0;
    }

    if ((p_ccb = l2cu_allocate_ccb(p_lcb)) == 0) {
        L2CAP_TRACE_WARNING0("L2CAP - no CCB for L2CA_conn_req");
        return 0;
    }

    p_ccb->p_rcb = p_rcb;

    if (p_lcb->link_state == 4) {
        l2c_csm_execute(p_ccb, 0x14, 0);
    }

    L2CAP_TRACE_API1("L2CAP - L2CA_conn_req() returned CID: 0x%04x", p_ccb->local_cid);
    return p_ccb->local_cid;
}

BOOLEAN L2CA_ConnectRsp(BD_ADDR p_bd_addr, UINT8 id, UINT16 lcid, UINT16 result, UINT16 status) {
    tL2C_LCB *p_lcb;
    tL2C_CCB *p_ccb;

    L2CAP_TRACE_API3("L2CA_ConnectRsp()  CID: 0x%04x  Result: %d  Status: %d", lcid, result, status);
    L2CAP_TRACE_API6("L2CA_ConnectRsp()  BDA: %02x-%02x-%02x-%02x-%02x-%02x",
                     p_bd_addr[0], p_bd_addr[1], p_bd_addr[2],
                     p_bd_addr[3], p_bd_addr[4], p_bd_addr[5]);

    if ((p_lcb = l2cu_find_lcb_by_bd_addr(p_bd_addr)) == 0) {
        L2CAP_TRACE_WARNING0("L2CAP - no LCB for L2CA_conn_rsp");
        return 0;
    }

    if ((p_ccb = l2cu_find_ccb_by_cid(p_lcb, lcid)) == 0) {
        L2CAP_TRACE_WARNING0("L2CAP - no CCB for L2CA_conn_rsp");
        return 0;
    }

    if (p_ccb->remote_id != id) {
        L2CAP_TRACE_WARNING2("L2CAP - bad id in L2CA_conn_rsp. Exp: %d  Got: %d", p_ccb->remote_id, id);
        return 0;
    }

    if (result == 0) {
        l2c_csm_execute(p_ccb, 0x15, 0);
    } else {
        tL2C_CONN_INFO conn_info;
        conn_info.l2cap_result = result;
        conn_info.l2cap_status = status;

        if (result == 1) {
            l2c_csm_execute(p_ccb, 0x15, &conn_info);
        } else {
            l2c_csm_execute(p_ccb, 0x16, &conn_info);
        }
    }

    return 1;
}

BOOLEAN L2CA_ConfigReq(UINT16 cid, tL2CAP_CFG_INFO *p_cfg) {
    tL2C_CCB *p_ccb;

    L2CAP_TRACE_API1("L2CA_ConfigReq()  CID: 0x%04x", cid);

    if ((p_ccb = l2cu_find_ccb_by_cid(0, cid)) == 0) {
        L2CAP_TRACE_WARNING1("L2CAP - no CCB for L2CA_cfg_req, CID: %d", cid);
        return 0;
    }

    p_cfg->flags = 0;
    l2c_csm_execute(p_ccb, 0x17, p_cfg);
    return 1;
}

BOOLEAN L2CA_ConfigRsp(UINT16 cid, tL2CAP_CFG_INFO *p_cfg) {
    tL2C_CCB *p_ccb;

    L2CAP_TRACE_API2("L2CA_ConfigRsp()  CID: 0x%04x  Result: %d", cid, p_cfg->result);

    if ((p_ccb = l2cu_find_ccb_by_cid(0, cid)) == 0) {
        L2CAP_TRACE_WARNING1("L2CAP - no CCB for L2CA_cfg_rsp, CID: %d", cid);
        return 0;
    }

    if (p_cfg->result == 0) {
        l2c_csm_execute(p_ccb, 0x18, p_cfg);
    } else {
        l2c_csm_execute(p_ccb, 0x19, p_cfg);
    }

    return 1;
}

BOOLEAN L2CA_DisconnectReq(UINT16 cid) {
    tL2C_CCB *p_ccb;

    L2CAP_TRACE_API1("L2CA_DisconnectReq()  CID: 0x%04x", cid);

    if ((p_ccb = l2cu_find_ccb_by_cid(0, cid)) == 0) {
        L2CAP_TRACE_WARNING1("L2CAP - no CCB for L2CA_disc_req, CID: %d", cid);
        return 0;
    }

    l2c_csm_execute(p_ccb, 0x1A, 0);
    return 1;
}

BOOLEAN L2CA_DisconnectRsp(UINT16 cid) {
    tL2C_CCB *p_ccb;

    L2CAP_TRACE_API1("L2CA_DisconnectRsp()  CID: 0x%04x", cid);

    if ((p_ccb = l2cu_find_ccb_by_cid(0, cid)) == 0) {
        L2CAP_TRACE_WARNING1("L2CAP - no CCB for L2CA_disc_rsp, CID: %d", cid);
        return 0;
    }

    l2c_csm_execute(p_ccb, 0x1B, 0);
    return 1;
}

int L2CA_DataWrite(UINT16 cid, BT_HDR *p_data) {
    tL2C_CCB *p_ccb;

    L2CAP_TRACE_API2("L2CA_DataWrite()  CID: 0x%04x  Len: %d", cid, p_data->len);

    if ((p_ccb = l2cu_find_ccb_by_cid(0, cid)) == 0) {
        L2CAP_TRACE_WARNING1("L2CAP - no CCB for L2CA_DataWrite, CID: %d", cid);
        GKI_freebuf(p_data);
        return 0;
    }

    if (p_data->len <= p_ccb->out_mtu) {
        l2c_csm_execute(p_ccb, 0x1D, p_data);
        return p_ccb->p_lcb->cong_sent ? 2 : 1;
    } else {
        L2CAP_TRACE_WARNING0("L2CAP - cannot send message bigger than peer's mtu size");
        GKI_freebuf(p_data);
        return 0;
    }
}

BOOLEAN L2CA_SetIdleTimeout(UINT16 cid, UINT16 timeout, BOOLEAN is_global) {
    tL2C_CCB *p_ccb;
    tL2C_LCB *p_lcb;

    if (is_global) {
        l2cb.idle_timeout = timeout;
    } else {
        if ((p_ccb = l2cu_find_ccb_by_cid(0, cid)) == 0) {
            L2CAP_TRACE_WARNING1("L2CAP - no CCB for L2CA_SetIdleTimeout, CID: %d", cid);
            return 0;
        }
        p_lcb = p_ccb->p_lcb;
        if ((p_lcb) && (p_lcb->in_use) && (p_lcb->link_state == 4)) {
            p_lcb->idle_timeout = timeout;
        } else {
            return 0;
        }
    }

    return 1;
}

static const BD_ADDR bd_addr_any = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };

BOOLEAN L2CA_SetIdleTimeoutByBdAddr(BD_ADDR bd_addr, UINT16 timeout) {
    tL2C_LCB *p_lcb;

    if (memcmp(bd_addr_any, bd_addr, 6)) {
        p_lcb = l2cu_find_lcb_by_bd_addr(bd_addr);
        if ((p_lcb) && (p_lcb->in_use) && (p_lcb->link_state == 4)) {
            p_lcb->idle_timeout = timeout;
        } else {
            return 0;
        }
    } else {
        int xx;
        p_lcb = &l2cb.lcb_pool[0];
        for (xx = 0; xx < 4; xx++, p_lcb++) {
            if ((p_lcb->in_use) && (p_lcb->link_state == 4)) {
                p_lcb->idle_timeout = timeout;
            }
        }
    }

    return 1;
}

UINT8 L2CA_SetTraceLevel(UINT8 new_level) {
    if (new_level != 0xFF) {
        l2cb.l2cap_trace_level = new_level;
    }
    return l2cb.l2cap_trace_level;
}

void L2CA_RegisterCompression(void) {
}
