extern void *memset(void *s, int c, unsigned long n);
extern unsigned long strlen(const char *s);

typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];

typedef struct {
    UINT16 len;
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

typedef struct t_sdp_disc_rec {
    tSDP_DISC_ATTR *p_first_attr;
    struct t_sdp_disc_rec *p_next_rec;
    UINT32 time_read;
    BD_ADDR remote_bd_addr;
} tSDP_DISC_REC;

typedef struct {
    UINT32 mem_size;
    UINT32 mem_free;
    tSDP_DISC_REC *p_first_rec;
    UINT16 num_uuid_filters;
    tSDP_UUID uuid_filters[3];
    UINT16 num_attr_filters;
    UINT16 attr_filters[12];
    UINT8 *p_free_mem;
} tSDP_DISCOVERY_DB;

typedef struct {
    UINT32 len;
    UINT8 *value_ptr;
    UINT16 id;
    UINT8 type;
} tSDP_ATTRIBUTE;

typedef struct {
    UINT32 record_handle;
    UINT32 free_pad_ptr;
    UINT16 num_attributes;
    tSDP_ATTRIBUTE attribute[25];
    UINT8 attr_pad[250];
} tSDP_RECORD;

typedef struct {
    UINT16 vendor;
    UINT16 vendor_id_source;
    UINT16 product;
    UINT16 version;
    BOOLEAN primary_record;
    char client_executable_url[80];
    char service_description[80];
    char documentation_url[80];
} tSDP_DI_RECORD;

typedef struct {
    UINT16 spec_id;
    tSDP_DI_RECORD rec;
} tSDP_DI_GET_RECORD;

typedef void tSDP_DISC_CMPL_CB(UINT16 result);

typedef struct {
    UINT8 pad0[0x410];
    tSDP_DISCOVERY_DB *p_db;
    tSDP_DISC_CMPL_CB *p_cb;
    UINT8 pad1[0x474 - 0x418];
    UINT8 disc_state;
    BOOLEAN is_attr_search;
} tCONN_CB;

typedef struct {
    UINT8 pad0[0x121C];
    UINT32 di_primary_handle;
    UINT8 pad1[0x4630 - 0x1220];
    UINT8 trace_level;
    UINT8 pad2[3];
} tSDP_CB;

extern tSDP_CB sdp_cb;

extern void sdpu_sort_attr_list(UINT16 num_attr, tSDP_DISCOVERY_DB *p_db);
extern tCONN_CB *sdp_conn_originate(UINT8 *p_bd_addr);
extern BOOLEAN sdpu_compare_uuid_with_attr(tSDP_UUID *p_btuuid, tSDP_DISC_ATTR *p_attr);
extern UINT32 SDP_CreateRecord(void);
extern BOOLEAN SDP_DeleteRecord(UINT32 handle);
extern BOOLEAN SDP_AddServiceClassIdList(UINT32 handle, UINT16 num_services, UINT16 *p_service_uuids);
extern BOOLEAN SDP_AddAttribute(UINT32 handle, UINT16 attr_id, UINT8 attr_type, UINT32 attr_len, UINT8 *p_val);
extern tSDP_RECORD *sdp_db_find_record(UINT32 handle);
extern tSDP_ATTRIBUTE *sdp_db_find_attr_in_rec(tSDP_RECORD *p_rec, UINT16 start_attr, UINT16 end_attr);
extern void LogMsg_4(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4);

#define SDP_TRACE_ERROR4(m, p1, p2, p3, p4) \
    { if (sdp_cb.trace_level >= 1) LogMsg_4(0x000A0000, m, (UINT32)(p1), (UINT32)(p2), (UINT32)(p3), (UINT32)(p4)); }

#define SDP_DISC_ATTR_LEN(attr_len_type) ((attr_len_type) & 0x0FFF)
#define SDP_DISC_ATTR_TYPE(attr_len_type) ((attr_len_type) >> 12)


BOOLEAN SDP_InitDiscoveryDb(tSDP_DISCOVERY_DB *p_db, UINT32 len, UINT16 num_uuid,
                            tSDP_UUID *p_uuid_list, UINT16 num_attr, UINT16 *p_attr_list);
BOOLEAN SDP_ServiceSearchRequest(UINT8 *p_bd_addr, tSDP_DISCOVERY_DB *p_db, tSDP_DISC_CMPL_CB *p_cb);
BOOLEAN SDP_ServiceSearchAttributeRequest(UINT8 *p_bd_addr, tSDP_DISCOVERY_DB *p_db, tSDP_DISC_CMPL_CB *p_cb);
tSDP_DISC_ATTR *SDP_FindAttributeInRec(tSDP_DISC_REC *p_rec, UINT16 attr_id);
tSDP_DISC_REC *SDP_FindServiceInDb(tSDP_DISCOVERY_DB *p_db, UINT16 service_uuid, tSDP_DISC_REC *p_start_rec);
tSDP_DISC_REC *SDP_FindServiceUUIDInDb(tSDP_DISCOVERY_DB *p_db, tSDP_UUID *p_uuid, tSDP_DISC_REC *p_start_rec);
UINT16 SDP_SetLocalDiRecord(tSDP_DI_RECORD *p_device_info, UINT32 *p_handle);
UINT16 SDP_GetLocalDiRecord(tSDP_DI_GET_RECORD *p_device_info, UINT32 *p_handle);
UINT8 SDP_SetTraceLevel(UINT8 new_level);

BOOLEAN SDP_InitDiscoveryDb(tSDP_DISCOVERY_DB *p_db, UINT32 len, UINT16 num_uuid,
                            tSDP_UUID *p_uuid_list, UINT16 num_attr, UINT16 *p_attr_list) {
    UINT16 xx;

    if ((p_db == (tSDP_DISCOVERY_DB *)0) || (len < sizeof(tSDP_DISCOVERY_DB)) ||
        (num_attr > 12) || (num_uuid > 3)) {
        SDP_TRACE_ERROR4("SDP_InitDiscoveryDb Illegal param: p_db 0x%x, len %d, num_uuid %d, num_attr %d",
                         p_db, len, num_uuid, num_attr);
        return 0;
    }

    memset(p_db, 0, len);

    p_db->mem_size = len - sizeof(tSDP_DISCOVERY_DB);
    p_db->mem_free = p_db->mem_size;
    p_db->p_first_rec = (tSDP_DISC_REC *)0;
    p_db->p_free_mem = (UINT8 *)(p_db + 1);

    for (xx = 0; xx < num_uuid; xx++) {
        p_db->uuid_filters[xx] = *p_uuid_list++;
    }

    p_db->num_uuid_filters = num_uuid;

    for (xx = 0; xx < num_attr; xx++) {
        p_db->attr_filters[xx] = *p_attr_list++;
    }

    sdpu_sort_attr_list(num_attr, p_db);

    p_db->num_attr_filters = num_attr;

    return 1;
}

BOOLEAN SDP_ServiceSearchRequest(UINT8 *p_bd_addr, tSDP_DISCOVERY_DB *p_db, tSDP_DISC_CMPL_CB *p_cb) {
    tCONN_CB *p_ccb;

    p_ccb = sdp_conn_originate(p_bd_addr);
    if (!p_ccb) {
        return 0;
    }

    p_ccb->disc_state = 0;
    p_ccb->p_db = p_db;
    p_ccb->p_cb = p_cb;

    return 1;
}

BOOLEAN SDP_ServiceSearchAttributeRequest(UINT8 *p_bd_addr, tSDP_DISCOVERY_DB *p_db, tSDP_DISC_CMPL_CB *p_cb) {
    tCONN_CB *p_ccb;

    p_ccb = sdp_conn_originate(p_bd_addr);
    if (!p_ccb) {
        return 0;
    }

    p_ccb->disc_state = 0;
    p_ccb->p_db = p_db;
    p_ccb->p_cb = p_cb;
    p_ccb->is_attr_search = 1;

    return 1;
}

tSDP_DISC_ATTR *SDP_FindAttributeInRec(tSDP_DISC_REC *p_rec, UINT16 attr_id) {
    tSDP_DISC_ATTR *p_attr;

    p_attr = p_rec->p_first_attr;
    while (p_attr) {
        if (p_attr->attr_id == attr_id) {
            return p_attr;
        }
        p_attr = p_attr->p_next_attr;
    }

    return (tSDP_DISC_ATTR *)0;
}

tSDP_DISC_REC *SDP_FindServiceInDb(tSDP_DISCOVERY_DB *p_db, UINT16 service_uuid, tSDP_DISC_REC *p_start_rec) {
    tSDP_DISC_REC *p_rec;
    tSDP_DISC_ATTR *p_attr;
    tSDP_DISC_ATTR *p_sattr;

    if (p_start_rec == (tSDP_DISC_REC *)0) {
        p_rec = p_db->p_first_rec;
    } else {
        p_rec = p_start_rec->p_next_rec;
    }

    while (p_rec) {
        p_attr = p_rec->p_first_attr;
        while (p_attr) {
            if ((p_attr->attr_id == 0x0001) && (SDP_DISC_ATTR_TYPE(p_attr->attr_len_type) == 6)) {
                for (p_sattr = p_attr->attr_value.p_sub_attr; p_sattr; p_sattr = p_sattr->p_next_attr) {
                    if ((SDP_DISC_ATTR_TYPE(p_sattr->attr_len_type) == 3) &&
                        (SDP_DISC_ATTR_LEN(p_sattr->attr_len_type) == 2)) {
                        if (p_sattr->attr_value.u16 == service_uuid) {
                            return p_rec;
                        }
                    }
                }
                break;
            } else if (p_attr->attr_id == 0x0003) {
                if ((SDP_DISC_ATTR_TYPE(p_attr->attr_len_type) == 3) &&
                    (SDP_DISC_ATTR_LEN(p_attr->attr_len_type) == 2)) {
                    if (p_attr->attr_value.u16 == service_uuid) {
                        return p_rec;
                    }
                }
            }
            p_attr = p_attr->p_next_attr;
        }
        p_rec = p_rec->p_next_rec;
    }

    return (tSDP_DISC_REC *)0;
}

tSDP_DISC_REC *SDP_FindServiceUUIDInDb(tSDP_DISCOVERY_DB *p_db, tSDP_UUID *p_uuid, tSDP_DISC_REC *p_start_rec) {
    tSDP_DISC_REC *p_rec;
    tSDP_DISC_ATTR *p_attr;
    tSDP_DISC_ATTR *p_sattr;

    if (p_start_rec == (tSDP_DISC_REC *)0) {
        p_rec = p_db->p_first_rec;
    } else {
        p_rec = p_start_rec->p_next_rec;
    }

    while (p_rec) {
        p_attr = p_rec->p_first_attr;
        while (p_attr) {
            if ((p_attr->attr_id == 0x0001) && (SDP_DISC_ATTR_TYPE(p_attr->attr_len_type) == 6)) {
                for (p_sattr = p_attr->attr_value.p_sub_attr; p_sattr; p_sattr = p_sattr->p_next_attr) {
                    if (SDP_DISC_ATTR_TYPE(p_sattr->attr_len_type) == 3) {
                        if (sdpu_compare_uuid_with_attr(p_uuid, p_sattr)) {
                            return p_rec;
                        }
                    }
                }
                break;
            } else if (p_attr->attr_id == 0x0003) {
                if (SDP_DISC_ATTR_TYPE(p_attr->attr_len_type) == 3) {
                    if (sdpu_compare_uuid_with_attr(p_uuid, p_attr)) {
                        return p_rec;
                    }
                }
            }
            p_attr = p_attr->p_next_attr;
        }
        p_rec = p_rec->p_next_rec;
    }

    return (tSDP_DISC_REC *)0;
}

UINT16 SDP_SetLocalDiRecord(tSDP_DI_RECORD *p_device_info, UINT32 *p_handle) {
    UINT16 result = 0;
    UINT32 handle;
    UINT16 di_uuid = 0x1200;
    UINT16 di_specid = 0x0009;
    UINT8 temp_u16[2];
    UINT8 *p_temp;
    UINT8 u8;

    *p_handle = 0;
    if (p_device_info == (tSDP_DI_RECORD *)0) {
        return 0x0B;
    }

    if (p_device_info->primary_record == 1 && sdp_cb.di_primary_handle) {
        handle = sdp_cb.di_primary_handle;
    } else if ((handle = SDP_CreateRecord()) == 0) {
        return 0x06;
    }

    *p_handle = handle;

    if (!SDP_AddServiceClassIdList(handle, 1, &di_uuid)) {
        result = 7;
    }

    if (result == 0) {
        p_temp = temp_u16;
        *p_temp++ = (UINT8)(di_specid >> 8);
        *p_temp++ = (UINT8)(di_specid & 0xFF);
        if (!SDP_AddAttribute(handle, 0x0200, 1, 2, temp_u16)) {
            result = 7;
        }
    }

    if (result == 0 && p_device_info->client_executable_url[0] != '\0') {
        if (!((strlen(p_device_info->client_executable_url) + 1 <= 80) &&
              SDP_AddAttribute(handle, 0x000B, 8,
                               (UINT32)(strlen(p_device_info->client_executable_url) + 1),
                               (UINT8 *)p_device_info->client_executable_url))) {
            result = 7;
        }
    }

    if (result == 0 && p_device_info->service_description[0] != '\0') {
        if (!((strlen(p_device_info->service_description) + 1 <= 80) &&
              SDP_AddAttribute(handle, 0x0101, 4,
                               (UINT32)(strlen(p_device_info->service_description) + 1),
                               (UINT8 *)p_device_info->service_description))) {
            result = 7;
        }
    }

    if (result == 0 && p_device_info->documentation_url[0] != '\0') {
        if (!((strlen(p_device_info->documentation_url) + 1 <= 80) &&
              SDP_AddAttribute(handle, 0x000A, 8,
                               (UINT32)(strlen(p_device_info->documentation_url) + 1),
                               (UINT8 *)p_device_info->documentation_url))) {
            result = 7;
        }
    }

    if (result == 0) {
        p_temp = temp_u16;
        *p_temp++ = (UINT8)(p_device_info->vendor >> 8);
        *p_temp++ = (UINT8)(p_device_info->vendor & 0xFF);
        if (!SDP_AddAttribute(handle, 0x0201, 1, 2, temp_u16)) {
            result = 7;
        }
    }

    if (result == 0) {
        p_temp = temp_u16;
        *p_temp++ = (UINT8)(p_device_info->product >> 8);
        *p_temp++ = (UINT8)(p_device_info->product & 0xFF);
        if (!SDP_AddAttribute(handle, 0x0202, 1, 2, temp_u16)) {
            result = 7;
        }
    }

    if (result == 0) {
        p_temp = temp_u16;
        *p_temp++ = (UINT8)(p_device_info->version >> 8);
        *p_temp++ = (UINT8)(p_device_info->version & 0xFF);
        if (!SDP_AddAttribute(handle, 0x0203, 1, 2, temp_u16)) {
            result = 7;
        }
    }

    if (result == 0) {
        u8 = p_device_info->primary_record;
        (void)u8;
        if (!SDP_AddAttribute(handle, 0x0204, 5, 1, &p_device_info->primary_record)) {
            result = 7;
        }
    }

    if (result == 0) {
        p_temp = temp_u16;
        *p_temp++ = (UINT8)(p_device_info->vendor_id_source >> 8);
        *p_temp++ = (UINT8)(p_device_info->vendor_id_source & 0xFF);
        if (!SDP_AddAttribute(handle, 0x0205, 1, 2, temp_u16)) {
            result = 7;
        }
    }

    if (result != 0) {
        SDP_DeleteRecord(handle);
    } else if (p_device_info->primary_record == 1) {
        sdp_cb.di_primary_handle = handle;
    }

    return result;
}

UINT16 SDP_GetLocalDiRecord(tSDP_DI_GET_RECORD *p_device_info, UINT32 *p_handle) {
    UINT16 result = 9;
    tSDP_RECORD *p_rec;
    tSDP_ATTRIBUTE *p_attr;
    UINT8 *p_src;

    if (*p_handle == 0) {
        *p_handle = sdp_cb.di_primary_handle;
    }

    if ((p_rec = sdp_db_find_record(*p_handle)) != (tSDP_RECORD *)0) {
        memset(p_device_info, 0, sizeof(tSDP_DI_RECORD));
        result = 0;

        if ((p_attr = sdp_db_find_attr_in_rec(p_rec, 0x0200, 0x0200)) != (tSDP_ATTRIBUTE *)0) {
            p_device_info->spec_id = (UINT16)((p_attr->value_ptr[0] << 8) + p_attr->value_ptr[1]);
        }
        if ((p_attr = sdp_db_find_attr_in_rec(p_rec, 0x0201, 0x0201)) != (tSDP_ATTRIBUTE *)0) {
            p_device_info->rec.vendor = (UINT16)((p_attr->value_ptr[0] << 8) + p_attr->value_ptr[1]);
        }
        if ((p_attr = sdp_db_find_attr_in_rec(p_rec, 0x0202, 0x0202)) != (tSDP_ATTRIBUTE *)0) {
            p_device_info->rec.product = (UINT16)((p_attr->value_ptr[0] << 8) + p_attr->value_ptr[1]);
        }
        if ((p_attr = sdp_db_find_attr_in_rec(p_rec, 0x0203, 0x0203)) != (tSDP_ATTRIBUTE *)0) {
            p_device_info->rec.version = (UINT16)((p_attr->value_ptr[0] << 8) + p_attr->value_ptr[1]);
        }
        if ((p_attr = sdp_db_find_attr_in_rec(p_rec, 0x0205, 0x0205)) != (tSDP_ATTRIBUTE *)0) {
            p_device_info->rec.vendor_id_source = (UINT16)((p_attr->value_ptr[0] << 8) + p_attr->value_ptr[1]);
        }
        if ((p_attr = sdp_db_find_attr_in_rec(p_rec, 0x0204, 0x0204)) != (tSDP_ATTRIBUTE *)0) {
            p_device_info->rec.primary_record = p_attr->value_ptr[0];
        }
        if ((p_attr = sdp_db_find_attr_in_rec(p_rec, 0x000B, 0x000B)) != (tSDP_ATTRIBUTE *)0) {
            int len = (p_attr->len >= 80) ? 80 : (int)p_attr->len;
            int templist;
            p_src = p_attr->value_ptr;
            for (templist = 0; templist < len; templist++) {
                ((UINT8 *)p_device_info->rec.client_executable_url)[templist] = *p_src++;
            }
        }
        if ((p_attr = sdp_db_find_attr_in_rec(p_rec, 0x0101, 0x0101)) != (tSDP_ATTRIBUTE *)0) {
            int len = (p_attr->len >= 80) ? 80 : (int)p_attr->len;
            int templist;
            p_src = p_attr->value_ptr;
            for (templist = 0; templist < len; templist++) {
                ((UINT8 *)p_device_info->rec.service_description)[templist] = *p_src++;
            }
        }
        if ((p_attr = sdp_db_find_attr_in_rec(p_rec, 0x000A, 0x000A)) != (tSDP_ATTRIBUTE *)0) {
            int len = (p_attr->len >= 80) ? 80 : (int)p_attr->len;
            int templist;
            p_src = p_attr->value_ptr;
            for (templist = 0; templist < len; templist++) {
                ((UINT8 *)p_device_info->rec.documentation_url)[templist] = *p_src++;
            }
        }
    } else {
        *p_handle = 0;
    }

    return result;
}

UINT8 SDP_SetTraceLevel(UINT8 new_level) {
    if (new_level != 0xFF) {
        sdp_cb.trace_level = new_level;
    }
    return sdp_cb.trace_level;
}
