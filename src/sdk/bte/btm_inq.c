typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef signed char INT8;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];
typedef UINT8 DEV_CLASS[3];
typedef UINT8 LAP[3];
typedef UINT8 tBTM_STATUS;

extern void *memset(void *s, int c, unsigned int n);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern int memcmp(const void *s1, const void *s2, unsigned int n);

typedef struct _tle {
    struct _tle *p_next;
    struct _tle *p_prev;
    unsigned int param;
    unsigned int param2;
    int ticks;
    UINT16 event;
    UINT8 in_use;
    UINT8 pad;
} TIMER_LIST_ENT;

typedef struct {
    UINT16 len;
    UINT16 uu_pad;
    UINT16 uuid16;
    UINT8 pad[14];
} tBT_UUID;

typedef struct {
    UINT32 inq_count;
    BD_ADDR bd_addr;
    UINT16 pad;
} tINQ_BDADDR;

typedef struct {
    UINT16 clock_offset;
    BD_ADDR remote_bd_addr;
    DEV_CLASS dev_class;
    UINT8 page_scan_rep_mode;
    UINT8 page_scan_per_mode;
    UINT8 page_scan_mode;
    INT8 rssi;
    UINT8 pad;
    BOOLEAN appl_knows_rem_name;
    UINT8 pad2;
} tBTM_INQ_INFO;

typedef struct {
    UINT32 time_of_resp;
    UINT32 inq_count;
    tBTM_INQ_INFO inq_info;
    BOOLEAN in_use;
    UINT8 pad;
} tINQ_DB_ENT;

typedef struct {
    DEV_CLASS dev_class;
    DEV_CLASS dev_class_mask;
} tBTM_COD_COND;

typedef union {
    BD_ADDR bdaddr_cond;
    tBTM_COD_COND cod_cond;
} tBTM_INQ_FILT_COND;

typedef struct {
    UINT8 mode;
    UINT8 duration;
    UINT8 max_resps;
    UINT8 filter_cond_type;
    tBTM_INQ_FILT_COND filter_cond;
} tBTM_INQ_PARMS;

typedef struct {
    UINT8 status;
    UINT8 num_resp;
} tBTM_INQ_CMPL;

typedef struct {
    UINT16 status;
    UINT16 length;
    UINT8 remote_bd_name[248];
} tBTM_REMOTE_DEV_NAME;

typedef void (tBTM_CMPL_CB)(void *p1);
typedef void (tBTM_INQ_RESULTS_CB)(tBTM_INQ_INFO *p_results);
typedef void (tBTM_INQ_DB_CHANGE_CB)(void *p1, BOOLEAN is_new);
typedef BOOLEAN (tBTM_INQ_FILTER_CB)(BD_ADDR bda, DEV_CLASS dc);

typedef struct {
    UINT8 pad0[0x643];
    UINT8 local_features[8];
    UINT8 pad1[3];
    UINT8 devcb_state;
    UINT8 pad2[9];
    TIMER_LIST_ENT disc_timer_ent;
    UINT16 num_uuids;
    UINT16 pad_672;
    UINT16 uuid_list_len;
    UINT16 pad_676;
    UINT16 uuid_list_val;
    UINT8 pad_67a[0x56];
    tBTM_CMPL_CB *p_disc_cb;
    UINT8 disc_db[0xFA0];
    BOOLEAN disc_active;
    UINT8 pad_1675[3];
    void *p_disc_db;
    tBTM_CMPL_CB *p_remname_cmpl_cb;
    TIMER_LIST_ENT rmt_name_timer_ent;
    UINT16 discoverable_mode;
    UINT16 connectable_mode;
    UINT16 page_scan_window;
    UINT16 page_scan_period;
    UINT16 inq_scan_window;
    UINT16 inq_scan_period;
    UINT16 inq_scan_type;
    UINT16 page_scan_type;
    BD_ADDR remname_bda;
    BOOLEAN remname_active;
    UINT8 pad_16af;
    tBTM_CMPL_CB *p_inq_cmpl_cb;
    tBTM_INQ_RESULTS_CB *p_inq_results_cb;
    tBTM_CMPL_CB *p_inqfilter_cmpl_cb;
    tBTM_INQ_DB_CHANGE_CB *p_inq_change_cb;
    UINT32 inq_counter;
    TIMER_LIST_ENT inq_timer_ent;
    tINQ_BDADDR *p_bd_db;
    UINT16 num_bd_entries;
    UINT16 max_bd_entries;
    tINQ_DB_ENT inq_db[12];
    tBTM_INQ_PARMS inqparms;
    tBTM_INQ_CMPL inq_cmpl_info;
    UINT16 per_min_delay;
    UINT16 per_max_delay;
    BOOLEAN inqfilt_active;
    UINT8 pending_filt_complete_event;
    UINT8 pad_1846;
    UINT8 state;
    UINT8 inq_active;
    UINT8 pad_1849[3];
    tBTM_INQ_FILTER_CB *p_inq_filter_cb;
    UINT8 pad_1850[0xF70];
    UINT8 trace_level;
} tBTM_CB;

extern tBTM_CB btm_cb;
extern const LAP lbl_805b7230;
extern const LAP lbl_805b7234;

extern void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout);
extern void btu_stop_timer(TIMER_LIST_ENT *p_tle);
extern BOOLEAN SDP_InitDiscoveryDb(void *p_db, UINT32 len, UINT16 num_uuid, void *p_uuid_list, UINT16 num_attr, UINT16 *p_attr_list);
extern void *GKI_getpoolbuf(UINT8 pool_id);
extern void *GKI_getbuf(UINT16 size);
extern void GKI_freebuf(void *p_buf);
extern UINT32 GKI_get_tick_count(void);
extern BOOLEAN BTM_IsDeviceUp(void);
extern UINT8 *BTM_ReadDeviceClass(void);
extern tBTM_STATUS BTM_SetDeviceClass(DEV_CLASS dev_class);
extern void btsnd_hcic_write_cur_iac_lap(void *buffer, UINT8 num_cur_iac, const LAP *iac_lap);
extern void btsnd_hcic_write_inqscan_cfg(void *buffer, UINT16 interval, UINT16 window);
extern void btsnd_hcic_write_pagescan_cfg(void *buffer, UINT16 interval, UINT16 window);
extern void btsnd_hcic_write_scan_enable(void *buffer, UINT8 flag);
extern void btsnd_hcic_write_inqscan_type(void *buffer, UINT8 type);
extern void btsnd_hcic_write_pagescan_type(void *buffer, UINT8 type);
extern void btsnd_hcic_write_inquiry_mode(void *buffer, UINT8 mode);
extern BOOLEAN btsnd_hcic_inq_cancel(void);
extern BOOLEAN btsnd_hcic_rmt_name_req(BD_ADDR bd_addr, UINT8 page_scan_rep_mode, UINT8 page_scan_mode, UINT16 clock_offset);
extern BOOLEAN btsnd_hcic_rmt_name_req_cancel(BD_ADDR bd_addr);
extern void btsnd_hcic_set_event_filter(void *buffer, UINT8 filt_type, UINT8 filt_cond_type, UINT8 *filt_cond, UINT8 filt_cond_len);
extern BOOLEAN btsnd_hcic_per_inq_mode(UINT16 max_period, UINT16 min_period, const LAP inq_lap, UINT8 duration, UINT8 response_cnt);
extern BOOLEAN btsnd_hcic_inquiry(const LAP inq_lap, UINT8 duration, UINT8 response_cnt);
extern void btm_sec_rmt_name_request_complete(UINT8 *p_bd_addr, UINT8 *p_bd_name, UINT8 status);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
extern void LogMsg_3(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3);
extern void LogMsg_4(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4);
extern void LogMsg_6(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4, UINT32 p5, UINT32 p6);

void btm_discovery_db_init(void);
void btm_discovery_db_reset(void);
void btm_discovery_timeout(void);
tBTM_STATUS BTM_SetDiscoverability(UINT16 inq_mode, UINT16 window, UINT16 interval);
tBTM_STATUS BTM_SetInquiryScanType(UINT16 scan_type);
tBTM_STATUS BTM_SetPageScanType(UINT16 scan_type);
tBTM_STATUS BTM_SetInquiryMode(UINT8 mode);
tBTM_STATUS BTM_SetConnectability(UINT16 page_mode, UINT16 window, UINT16 interval);
UINT16 BTM_IsInquiryActive(void);
tBTM_STATUS BTM_CancelInquiry(void);
tBTM_STATUS BTM_StartInquiry(tBTM_INQ_PARMS *p_inqparms, tBTM_INQ_RESULTS_CB *p_results_cb, tBTM_CMPL_CB *p_cmpl_cb);
tBTM_STATUS BTM_ReadRemoteDeviceName(BD_ADDR remote_bda, tBTM_CMPL_CB *p_cb);
tBTM_STATUS BTM_CancelRemoteDeviceName(void);
tBTM_INQ_INFO *BTM_InqDbRead(BD_ADDR p_bda);
tBTM_INQ_INFO *BTM_InqDbFirst(void);
tBTM_INQ_INFO *BTM_InqDbNext(tBTM_INQ_INFO *p_cur);
tBTM_STATUS BTM_ClearInqDb(BD_ADDR p_bda);
void btm_inq_db_reset(void);
void btm_inq_db_init(void);
BOOLEAN btm_inq_find_bdaddr(BD_ADDR p_bda);
tINQ_DB_ENT *btm_inq_db_new(BD_ADDR p_bda);
tBTM_STATUS btm_set_inq_event_filter(UINT8 filter_cond_type, tBTM_INQ_FILT_COND *p_filt_cond);
void btm_event_filter_complete(UINT8 *p);
void btm_process_inq_results(UINT8 *p, UINT8 with_rssi);
void btm_process_inq_complete(UINT8 status);
tBTM_STATUS btm_initiate_rem_name(BD_ADDR remote_bda, tBTM_INQ_INFO *p_cur, UINT8 origin, UINT32 timeout, tBTM_CMPL_CB *p_cb);
void btm_process_remote_name(BD_ADDR bda, UINT8 *name, UINT16 evt_len, UINT8 hci_status);
void btm_inq_rmt_name_failed(void);


static void btm_clr_inq_result_flt(void) {
    tBTM_CB *p_inq = &btm_cb;
    if (p_inq->p_bd_db) {
        GKI_freebuf(p_inq->p_bd_db);
        p_inq->p_bd_db = 0;
    }
    p_inq->num_bd_entries = 0;
    p_inq->max_bd_entries = 0;
}

static void btm_clr_inq_db(BD_ADDR p_bda) {
    tINQ_DB_ENT *p_ent = btm_cb.inq_db;
    UINT16 xx;

    for (xx = 0; xx < 12; xx++, p_ent++) {
        if (p_ent->in_use) {
            if (!p_bda || !memcmp(p_ent->inq_info.remote_bd_addr, p_bda, 6)) {
                p_ent->in_use = 0;
                if (btm_cb.p_inq_change_cb) {
                    (*btm_cb.p_inq_change_cb)(&p_ent->inq_info, 0);
                }
            }
        }
    }
}

void btm_discovery_db_init(void) {
    btm_cb.p_disc_db = btm_cb.disc_db;
    memset(&btm_cb.disc_timer_ent, 0, 0x1020);
    btm_cb.num_uuids = 1;
    btm_cb.uuid_list_len = 2;
    btm_cb.uuid_list_val = 0x1002;
    SDP_InitDiscoveryDb(btm_cb.p_disc_db, 0xFA0, 1, &btm_cb.uuid_list_len, 0, 0);
}

void btm_discovery_db_reset(void) {
    tBTM_CMPL_CB *p_cb;

    btu_stop_timer(&btm_cb.disc_timer_ent);
    if (btm_cb.disc_active) {
        p_cb = btm_cb.p_disc_cb;
        btm_cb.disc_active = 0;
        btm_cb.p_disc_cb = 0;
        if (p_cb) {
            (*p_cb)(0);
        }
    }
    btm_discovery_db_init();
}

void btm_discovery_timeout(void) {
}

tBTM_STATUS BTM_SetDiscoverability(UINT16 inq_mode, UINT16 window, UINT16 interval) {
    UINT8 scan_mode = 0;
    UINT16 service_class;
    UINT8 *p_cod;
    UINT8 major;
    UINT8 minor;
    DEV_CLASS cod;
    LAP temp_lap[2];
    BOOLEAN is_limited;
    BOOLEAN cod_limited;
    void *p_buf;

    if (inq_mode != 0 && inq_mode != 1 && inq_mode != 2) {
        return 5;
    }

    if (btm_cb.devcb_state < 3) {
        return 12;
    }

    if (!window) {
        window = 0x12;
    }
    if (!interval) {
        interval = 0x800;
    }

    if (btm_cb.trace_level >= 3) {
        LogMsg_3(0x000D0002, "BTM_SetDiscoverability: mode %d [NonDisc-0, Lim-1, Gen-2], window 0x%04x, interval 0x%04x", inq_mode, window, interval);
    }

    if (inq_mode != 0) {
        if (window < 0x12 || window > 0x1000 || interval < 0x12 || interval > 0x1000 || window > interval) {
            return 5;
        }
    }

    if (inq_mode != 0) {
        p_buf = GKI_getpoolbuf(2);
        if (p_buf != 0) {
            if (inq_mode & 1) {
                memcpy(temp_lap[0], lbl_805b7234, 3);
                memcpy(temp_lap[1], lbl_805b7230, 3);
                btsnd_hcic_write_cur_iac_lap(p_buf, 2, temp_lap);
            } else {
                btsnd_hcic_write_cur_iac_lap(p_buf, 1, &lbl_805b7230);
            }
            scan_mode |= 1;
        } else {
            return 3;
        }
    }

    if (window != btm_cb.inq_scan_window || interval != btm_cb.inq_scan_period) {
        p_buf = GKI_getpoolbuf(2);
        if (p_buf != 0) {
            btm_cb.inq_scan_window = window;
            btm_cb.inq_scan_period = interval;
            btsnd_hcic_write_inqscan_cfg(p_buf, interval, window);
        } else {
            return 3;
        }
    }

    p_buf = GKI_getpoolbuf(2);
    if (p_buf != 0) {
        if (btm_cb.connectable_mode != 0) {
            scan_mode |= 2;
        }
        btm_cb.discoverable_mode = inq_mode;
        btsnd_hcic_write_scan_enable(p_buf, scan_mode);
    } else {
        return 3;
    }

    p_cod = BTM_ReadDeviceClass();
    service_class = (UINT16)((p_cod[0] << 8) + (p_cod[1] & 0xE0));
    is_limited = (UINT8)((inq_mode & 1) ? 1 : 0);
    cod_limited = (UINT8)((service_class & 0x20) ? 1 : 0);

    if (is_limited ^ cod_limited) {
        major = (UINT8)(p_cod[1] & 0x1F);
        minor = (UINT8)(p_cod[2] & 0xFC);
        if (is_limited) {
            service_class |= 0x20;
        } else {
            service_class &= ~0x20;
        }
        cod[2] = minor;
        cod[1] = (UINT8)(major + (service_class & 0xE0));
        cod[0] = (UINT8)((service_class >> 8) & 0xFF);
        BTM_SetDeviceClass(cod);
    }

    return 0;
}

tBTM_STATUS BTM_SetInquiryScanType(UINT16 scan_type) {
    void *p_buf;

    if (scan_type != 0 && scan_type != 1) {
        return 5;
    }

    if (!(btm_cb.local_features[0] & 0x10)) {
        return 4;
    }

    if (scan_type != btm_cb.inq_scan_type) {
        if (BTM_IsDeviceUp()) {
            p_buf = GKI_getpoolbuf(2);
            if (p_buf != 0) {
                btsnd_hcic_write_inqscan_type(p_buf, (UINT8)scan_type);
                btm_cb.inq_scan_type = scan_type;
            } else {
                return 3;
            }
        } else {
            return 6;
        }
    }
    return 0;
}

tBTM_STATUS BTM_SetPageScanType(UINT16 scan_type) {
    void *p_buf;

    if (scan_type != 0 && scan_type != 1) {
        return 5;
    }

    if (!(btm_cb.local_features[0] & 0x20)) {
        return 4;
    }

    if (scan_type != btm_cb.page_scan_type) {
        if (BTM_IsDeviceUp()) {
            p_buf = GKI_getpoolbuf(2);
            if (p_buf != 0) {
                btsnd_hcic_write_pagescan_type(p_buf, (UINT8)scan_type);
                btm_cb.page_scan_type = scan_type;
            } else {
                return 3;
            }
        } else {
            return 6;
        }
    }
    return 0;
}

tBTM_STATUS BTM_SetInquiryMode(UINT8 mode) {
    void *p_buf;

    if (mode != 0 && mode != 1) {
        return 5;
    }

    if (!(btm_cb.local_features[0] & 0x40)) {
        return 4;
    }

    if (!BTM_IsDeviceUp()) {
        return 6;
    }

    p_buf = GKI_getpoolbuf(2);
    if (p_buf != 0) {
        btsnd_hcic_write_inquiry_mode(p_buf, mode);
    } else {
        return 3;
    }
    return 0;
}

tBTM_STATUS BTM_SetConnectability(UINT16 page_mode, UINT16 window, UINT16 interval) {
    tBTM_CB *p_inq = &btm_cb;
    UINT8 scan_mode = 0;
    void *p_buf;

    if (page_mode != 0 && page_mode != 1) {
        return 5;
    }

    if (btm_cb.devcb_state < 3) {
        return 12;
    }

    if (!window) {
        window = 0x12;
    }
    if (!interval) {
        interval = 0x800;
    }

    if (btm_cb.trace_level >= 3) {
        LogMsg_3(0x000D0002, "BTM_SetConnectability: mode %d [NonConn-0, Conn-1], window 0x%04x, interval 0x%04x", page_mode, window, interval);
    }

    if (page_mode == 1) {
        if (window < 0x12 || window > 0x1000 || interval < 0x12 || interval > 0x1000 || window > interval) {
            return 5;
        }
        scan_mode |= 2;
    }

    if (window != p_inq->page_scan_window || interval != p_inq->page_scan_period) {
        p_buf = GKI_getpoolbuf(2);
        if (p_buf != 0) {
            p_inq->page_scan_window = window;
            p_inq->page_scan_period = interval;
            btsnd_hcic_write_pagescan_cfg(p_buf, interval, window);
        } else {
            return 3;
        }
    }

    p_buf = GKI_getpoolbuf(2);
    if (p_buf != 0) {
        if (p_inq->discoverable_mode != 0) {
            scan_mode |= 1;
        }
        p_inq->connectable_mode = page_mode;
        btsnd_hcic_write_scan_enable(p_buf, scan_mode);
    } else {
        return 3;
    }

    return 0;
}

UINT16 BTM_IsInquiryActive(void) {
    return btm_cb.inq_active;
}

tBTM_STATUS BTM_CancelInquiry(void) {
    tBTM_CB *p_inq = &btm_cb;
    tBTM_STATUS status = 0;

    if (p_inq->trace_level >= 3) {
        LogMsg_0(0x000D0002, "BTM_CancelInquiry called");
    }

    if (!BTM_IsDeviceUp()) {
        return 6;
    }

    if (p_inq->inq_active != 0 && !(p_inq->inq_active & 4)) {
        p_inq->inq_active = 0;
        p_inq->state = 0;
        p_inq->p_inq_results_cb = 0;
        p_inq->p_inq_cmpl_cb = 0;

        if (p_inq->inqfilt_active) {
            p_inq->inqfilt_active = 0;
            p_inq->pending_filt_complete_event++;
        } else {
            if (!btsnd_hcic_inq_cancel()) {
                status = 3;
            }
        }

        p_inq->inq_counter++;
        btm_clr_inq_result_flt();
    }

    return status;
}

tBTM_STATUS BTM_StartInquiry(tBTM_INQ_PARMS *p_inqparms, tBTM_INQ_RESULTS_CB *p_results_cb, tBTM_CMPL_CB *p_cmpl_cb) {
    tBTM_STATUS status;
    tBTM_CB *p_inq = &btm_cb;

    if (p_inq->trace_level >= 3) {
        LogMsg_4(0x000D0002, "BTM_StartInquiry: mode: %d, dur: %d, rsps: %d, flt: %d",
                 p_inqparms->mode, p_inqparms->duration, p_inqparms->max_resps, p_inqparms->filter_cond_type);
    }

    if (p_inq->inq_active || p_inq->inqfilt_active) {
        return 2;
    }

    if (p_inqparms->mode != 0 && p_inqparms->mode != 1) {
        return 5;
    }

    if (!BTM_IsDeviceUp()) {
        return 6;
    }

    p_inq->inqparms = *p_inqparms;
    p_inq->state = 3;
    p_inq->p_inq_cmpl_cb = p_cmpl_cb;
    p_inq->p_inq_results_cb = p_results_cb;
    p_inq->inq_cmpl_info.num_resp = 0;
    p_inq->inq_active = (UINT8)((p_inqparms->mode == 1) ? 1 : 2);

    switch (p_inqparms->filter_cond_type) {
    case 0:
        p_inq->state = 2;
        break;
    case 1:
    case 2:
        p_inq->state = 1;
        p_inqparms->filter_cond_type = 0;
        break;
    default:
        return 5;
    }

    status = btm_set_inq_event_filter(p_inqparms->filter_cond_type, &p_inqparms->filter_cond);
    if (status != 1) {
        p_inq->state = 0;
    }
    return status;
}

static tINQ_DB_ENT *btm_inq_db_find(BD_ADDR p_bda) {
    UINT16 xx;
    tINQ_DB_ENT *p_ent = btm_cb.inq_db;

    for (xx = 0; xx < 12; xx++, p_ent++) {
        if (p_ent->in_use && !memcmp(p_ent->inq_info.remote_bd_addr, p_bda, 6)) {
            return p_ent;
        }
    }
    return 0;
}

tBTM_STATUS BTM_ReadRemoteDeviceName(BD_ADDR remote_bda, tBTM_CMPL_CB *p_cb) {
    tBTM_INQ_INFO *p_cur = 0;
    tINQ_DB_ENT *p_i;

    if (btm_cb.trace_level >= 3) {
        LogMsg_6(0x000D0002, "BTM_ReadRemoteDeviceName: bd addr [%02x%02x%02x%02x%02x%02x]",
                 remote_bda[0], remote_bda[1], remote_bda[2], remote_bda[3], remote_bda[4], remote_bda[5]);
    }

    p_i = btm_inq_db_find(remote_bda);
    if (p_i != 0) {
        p_cur = &p_i->inq_info;
    }

    return btm_initiate_rem_name(remote_bda, p_cur, 1, 40, p_cb);
}

tBTM_STATUS BTM_CancelRemoteDeviceName(void) {
    tBTM_CB *p_inq = &btm_cb;
    if (p_inq->trace_level >= 3) {
        LogMsg_0(0x000D0002, "BTM_CancelRemoteDeviceName()");
    }

    if (p_inq->remname_active & 1) {
        if (btsnd_hcic_rmt_name_req_cancel(p_inq->remname_bda)) {
            return 1;
        } else {
            return 3;
        }
    } else {
        return 6;
    }
}

tBTM_INQ_INFO *BTM_InqDbRead(BD_ADDR p_bda) {
    UINT16 xx;
    tINQ_DB_ENT *p_ent = btm_cb.inq_db;

    if (btm_cb.trace_level >= 3) {
        LogMsg_6(0x000D0002, "BTM_InqDbRead: bd addr [%02x%02x%02x%02x%02x%02x]",
                 p_bda[0], p_bda[1], p_bda[2], p_bda[3], p_bda[4], p_bda[5]);
    }

    for (xx = 0; xx < 12; xx++, p_ent++) {
        if (p_ent->in_use && !memcmp(p_ent->inq_info.remote_bd_addr, p_bda, 6)) {
            return &p_ent->inq_info;
        }
    }
    return 0;
}

tBTM_INQ_INFO *BTM_InqDbFirst(void) {
    UINT16 xx;
    tINQ_DB_ENT *p_ent = btm_cb.inq_db;

    for (xx = 0; xx < 12; xx++, p_ent++) {
        if (p_ent->in_use) {
            return &p_ent->inq_info;
        }
    }
    return 0;
}

tBTM_INQ_INFO *BTM_InqDbNext(tBTM_INQ_INFO *p_cur) {
    tINQ_DB_ENT *p_ent;
    UINT16 inx;

    if (p_cur) {
        p_ent = (tINQ_DB_ENT *)((UINT8 *)p_cur - 8);
        inx = (UINT16)((p_ent - btm_cb.inq_db) + 1);
        for (p_ent = &btm_cb.inq_db[inx]; inx < 12; inx++, p_ent++) {
            if (p_ent->in_use) {
                return &p_ent->inq_info;
            }
        }
        return 0;
    } else {
        return BTM_InqDbFirst();
    }
}

tBTM_STATUS BTM_ClearInqDb(BD_ADDR p_bda) {
    if (btm_cb.inq_active != 0 || btm_cb.remname_active != 0 || btm_cb.inqfilt_active != 0) {
        return 2;
    }

    btm_clr_inq_db(p_bda);
    return 0;
}

void btm_inq_db_reset(void) {
    tBTM_REMOTE_DEV_NAME rem_name;
    UINT8 num_responses;
    UINT8 temp_inq_active;
    tBTM_STATUS status;
    tBTM_CB *p_inq = &btm_cb;

    btu_stop_timer(&p_inq->inq_timer_ent);

    if (p_inq->inq_active != 0) {
        temp_inq_active = p_inq->inq_active;
        p_inq->inq_active = 0;

        if (temp_inq_active == 1 || temp_inq_active == 2) {
            if (p_inq->p_inq_cmpl_cb) {
                num_responses = 0;
                (*p_inq->p_inq_cmpl_cb)(&num_responses);
            }
        }
    }

    if (p_inq->remname_active & 1) {
        btu_stop_timer(&p_inq->rmt_name_timer_ent);
        p_inq->remname_active = 0;
        memset(p_inq->remname_bda, 0, 6);

        if (p_inq->p_remname_cmpl_cb) {
            rem_name.status = 12;
            (*p_inq->p_remname_cmpl_cb)(&rem_name);
            p_inq->p_remname_cmpl_cb = 0;
        }
    }

    if (p_inq->inqfilt_active) {
        p_inq->inqfilt_active = 0;
        if (p_inq->p_inqfilter_cmpl_cb) {
            status = 12;
            (*p_inq->p_inqfilter_cmpl_cb)(&status);
        }
    }

    p_inq->state = 0;
    p_inq->pending_filt_complete_event = 0;
    p_inq->p_inq_results_cb = 0;
    btm_clr_inq_db(0);
    btm_clr_inq_result_flt();

    p_inq->discoverable_mode = 0;
    p_inq->connectable_mode = 0;
    p_inq->page_scan_type = 0;
    p_inq->inq_scan_type = 0;
}

void btm_inq_db_init(void) {
}

BOOLEAN btm_inq_find_bdaddr(BD_ADDR p_bda) {
    tBTM_CB *p_inq = &btm_cb;
    UINT16 num_entries;
    tINQ_BDADDR *p_db = p_inq->p_bd_db;
    UINT16 xx;

    if ((p_inq->inq_active & 4) || !p_db) {
        return 0;
    }

    num_entries = p_inq->num_bd_entries;

    for (xx = 0; xx < num_entries; xx++, p_db++) {
        if (!memcmp(p_db->bd_addr, p_bda, 6) && p_db->inq_count == p_inq->inq_counter) {
            return 1;
        }
    }

    if (xx < p_inq->max_bd_entries) {
        p_db->inq_count = p_inq->inq_counter;
        memcpy(p_db->bd_addr, p_bda, 6);
        p_inq->num_bd_entries++;
    }

    return 0;
}

tINQ_DB_ENT *btm_inq_db_new(BD_ADDR p_bda) {
    UINT16 xx;
    tINQ_DB_ENT *p_ent = btm_cb.inq_db;
    tINQ_DB_ENT *p_old = btm_cb.inq_db;
    UINT32 ot = 0xFFFFFFFF;

    for (xx = 0; xx < 12; xx++, p_ent++) {
        if (!p_ent->in_use) {
            memset(p_ent, 0, sizeof(tINQ_DB_ENT));
            memcpy(p_ent->inq_info.remote_bd_addr, p_bda, 6);
            p_ent->in_use = 1;
            return p_ent;
        }

        if (p_ent->time_of_resp < ot) {
            p_old = p_ent;
            ot = p_ent->time_of_resp;
        }
    }

    if (btm_cb.p_inq_change_cb) {
        (*btm_cb.p_inq_change_cb)(&p_old->inq_info, 0);
    }

    memset(p_old, 0, sizeof(tINQ_DB_ENT));
    memcpy(p_old->inq_info.remote_bd_addr, p_bda, 6);
    p_old->in_use = 1;
    return p_old;
}

tBTM_STATUS btm_set_inq_event_filter(UINT8 filter_cond_type, tBTM_INQ_FILT_COND *p_filt_cond) {
    UINT8 condition_length = 6;
    UINT8 condition_buf[6];
    UINT8 *p_cond = condition_buf;
    void *p_buf;

    p_buf = GKI_getpoolbuf(2);
    if (p_buf != 0) {
        switch (filter_cond_type) {
        case 1:
            memcpy(condition_buf, p_filt_cond->cod_cond.dev_class, 3);
            memcpy(&condition_buf[3], p_filt_cond->cod_cond.dev_class_mask, 3);
            break;
        case 2:
            p_cond = p_filt_cond->bdaddr_cond;
            break;
        case 0:
            condition_length = 0;
            break;
        default:
            return 5;
        }

        btm_cb.inqfilt_active = 1;
        btsnd_hcic_set_event_filter(p_buf, 1, filter_cond_type, p_cond, condition_length);
        return 1;
    }

    return 3;
}

void btm_event_filter_complete(UINT8 *p) {
    tBTM_CB *p_inq = &btm_cb;
    UINT8 hci_status;
    tBTM_STATUS status;
    const LAP *p_lap;
    tBTM_CMPL_CB *p_cb = p_inq->p_inqfilter_cmpl_cb;

    if (p_inq->pending_filt_complete_event) {
        p_inq->pending_filt_complete_event--;
        return;
    }

    if (p_inq->inqfilt_active == 1) {
        hci_status = *p;
        if (hci_status != 0) {
            if (p_inq->trace_level >= 2) {
                LogMsg_1(0x000D0001, "BTM Warning: Set Event Filter Failed (HCI returned 0x%x)", hci_status);
            }
            status = 10;
        } else {
            status = 0;
        }

        if (p_inq->state == 0) {
            p_inq->inqfilt_active = 0;
            if (p_cb) {
                (*p_cb)(&status);
            }
        } else {
            if (status != 0) {
                btm_process_inq_complete(10);
                p_inq->inqfilt_active = 0;
                p_inq->inq_active = 0;
                p_inq->state = 0;
                return;
            }

            if (p_inq->state == 1) {
                status = btm_set_inq_event_filter(p_inq->inqparms.filter_cond_type, &p_inq->inqparms.filter_cond);
                if (status == 1) {
                    p_inq->state = 2;
                } else {
                    p_inq->inqfilt_active = 0;
                    btm_process_inq_complete(10);
                }
            } else {
                p_inq->state = 3;
                p_inq->inqfilt_active = 0;
                p_inq->inqparms.max_resps = (UINT8)((p_inq->inqparms.max_resps <= 12) ? p_inq->inqparms.max_resps : 12);

                if (p_inq->inq_active & 1) {
                    p_lap = &lbl_805b7234;
                } else {
                    p_lap = &lbl_805b7230;
                }

                if (p_inq->inq_active & 4) {
                    if (!btsnd_hcic_per_inq_mode(p_inq->per_max_delay, p_inq->per_min_delay, *p_lap,
                                                 p_inq->inqparms.duration, p_inq->inqparms.max_resps)) {
                        btm_process_inq_complete(3);
                    }
                } else {
                    btm_clr_inq_result_flt();
                    p_inq->p_bd_db = (tINQ_BDADDR *)GKI_getbuf(0x708);
                    if (p_inq->p_bd_db != 0) {
                        p_inq->max_bd_entries = 150;
                        memset(p_inq->p_bd_db, 0, 0x708);
                    }
                    if (!btsnd_hcic_inquiry(*p_lap, p_inq->inqparms.duration, 0)) {
                        btm_process_inq_complete(3);
                    }
                }
            }
        }
    }
}

void btm_process_inq_results(UINT8 *p, UINT8 with_rssi) {
    tBTM_CB *p_inq = &btm_cb;
    UINT8 num_resp;
    UINT8 xx;
    BD_ADDR bda;
    tINQ_DB_ENT *p_i;
    tBTM_INQ_INFO *p_cur;
    BOOLEAN is_new = 1;
    tBTM_INQ_RESULTS_CB *p_inq_results_cb = p_inq->p_inq_results_cb;
    UINT8 page_scan_rep_mode = 0;
    UINT8 page_scan_per_mode = 0;
    UINT8 page_scan_mode = 0;
    UINT8 rssi = 0;
    DEV_CLASS dc;
    UINT16 clock_offset;

    if (!p_inq->inq_active) {
        return;
    }

    num_resp = *p++;

    for (xx = 0; xx < num_resp; xx++) {
        bda[5] = p[0];
        bda[4] = p[1];
        bda[3] = p[2];
        bda[2] = p[3];
        bda[1] = p[4];
        bda[0] = p[5];
        p += 6;

        page_scan_rep_mode = *p++;
        page_scan_per_mode = *p++;
        if (!with_rssi) {
            page_scan_mode = *p++;
        }

        dc[2] = p[0];
        dc[1] = p[1];
        dc[0] = p[2];
        p += 3;

        clock_offset = (UINT16)(p[0] + (p[1] << 8));
        p += 2;

        if (with_rssi) {
            rssi = *p++;
        }

        if (btm_inq_find_bdaddr(bda)) {
            continue;
        }

        if (p_inq->p_inq_filter_cb) {
            if (!(*p_inq->p_inq_filter_cb)(bda, dc)) {
                continue;
            }
        }

        p_i = btm_inq_db_find(bda);
        if (!p_i) {
            p_i = btm_inq_db_new(bda);
            is_new = 1;
        } else if (p_i->inq_count == p_inq->inq_counter) {
            is_new = 0;
        }

        if (is_new == 1) {
            p_cur = &p_i->inq_info;
            p_cur->page_scan_rep_mode = page_scan_rep_mode;
            p_cur->page_scan_per_mode = page_scan_per_mode;
            p_cur->page_scan_mode = page_scan_mode;
            p_cur->dev_class[0] = dc[0];
            p_cur->dev_class[1] = dc[1];
            p_cur->dev_class[2] = dc[2];
            p_cur->clock_offset = (UINT16)(clock_offset | 0x8000);

            if (with_rssi) {
                p_cur->rssi = (INT8)rssi;
            } else {
                p_cur->rssi = 0x7F;
            }

            p_i->time_of_resp = GKI_get_tick_count();
            p_i->inq_count = p_inq->inq_counter;
            p_inq->inq_cmpl_info.num_resp++;

            if (!(p_inq->inq_active & 4) && p_inq->inqparms.max_resps &&
                p_inq->inq_cmpl_info.num_resp == p_inq->inqparms.max_resps) {
                btsnd_hcic_inq_cancel();
            }

            p_cur->appl_knows_rem_name = 0;
            if (p_inq_results_cb) {
                (*p_inq_results_cb)(p_cur);
            }
            if (p_inq->p_inq_change_cb) {
                (*p_inq->p_inq_change_cb)(p_cur, 1);
            }
        }
    }
}

void btm_process_inq_complete(UINT8 status) {
    tBTM_CB *p_inq = &btm_cb;
    tBTM_CMPL_CB *p_inq_cb = p_inq->p_inq_cmpl_cb;

    if (p_inq->inq_active != 0) {
        p_inq->inq_counter++;
        { UINT8 res = 10; if (status == 0) res = 0; p_inq->inq_cmpl_info.status = res; }

        if (!(p_inq->inq_active & 4)) {
            p_inq->p_inq_results_cb = 0;
            p_inq->inq_active = 0;
            p_inq->state = 0;
            p_inq->p_inq_cmpl_cb = 0;
            btm_clr_inq_result_flt();

            if (btm_cb.trace_level >= 5) {
                LogMsg_2(0x000D0004, "BTM Inq Compl Callback: status 0x%02x, num results %d",
                         p_inq->inq_cmpl_info.status, p_inq->inq_cmpl_info.num_resp);
            }

            if (p_inq_cb) {
                (*p_inq_cb)(&p_inq->inq_cmpl_info);
            }
        }
    }
}

tBTM_STATUS btm_initiate_rem_name(BD_ADDR remote_bda, tBTM_INQ_INFO *p_cur, UINT8 origin, UINT32 timeout, tBTM_CMPL_CB *p_cb) {
    tBTM_CB *p_inq = &btm_cb;
    BOOLEAN send_cmd = 1;
    BOOLEAN cmd_ok = 1;
    tBTM_STATUS status = 1;

    if (!BTM_IsDeviceUp()) {
        return 6;
    }

    if (!(p_inq->remname_active & origin)) {
        if (origin == 1) {
            if (p_inq->remname_active) {
                if (!memcmp(remote_bda, p_inq->remname_bda, 6)) {
                    send_cmd = 0;
                } else {
                    return 2;
                }
            }
            p_inq->p_remname_cmpl_cb = p_cb;
        } else if (p_inq->remname_active) {
            return 2;
        }

        if (send_cmd) {
            memcpy(p_inq->remname_bda, remote_bda, 6);
            btu_start_timer(&p_inq->rmt_name_timer_ent, 10, timeout);

            if (p_cur) {
                cmd_ok = btsnd_hcic_rmt_name_req(remote_bda, p_cur->page_scan_rep_mode,
                                                 p_cur->page_scan_mode, (UINT16)(p_cur->clock_offset | 0x8000));
            } else {
                cmd_ok = btsnd_hcic_rmt_name_req(remote_bda, 1, 0, 0);
            }
        }

        if (cmd_ok) {
            p_inq->remname_active |= origin;
        } else {
            status = 3;
        }
    } else {
        status = 2;
    }

    return status;
}

void btm_process_remote_name(BD_ADDR bda, UINT8 *name, UINT16 evt_len, UINT8 hci_status) {
    tBTM_CB *p_inq = &btm_cb;
    tBTM_REMOTE_DEV_NAME rem_name;
    tBTM_CMPL_CB *p_cb = p_inq->p_remname_cmpl_cb;
    UINT8 *p_n1;
    UINT16 temp_evt_len;
    UINT8 remname_active = p_inq->remname_active;

    (void)bda;

    btu_stop_timer(&p_inq->rmt_name_timer_ent);
    p_inq->remname_active = 0;

    if (hci_status == 0) {
        rem_name.length = (UINT16)((evt_len < 248) ? evt_len : 248);
        rem_name.status = 0;
        p_n1 = rem_name.remote_bd_name;
        temp_evt_len = rem_name.length;

        while (temp_evt_len > 0) {
            *p_n1++ = *name++;
            temp_evt_len--;
        }
    } else {
        rem_name.status = 9;
        rem_name.length = 0;
        rem_name.remote_bd_name[0] = 0;
    }

    memset(p_inq->remname_bda, 0, 6);

    if (remname_active & 1) {
        p_inq->p_remname_cmpl_cb = 0;
        if (p_cb) {
            (*p_cb)(&rem_name);
        }
    }
}

void btm_inq_rmt_name_failed(void) {
    btm_process_remote_name(0, 0, 0, 0x1F);
    btm_sec_rmt_name_request_complete(0, 0, 0x1F);
}
