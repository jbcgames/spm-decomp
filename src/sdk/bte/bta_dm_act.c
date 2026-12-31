typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef int INT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];
typedef UINT8 DEV_CLASS[3];
typedef UINT8 LINK_KEY[16];

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct _tle {
    struct _tle *p_next;
    struct _tle *p_prev;
    void (*p_cback)(struct _tle *);
    INT32 ticks;
    UINT32 param;
    UINT16 event;
    UINT16 in_use;
} TIMER_LIST_ENT;

typedef struct {
    BD_ADDR bd_addr;
    UINT8 conn_state;
    UINT8 pref_role;
    u8 pad0[3];
} tBTA_DM_PEER_DEVICE;

typedef void tBTA_DM_SEC_CBACK(UINT8 event, void *p_data);
typedef void tBTA_DM_SEARCH_CBACK(UINT8 event, void *p_data);

typedef struct {
    tBTA_DM_PEER_DEVICE peer_device[7];
    UINT8 count;
    u8 pad0[2];
    tBTA_DM_SEC_CBACK *p_sec_cback;
    TIMER_LIST_ENT signal_strength_timer;
    UINT8 signal_strength_mask;
    u8 pad1[3];
    UINT16 signal_strength_period;
    BOOLEAN disabling;
    u8 pad2;
    TIMER_LIST_ENT disable_timer;
    u8 pad3[0xF8 - (0x74 + 0x18)];
    BD_ADDR pin_bd_addr;
    DEV_CLASS pin_dev_class;
    BOOLEAN keep_acl_on_shut_down;
} tBTA_DM_CB;

typedef struct {
    u8 pad0[2];
    BD_ADDR remote_bd_addr;
    DEV_CLASS dev_class;
    u8 pad1[3];
    UINT8 rssi;
    u8 pad2;
    BOOLEAN appl_knows_rem_name;
} tBTM_INQ_INFO;

typedef struct {
    tBTA_DM_SEARCH_CBACK *p_search_cback;
    tBTM_INQ_INFO *p_btm_inq_info;
    UINT32 services;
    UINT32 services_to_search;
    UINT32 services_found;
    void *p_sdp_db;
    u8 pad0[2];
    BD_ADDR peer_bdaddr;
    char peer_name[32];
    TIMER_LIST_ENT search_timer;
    TIMER_LIST_ENT rmt_name_timer;
    UINT8 service_index;
    u8 pad1[3];
    BT_HDR *p_search_queue;
    BOOLEAN wait_disc;
    BOOLEAN sdp_results;
    u8 pad2[2];
} tBTA_DM_SEARCH_CB;

typedef struct {
    BD_ADDR bd_addr;
    UINT8 id;
    UINT8 app_id;
    UINT8 state;
} tBTA_DM_COMPRESS_ENTRY;

typedef struct {
    UINT8 count;
    tBTA_DM_COMPRESS_ENTRY conn_srvc[5];
} tBTA_DM_CONNECTED_SRVCS;

typedef struct {
    DEV_CLASS dev_class;
    u8 pad0;
    UINT16 link_policy;
    UINT16 page_timeout;
    UINT16 link_super_tout;
} tBTA_DM_CFG;

typedef struct {
    UINT8 id;
    UINT8 app_id;
    UINT8 cfg;
} tBTA_DM_RM_ENTRY;

typedef struct {
    u8 pad0[0x64C];
    UINT16 page_timeout;
} tBTM_CB;

typedef struct {
    u8 pad0[0x7E];
    UINT8 is_resetting;
} tBTA_SYS_RESET_CB;

typedef struct {
    BT_HDR hdr;
    tBTA_DM_SEC_CBACK *p_sec_cback;
} tBTA_DM_API_ENABLE;

typedef struct {
    BT_HDR hdr;
    char name[32];
} tBTA_DM_API_SET_NAME;

typedef struct {
    BT_HDR hdr;
    UINT8 disc_mode;
    UINT8 conn_mode;
} tBTA_DM_API_SET_VISIBILITY;

typedef struct {
    BT_HDR hdr;
    BD_ADDR bd_addr;
    UINT8 pin_len;
    UINT8 p_pin[16];
} tBTA_DM_API_BOND;

typedef struct {
    BT_HDR hdr;
    BD_ADDR bd_addr;
    BOOLEAN accept;
    UINT8 pin_len;
    UINT8 p_pin[16];
} tBTA_DM_API_PIN_REPLY;

typedef struct {
    BT_HDR hdr;
    BD_ADDR bd_addr;
    UINT8 trusted_mask;
    UINT8 response;
} tBTA_DM_API_AUTH_REPLY;

typedef struct {
    BT_HDR hdr;
    u8 inq_params[12];
    UINT32 services;
    tBTA_DM_SEARCH_CBACK *p_cback;
} tBTA_DM_API_SEARCH;

typedef struct {
    BT_HDR hdr;
    BD_ADDR bd_addr;
    u8 pad0[2];
    UINT32 services;
    tBTA_DM_SEARCH_CBACK *p_cback;
} tBTA_DM_API_DISCOVER;

typedef struct {
    BT_HDR hdr;
    UINT8 num_resps;
} tBTA_DM_INQ_CMPL;

typedef struct {
    BT_HDR hdr;
    BD_ADDR bd_addr;
    char bd_name[250];
    UINT32 services;
    UINT8 result;
    u8 pad0[3];
} tBTA_DM_DISC_RESULT;

typedef struct {
    BT_HDR hdr;
    UINT16 sdp_result;
} tBTA_DM_SDP_RESULT;

typedef struct {
    BT_HDR hdr;
    UINT8 mask;
    u8 pad0;
    UINT16 period;
    BOOLEAN start;
} tBTA_DM_API_SIG_STRENGTH;

typedef struct {
    BT_HDR hdr;
    u8 pad0[2];
    BOOLEAN is_new;
    BD_ADDR bd_addr;
    u8 pad1;
} tBTA_DM_ACL_CHANGE;

typedef struct {
    BT_HDR hdr;
    BOOLEAN keep_acl;
} tBTA_DM_API_KEEP_ACL;

typedef union {
    BT_HDR hdr;
    tBTA_DM_API_ENABLE enable;
    tBTA_DM_API_SET_NAME set_name;
    tBTA_DM_API_SET_VISIBILITY set_visibility;
    tBTA_DM_API_BOND bond;
    tBTA_DM_API_PIN_REPLY pin_reply;
    tBTA_DM_API_AUTH_REPLY auth_reply;
    tBTA_DM_API_SEARCH search;
    tBTA_DM_API_DISCOVER discover;
    tBTA_DM_INQ_CMPL inq_cmpl;
    tBTA_DM_DISC_RESULT disc_result;
    tBTA_DM_SDP_RESULT sdp_event;
    tBTA_DM_API_SIG_STRENGTH sig_strength;
    tBTA_DM_ACL_CHANGE acl_change;
} tBTA_DM_MSG;

typedef struct {
    BD_ADDR bd_addr;
    DEV_CLASS dev_class;
    UINT8 rssi;
    BOOLEAN remt_name_not_required;
    u8 pad0[0x108 - 0x0B];
} tBTA_DM_INQ_RES;

typedef struct {
    BD_ADDR bd_addr;
    char bd_name[250];
    UINT32 services;
    UINT8 result;
    u8 pad0[3];
} tBTA_DM_DISC_RES;

typedef struct {
    UINT8 num_resps;
} tBTA_DM_INQ_CMPL_EVT;

typedef union {
    tBTA_DM_INQ_RES inq_res;
    tBTA_DM_INQ_CMPL_EVT inq_cmpl;
    tBTA_DM_DISC_RES disc_res;
} tBTA_DM_SEARCH;

typedef struct {
    BD_ADDR bd_addr;
    char bd_name[248];
    UINT8 service;
    u8 pad0[0x110 - 0xFF];
} tBTA_DM_AUTHORIZE;

typedef struct {
    BD_ADDR bd_addr;
    char bd_name[248];
    DEV_CLASS dev_class;
    u8 pad0[0x110 - 0x101];
} tBTA_DM_PIN_REQ;

typedef struct {
    BD_ADDR bd_addr;
    char bd_name[248];
    BOOLEAN key_present;
    LINK_KEY key;
    BOOLEAN success;
} tBTA_DM_AUTH_CMPL;

typedef struct {
    BD_ADDR bd_addr;
    UINT8 reason;
    u8 pad0[0x110 - 0x07];
} tBTA_DM_LINK_EVT;

typedef struct {
    BD_ADDR bd_addr;
    UINT8 mask;
    UINT8 rssi_value;
    UINT8 link_quality_value;
} tBTA_DM_SIG_STRENGTH;

typedef struct {
    UINT16 status;
    UINT16 length;
    char remote_bd_name[248];
} tBTM_REMOTE_DEV_NAME;

typedef struct {
    UINT8 status;
    UINT8 num_resp;
} tBTM_INQUIRY_CMPL;

typedef struct {
    UINT8 status;
    u8 pad0;
    UINT8 val;
    BD_ADDR rem_bda;
} tBTM_RSSI_RESULTS;

typedef struct {
    UINT16 len;
    u8 pad0[2];
    UINT16 uuid16;
    u8 pad1[14];
} tSDP_UUID;

extern tBTA_DM_CB bta_dm_cb;
extern tBTA_DM_SEARCH_CB lbl_80599e38;
extern tBTA_DM_CONNECTED_SRVCS lbl_80599fb8;
extern tBTA_DM_COMPRESS_ENTRY lbl_80599e08[5];
extern tBTA_DM_CFG lbl_803f2d98;
extern u8 lbl_803f2ec8[16];
extern UINT16 lbl_803f2e38[24];
extern UINT32 bta_service_id_to_btm_srv_id_lkup_tbl[24];
extern BD_ADDR lbl_805b7248;
extern tBTA_DM_RM_ENTRY *lbl_805ae52c;
extern tBTA_DM_RM_ENTRY *lbl_805ae528;
extern tBTM_CB btm_cb;
extern tBTA_SYS_RESET_CB lbl_80599d78;
extern UINT8 appl_trace_level;

extern void *memset(void *s, int c, unsigned long n);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern char *strncpy(char *dst, const char *src, unsigned long n);
extern void bdcpy(BD_ADDR a, const BD_ADDR b);
extern int bdcmp(const BD_ADDR a, const BD_ADDR b);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_3(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3);
extern void *GKI_getbuf(UINT16 size);
extern void *GKI_getpoolbuf(UINT8 pool_id);
extern void GKI_freebuf(void *p_buf);
extern void bta_sys_sendmsg(void *p_msg);
extern void bta_sys_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, INT32 timeout);
extern void bta_sys_stop_timer(TIMER_LIST_ENT *p_tle);
extern void bta_sys_disable(void);
extern void bta_sys_rm_register(void *p_cback);
extern void bta_sys_compress_register(void *p_cback);
extern void bta_dm_init_pm(void);
extern void bta_dm_disable_pm(void);
extern void BTM_SetDeviceClass(DEV_CLASS dev_class);
extern void BTM_SecRegister(void *p_cb_info);
extern void BTM_SetDefaultLinkSuperTout(UINT16 timeout);
extern void BTM_WritePageTimeout(UINT16 timeout);
extern void BTM_SetDefaultLinkPolicy(UINT16 settings);
extern void BTM_AclRegisterForChanges(void *p_cb);
extern void BTM_ReadLocalDeviceAddr(void *p_cb);
extern void L2CA_RegisterCompression(void *p_cb, UINT8 mode);
extern void WBT_ExtCreateRecord(void);
extern void L2CA_SetIdleTimeoutByBdAddr(BD_ADDR bd_addr, UINT16 timeout);
extern void L2CA_SetIdleTimeout(UINT16 cid, UINT16 timeout, BOOLEAN is_global);
extern void BTM_SetDiscoverability(UINT16 inq_mode, UINT16 window, UINT16 interval);
extern void BTM_SetConnectability(UINT16 page_mode, UINT16 window, UINT16 interval);
extern UINT16 BTM_GetNumAclLinks(void);
extern void btm_remove_acl(BD_ADDR bd_addr);
extern void BTM_SetLocalDeviceName(char *p_name);
extern UINT32 *btm_read_trusted_mask(BD_ADDR bd_addr);
extern void BTM_SecBond(BD_ADDR bd_addr, UINT8 pin_len, UINT8 *p_pin, UINT32 trusted_mask[]);
extern void BTM_PINCodeReply(BD_ADDR bd_addr, UINT8 res, UINT8 pin_len, UINT8 *p_pin, UINT32 trusted_mask[]);
extern void BTM_DeviceAuthorized(BD_ADDR bd_addr, UINT8 res, UINT32 trusted_mask[]);
extern void BTM_ClearInqDb(BD_ADDR *p_bda);
extern void BTM_StartInquiry(void *p_inqparms, void *p_results_cb, void *p_cmpl_cb);
extern UINT16 BTM_IsInquiryActive(void);
extern void BTM_CancelInquiry(void);
extern void BTM_CancelRemoteDeviceName(void);
extern void BTM_SecAddRmtNameNotifyCallback(void *p_callback);
extern void BTM_SecDeleteRmtNameNotifyCallback(void *p_callback);
extern UINT8 BTM_ReadRemoteDeviceName(BD_ADDR remote_bda, void *p_cb);
extern tBTM_INQ_INFO *BTM_InqDbFirst(void);
extern tBTM_INQ_INFO *BTM_InqDbNext(tBTM_INQ_INFO *p_cur);
extern tBTM_INQ_INFO *BTM_InqDbRead(BD_ADDR p_bda);
extern BOOLEAN BTM_IsAclConnectionUp(BD_ADDR remote_bda);
extern void *SDP_FindServiceInDb(void *p_db, UINT16 service_uuid, void *p_start_rec);
extern void *SDP_FindAttributeInRec(void *p_rec, UINT16 attr_id);
extern char *BTM_SecReadDevName(BD_ADDR bd_addr);
extern void SDP_InitDiscoveryDb(void *p_db, UINT32 len, UINT16 num_uuid, tSDP_UUID *p_uuid_list,
                                UINT16 num_attr, UINT16 *p_attr_list);
extern BOOLEAN SDP_ServiceSearchAttributeRequest(BD_ADDR p_bd_addr, void *p_db, void *p_cb);
extern void BTM_ReadRSSI(BD_ADDR remote_bda, void *p_cb);
extern void BTM_ReadLinkQuality(BD_ADDR remote_bda, void *p_cb);
extern UINT8 btm_get_acl_disc_reason_code(void);
extern BOOLEAN bta_dm_co_get_compress_memory(UINT8 id, UINT8 **memory_p, UINT32 *memory_size);
extern void btsnd_hcic_write_scan_enable(void *p_buf, UINT8 flag);
extern void BTM_SendHciReset(void *p_cb);

void bta_dm_enable(tBTA_DM_MSG *p_data);
void bta_dm_disable(tBTA_DM_MSG *p_data);
void bta_dm_disable_timer_cback(TIMER_LIST_ENT *p_tle);
void bta_dm_set_dev_name(tBTA_DM_MSG *p_data);
void bta_dm_set_visibility(tBTA_DM_MSG *p_data);
void bta_dm_bond(tBTA_DM_MSG *p_data);
void bta_dm_pin_reply(tBTA_DM_MSG *p_data);
void bta_dm_auth_reply(tBTA_DM_MSG *p_data);
void bta_dm_search_start(tBTA_DM_MSG *p_data);
void bta_dm_search_cancel(void);
void bta_dm_discover(tBTA_DM_MSG *p_data);
void bta_dm_inq_cmpl(tBTA_DM_MSG *p_data);
void bta_dm_rmt_name(tBTA_DM_MSG *p_data);
void bta_dm_disc_rmt_name(tBTA_DM_MSG *p_data);
void bta_dm_sdp_result(tBTA_DM_MSG *p_data);
void bta_dm_search_cmpl(void);
void bta_dm_disc_result(tBTA_DM_MSG *p_data);
void bta_dm_search_result(tBTA_DM_MSG *p_data);
void bta_dm_search_timer_cback(TIMER_LIST_ENT *p_tle);
void bta_dm_free_sdp_db(void);
void bta_dm_queue_search(tBTA_DM_MSG *p_data);
void bta_dm_queue_disc(tBTA_DM_MSG *p_data);
void bta_dm_search_clear_queue(void);
void bta_dm_search_cancel_cmpl(void);
void bta_dm_search_cancel_transac_cmpl(void);
void func_802a3f14(void);
void bta_dm_find_services(BD_ADDR bd_addr);
void bta_dm_discover_next_device(void);
void bta_dm_sdp_callback(UINT16 sdp_status);
void bta_dm_inq_results_cb(tBTM_INQ_INFO *p_inq);
void bta_dm_inq_cmpl_cb(void *p_result);
void bta_dm_service_search_remname_cback(BD_ADDR bd_addr, DEV_CLASS dc, char *bd_name);
void bta_dm_remname_cback(tBTM_REMOTE_DEV_NAME *p_remote_name);
void bta_dm_disc_remname_cback(tBTM_REMOTE_DEV_NAME *p_remote_name);
void bta_dm_cancel_rmt_name(void);
UINT8 bta_dm_authorize_cback(BD_ADDR bd_addr, DEV_CLASS dev_class, char *bd_name, UINT8 *service_name,
                             UINT8 service_id, BOOLEAN is_originator);
void bta_dm_pinname_cback(void *p_data);
UINT8 bta_dm_pin_cback(BD_ADDR bd_addr, DEV_CLASS dev_class, UINT8 *bd_name);
UINT8 bta_dm_link_key_request_cback(BD_ADDR bd_addr, LINK_KEY key);
UINT8 bta_dm_new_link_key_cback(BD_ADDR bd_addr, DEV_CLASS dev_class, char *bd_name, LINK_KEY key,
                                UINT8 key_type);
UINT8 bta_dm_authentication_complete_cback(BD_ADDR bd_addr, DEV_CLASS dev_class, char *bd_name,
                                           int result);
void bta_dm_local_addr_cback(BD_ADDR bd_addr);
void bta_dm_signal_strength(tBTA_DM_MSG *p_data);
void bta_dm_signal_strength_timer_cback(TIMER_LIST_ENT *p_tle);
void bta_dm_acl_change_cback(BD_ADDR p_bda, DEV_CLASS p_dc, char *p_bdn, UINT8 *features,
                             BOOLEAN is_new);
void bta_dm_acl_change(tBTA_DM_MSG *p_data);
void bta_dm_disable_conn_down_timer_cback(TIMER_LIST_ENT *p_tle);
void bta_dm_rssi_cback(tBTM_RSSI_RESULTS *p_result);
void bta_dm_link_quality_cback(tBTM_RSSI_RESULTS *p_result);
BOOLEAN bta_dm_l2cap_server_compress_cback(BD_ADDR peer_addr, UINT8 a2, UINT8 a3, UINT8 a4, UINT8 a5,
                                           UINT8 a6, UINT8 a7, UINT8 **memory_p, UINT32 *memory_size);
void bta_dm_compress_cback(UINT8 status, UINT8 id, UINT8 app_id, BD_ADDR peer_addr);
void bta_dm_rm_cback(UINT8 status, UINT8 id, UINT8 app_id, BD_ADDR peer_addr);
void bta_dm_keep_acl(tBTA_DM_MSG *p_data);
void bta_dm_immediate_disable(void);
void bta_dm_reset_complete(void);
void bta_dm_send_hci_reset(void);

void bta_dm_enable(tBTA_DM_MSG *p_data) {
    DEV_CLASS dev_class;

    memset(&lbl_80599e38, 0, sizeof(tBTA_DM_SEARCH_CB));
    memset(&lbl_80599fb8, 0, sizeof(tBTA_DM_CONNECTED_SRVCS));

    memcpy(dev_class, lbl_803f2d98.dev_class, sizeof(DEV_CLASS));
    BTM_SetDeviceClass(dev_class);

    bta_dm_cb.p_sec_cback = p_data->enable.p_sec_cback;
    BTM_SecRegister(lbl_803f2ec8);

    BTM_SetDefaultLinkSuperTout(lbl_803f2d98.link_super_tout);
    BTM_WritePageTimeout(lbl_803f2d98.page_timeout);
    BTM_SetDefaultLinkPolicy(lbl_803f2d98.link_policy);

    BTM_AclRegisterForChanges(bta_dm_acl_change_cback);
    BTM_ReadLocalDeviceAddr(bta_dm_local_addr_cback);

    bta_sys_rm_register(bta_dm_rm_cback);
    bta_sys_compress_register(bta_dm_compress_cback);
    bta_dm_init_pm();

    memset(lbl_80599e08, 0, sizeof(lbl_80599e08));
    bta_sys_compress_register(bta_dm_compress_cback);
    L2CA_RegisterCompression(bta_dm_l2cap_server_compress_cback, 0);

    WBT_ExtCreateRecord();
}

void bta_dm_disable(tBTA_DM_MSG *p_data) {
    (void)p_data;

    L2CA_SetIdleTimeoutByBdAddr(lbl_805b7248, 0);
    bta_sys_disable();

    BTM_SetDiscoverability(0, 0, 0);
    BTM_SetConnectability(0, 0, 0);

    bta_dm_disable_pm();

    if (BTM_GetNumAclLinks() == 0) {
        bta_dm_cb.disable_timer.p_cback = bta_dm_disable_conn_down_timer_cback;
        bta_sys_start_timer(&bta_dm_cb.disable_timer, 0, 1000);
    } else {
        bta_dm_cb.disabling = TRUE;
        bta_dm_cb.disable_timer.p_cback = bta_dm_disable_timer_cback;
        bta_sys_start_timer(&bta_dm_cb.disable_timer, 0, 5000);
    }
}

void bta_dm_disable_timer_cback(TIMER_LIST_ENT *p_tle) {
    UINT8 i;

    (void)p_tle;

    if (appl_trace_level >= 4) {
        LogMsg_0(0x00000503, " bta_dm_disable_timer_cback  ");
    }

    if (BTM_GetNumAclLinks() && !bta_dm_cb.keep_acl_on_shut_down) {
        for (i = 0; i < bta_dm_cb.count; i++) {
            btm_remove_acl(bta_dm_cb.peer_device[i].bd_addr);
        }
    } else {
        bta_dm_cb.disabling = FALSE;
        (*bta_dm_cb.p_sec_cback)(1, NULL);
    }
}

void bta_dm_set_dev_name(tBTA_DM_MSG *p_data) {
    BTM_SetLocalDeviceName(p_data->set_name.name);
}

void bta_dm_set_visibility(tBTA_DM_MSG *p_data) {
    BTM_SetDiscoverability(p_data->set_visibility.disc_mode, 0, 0);
    BTM_SetConnectability(p_data->set_visibility.conn_mode, 0, 0);
}

void bta_dm_bond(tBTA_DM_MSG *p_data) {
    UINT32 trusted_mask[2];
    UINT32 *current_trusted_mask;

    current_trusted_mask = btm_read_trusted_mask(p_data->bond.bd_addr);
    if (current_trusted_mask) {
        memcpy(trusted_mask, current_trusted_mask, sizeof(trusted_mask));
    } else {
        memset(trusted_mask, 0, sizeof(trusted_mask));
    }

    BTM_SecBond(p_data->bond.bd_addr, p_data->bond.pin_len, p_data->bond.p_pin, trusted_mask);
}

void bta_dm_pin_reply(tBTA_DM_MSG *p_data) {
    UINT32 trusted_mask[2];
    UINT32 *current_trusted_mask;

    current_trusted_mask = btm_read_trusted_mask(p_data->pin_reply.bd_addr);
    if (current_trusted_mask) {
        memcpy(trusted_mask, current_trusted_mask, sizeof(trusted_mask));
    } else {
        memset(trusted_mask, 0, sizeof(trusted_mask));
    }

    if (p_data->pin_reply.accept) {
        BTM_PINCodeReply(p_data->pin_reply.bd_addr, 0, p_data->pin_reply.pin_len,
                         p_data->pin_reply.p_pin, trusted_mask);
    } else {
        BTM_PINCodeReply(p_data->pin_reply.bd_addr, 11, 0, NULL, trusted_mask);
    }
}

void bta_dm_auth_reply(tBTA_DM_MSG *p_data) {
    UINT32 trusted_mask[2];
    UINT32 *current_trusted_mask;

    current_trusted_mask = btm_read_trusted_mask(p_data->auth_reply.bd_addr);
    if (current_trusted_mask) {
        memcpy(trusted_mask, current_trusted_mask, sizeof(trusted_mask));
    } else {
        memset(trusted_mask, 0, sizeof(trusted_mask));
    }

    if (p_data->auth_reply.response != 2) {
        if (p_data->auth_reply.response == 0 && p_data->auth_reply.trusted_mask <= 0x17) {
            UINT32 btm_srv = bta_service_id_to_btm_srv_id_lkup_tbl[p_data->auth_reply.trusted_mask];
            UINT8 index = (UINT8)(btm_srv / 32);
            trusted_mask[index] |= (UINT32)(1 << (btm_srv - (UINT32)(index * 32)));
        }
        BTM_DeviceAuthorized(p_data->auth_reply.bd_addr, 0, trusted_mask);
    } else {
        BTM_DeviceAuthorized(p_data->auth_reply.bd_addr, 11, trusted_mask);
    }
}

void bta_dm_search_start(tBTA_DM_MSG *p_data) {
    BTM_ClearInqDb(NULL);
    lbl_80599e38.p_search_cback = p_data->search.p_cback;
    lbl_80599e38.services = p_data->search.services;
    BTM_StartInquiry(p_data->search.inq_params, bta_dm_inq_results_cb, bta_dm_inq_cmpl_cb);
}

void bta_dm_search_cancel(void) {
    BT_HDR *p_msg;

    BTM_ClearInqDb(NULL);

    if (BTM_IsInquiryActive()) {
        BTM_CancelInquiry();
        (*lbl_80599e38.p_search_cback)(4, NULL);

        if ((p_msg = (BT_HDR *)GKI_getbuf(0x110)) != NULL) {
            p_msg->event = 0x207;
            bta_sys_sendmsg(p_msg);
        }
    } else if (!lbl_80599e38.services) {
        BTM_CancelRemoteDeviceName();
    }
}

void bta_dm_discover(tBTA_DM_MSG *p_data) {
    tBTA_DM_DISC_RESULT *p_msg;

    lbl_80599e38.p_search_cback = p_data->discover.p_cback;
    lbl_80599e38.services = p_data->discover.services;
    lbl_80599e38.services_to_search = lbl_80599e38.services;
    lbl_80599e38.service_index = 0;
    lbl_80599e38.services_found = 0;
    lbl_80599e38.peer_name[0] = 0;

    BTM_SecAddRmtNameNotifyCallback(bta_dm_service_search_remname_cback);

    bdcpy(lbl_80599e38.peer_bdaddr, p_data->discover.bd_addr);

    if (lbl_80599e38.services) {
        bta_dm_find_services(lbl_80599e38.peer_bdaddr);
    } else {
        if (btm_cb.page_timeout < 30000) {
            bta_sys_start_timer(&lbl_80599e38.rmt_name_timer, 0x205, btm_cb.page_timeout + 100);
        }
        if (BTM_ReadRemoteDeviceName(lbl_80599e38.peer_bdaddr, bta_dm_disc_remname_cback) != 1) {
            bta_sys_stop_timer(&lbl_80599e38.rmt_name_timer);
            if ((p_msg = (tBTA_DM_DISC_RESULT *)GKI_getbuf(0x110)) != NULL) {
                bdcpy(p_msg->bd_addr, lbl_80599e38.peer_bdaddr);
                p_msg->bd_name[0] = 0;
                p_msg->hdr.event = 0x204;
                bta_sys_sendmsg(p_msg);
            }
        }
    }
}

void bta_dm_inq_cmpl(tBTA_DM_MSG *p_data) {
    tBTA_DM_SEARCH inq_cmpl;
    tBTA_DM_SEARCH data;
    UINT8 *p_bda;
    tBTA_DM_DISC_RESULT *p_msg;
    BOOLEAN send_cmpl = TRUE;

    if ((lbl_80599e38.p_btm_inq_info = BTM_InqDbFirst()) != NULL) {
        send_cmpl = FALSE;
        if (lbl_80599e38.services) {
            if (BTM_IsAclConnectionUp(lbl_80599e38.p_btm_inq_info->remote_bd_addr)) {
                lbl_80599e38.wait_disc = FALSE;
            } else {
                lbl_80599e38.wait_disc = TRUE;
            }

            lbl_80599e38.sdp_results = FALSE;
            BTM_SecAddRmtNameNotifyCallback(bta_dm_service_search_remname_cback);

            lbl_80599e38.service_index = 0;
            lbl_80599e38.services_found = 0;
            lbl_80599e38.services_to_search = lbl_80599e38.services;
            lbl_80599e38.peer_name[0] = 0;
            bdcpy(lbl_80599e38.peer_bdaddr, lbl_80599e38.p_btm_inq_info->remote_bd_addr);
            bta_dm_find_services(lbl_80599e38.p_btm_inq_info->remote_bd_addr);
        } else {
            send_cmpl = TRUE;
            while (lbl_80599e38.p_btm_inq_info != NULL) {
                if (lbl_80599e38.p_btm_inq_info->appl_knows_rem_name) {
                    bdcpy(data.disc_res.bd_addr, lbl_80599e38.p_btm_inq_info->remote_bd_addr);
                    data.disc_res.bd_name[0] = 0;
                    data.disc_res.services = 0;
                    (*lbl_80599e38.p_search_cback)(2, &data);
                } else {
                    if (btm_cb.page_timeout < 30000) {
                        bta_sys_start_timer(&lbl_80599e38.rmt_name_timer, 0x205,
                                            btm_cb.page_timeout + 100);
                    }
                    if (BTM_ReadRemoteDeviceName(lbl_80599e38.p_btm_inq_info->remote_bd_addr,
                                                 bta_dm_remname_cback) != 1) {
                        bta_sys_stop_timer(&lbl_80599e38.rmt_name_timer);
                        p_bda = lbl_80599e38.p_btm_inq_info->remote_bd_addr;
                        if ((p_msg = (tBTA_DM_DISC_RESULT *)GKI_getbuf(0x110)) != NULL) {
                            bdcpy(p_msg->bd_addr, p_bda);
                            p_msg->bd_name[0] = 0;
                            p_msg->hdr.event = 0x204;
                            bta_sys_sendmsg(p_msg);
                        }
                    }
                    send_cmpl = FALSE;
                    break;
                }
                lbl_80599e38.p_btm_inq_info = BTM_InqDbNext(lbl_80599e38.p_btm_inq_info);
            }
        }
    }

    if (send_cmpl) {
        lbl_80599e38.services = 0;
        if ((p_msg = (tBTA_DM_DISC_RESULT *)GKI_getbuf(0x110)) != NULL) {
            p_msg->hdr.event = 0x207;
            bta_sys_sendmsg(p_msg);
        }
    }

    inq_cmpl.inq_cmpl.num_resps = p_data->inq_cmpl.num_resps;
    (*lbl_80599e38.p_search_cback)(1, &inq_cmpl);
}

void bta_dm_rmt_name(tBTA_DM_MSG *p_data) {
    tBTA_DM_SEARCH data;
    UINT8 *p_bda;
    tBTA_DM_DISC_RESULT *p_msg;
    BOOLEAN send_cmpl = TRUE;

    while ((lbl_80599e38.p_btm_inq_info = BTM_InqDbNext(lbl_80599e38.p_btm_inq_info)) != NULL) {
        if (lbl_80599e38.p_btm_inq_info->appl_knows_rem_name) {
            bdcpy(data.disc_res.bd_addr, lbl_80599e38.p_btm_inq_info->remote_bd_addr);
            data.disc_res.bd_name[0] = 0;
            data.disc_res.services = 0;
            (*lbl_80599e38.p_search_cback)(2, &data);
        } else {
            if (btm_cb.page_timeout < 30000) {
                bta_sys_start_timer(&lbl_80599e38.rmt_name_timer, 0x205, btm_cb.page_timeout + 100);
            }
            if (BTM_ReadRemoteDeviceName(lbl_80599e38.p_btm_inq_info->remote_bd_addr,
                                         bta_dm_remname_cback) != 1) {
                bta_sys_stop_timer(&lbl_80599e38.rmt_name_timer);
                p_bda = lbl_80599e38.p_btm_inq_info->remote_bd_addr;
                if ((p_msg = (tBTA_DM_DISC_RESULT *)GKI_getbuf(0x110)) != NULL) {
                    bdcpy(p_msg->bd_addr, p_bda);
                    p_msg->bd_name[0] = 0;
                    p_msg->hdr.event = 0x204;
                    bta_sys_sendmsg(p_msg);
                }
            }
            send_cmpl = FALSE;
            break;
        }
    }

    if (send_cmpl) {
        if ((p_msg = (tBTA_DM_DISC_RESULT *)GKI_getbuf(0x110)) != NULL) {
            p_msg->hdr.event = 0x207;
            bta_sys_sendmsg(p_msg);
        }
    }

    (*lbl_80599e38.p_search_cback)(2, &p_data->disc_result.bd_addr);
}

void bta_dm_disc_rmt_name(tBTA_DM_MSG *p_data) {
    BT_HDR *p_msg;

    if ((p_msg = (BT_HDR *)GKI_getbuf(0x110)) != NULL) {
        p_msg->event = 0x207;
        bta_sys_sendmsg(p_msg);
    }

    p_data->disc_result.services = 0;
    (*lbl_80599e38.p_search_cback)(2, &p_data->disc_result.bd_addr);
}

void bta_dm_sdp_result(tBTA_DM_MSG *p_data) {
    void *p_sdp_rec = NULL;
    BOOLEAN service_found = FALSE;
    tBTA_DM_DISC_RESULT *p_msg;
    UINT16 service;

    if (p_data->sdp_event.sdp_result == 0 || p_data->sdp_event.sdp_result == 0xFFF0 ||
        p_data->sdp_event.sdp_result == 0xFFF4) {
        service = lbl_803f2e38[lbl_80599e38.service_index - 1];

        if (p_data->sdp_event.sdp_result == 0xFFF4 ||
            (p_sdp_rec = SDP_FindServiceInDb(lbl_80599e38.p_sdp_db, service, NULL)) != NULL) {
            if (service == 0x1200) {
                if (p_sdp_rec != NULL && SDP_FindAttributeInRec(p_sdp_rec, 0x8001) != NULL) {
                    service_found = TRUE;
                }
            } else {
                service_found = TRUE;
            }

            if (service_found) {
                lbl_80599e38.services_found |= (UINT32)(1 << (lbl_80599e38.service_index - 1));
            }
        }

        GKI_freebuf(lbl_80599e38.p_sdp_db);
        lbl_80599e38.p_sdp_db = NULL;

        if (lbl_80599e38.services_to_search) {
            bta_dm_find_services(lbl_80599e38.peer_bdaddr);
        } else {
            BTM_SecDeleteRmtNameNotifyCallback(bta_dm_service_search_remname_cback);

            if ((p_msg = (tBTA_DM_DISC_RESULT *)GKI_getbuf(0x110)) != NULL) {
                char *p_name;

                p_msg->hdr.event = 0x208;
                p_msg->result = 0;
                p_msg->services = lbl_80599e38.services_found;
                bdcpy(p_msg->bd_addr, lbl_80599e38.peer_bdaddr);

                p_name = lbl_80599e38.peer_name;
                if (lbl_80599e38.peer_name[0] == 0) {
                    char *p_sec_name = BTM_SecReadDevName(lbl_80599e38.peer_bdaddr);
                    if (p_sec_name != NULL) {
                        p_name = p_sec_name;
                    }
                }
                strncpy(p_msg->bd_name, p_name, 0x20);
                bta_sys_sendmsg(p_msg);
            }
        }
    } else {
        if (p_data->sdp_event.sdp_result == 0xFFF1 || p_data->sdp_event.sdp_result == 0xFFF6 ||
            p_data->sdp_event.sdp_result == 0xFFF7) {
            lbl_80599e38.wait_disc = FALSE;
        }

        GKI_freebuf(lbl_80599e38.p_sdp_db);
        lbl_80599e38.p_sdp_db = NULL;

        BTM_SecDeleteRmtNameNotifyCallback(bta_dm_service_search_remname_cback);

        if ((p_msg = (tBTA_DM_DISC_RESULT *)GKI_getbuf(0x110)) != NULL) {
            char *p_name;

            p_msg->hdr.event = 0x208;
            p_msg->result = 1;
            p_msg->services = lbl_80599e38.services_found;
            bdcpy(p_msg->bd_addr, lbl_80599e38.peer_bdaddr);

            p_name = lbl_80599e38.peer_name;
            if (lbl_80599e38.peer_name[0] == 0) {
                char *p_sec_name = BTM_SecReadDevName(lbl_80599e38.peer_bdaddr);
                if (p_sec_name != NULL) {
                    p_name = p_sec_name;
                }
            }
            strncpy(p_msg->bd_name, p_name, 0x20);
            bta_sys_sendmsg(p_msg);
        }
    }
}

void bta_dm_search_cmpl(void) {
    (*lbl_80599e38.p_search_cback)(3, NULL);
}

void bta_dm_disc_result(tBTA_DM_MSG *p_data) {
    BT_HDR *p_msg;

    (*lbl_80599e38.p_search_cback)(2, &p_data->disc_result.bd_addr);

    if ((p_msg = (BT_HDR *)GKI_getbuf(0x110)) != NULL) {
        p_msg->event = 0x207;
        bta_sys_sendmsg(p_msg);
    }
}

void bta_dm_search_result(tBTA_DM_MSG *p_data) {
    if (p_data->disc_result.services) {
        (*lbl_80599e38.p_search_cback)(2, &p_data->disc_result.bd_addr);
    }

    if (!lbl_80599e38.wait_disc) {
        lbl_80599e38.wait_disc = FALSE;
        bta_dm_discover_next_device();
    } else {
        lbl_80599e38.sdp_results = TRUE;
        lbl_80599e38.search_timer.p_cback = bta_dm_search_timer_cback;
        bta_sys_start_timer(&lbl_80599e38.search_timer, 0, 3000);
    }
}

void bta_dm_search_timer_cback(TIMER_LIST_ENT *p_tle) {
    (void)p_tle;

    if (appl_trace_level >= 4) {
        LogMsg_0(0x00000503, " bta_dm_search_timer_cback  ");
    }

    lbl_80599e38.wait_disc = FALSE;
    bta_dm_discover_next_device();
}

void bta_dm_free_sdp_db(void) {
    if (lbl_80599e38.p_sdp_db) {
        GKI_freebuf(lbl_80599e38.p_sdp_db);
        lbl_80599e38.p_sdp_db = NULL;
    }
}

void bta_dm_queue_search(tBTA_DM_MSG *p_data) {
    lbl_80599e38.p_search_queue = (BT_HDR *)GKI_getbuf(0x1C);
    memcpy(lbl_80599e38.p_search_queue, p_data, 0x1C);
}

void bta_dm_queue_disc(tBTA_DM_MSG *p_data) {
    lbl_80599e38.p_search_queue = (BT_HDR *)GKI_getbuf(0x18);
    memcpy(lbl_80599e38.p_search_queue, p_data, 0x18);
}

void bta_dm_search_clear_queue(void) {
    if (lbl_80599e38.p_search_queue) {
        GKI_freebuf(lbl_80599e38.p_search_queue);
        lbl_80599e38.p_search_queue = NULL;
    }
}

void bta_dm_search_cancel_cmpl(void) {
    if (lbl_80599e38.p_search_queue) {
        bta_sys_sendmsg(lbl_80599e38.p_search_queue);
        lbl_80599e38.p_search_queue = NULL;
    }
}

void bta_dm_search_cancel_transac_cmpl(void) {
    if (lbl_80599e38.p_sdp_db) {
        GKI_freebuf(lbl_80599e38.p_sdp_db);
        lbl_80599e38.p_sdp_db = NULL;
    }
    (*lbl_80599e38.p_search_cback)(4, NULL);
}

void func_802a3f14(void) {
    (*lbl_80599e38.p_search_cback)(4, NULL);
}

void bta_dm_find_services(BD_ADDR bd_addr) {
    tSDP_UUID uuid;
    UINT16 attr_list[] = {0x0001, 0x8001};
    UINT16 num_attrs = 1;
    char *p_name;
    tBTA_DM_DISC_RESULT *p_msg;

    while (lbl_80599e38.service_index < 0x17) {
        if (lbl_80599e38.services_to_search & (UINT32)(1 << lbl_80599e38.service_index)) {
            if ((lbl_80599e38.p_sdp_db = GKI_getbuf(0xFA)) != NULL) {
                lbl_80599e38.services_to_search &= (UINT32)(~(1 << lbl_80599e38.service_index));

                uuid.len = 2;
                uuid.uuid16 = lbl_803f2e38[lbl_80599e38.service_index];

                if (uuid.uuid16 == 0x1200) {
                    num_attrs = 2;
                }

                SDP_InitDiscoveryDb(lbl_80599e38.p_sdp_db, 0xFA, 1, &uuid, num_attrs, attr_list);

                if (!SDP_ServiceSearchAttributeRequest(bd_addr, lbl_80599e38.p_sdp_db,
                                                       bta_dm_sdp_callback)) {
                    GKI_freebuf(lbl_80599e38.p_sdp_db);
                    lbl_80599e38.p_sdp_db = NULL;
                    lbl_80599e38.service_index = 0x17;
                } else {
                    lbl_80599e38.service_index++;
                    return;
                }
            }
        }
        lbl_80599e38.service_index++;
    }

    if (lbl_80599e38.service_index >= 0x17) {
        if ((p_msg = (tBTA_DM_DISC_RESULT *)GKI_getbuf(0x110)) != NULL) {

            p_msg->hdr.event = 0x208;
            p_msg->services = lbl_80599e38.services_found;
            bdcpy(p_msg->bd_addr, lbl_80599e38.peer_bdaddr);

            p_name = lbl_80599e38.peer_name;
            if (lbl_80599e38.peer_name[0] == 0) {
                char *p_sec_name = BTM_SecReadDevName(lbl_80599e38.peer_bdaddr);
                if (p_sec_name != NULL) {
                    p_name = p_sec_name;
                }
            }
            strncpy(p_msg->bd_name, p_name, 0x20);
            bta_sys_sendmsg(p_msg);
        }
    }
}

void bta_dm_discover_next_device(void) {
    BT_HDR *p_msg;

    if ((lbl_80599e38.p_btm_inq_info = BTM_InqDbNext(lbl_80599e38.p_btm_inq_info)) != NULL) {
        if (BTM_IsAclConnectionUp(lbl_80599e38.p_btm_inq_info->remote_bd_addr)) {
            lbl_80599e38.wait_disc = FALSE;
        } else {
            lbl_80599e38.wait_disc = TRUE;
        }

        lbl_80599e38.sdp_results = FALSE;
        BTM_SecAddRmtNameNotifyCallback(bta_dm_service_search_remname_cback);

        lbl_80599e38.service_index = 0;
        lbl_80599e38.services_found = 0;
        lbl_80599e38.peer_name[0] = 0;
        lbl_80599e38.services_to_search = lbl_80599e38.services;
        bdcpy(lbl_80599e38.peer_bdaddr, lbl_80599e38.p_btm_inq_info->remote_bd_addr);
        bta_dm_find_services(lbl_80599e38.p_btm_inq_info->remote_bd_addr);
    } else {
        lbl_80599e38.services = 0;
        if ((p_msg = (BT_HDR *)GKI_getbuf(0x110)) != NULL) {
            p_msg->event = 0x207;
            bta_sys_sendmsg(p_msg);
        }
    }
}

void bta_dm_sdp_callback(UINT16 sdp_status) {
    tBTA_DM_SDP_RESULT *p_msg;

    if ((p_msg = (tBTA_DM_SDP_RESULT *)GKI_getbuf(0x0A)) != NULL) {
        p_msg->hdr.event = 0x206;
        p_msg->sdp_result = sdp_status;
        bta_sys_sendmsg(p_msg);
    }
}

void bta_dm_inq_results_cb(tBTM_INQ_INFO *p_inq) {
    tBTA_DM_SEARCH result;
    tBTM_INQ_INFO *p_inq_info;

    bdcpy(result.inq_res.bd_addr, p_inq->remote_bd_addr);
    memcpy(result.inq_res.dev_class, p_inq->dev_class, sizeof(DEV_CLASS));
    result.inq_res.rssi = p_inq->rssi;

    if ((p_inq_info = BTM_InqDbRead(p_inq->remote_bd_addr)) != NULL) {
        result.inq_res.remt_name_not_required = FALSE;
    }

    (*lbl_80599e38.p_search_cback)(0, &result);

    if (p_inq_info != NULL) {
        p_inq_info->appl_knows_rem_name = result.inq_res.remt_name_not_required;
    }
}

void bta_dm_inq_cmpl_cb(void *p_result) {
    tBTA_DM_INQ_CMPL *p_msg;

    if ((p_msg = (tBTA_DM_INQ_CMPL *)GKI_getbuf(0x110)) != NULL) {
        p_msg->hdr.event = 0x203;
        p_msg->num_resps = ((tBTM_INQUIRY_CMPL *)p_result)->num_resp;
        bta_sys_sendmsg(p_msg);
    }
}

void bta_dm_service_search_remname_cback(BD_ADDR bd_addr, DEV_CLASS dc, char *bd_name) {
    (void)bd_addr;
    (void)dc;

    strncpy(lbl_80599e38.peer_name, bd_name, 0x1F);
    BTM_SecDeleteRmtNameNotifyCallback(bta_dm_service_search_remname_cback);
}

void bta_dm_remname_cback(tBTM_REMOTE_DEV_NAME *p_remote_name) {
    tBTA_DM_DISC_RESULT *p_msg;

    bta_sys_stop_timer(&lbl_80599e38.rmt_name_timer);

    if ((p_msg = (tBTA_DM_DISC_RESULT *)GKI_getbuf(0x110)) != NULL) {
        bdcpy(p_msg->bd_addr, lbl_80599e38.p_btm_inq_info->remote_bd_addr);
        strncpy(p_msg->bd_name, p_remote_name->remote_bd_name, 0x20);
        p_msg->hdr.event = 0x204;
        bta_sys_sendmsg(p_msg);
    }
}

void bta_dm_disc_remname_cback(tBTM_REMOTE_DEV_NAME *p_remote_name) {
    tBTA_DM_DISC_RESULT *p_msg;

    bta_sys_stop_timer(&lbl_80599e38.rmt_name_timer);

    if ((p_msg = (tBTA_DM_DISC_RESULT *)GKI_getbuf(0x110)) != NULL) {
        bdcpy(p_msg->bd_addr, lbl_80599e38.peer_bdaddr);
        strncpy(p_msg->bd_name, p_remote_name->remote_bd_name, 0x20);
        p_msg->hdr.event = 0x204;
        bta_sys_sendmsg(p_msg);
    }
}

void bta_dm_cancel_rmt_name(void) {
    BTM_CancelRemoteDeviceName();
}

UINT8 bta_dm_authorize_cback(BD_ADDR bd_addr, DEV_CLASS dev_class, char *bd_name, UINT8 *service_name,
                             UINT8 service_id, BOOLEAN is_originator) {
    tBTA_DM_AUTHORIZE auth_req;
    UINT8 index = 1;

    (void)dev_class;
    (void)service_name;
    (void)is_originator;

    bdcpy(auth_req.bd_addr, bd_addr);
    strncpy(auth_req.bd_name, bd_name, 0x20);

    while (index <= 0x17) {
        if (bta_service_id_to_btm_srv_id_lkup_tbl[index] == service_id) {
            auth_req.service = index;
            break;
        }
        index++;
    }

    if (bta_dm_cb.p_sec_cback && index <= 0x17) {
        (*bta_dm_cb.p_sec_cback)(4, &auth_req);
        return 1;
    }

    return 11;
}

void bta_dm_pinname_cback(void *p_data) {
    tBTM_REMOTE_DEV_NAME *p_result = (tBTM_REMOTE_DEV_NAME *)p_data;
    tBTA_DM_PIN_REQ pin_req;
    UINT32 bytes_to_copy;

    bdcpy(pin_req.bd_addr, bta_dm_cb.pin_bd_addr);
    pin_req.dev_class[0] = bta_dm_cb.pin_dev_class[0];
    pin_req.dev_class[1] = bta_dm_cb.pin_dev_class[1];
    pin_req.dev_class[2] = bta_dm_cb.pin_dev_class[2];

    if (p_result && p_result->status == 0) {
        bytes_to_copy = (p_result->length < 0x20) ? (UINT32)p_result->length : 0x20U;
        memcpy(pin_req.bd_name, p_result->remote_bd_name, bytes_to_copy);
        pin_req.bd_name[0x20] = 0;
    } else {
        pin_req.bd_name[0] = 0;
    }

    (*bta_dm_cb.p_sec_cback)(2, &pin_req);
}

UINT8 bta_dm_pin_cback(BD_ADDR bd_addr, DEV_CLASS dev_class, UINT8 *bd_name) {
    tBTA_DM_PIN_REQ pin_req;

    if (!bta_dm_cb.p_sec_cback) {
        return 11;
    }

    if (bd_name[0] == 0) {
        bdcpy(bta_dm_cb.pin_bd_addr, bd_addr);
        bta_dm_cb.pin_dev_class[0] = dev_class[0];
        bta_dm_cb.pin_dev_class[1] = dev_class[1];
        bta_dm_cb.pin_dev_class[2] = dev_class[2];
        if (BTM_ReadRemoteDeviceName(bd_addr, bta_dm_pinname_cback) == 1) {
            return 1;
        }
        if (appl_trace_level >= 2) {
            LogMsg_0(0x00000501, " bta_dm_pin_cback() -> Failed to start Remote Name Request  ");
        }
    }

    bdcpy(pin_req.bd_addr, bd_addr);
    pin_req.dev_class[0] = dev_class[0];
    pin_req.dev_class[1] = dev_class[1];
    pin_req.dev_class[2] = dev_class[2];
    strncpy(pin_req.bd_name, (char *)bd_name, 0x20);
    pin_req.bd_name[0x20] = 0;

    (*bta_dm_cb.p_sec_cback)(2, &pin_req);
    return 1;
}

UINT8 bta_dm_link_key_request_cback(BD_ADDR bd_addr, LINK_KEY key) {
    (void)bd_addr;
    (void)key;
    return 11;
}

UINT8 bta_dm_new_link_key_cback(BD_ADDR bd_addr, DEV_CLASS dev_class, char *bd_name, LINK_KEY key,
                                UINT8 key_type) {
    tBTA_DM_AUTH_CMPL auth_cmpl;

    (void)dev_class;
    (void)key_type;

    bdcpy(auth_cmpl.bd_addr, bd_addr);
    memcpy(auth_cmpl.bd_name, bd_name, 0x1F);
    auth_cmpl.bd_name[0x1F] = 0;
    memcpy(auth_cmpl.key, key, sizeof(LINK_KEY));
    auth_cmpl.key_present = TRUE;
    auth_cmpl.success = TRUE;

    if (bta_dm_cb.p_sec_cback) {
        (*bta_dm_cb.p_sec_cback)(3, &auth_cmpl);
    }

    return 1;
}

UINT8 bta_dm_authentication_complete_cback(BD_ADDR bd_addr, DEV_CLASS dev_class, char *bd_name,
                                           int result) {
    tBTA_DM_AUTH_CMPL auth_cmpl;

    (void)dev_class;

    if (result != 0) {
        bdcpy(auth_cmpl.bd_addr, bd_addr);
        memcpy(auth_cmpl.bd_name, bd_name, 0x1F);
        auth_cmpl.bd_name[0x1F] = 0;
        auth_cmpl.success = FALSE;
        auth_cmpl.key_present = FALSE;

        if (bta_dm_cb.p_sec_cback) {
            (*bta_dm_cb.p_sec_cback)(3, &auth_cmpl);
        }
    }

    return 0;
}

void bta_dm_local_addr_cback(BD_ADDR bd_addr) {
    if (bta_dm_cb.p_sec_cback) {
        (*bta_dm_cb.p_sec_cback)(0, bd_addr);
    }
}

void bta_dm_signal_strength(tBTA_DM_MSG *p_data) {
    if (p_data->sig_strength.start) {
        bta_dm_cb.signal_strength_mask = p_data->sig_strength.mask;
        bta_dm_cb.signal_strength_period = p_data->sig_strength.period;
        bta_dm_signal_strength_timer_cback(NULL);
    } else {
        bta_sys_stop_timer(&bta_dm_cb.signal_strength_timer);
    }
}

void bta_dm_signal_strength_timer_cback(TIMER_LIST_ENT *p_tle) {
    UINT8 i;

    (void)p_tle;

    if (bta_dm_cb.signal_strength_mask & 1) {
        for (i = 0; i < bta_dm_cb.count; i++) {
            BTM_ReadRSSI(bta_dm_cb.peer_device[i].bd_addr, bta_dm_rssi_cback);
        }
    }

    if (bta_dm_cb.signal_strength_mask & 2) {
        for (i = 0; i < bta_dm_cb.count; i++) {
            BTM_ReadLinkQuality(bta_dm_cb.peer_device[i].bd_addr, bta_dm_link_quality_cback);
        }
    }

    if (bta_dm_cb.signal_strength_period) {
        bta_dm_cb.signal_strength_timer.p_cback = bta_dm_signal_strength_timer_cback;
        bta_sys_start_timer(&bta_dm_cb.signal_strength_timer, 0,
                            bta_dm_cb.signal_strength_period * 1000);
    }
}

void bta_dm_acl_change_cback(BD_ADDR p_bda, DEV_CLASS p_dc, char *p_bdn, UINT8 *features,
                             BOOLEAN is_new) {
    tBTA_DM_ACL_CHANGE *p_msg;

    (void)p_dc;
    (void)p_bdn;
    (void)features;

    if ((p_msg = (tBTA_DM_ACL_CHANGE *)GKI_getbuf(0x12)) != NULL) {
        bdcpy(p_msg->bd_addr, p_bda);
        p_msg->is_new = is_new;
        p_msg->hdr.event = 0x105;
        bta_sys_sendmsg(p_msg);
    }
}

void bta_dm_acl_change(tBTA_DM_MSG *p_data) {
    UINT8 i;
    UINT8 *p_bda = p_data->acl_change.bd_addr;
    BOOLEAN is_new = p_data->acl_change.is_new;
    tBTA_DM_LINK_EVT conn;

    if (is_new) {
        for (i = 0; i < bta_dm_cb.count; i++) {
            if (!bdcmp(bta_dm_cb.peer_device[i].bd_addr, p_bda)) {
                break;
            }
        }

        if (i == bta_dm_cb.count) {
            bdcpy(bta_dm_cb.peer_device[bta_dm_cb.count].bd_addr, p_bda);
            bta_dm_cb.count++;
        }

        bta_dm_cb.peer_device[i].conn_state = 1;
        bta_dm_cb.peer_device[i].pref_role = 0;

        bdcpy(conn.bd_addr, p_bda);
        (*bta_dm_cb.p_sec_cback)(5, &conn);
    } else {
        for (i = 0; i < bta_dm_cb.count; i++) {
            if (!bdcmp(bta_dm_cb.peer_device[i].bd_addr, p_bda)) {
                for (; i < bta_dm_cb.count; i++) {
                    memcpy(&bta_dm_cb.peer_device[i], &bta_dm_cb.peer_device[i + 1],
                           sizeof(tBTA_DM_PEER_DEVICE));
                }
                break;
            }
        }

        bta_dm_cb.count--;

        if (lbl_80599e38.wait_disc && !bdcmp(lbl_80599e38.peer_bdaddr, p_bda)) {
            lbl_80599e38.wait_disc = FALSE;
            if (lbl_80599e38.sdp_results) {
                if (appl_trace_level >= 4) {
                    LogMsg_0(0x00000503, " timer stopped  ");
                }
                bta_sys_stop_timer(&lbl_80599e38.search_timer);
                bta_dm_discover_next_device();
            }
        }

        if (bta_dm_cb.disabling) {
            if (!BTM_GetNumAclLinks()) {
                bta_dm_cb.disabling = FALSE;
                bta_sys_stop_timer(&bta_dm_cb.disable_timer);
                bta_dm_cb.disable_timer.p_cback = bta_dm_disable_conn_down_timer_cback;
                bta_sys_start_timer(&bta_dm_cb.disable_timer, 0, 1000);
            }
        }

        bdcpy(conn.bd_addr, p_bda);
        conn.reason = btm_get_acl_disc_reason_code();
        (*bta_dm_cb.p_sec_cback)(6, &conn);
    }
}

void bta_dm_disable_conn_down_timer_cback(TIMER_LIST_ENT *p_tle) {
    (void)p_tle;
    (*bta_dm_cb.p_sec_cback)(1, NULL);
}

void bta_dm_rssi_cback(tBTM_RSSI_RESULTS *p_result) {
    tBTA_DM_SIG_STRENGTH sig;

    if (p_result->status == 0) {
        bdcpy(sig.bd_addr, p_result->rem_bda);
        sig.mask = 1;
        sig.rssi_value = p_result->val;
        (*bta_dm_cb.p_sec_cback)(7, &sig);
    }
}

void bta_dm_link_quality_cback(tBTM_RSSI_RESULTS *p_result) {
    tBTA_DM_SIG_STRENGTH sig;

    if (p_result->status == 0) {
        bdcpy(sig.bd_addr, p_result->rem_bda);
        sig.mask = 2;
        sig.link_quality_value = p_result->val;
        (*bta_dm_cb.p_sec_cback)(7, &sig);
    }
}

BOOLEAN bta_dm_l2cap_server_compress_cback(BD_ADDR peer_addr, UINT8 a2, UINT8 a3, UINT8 a4, UINT8 a5,
                                           UINT8 a6, UINT8 a7, UINT8 **memory_p, UINT32 *memory_size) {
    BOOLEAN ret = FALSE;
    int i;

    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;

    for (i = 0; i < 5; i++) {
        if (lbl_80599e08[i].state == 1 && !bdcmp(lbl_80599e08[i].bd_addr, peer_addr)) {
            if (appl_trace_level >= 4) {
                LogMsg_1(0x00000503, "bta_dm_l2cap_server_compress_cback, BTA ID %d",
                         lbl_80599e08[i].id);
            }
            ret = bta_dm_co_get_compress_memory(lbl_80599e08[i].id, memory_p, memory_size);
            break;
        }
    }

    return ret;
}

void bta_dm_compress_cback(UINT8 status, UINT8 id, UINT8 app_id, BD_ADDR peer_addr) {
    UINT8 i, j, k;
    BOOLEAN found;

    if (status == 0) {
        for (i = 1; i <= lbl_805ae52c[0].app_id; i++) {
            if ((lbl_805ae52c[i].app_id == app_id || lbl_805ae52c[i].app_id == 0xFF) &&
                lbl_805ae52c[i].id == id && lbl_805ae52c[i].cfg == 1) {
                found = FALSE;
                for (j = 1; j <= lbl_805ae52c[0].app_id; j++) {
                    if (lbl_805ae52c[j].cfg == 2) {
                        for (k = 0; k < lbl_80599fb8.count; k++) {
                            if (lbl_80599fb8.conn_srvc[k].id == lbl_805ae52c[j].id) {
                                found = TRUE;
                            }
                        }
                    }
                }
                if (!found) {
                    lbl_80599e08[i - 1].app_id = app_id;
                    lbl_80599e08[i - 1].id = id;
                    bdcpy(lbl_80599e08[i - 1].bd_addr, peer_addr);
                    lbl_80599e08[i - 1].state = 1;
                    if (appl_trace_level >= 4) {
                        LogMsg_3(0x00000503,
                                 "bta_dm_compress_cback open app_id %d, BTA id %d, state %d",
                                 lbl_80599e08[i - 1].app_id, lbl_80599e08[i - 1].id,
                                 lbl_80599e08[i - 1].state);
                    }
                }
                break;
            }
        }
    } else if (status == 1) {
        for (i = 1; i <= lbl_805ae52c[0].app_id; i++) {
            if ((lbl_805ae52c[i].app_id == app_id || lbl_805ae52c[i].app_id == 0xFF) &&
                lbl_805ae52c[i].id == id) {
                lbl_80599e08[i - 1].state = 0;
                if (appl_trace_level >= 4) {
                    LogMsg_3(0x00000503,
                             "bta_dm_compress_cback close app_id %d, BTA id %d, state %d",
                             lbl_80599e08[i - 1].app_id, lbl_80599e08[i - 1].id,
                             lbl_80599e08[i - 1].state);
                }
                break;
            }
        }
    }
}

void bta_dm_rm_cback(UINT8 status, UINT8 id, UINT8 app_id, BD_ADDR peer_addr) {
    UINT8 i, j;
    UINT8 cfg;

    if (status == 0) {
        for (i = 0; i < bta_dm_cb.count; i++) {
            if (!bdcmp(bta_dm_cb.peer_device[i].bd_addr, peer_addr)) {
                bta_dm_cb.peer_device[i].conn_state = 1;
                for (j = 1; j <= lbl_805ae528[0].app_id; j++) {
                    if ((lbl_805ae528[j].app_id == app_id || lbl_805ae528[j].app_id == 0xFF) &&
                        lbl_805ae528[j].id == id) {
                        cfg = lbl_805ae528[j].cfg;
                        if (cfg > bta_dm_cb.peer_device[i].pref_role) {
                            bta_dm_cb.peer_device[i].pref_role = cfg;
                        }
                        break;
                    }
                }
                break;
            }
        }
    }
}

void bta_dm_keep_acl(tBTA_DM_MSG *p_data) {
    bta_dm_cb.keep_acl_on_shut_down = (BOOLEAN)p_data->hdr.layer_specific;
    if (bta_dm_cb.keep_acl_on_shut_down) {
        L2CA_SetIdleTimeoutByBdAddr(lbl_805b7248, 0xFFFF);
        L2CA_SetIdleTimeout(0, 0xFFFF, TRUE);
    } else {
        L2CA_SetIdleTimeoutByBdAddr(lbl_805b7248, 2);
        L2CA_SetIdleTimeout(0, 2, TRUE);
    }
}

void bta_dm_immediate_disable(void) {
    (*bta_dm_cb.p_sec_cback)(1, NULL);
}

void bta_dm_reset_complete(void) {
}

void bta_dm_send_hci_reset(void) {
    void *p_buf;

    lbl_80599d78.is_resetting = TRUE;
    if ((p_buf = GKI_getpoolbuf(2)) != NULL) {
        btsnd_hcic_write_scan_enable(p_buf, 0);
    }
    BTM_SendHciReset(bta_dm_reset_complete);
}
