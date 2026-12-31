
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];
typedef UINT8 LINK_KEY[16];
typedef UINT8 tBTA_STATUS;
typedef UINT32 tBTA_SERVICE_MASK;
typedef UINT8 tBTA_DM_DISC;
typedef UINT8 tBTA_DM_CONN;
typedef void (tBTA_DM_SEC_CBACK)(UINT8 event, void *p_data);
typedef void (tBTA_DM_SEARCH_CBACK)(UINT8 event, void *p_data);

#define NULL 0
#define BTA_SUCCESS 0
#define BTA_FAILURE 1
#define BTA_ID_DM 1
#define BTA_ID_DM_SEARCH 2
#define BTA_MAX_SERVICE_ID 23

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
    UINT8 pad[0x104];
} tBTA_DM_CB;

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
    tBTA_DM_DISC disc_mode;
    tBTA_DM_CONN conn_mode;
    UINT8 pad[0x106];
} tBTA_DM_API_SET_VISIBILITY;

typedef struct {
    UINT8 pad[0x0a];
} tBTA_DM_INQ;

typedef struct {
    BT_HDR hdr;
    tBTA_DM_INQ inq_params;
    UINT8 pad_12[2];
    tBTA_SERVICE_MASK services;
    tBTA_DM_SEARCH_CBACK *p_cback;
} tBTA_DM_API_SEARCH;

typedef struct {
    BT_HDR hdr;
    BD_ADDR bd_addr;
    BOOLEAN accept;
    UINT8 pin_len;
    UINT8 p_pin[16];
} tBTA_DM_API_PIN_REPLY;

extern tBTA_DM_CB bta_dm_cb;
extern const tBTA_SYS_REG bta_dm_reg;
extern const tBTA_SYS_REG bta_dm_search_reg;
extern const UINT32 bta_service_id_to_btm_srv_id_lkup_tbl[BTA_MAX_SERVICE_ID];

extern void *memset(void *s, int c, unsigned long n);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern char *strncpy(char *dst, const char *src, unsigned long n);
extern void GKI_sched_lock(void);
extern void GKI_sched_unlock(void);
extern void *GKI_getbuf(UINT16 size);
extern void bta_sys_register(UINT8 id, const tBTA_SYS_REG *p_reg);
extern void bta_sys_sendmsg(void *p_msg);
extern BOOLEAN BTM_IsDeviceUp(void);
extern BOOLEAN BTM_SecAddDevice(BD_ADDR bd_addr, void *dev_class, void *bd_name, void *features, UINT32 trusted_mask[], LINK_KEY link_key);
extern BOOLEAN BTM_SecDeleteDevice(BD_ADDR bd_addr);
extern void bdcpy(BD_ADDR a, const BD_ADDR b);

tBTA_STATUS BTA_EnableBluetooth(tBTA_DM_SEC_CBACK *p_cback);
void BTA_DisableBluetooth(void);
BOOLEAN BTA_DmIsDeviceUp(void);
void BTA_DmSetDeviceName(char *p_name);
void BTA_DmSetVisibility(tBTA_DM_DISC disc_mode, tBTA_DM_CONN conn_mode);
void BTA_DmSearch(tBTA_DM_INQ *p_dm_inq, tBTA_SERVICE_MASK services, tBTA_DM_SEARCH_CBACK *p_cback);
void BTA_DmSearchCancel(void);
void BTA_DmPinReply(BD_ADDR bd_addr, BOOLEAN accept, UINT8 pin_len, UINT8 *p_pin);
tBTA_STATUS BTA_DmAddDevice(BD_ADDR bd_addr, LINK_KEY link_key, UINT32 trusted_mask, BOOLEAN is_trusted);
tBTA_STATUS BTA_DmRemoveDevice(BD_ADDR bd_addr);
void BTA_DmSendHciReset(void);

tBTA_STATUS BTA_EnableBluetooth(tBTA_DM_SEC_CBACK *p_cback) {
    tBTA_DM_API_ENABLE *p_msg;

    memset(&bta_dm_cb, 0, sizeof(bta_dm_cb));

    GKI_sched_lock();
    bta_sys_register(BTA_ID_DM, &bta_dm_reg);
    bta_sys_register(BTA_ID_DM_SEARCH, &bta_dm_search_reg);
    GKI_sched_unlock();

    if ((p_msg = (tBTA_DM_API_ENABLE *)GKI_getbuf(sizeof(tBTA_DM_API_ENABLE))) != NULL) {
        p_msg->hdr.event = 0x0100;
        p_msg->p_sec_cback = p_cback;
        bta_sys_sendmsg(p_msg);
        return BTA_SUCCESS;
    }

    return BTA_FAILURE;
}

void BTA_DisableBluetooth(void) {
    BT_HDR *p_msg;

    if ((p_msg = (BT_HDR *)GKI_getbuf(sizeof(BT_HDR))) != NULL) {
        p_msg->event = 0x0101;
        bta_sys_sendmsg(p_msg);
    }
}

BOOLEAN BTA_DmIsDeviceUp(void) {
    BOOLEAN status;

    GKI_sched_lock();
    status = BTM_IsDeviceUp();
    GKI_sched_unlock();

    return status;
}

void BTA_DmSetDeviceName(char *p_name) {
    tBTA_DM_API_SET_NAME *p_msg;

    if ((p_msg = (tBTA_DM_API_SET_NAME *)GKI_getbuf(sizeof(tBTA_DM_API_SET_NAME))) != NULL) {
        p_msg->hdr.event = 0x0102;
        strncpy(p_msg->name, p_name, 32);
        bta_sys_sendmsg(p_msg);
    }
}

void BTA_DmSetVisibility(tBTA_DM_DISC disc_mode, tBTA_DM_CONN conn_mode) {
    tBTA_DM_API_SET_VISIBILITY *p_msg;

    if ((p_msg = (tBTA_DM_API_SET_VISIBILITY *)GKI_getbuf(sizeof(tBTA_DM_API_SET_VISIBILITY))) != NULL) {
        p_msg->hdr.event = 0x0103;
        p_msg->disc_mode = disc_mode;
        p_msg->conn_mode = conn_mode;
        bta_sys_sendmsg(p_msg);
    }
}

void BTA_DmSearch(tBTA_DM_INQ *p_dm_inq, tBTA_SERVICE_MASK services, tBTA_DM_SEARCH_CBACK *p_cback) {
    tBTA_DM_API_SEARCH *p_msg;

    if ((p_msg = (tBTA_DM_API_SEARCH *)GKI_getbuf(sizeof(tBTA_DM_API_SEARCH))) != NULL) {
        p_msg->hdr.event = 0x0200;
        memcpy(&p_msg->inq_params, p_dm_inq, sizeof(tBTA_DM_INQ));
        p_msg->services = services;
        p_msg->p_cback = p_cback;
        bta_sys_sendmsg(p_msg);
    }
}

void BTA_DmSearchCancel(void) {
    BT_HDR *p_msg;

    if ((p_msg = (BT_HDR *)GKI_getbuf(sizeof(BT_HDR))) != NULL) {
        p_msg->event = 0x0201;
        bta_sys_sendmsg(p_msg);
    }
}

void BTA_DmPinReply(BD_ADDR bd_addr, BOOLEAN accept, UINT8 pin_len, UINT8 *p_pin) {
    tBTA_DM_API_PIN_REPLY *p_msg;

    if ((p_msg = (tBTA_DM_API_PIN_REPLY *)GKI_getbuf(sizeof(tBTA_DM_API_PIN_REPLY))) != NULL) {
        p_msg->hdr.event = 0x0107;
        bdcpy(p_msg->bd_addr, bd_addr);
        p_msg->accept = accept;
        if (accept) {
            p_msg->pin_len = pin_len;
            memcpy(p_msg->p_pin, p_pin, pin_len);
        }
        bta_sys_sendmsg(p_msg);
    }
}

tBTA_STATUS BTA_DmAddDevice(BD_ADDR bd_addr, LINK_KEY link_key, UINT32 trusted_mask, BOOLEAN is_trusted) {
    UINT32 trusted_services_mask[2];
    UINT8 i = 0;
    UINT8 btm_mask_index;
    BOOLEAN status;

    memset(trusted_services_mask, 0, sizeof(trusted_services_mask));

    if (is_trusted) {
        while (trusted_mask && i < 23) {
            if (trusted_mask & (1U << i)) {
                trusted_mask &= ~(1U << i);
                btm_mask_index = (UINT8)(bta_service_id_to_btm_srv_id_lkup_tbl[i] / 32);
                trusted_services_mask[btm_mask_index] |=
                    (UINT32)(1 << (bta_service_id_to_btm_srv_id_lkup_tbl[i] - (btm_mask_index * 32)));
            }
            i++;
        }
    }

    GKI_sched_lock();
    status = BTM_SecAddDevice(bd_addr, NULL, NULL, NULL, trusted_services_mask, link_key);
    GKI_sched_unlock();

    return (UINT8)(status ? 0 : 1);
}

tBTA_STATUS BTA_DmRemoveDevice(BD_ADDR bd_addr) {
    BOOLEAN btm_status;

    GKI_sched_lock();
    btm_status = BTM_SecDeleteDevice(bd_addr);
    GKI_sched_unlock();

    return (tBTA_STATUS)(btm_status ? BTA_SUCCESS : BTA_FAILURE);
}

void BTA_DmSendHciReset(void) {
    BT_HDR *p_msg;

    if ((p_msg = (BT_HDR *)GKI_getbuf(sizeof(BT_HDR))) != NULL) {
        p_msg->event = 0x010c;
        bta_sys_sendmsg(p_msg);
    }
}
