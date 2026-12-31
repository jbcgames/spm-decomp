
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];
typedef UINT8 DEV_CLASS[3];
typedef UINT8 BD_NAME[64];
typedef UINT8 LINK_KEY[16];

#define TRUE 1
#define FALSE 0
#define NULL 0

#define BTM_SEC_MAX_DEVICE_RECORDS 16
#define BTM_SEC_IN_USE 0x80
#define BTM_SEC_NAME_KNOWN 0x08
#define BTM_SEC_LINK_KEY_KNOWN 0x10
#define BTM_SEC_STATE_IDLE 0
#define BTM_MAX_REM_BD_NAME_LEN 64
#define BD_ADDR_LEN 6
#define DEV_CLASS_LEN 3
#define LINK_KEY_LEN 16
#define BD_FEATURES_LEN 8

typedef struct {
    UINT8 pad_00[0x0c];
    UINT32 timestamp;
    UINT32 trusted_mask[2];
    UINT16 hci_handle;
    UINT8 pad_1a[2];
    BD_ADDR bd_addr;
    DEV_CLASS dev_class;
    LINK_KEY link_key;
    UINT8 sec_bd_name[BTM_MAX_REM_BD_NAME_LEN + 1];
    UINT8 sec_flags;
    UINT8 features[BD_FEATURES_LEN];
    UINT8 pad_7f[0x85 - 0x7f];
    UINT8 sec_state;
    UINT8 pad_86[2];
} tBTM_SEC_DEV_REC;

typedef struct {
    UINT8 pad_00[0x1974];
    UINT32 dev_rec_count;
    UINT8 pad_1978[0x1f30 - 0x1978];
    tBTM_SEC_DEV_REC sec_dev_rec[BTM_SEC_MAX_DEVICE_RECORDS];
    UINT8 pad_27b0[0x27ba - 0x27b0];
    DEV_CLASS dev_class;
    UINT8 pad_27bd[7];
} tBTM_CB;

typedef struct {
    UINT8 pad_00[0x08];
    DEV_CLASS dev_class;
} tBTM_INQ_INFO;

extern tBTM_CB btm_cb;

extern int memcmp(const void *s1, const void *s2, unsigned long n);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void *memset(void *s, int c, unsigned long n);
extern char *strncpy(char *dst, const char *src, unsigned long n);
extern UINT8 BTM_DeleteStoredLinkKey(BD_ADDR bd_addr, void *p_cb);
extern tBTM_INQ_INFO *BTM_InqDbRead(BD_ADDR p_bda);
extern UINT16 BTM_GetHCIConnHandle(BD_ADDR remote_bda);

BOOLEAN BTM_SecAddDevice(BD_ADDR bd_addr, DEV_CLASS dev_class, BD_NAME bd_name, UINT8 *features, UINT32 trusted_mask[], LINK_KEY link_key);
BOOLEAN BTM_SecDeleteDevice(BD_ADDR bd_addr);
char *BTM_SecReadDevName(BD_ADDR bd_addr);
tBTM_SEC_DEV_REC *btm_sec_alloc_dev(BD_ADDR bd_addr);
tBTM_SEC_DEV_REC *btm_find_dev_by_handle(UINT16 handle);
tBTM_SEC_DEV_REC *btm_find_dev(BD_ADDR bd_addr);
tBTM_SEC_DEV_REC *btm_find_oldest_dev(void);

BOOLEAN BTM_SecAddDevice(BD_ADDR bd_addr, DEV_CLASS dev_class, BD_NAME bd_name, UINT8 *features, UINT32 trusted_mask[], LINK_KEY link_key) {
    tBTM_SEC_DEV_REC *p_dev_rec;

    p_dev_rec = btm_find_dev(bd_addr);
    if (!p_dev_rec) {
        if ((p_dev_rec = btm_sec_alloc_dev(bd_addr)) == NULL) {
            return FALSE;
        }
    } else {
        p_dev_rec->timestamp = btm_cb.dev_rec_count++;
    }

    if (dev_class) {
        memcpy(p_dev_rec->dev_class, dev_class, DEV_CLASS_LEN);
    }

    memset(p_dev_rec->sec_bd_name, 0, sizeof(p_dev_rec->sec_bd_name));

    if (bd_name && bd_name[0]) {
        p_dev_rec->sec_flags |= BTM_SEC_NAME_KNOWN;
        strncpy((char *)p_dev_rec->sec_bd_name, (char *)bd_name, BTM_MAX_REM_BD_NAME_LEN);
    }

    if (features) {
        memcpy(p_dev_rec->features, features, BD_FEATURES_LEN);
    } else {
        memset(p_dev_rec->features, 0, BD_FEATURES_LEN);
    }

    p_dev_rec->trusted_mask[0] = trusted_mask[0];
    p_dev_rec->trusted_mask[1] = trusted_mask[1];

    if (link_key) {
        p_dev_rec->sec_flags |= BTM_SEC_LINK_KEY_KNOWN;
        memcpy(p_dev_rec->link_key, link_key, LINK_KEY_LEN);
    }

    return TRUE;
}

BOOLEAN BTM_SecDeleteDevice(BD_ADDR bd_addr) {
    tBTM_SEC_DEV_REC *p_dev_rec;

    if ((p_dev_rec = btm_find_dev(bd_addr)) == NULL) {
        return FALSE;
    }

    p_dev_rec->sec_flags = 0;

    BTM_DeleteStoredLinkKey(bd_addr, NULL);

    return TRUE;
}

char *BTM_SecReadDevName(BD_ADDR bd_addr) {
    char *p_name = NULL;
    tBTM_SEC_DEV_REC *p_srec;

    if ((p_srec = btm_find_dev(bd_addr)) != NULL) {
        p_name = (char *)p_srec->sec_bd_name;
    }

    return p_name;
}

tBTM_SEC_DEV_REC *btm_sec_alloc_dev(BD_ADDR bd_addr) {
    tBTM_SEC_DEV_REC *p_dev_rec = NULL;
    tBTM_INQ_INFO *p_inq_info;
    int i;

    for (i = 0; i < BTM_SEC_MAX_DEVICE_RECORDS; i++) {
        if (!(btm_cb.sec_dev_rec[i].sec_flags & BTM_SEC_IN_USE)) {
            p_dev_rec = &btm_cb.sec_dev_rec[i];
            break;
        }
    }

    if (!p_dev_rec) {
        p_dev_rec = btm_find_oldest_dev();
    }

    memset(p_dev_rec, 0, sizeof(tBTM_SEC_DEV_REC));

    p_dev_rec->sec_flags = BTM_SEC_IN_USE;
    p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;

    if ((p_inq_info = BTM_InqDbRead(bd_addr)) != NULL) {
        memcpy(p_dev_rec->dev_class, p_inq_info->dev_class, DEV_CLASS_LEN);
    } else {
        memcpy(p_dev_rec->dev_class, btm_cb.dev_class, DEV_CLASS_LEN);
    }

    memcpy(p_dev_rec->bd_addr, bd_addr, BD_ADDR_LEN);
    p_dev_rec->hci_handle = BTM_GetHCIConnHandle(bd_addr);
    p_dev_rec->timestamp = btm_cb.dev_rec_count++;

    return p_dev_rec;
}

tBTM_SEC_DEV_REC *btm_find_dev_by_handle(UINT16 handle) {
    tBTM_SEC_DEV_REC *p_dev_rec = &btm_cb.sec_dev_rec[0];
    int i;

    for (i = 0; i < BTM_SEC_MAX_DEVICE_RECORDS; i++, p_dev_rec++) {
        if ((p_dev_rec->sec_flags & BTM_SEC_IN_USE) && (p_dev_rec->hci_handle == handle)) {
            return p_dev_rec;
        }
    }
    return NULL;
}

tBTM_SEC_DEV_REC *btm_find_dev(BD_ADDR bd_addr) {
    tBTM_SEC_DEV_REC *p_dev_rec = &btm_cb.sec_dev_rec[0];
    int i;

    for (i = 0; i < BTM_SEC_MAX_DEVICE_RECORDS; i++, p_dev_rec++) {
        if ((p_dev_rec->sec_flags & BTM_SEC_IN_USE) && (!memcmp(p_dev_rec->bd_addr, bd_addr, BD_ADDR_LEN))) {
            return p_dev_rec;
        }
    }
    return NULL;
}

tBTM_SEC_DEV_REC *btm_find_oldest_dev(void) {
    tBTM_SEC_DEV_REC *p_dev_rec = &btm_cb.sec_dev_rec[0];
    tBTM_SEC_DEV_REC *p_oldest = p_dev_rec;
    UINT32 ot = 0xFFFFFFFF;
    int i;

    for (i = 0; i < BTM_SEC_MAX_DEVICE_RECORDS; i++, p_dev_rec++) {
        if ((p_dev_rec->sec_flags & BTM_SEC_IN_USE) &&
            ((p_dev_rec->sec_flags & BTM_SEC_LINK_KEY_KNOWN) == 0)) {
            if (p_dev_rec->timestamp < ot) {
                p_oldest = p_dev_rec;
                ot = p_dev_rec->timestamp;
            }
        }
    }

    if (ot != 0xFFFFFFFF) {
        return p_oldest;
    }

    p_dev_rec = &btm_cb.sec_dev_rec[0];
    for (i = 0; i < BTM_SEC_MAX_DEVICE_RECORDS; i++, p_dev_rec++) {
        if (p_dev_rec->sec_flags & BTM_SEC_IN_USE) {
            if (p_dev_rec->timestamp < ot) {
                p_oldest = p_dev_rec;
                ot = p_dev_rec->timestamp;
            }
        }
    }
    return p_oldest;
}
