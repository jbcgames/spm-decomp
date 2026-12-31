
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];
typedef UINT8 tBTA_SEC;
typedef UINT8 tBTA_HH_PROTO_MODE;
typedef void (tBTA_HH_CBACK)(UINT8 event, void *p_data);

#define NULL 0
#define BTA_ID_HH 23
#define BTA_HH_INVALID_HANDLE 0xFF

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct {
    void *evt_hdlr;
    void *disable;
} tBTA_SYS_REG;

typedef struct {
    BT_HDR hdr;
    tBTA_SEC sec_mask;
    UINT8 service_name[36];
    tBTA_HH_CBACK *p_cback;
} tBTA_HH_API_ENABLE;

typedef struct {
    BT_HDR hdr;
    BD_ADDR bd_addr;
    tBTA_SEC sec_mask;
    tBTA_HH_PROTO_MODE mode;
} tBTA_HH_API_CONN;

typedef struct {
    BT_HDR hdr;
    UINT8 t_type;
    UINT8 param;
    UINT8 rpt_id;
    UINT8 pad;
    UINT16 data;
    UINT16 pad2;
    BT_HDR *p_data;
} tBTA_HH_CMD_DATA;

typedef struct {
    UINT8 pad[8];
} tHID_DEV_DSCP_INFO;

typedef struct {
    BT_HDR hdr;
    BD_ADDR bd_addr;
    UINT16 attr_mask;
    UINT16 sub_event;
    UINT8 sub_class;
    UINT8 app_id;
    tHID_DEV_DSCP_INFO dscp_info;
} tBTA_HH_MAINT_DEV;

extern const tBTA_SYS_REG bta_hh_reg;
extern UINT8 appl_trace_level;

extern void *memset(void *s, int c, unsigned long n);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void GKI_sched_lock(void);
extern void GKI_sched_unlock(void);
extern void *GKI_getbuf(UINT16 size);
extern void bta_sys_register(UINT8 id, const tBTA_SYS_REG *p_reg);
extern void bta_sys_sendmsg(void *p_msg);
extern void bdcpy(BD_ADDR a, const BD_ADDR b);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);

void BTA_HhEnable(tBTA_SEC sec_mask, tBTA_HH_CBACK *p_cback);
void BTA_HhDisable(void);
void BTA_HhClose(UINT8 dev_handle);
void BTA_HhOpen(BD_ADDR dev_bda, tBTA_HH_PROTO_MODE mode, tBTA_SEC sec_mask);
void BTA_HhSendData(UINT8 dev_handle, BT_HDR *p_data);
void BTA_HhAddDev(BD_ADDR bda, UINT16 attr_mask, UINT8 sub_class, UINT8 app_id, tHID_DEV_DSCP_INFO *p_dscp_info);
void BTA_HhRemoveDev(UINT8 dev_handle);
void BTA_HhGetAclQueueInfo(void);

void BTA_HhEnable(tBTA_SEC sec_mask, tBTA_HH_CBACK *p_cback) {
    tBTA_HH_API_ENABLE *p_buf;

    GKI_sched_lock();
    bta_sys_register(BTA_ID_HH, &bta_hh_reg);
    GKI_sched_unlock();

    if ((p_buf = (tBTA_HH_API_ENABLE *)GKI_getbuf(sizeof(tBTA_HH_API_ENABLE))) != NULL) {
        memset(p_buf, 0, sizeof(tBTA_HH_API_ENABLE));
        p_buf->hdr.event = 0x170c;
        p_buf->p_cback = p_cback;
        p_buf->sec_mask = sec_mask;
        bta_sys_sendmsg(p_buf);
    }
}

void BTA_HhDisable(void) {
    BT_HDR *p_buf;

    if ((p_buf = (BT_HDR *)GKI_getbuf(sizeof(BT_HDR))) != NULL) {
        p_buf->event = 0x170d;
        bta_sys_sendmsg(p_buf);
    }
}

void BTA_HhClose(UINT8 dev_handle) {
    BT_HDR *p_buf;

    if ((p_buf = (BT_HDR *)GKI_getbuf(sizeof(BT_HDR))) != NULL) {
        memset(p_buf, 0, sizeof(BT_HDR));
        p_buf->event = 0x1701;
        p_buf->layer_specific = (UINT16)dev_handle;
        bta_sys_sendmsg(p_buf);
    }
}

void BTA_HhOpen(BD_ADDR dev_bda, tBTA_HH_PROTO_MODE mode, tBTA_SEC sec_mask) {
    tBTA_HH_API_CONN *p_buf;

    if ((p_buf = (tBTA_HH_API_CONN *)GKI_getbuf(sizeof(tBTA_HH_API_CONN))) != NULL) {
        memset(p_buf, 0, sizeof(tBTA_HH_API_CONN));
        p_buf->hdr.event = 0x1700;
        p_buf->hdr.layer_specific = BTA_HH_INVALID_HANDLE;
        p_buf->sec_mask = sec_mask;
        p_buf->mode = mode;
        bdcpy(p_buf->bd_addr, dev_bda);
        bta_sys_sendmsg(p_buf);
    } else {
        if (appl_trace_level >= 1) {
            LogMsg_0(0x00000500, "No resource to send HID host Connect request.");
        }
    }
}

void BTA_HhSendData(UINT8 dev_handle, BT_HDR *p_data) {
    tBTA_HH_CMD_DATA *p_buf;

    if ((p_buf = (tBTA_HH_CMD_DATA *)GKI_getbuf(sizeof(tBTA_HH_CMD_DATA))) != NULL) {
        memset(p_buf, 0, sizeof(tBTA_HH_CMD_DATA));
        p_buf->hdr.event = 0x1708;
        p_buf->hdr.layer_specific = (UINT16)dev_handle;
        p_buf->t_type = 10;
        p_buf->data = 0;
        p_buf->param = 2;
        p_buf->p_data = p_data;
        p_buf->rpt_id = 0;
        bta_sys_sendmsg(p_buf);
    }
}

void BTA_HhAddDev(BD_ADDR bda, UINT16 attr_mask, UINT8 sub_class, UINT8 app_id, tHID_DEV_DSCP_INFO *p_dscp_info) {
    tBTA_HH_MAINT_DEV *p_buf;

    if ((p_buf = (tBTA_HH_MAINT_DEV *)GKI_getbuf(sizeof(tBTA_HH_MAINT_DEV))) != NULL) {
        memset(p_buf, 0, sizeof(tBTA_HH_MAINT_DEV));
        p_buf->hdr.event = 0x170a;
        p_buf->sub_event = 0x0b;
        p_buf->hdr.layer_specific = BTA_HH_INVALID_HANDLE;
        p_buf->attr_mask = (UINT16)attr_mask;
        p_buf->sub_class = sub_class;
        p_buf->app_id = app_id;
        memcpy(&p_buf->dscp_info, p_dscp_info, sizeof(tHID_DEV_DSCP_INFO));
        bdcpy(p_buf->bd_addr, bda);
        bta_sys_sendmsg(p_buf);
    }
}

void BTA_HhRemoveDev(UINT8 dev_handle) {
    tBTA_HH_MAINT_DEV *p_buf;

    if ((p_buf = (tBTA_HH_MAINT_DEV *)GKI_getbuf(sizeof(tBTA_HH_MAINT_DEV))) != NULL) {
        memset(p_buf, 0, sizeof(tBTA_HH_MAINT_DEV));
        p_buf->hdr.event = 0x170a;
        p_buf->sub_event = 0x0c;
        p_buf->hdr.layer_specific = (UINT16)dev_handle;
        bta_sys_sendmsg(p_buf);
    }
}

void BTA_HhGetAclQueueInfo(void) {
    BT_HDR *p_buf;

    if ((p_buf = (BT_HDR *)GKI_getbuf(sizeof(BT_HDR))) != NULL) {
        memset(p_buf, 0, sizeof(BT_HDR));
        p_buf->event = 0x170e;
        bta_sys_sendmsg(p_buf);
    }
}
