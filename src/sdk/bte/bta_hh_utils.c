typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)

typedef struct {
    UINT16 dl_len;
    UINT8 *dsc_list;
} tHID_DEV_DSCP_INFO;

typedef struct {
    tHID_DEV_DSCP_INFO dscp_info;
    BD_ADDR addr;
    UINT16 attr_mask;
    UINT16 w4_evt;
    UINT8 index;
    UINT8 sub_class;
    UINT8 sec_mask;
    UINT8 app_id;
    UINT8 hid_handle;
    BOOLEAN vp;
    BOOLEAN in_use;
    BOOLEAN incoming_conn;
    UINT8 incoming_hid_handle;
    BOOLEAN opened;
    UINT8 state;
    u8 pad[3];
} tBTA_HH_DEV_CB;

typedef struct {
    u8 pad[0x10];
    tBTA_HH_DEV_CB kdev[16];
    u8 pad2[4];
    UINT8 cb_index[16];
} tBTA_HH_CB;

typedef struct {
    UINT8 dev_type;
    UINT8 app_id;
} tBTA_HH_SPT_TOD;

typedef struct {
    UINT8 max_devt_spt;
    tBTA_HH_SPT_TOD *p_devt_list;
} tBTA_HH_CFG;

extern tBTA_HH_CB lbl_80599fe8;
extern BD_ADDR lbl_805b7728;
extern UINT8 appl_trace_level;
extern tBTA_HH_CFG *lbl_805ae548;

extern int bdcmp(const BD_ADDR a, const BD_ADDR b);
extern void bdcpy(BD_ADDR a, const BD_ADDR b);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
extern void LogMsg_3(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3);
extern void LogMsg_4(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4);
extern void utl_freebuf(void **p);
extern void *memset(void *, int, unsigned long);
extern void *memcpy(void *, const void *, unsigned long);
extern void *GKI_getbuf(UINT16 size);

UINT8 bta_hh_find_cb(BD_ADDR bda);
void bta_hh_clean_up_kdev(tBTA_HH_DEV_CB *p_cb);
void bta_hh_add_device_to_list(tBTA_HH_DEV_CB *p_cb, UINT8 handle, UINT16 attr_mask,
                               tHID_DEV_DSCP_INFO *p_dscp_info, UINT8 sub_class, UINT8 app_id);
BOOLEAN bta_hh_tod_spt(tBTA_HH_DEV_CB *p_cb, UINT8 sub_class);
void bta_hh_trace_dev_db(void);

UINT8 bta_hh_find_cb(BD_ADDR bda) {
    UINT8 xx;

    for (xx = 0; xx < 16; xx++) {
        if (bdcmp(bda, lbl_80599fe8.kdev[xx].addr) == 0 && bdcmp(bda, lbl_805b7728) != 0) {
            if (appl_trace_level >= 5) {
                LogMsg_2(0x504, "found kdev_cb[%d] hid_handle = %d ", xx, lbl_80599fe8.kdev[xx].hid_handle);
            }
            return xx;
        } else {
            if (appl_trace_level >= 5) {
                LogMsg_4(0x504, "in_use ? [%d] kdev[%d].hid_handle = %d state = [%d]",
                         lbl_80599fe8.kdev[xx].in_use, xx,
                         lbl_80599fe8.kdev[xx].hid_handle, lbl_80599fe8.kdev[xx].state);
            }
        }
    }

    for (xx = 0; xx < 16; xx++) {
        if (!lbl_80599fe8.kdev[xx].in_use) {
            bdcpy(lbl_80599fe8.kdev[xx].addr, bda);
            break;
        }
    }

    if (appl_trace_level >= 5) {
        LogMsg_2(0x504, "bta_hh_find_cb:: index = %d while max = %d", xx, 16);
    }

    return xx;
}

void bta_hh_clean_up_kdev(tBTA_HH_DEV_CB *p_cb) {
    UINT8 index;

    if (p_cb->hid_handle != 0xFF) {
        lbl_80599fe8.cb_index[p_cb->hid_handle] = 16;
    }

    index = p_cb->index;
    utl_freebuf((void **)&p_cb->dscp_info.dsc_list);
    memset(p_cb, 0, sizeof(tBTA_HH_DEV_CB));

    p_cb->index = index;
    p_cb->state = 1;
    p_cb->hid_handle = 0xFF;
}

void bta_hh_add_device_to_list(tBTA_HH_DEV_CB *p_cb, UINT8 handle, UINT16 attr_mask,
                               tHID_DEV_DSCP_INFO *p_dscp_info, UINT8 sub_class, UINT8 app_id) {
    if (appl_trace_level >= 5) {
        LogMsg_1(0x504, "subclass = 0x%2x", sub_class);
    }

    p_cb->hid_handle = handle;
    p_cb->in_use = TRUE;
    p_cb->attr_mask = attr_mask;
    p_cb->sub_class = sub_class;
    p_cb->app_id = app_id;

    if (p_dscp_info) {
        utl_freebuf((void **)&p_cb->dscp_info.dsc_list);
        if (p_dscp_info->dl_len &&
            (p_cb->dscp_info.dsc_list = (UINT8 *)GKI_getbuf(p_dscp_info->dl_len)) != NULL) {
            p_cb->dscp_info.dl_len = p_dscp_info->dl_len;
            memcpy(p_cb->dscp_info.dsc_list, p_dscp_info->dsc_list, p_dscp_info->dl_len);
        }
    }
}

BOOLEAN bta_hh_tod_spt(tBTA_HH_DEV_CB *p_cb, UINT8 sub_class) {
    UINT8 xx;
    UINT8 cod = (UINT8)(sub_class >> 2);

    for (xx = 0; xx < lbl_805ae548->max_devt_spt; xx++) {
        if (cod == lbl_805ae548->p_devt_list[xx].dev_type) {
            p_cb->app_id = lbl_805ae548->p_devt_list[xx].app_id;
            return TRUE;
        }
    }

    return FALSE;
}

void bta_hh_trace_dev_db(void) {
    UINT8 xx;

    if (appl_trace_level >= 5) {
        LogMsg_0(0x504, "bta_hh_trace_dev_db:: Device DB list********************");
    }

    for (xx = 0; xx < 16; xx++) {
        if (appl_trace_level >= 5) {
            LogMsg_3(0x504, "kdev[%d] in_use[%d]  handle[%d] ",
                     xx, lbl_80599fe8.kdev[xx].in_use, lbl_80599fe8.kdev[xx].hid_handle);
        }
        if (appl_trace_level >= 5) {
            LogMsg_4(0x504, "\t\t\t attr_mask[%04x] state [%d] sub_class[%02x] index = %d",
                     lbl_80599fe8.kdev[xx].attr_mask, lbl_80599fe8.kdev[xx].state,
                     lbl_80599fe8.kdev[xx].sub_class, lbl_80599fe8.kdev[xx].index);
        }
    }

    if (appl_trace_level >= 5) {
        LogMsg_0(0x504, "*********************************************************");
    }
}
