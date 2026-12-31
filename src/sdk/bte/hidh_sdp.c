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
    UINT16 len;
    u16 pad;
    union {
        UINT16 uuid16;
        UINT32 uuid32;
        UINT8 uuid128[16];
    } uu;
} tSDP_UUID;

typedef struct t_sdp_disc_attr {
    struct t_sdp_disc_attr *p_next_attr;
    UINT16 attr_id;
    UINT16 attr_len_type;
    union {
        UINT8 u8;
        UINT16 u16;
        UINT32 u32;
        UINT8 array[4];
        struct t_sdp_disc_attr *p_sub_attr;
    } attr_value;
} tSDP_DISC_ATTR;

typedef struct t_sdp_disc_rec tSDP_DISC_REC;
typedef struct t_sdp_discovery_db tSDP_DISCOVERY_DB;

typedef struct {
    UINT16 dl_len;
    UINT8 *dsc_list;
} tHID_DEV_DSCP_INFO;

typedef struct {
    char svc_name[32];
    char svc_descr[32];
    char prov_name[32];
    UINT16 rel_num;
    UINT16 hpars_ver;
    UINT8 sub_class;
    UINT8 ctry_code;
    UINT16 sup_timeout;
    tHID_DEV_DSCP_INFO dscp_info;
    tSDP_DISC_REC *p_sdp_rec;
} tHID_DEV_SDP_INFO;

typedef void (*tHID_HOST_SDP_CALLBACK)(UINT16 status, UINT16 attr_mask, tHID_DEV_SDP_INFO *p_sdp_info);

typedef struct {
    u8 pad0[0x380];
    BOOLEAN sdp_busy;
    u8 pad1[3];
    tHID_HOST_SDP_CALLBACK sdp_cback;
    tSDP_DISCOVERY_DB *p_sdp_db;
    tHID_DEV_SDP_INFO sdp_rec;
} tHID_HOST_CTB;

extern tHID_HOST_CTB lbl_8059ced8;

extern void *memset(void *, int, unsigned long);
extern void *memcpy(void *, const void *, unsigned long);
extern BOOLEAN SDP_InitDiscoveryDb(tSDP_DISCOVERY_DB *p_db, UINT32 len, UINT16 num_uuid,
                                   tSDP_UUID *p_uuid_list, UINT16 num_attr, UINT16 *p_attr_list);
extern BOOLEAN SDP_ServiceSearchRequest(BD_ADDR p_bd_addr, tSDP_DISCOVERY_DB *p_db,
                                        void (*p_cb)(UINT16 result));
extern tSDP_DISC_REC *SDP_FindServiceUUIDInDb(tSDP_DISCOVERY_DB *p_db, tSDP_UUID *p_uuid,
                                              tSDP_DISC_REC *p_start_rec);
extern tSDP_DISC_ATTR *SDP_FindAttributeInRec(tSDP_DISC_REC *p_rec, UINT16 attr_id);

UINT8 HID_HostGetSDPRecord(BD_ADDR addr, tSDP_DISCOVERY_DB *p_db, UINT32 db_len,
                           tHID_HOST_SDP_CALLBACK sdp_cback);
void hidh_search_callback(UINT16 sdp_result);

UINT8 HID_HostGetSDPRecord(BD_ADDR addr, tSDP_DISCOVERY_DB *p_db, UINT32 db_len,
                           tHID_HOST_SDP_CALLBACK sdp_cback) {
    tSDP_UUID uuid_list;

    if (lbl_8059ced8.sdp_busy) {
        return 16;
    }

    lbl_8059ced8.p_sdp_db = p_db;
    uuid_list.len = 2;
    uuid_list.uu.uuid16 = 0x1124;

    SDP_InitDiscoveryDb(p_db, db_len, 1, &uuid_list, 0, NULL);

    if (SDP_ServiceSearchRequest(addr, p_db, hidh_search_callback)) {
        lbl_8059ced8.sdp_cback = sdp_cback;
        lbl_8059ced8.sdp_busy = TRUE;
        return 0;
    } else {
        return 3;
    }
}

void hidh_search_callback(UINT16 sdp_result) {
    tSDP_DISCOVERY_DB *p_db = lbl_8059ced8.p_sdp_db;
    tSDP_DISC_REC *p_nrec;
    tSDP_DISC_ATTR *p_attr, *p_subattr1, *p_subattr2, *p_repdesc;
    tHID_DEV_SDP_INFO *p_sdp_info = &lbl_8059ced8.sdp_rec;
    UINT16 attr_mask = 0;
    tSDP_UUID uuid_list;
    UINT16 len;

    uuid_list.len = 2;
    uuid_list.uu.uuid16 = 0x1124;
    lbl_8059ced8.sdp_busy = FALSE;

    if (sdp_result != 0) {
        lbl_8059ced8.sdp_cback(sdp_result, 0, NULL);
        return;
    }

    if ((p_nrec = SDP_FindServiceUUIDInDb(p_db, &uuid_list, NULL)) == NULL) {
        lbl_8059ced8.sdp_cback(12, 0, NULL);
        return;
    }

    memset(p_sdp_info, 0, sizeof(tHID_DEV_SDP_INFO));

    if (((p_attr = SDP_FindAttributeInRec(p_nrec, 0x0206)) == NULL) ||
        ((p_attr->attr_len_type >> 12) != 6) ||
        ((p_subattr1 = p_attr->attr_value.p_sub_attr) == NULL) ||
        ((p_subattr1->attr_len_type >> 12) != 6) ||
        ((p_subattr2 = p_subattr1->attr_value.p_sub_attr) == NULL) ||
        ((p_repdesc = p_subattr2->p_next_attr) == NULL) ||
        ((p_repdesc->attr_len_type >> 12) != 4)) {
        lbl_8059ced8.sdp_cback(13, 0, NULL);
        return;
    }

    if ((p_sdp_info->dscp_info.dl_len = (UINT16)(p_repdesc->attr_len_type & 0xFFF)) != 0) {
        p_sdp_info->dscp_info.dsc_list = (UINT8 *)&p_repdesc->attr_value;
    }

    if (((p_attr = SDP_FindAttributeInRec(p_nrec, 0x0204)) != NULL) && p_attr->attr_value.u8) {
        attr_mask |= 0x0001;
    }
    if (((p_attr = SDP_FindAttributeInRec(p_nrec, 0x0205)) != NULL) && p_attr->attr_value.u8) {
        attr_mask |= 0x0004;
    }
    if (((p_attr = SDP_FindAttributeInRec(p_nrec, 0x020D)) != NULL) && p_attr->attr_value.u8) {
        attr_mask |= 0x0002;
    }
    if (((p_attr = SDP_FindAttributeInRec(p_nrec, 0x0208)) != NULL) && p_attr->attr_value.u8) {
        attr_mask |= 0x0008;
    }
    if (((p_attr = SDP_FindAttributeInRec(p_nrec, 0x0209)) != NULL) && p_attr->attr_value.u8) {
        attr_mask |= 0x0010;
    }
    if (((p_attr = SDP_FindAttributeInRec(p_nrec, 0x020A)) != NULL) && p_attr->attr_value.u8) {
        attr_mask |= 0x0020;
    }

    if ((p_attr = SDP_FindAttributeInRec(p_nrec, 0x0100)) != NULL) {
        len = (UINT16)(p_attr->attr_len_type & 0xFFF);
        if (len < 32) {
            memcpy(p_sdp_info->svc_name, p_attr->attr_value.array, len);
            p_sdp_info->svc_name[len] = 0;
        } else {
            memcpy(p_sdp_info->svc_name, p_attr->attr_value.array, 31);
            p_sdp_info->svc_name[32] = 0;
        }
    } else {
        p_sdp_info->svc_name[0] = 0;
    }

    if ((p_attr = SDP_FindAttributeInRec(p_nrec, 0x0101)) != NULL) {
        len = (UINT16)(p_attr->attr_len_type & 0xFFF);
        if (len < 32) {
            memcpy(p_sdp_info->svc_descr, p_attr->attr_value.array, len);
            p_sdp_info->svc_descr[len] = 0;
        } else {
            memcpy(p_sdp_info->svc_descr, p_attr->attr_value.array, 31);
            p_sdp_info->svc_descr[32] = 0;
        }
    } else {
        p_sdp_info->svc_descr[0] = 0;
    }

    if ((p_attr = SDP_FindAttributeInRec(p_nrec, 0x0102)) != NULL) {
        len = (UINT16)(p_attr->attr_len_type & 0xFFF);
        if (len < 32) {
            memcpy(p_sdp_info->prov_name, p_attr->attr_value.array, len);
            p_sdp_info->prov_name[len] = 0;
        } else {
            memcpy(p_sdp_info->prov_name, p_attr->attr_value.array, 31);
            p_sdp_info->prov_name[32] = 0;
        }
    } else {
        p_sdp_info->prov_name[0] = 0;
    }

    if ((p_attr = SDP_FindAttributeInRec(p_nrec, 0x0200)) != NULL) {
        p_sdp_info->rel_num = p_attr->attr_value.u16;
    }
    if ((p_attr = SDP_FindAttributeInRec(p_nrec, 0x0203)) != NULL) {
        p_sdp_info->ctry_code = p_attr->attr_value.u8;
    }
    if ((p_attr = SDP_FindAttributeInRec(p_nrec, 0x0202)) != NULL) {
        p_sdp_info->sub_class = p_attr->attr_value.u8;
    }
    if ((p_attr = SDP_FindAttributeInRec(p_nrec, 0x0201)) != NULL) {
        p_sdp_info->hpars_ver = p_attr->attr_value.u16;
    }
    if ((p_attr = SDP_FindAttributeInRec(p_nrec, 0x020C)) != NULL) {
        attr_mask |= 0x0040;
        p_sdp_info->sup_timeout = p_attr->attr_value.u16;
    }

    lbl_8059ced8.sdp_rec.p_sdp_rec = p_nrec;
    lbl_8059ced8.sdp_cback(0, attr_mask, &lbl_8059ced8.sdp_rec);
}
