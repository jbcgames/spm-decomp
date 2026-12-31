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
    UINT8 conn_state;
    UINT8 conn_flags;
    UINT8 ctrl_cid_pad[2];
    UINT16 ctrl_cid;
    UINT16 intr_cid;
    UINT16 rem_mtu_size;
    UINT16 disc_reason;
    TIMER_LIST_ENT timer_entry;
} tHID_CONN;

typedef struct {
    BOOLEAN in_use;
    BD_ADDR addr;
    UINT8 pad0;
    UINT16 attr_mask;
    UINT8 state;
    UINT8 pad1;
    UINT8 conn_tries;
    UINT8 pad2[3];
    tHID_CONN conn;
} tHID_HOST_DEV_CTB;

typedef struct {
    tHID_HOST_DEV_CTB devices[16];
    void *callback;
    UINT8 pad0[0x400 - (16 * 0x34) - 4];
    BOOLEAN reg_flag;
    UINT8 trace_level;
    UINT8 pad1[2];
} tHID_HOST_CTB;

extern tHID_HOST_CTB hh_cb;

extern void *memset(void *s, int c, unsigned long n);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern int memcmp(const void *s1, const void *s2, unsigned long n);
extern UINT8 hidh_conn_reg(void);
extern void hidh_conn_dereg(void);
extern UINT32 hidh_conn_disconnect(UINT8 dhandle);
extern UINT32 hidh_conn_initiate(UINT8 dhandle);
extern UINT32 hidh_conn_snd_data(UINT8 dhandle, UINT8 trans_type, UINT8 param, UINT16 data, UINT8 rpt_id, BT_HDR *buf);
extern void btu_stop_timer(TIMER_LIST_ENT *p_tle);
extern void GKI_freebuf(void *memPtr);
extern BOOLEAN BTM_SetSecurityLevel(BOOLEAN is_originator, const char *p_name, UINT8 service_id, UINT8 sec_level, UINT16 psm, UINT32 mx_proto_id, UINT32 mx_chan_id);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);

#define HIDH_TRACE_ERROR0(m)     { if (hh_cb.trace_level >= 1) LogMsg_0(0x001E0000, m); }
#define HIDH_TRACE_ERROR1(m, p1) { if (hh_cb.trace_level >= 1) LogMsg_1(0x001E0000, m, (UINT32)(p1)); }

void HID_HostInit(void);
UINT8 HID_HostRegister(void *dev_cback);
UINT32 HID_HostDeregister(void);
UINT32 HID_HostAddDev(BD_ADDR addr, UINT16 attr_mask, UINT8 *handle);
UINT32 HID_HostRemoveDev(UINT8 dev_handle);
UINT32 HID_HostOpenDev(UINT8 dev_handle);
UINT32 HID_HostWriteDev(UINT8 dev_handle, UINT8 t_type, UINT8 param, UINT16 data, UINT8 report_id, BT_HDR *pbuf);
UINT32 HID_HostCloseDev(UINT8 dev_handle);
UINT32 HID_HostSetSecurityLevel(char serv_name[], UINT8 sec_lvl);

void HID_HostInit(void) {
    memset(&hh_cb, 0, sizeof(tHID_HOST_CTB));
    hh_cb.trace_level = 0;
}

UINT8 HID_HostRegister(void *dev_cback) {
    UINT8 st;

    if (hh_cb.reg_flag)
        return 2;

    if (dev_cback == 0)
        return 5;

    if ((st = hidh_conn_reg()) != 0) {
        return st;
    }

    hh_cb.callback = dev_cback;
    hh_cb.reg_flag = 1;

    return 0;
}

UINT32 HID_HostDeregister(void) {
    UINT8 i;

    if (!hh_cb.reg_flag)
        return 1;

    for (i = 0; i < 16; i++) {
        HID_HostRemoveDev(i);
    }

    hidh_conn_dereg();
    hh_cb.reg_flag = 0;

    return 0;
}

UINT32 HID_HostAddDev(BD_ADDR addr, UINT16 attr_mask, UINT8 *handle) {
    int i;

    if (!hh_cb.reg_flag)
        return 1;

    for (i = 0; i < 16; i++) {
        if (memcmp(addr, hh_cb.devices[i].addr, 6) == 0)
            break;
    }

    if (i == 16) {
        for (i = 0; i < 16; i++) {
            if (!hh_cb.devices[i].in_use)
                break;
        }
    }

    if (i == 16)
        return 3;

    if (!hh_cb.devices[i].in_use) {
        hh_cb.devices[i].in_use = 1;
        memcpy(hh_cb.devices[i].addr, addr, 6);
        hh_cb.devices[i].state = 0;
        hh_cb.devices[i].conn_tries = 0;
    }

    hh_cb.devices[i].attr_mask = attr_mask;
    *handle = (UINT8)i;

    return 0;
}

UINT32 HID_HostRemoveDev(UINT8 dev_handle) {
    if (!hh_cb.reg_flag)
        return 1;

    if ((dev_handle > 16) || (!hh_cb.devices[dev_handle].in_use))
        return 5;

    HID_HostCloseDev(dev_handle);
    hh_cb.devices[dev_handle].in_use = 0;
    hh_cb.devices[dev_handle].conn.conn_state = 0;
    hh_cb.devices[dev_handle].conn.intr_cid = 0;
    hh_cb.devices[dev_handle].conn.ctrl_cid = 0;
    return 0;
}

UINT32 HID_HostOpenDev(UINT8 dev_handle) {
    if (!hh_cb.reg_flag)
        return 1;

    if ((dev_handle > 16) || (!hh_cb.devices[dev_handle].in_use))
        return 5;

    if (hh_cb.devices[dev_handle].state != 0)
        return 10;

    hh_cb.devices[dev_handle].conn_tries = 1;
    return hidh_conn_initiate(dev_handle);
}

UINT32 HID_HostWriteDev(UINT8 dev_handle, UINT8 t_type, UINT8 param, UINT16 data, UINT8 report_id, BT_HDR *pbuf) {
    UINT32 status = 0;

    if (!hh_cb.reg_flag) {
        HIDH_TRACE_ERROR0("HID_ERR_NOT_REGISTERED");
        status = 1;
    }

    if ((dev_handle > 16) || (!hh_cb.devices[dev_handle].in_use)) {
        HIDH_TRACE_ERROR0("HID_ERR_INVALID_PARAM");
        status = 5;
    }

    if (hh_cb.devices[dev_handle].state != 1) {
        HIDH_TRACE_ERROR1("HID_ERR_NO_CONNECTION dev_handle %d", dev_handle);
        status = 4;
    }

    if (status != 0) {
        if (pbuf)
            GKI_freebuf(pbuf);
    } else {
        status = hidh_conn_snd_data(dev_handle, t_type, param, data, report_id, pbuf);
    }

    return status;
}

UINT32 HID_HostCloseDev(UINT8 dev_handle) {
    if (!hh_cb.reg_flag)
        return 1;

    if ((dev_handle > 16) || (!hh_cb.devices[dev_handle].in_use))
        return 5;

    hh_cb.devices[dev_handle].conn_tries = 1;
    btu_stop_timer(&hh_cb.devices[dev_handle].conn.timer_entry);

    if (hh_cb.devices[dev_handle].state != 1)
        return 4;

    hh_cb.devices[dev_handle].conn_tries = 1;
    return hidh_conn_disconnect(dev_handle);
}

UINT32 HID_HostSetSecurityLevel(char serv_name[], UINT8 sec_lvl) {
    if (!BTM_SetSecurityLevel(0, serv_name, 0x20, sec_lvl, 0x11, 6, 1)) {
        HIDH_TRACE_ERROR0("Security Registration 1 failed");
        return 3;
    }

    if (!BTM_SetSecurityLevel(1, serv_name, 0x20, sec_lvl, 0x11, 6, 1)) {
        HIDH_TRACE_ERROR0("Security Registration 2 failed");
        return 3;
    }

    if (!BTM_SetSecurityLevel(0, serv_name, 0x21, 0, 0x11, 6, 2)) {
        HIDH_TRACE_ERROR0("Security Registration 3 failed");
        return 3;
    }

    if (!BTM_SetSecurityLevel(1, serv_name, 0x21, 0, 0x11, 6, 2)) {
        HIDH_TRACE_ERROR0("Security Registration 4 failed");
        return 3;
    }

    if (!BTM_SetSecurityLevel(1, serv_name, 0x22, 0, 0x13, 6, 0)) {
        HIDH_TRACE_ERROR0("Security Registration 5 failed");
        return 3;
    }

    if (!BTM_SetSecurityLevel(0, serv_name, 0x22, 0, 0x13, 6, 0)) {
        HIDH_TRACE_ERROR0("Security Registration 6 failed");
        return 3;
    }

    return 0;
}
