extern void *memset(void *s, int c, unsigned long n);
extern void *memcpy(void *dst, const void *src, unsigned long n);

typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;

typedef struct {
    UINT16 len;
    UINT8 value[16];
} tSDP_UUID_ELEM;

typedef struct {
    UINT16 num_uids;
    tSDP_UUID_ELEM uuid_entry[12];
} tSDP_UUID_SEQ;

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
    UINT8 attr_pad[352];
} tSDP_RECORD;

typedef struct {
    UINT32 di_primary_handle;
    BOOLEAN brcm_mask;
    UINT16 num_records;
    tSDP_RECORD record[20];
} tSDP_DB;

typedef struct {
    UINT8 pad0[0x121C];
    tSDP_DB server_db;
    UINT8 pad1[0x4630 - (0x121C + sizeof(tSDP_DB))];
    UINT8 trace_level;
} tSDP_CB;

extern tSDP_CB sdp_cb;

extern BOOLEAN sdpu_compare_uuid_arrays(UINT8 *p_uuid1, UINT32 len1, UINT8 *p_uuid2, UINT16 len2);
extern UINT8 *sdpu_get_len_from_type(UINT8 *p, UINT8 type, UINT32 *p_len);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);

#define SDP_TRACE_WARNING2(m, p1, p2) { if (sdp_cb.trace_level >= 2) LogMsg_2(0x000A0001, m, (UINT32)(p1), (UINT32)(p2)); }
#define SDP_TRACE_API2(m, p1, p2)     { if (sdp_cb.trace_level >= 3) LogMsg_2(0x000A0002, m, (UINT32)(p1), (UINT32)(p2)); }

tSDP_RECORD *sdp_db_service_search(tSDP_RECORD *p_rec, tSDP_UUID_SEQ *p_seq);
BOOLEAN find_uuid_in_seq(UINT8 *p, UINT32 seq_len, UINT8 *p_uuid, UINT16 uuid_len, int nest_level);
tSDP_RECORD *sdp_db_find_record(UINT32 handle);
tSDP_ATTRIBUTE *sdp_db_find_attr_in_rec(tSDP_RECORD *p_rec, UINT16 start_attr, UINT16 end_attr);
UINT32 SDP_CreateRecord(void);
BOOLEAN SDP_DeleteRecord(UINT32 handle);
BOOLEAN SDP_AddAttribute(UINT32 handle, UINT16 attr_id, UINT8 attr_type, UINT32 attr_len, UINT8 *p_val);
BOOLEAN SDP_AddUuidSequence(UINT32 handle, UINT16 attr_id, UINT16 num_uuids, UINT16 *p_uuids);
BOOLEAN SDP_AddServiceClassIdList(UINT32 handle, UINT16 num_services, UINT16 *p_service_uuids);
BOOLEAN SDP_DeleteAttribute(UINT32 handle, UINT16 attr_id);

tSDP_RECORD *sdp_db_service_search(tSDP_RECORD *p_rec, tSDP_UUID_SEQ *p_seq) {
    UINT16 xx, yy;
    tSDP_ATTRIBUTE *p_attr;
    tSDP_RECORD *p_end = &sdp_cb.server_db.record[sdp_cb.server_db.num_records];

    if (!p_rec) {
        p_rec = &sdp_cb.server_db.record[0];
    } else {
        p_rec++;
    }

    for (; p_rec < p_end; p_rec++) {
        for (yy = 0; yy < p_seq->num_uids; yy++) {
            p_attr = &p_rec->attribute[0];
            for (xx = 0; xx < p_rec->num_attributes; xx++, p_attr++) {
                if (p_attr->type == 3) {
                    if (sdpu_compare_uuid_arrays(p_attr->value_ptr, p_attr->len,
                                                 &p_seq->uuid_entry[yy].value[0],
                                                 p_seq->uuid_entry[yy].len)) {
                        break;
                    }
                } else if (p_attr->type == 6) {
                    if (find_uuid_in_seq(p_attr->value_ptr, p_attr->len,
                                         &p_seq->uuid_entry[yy].value[0],
                                         p_seq->uuid_entry[yy].len, 0)) {
                        break;
                    }
                }
            }
            if (xx == p_rec->num_attributes) {
                break;
            }
        }
        if (yy == p_seq->num_uids) {
            return p_rec;
        }
    }

    return (tSDP_RECORD *)0;
}

BOOLEAN find_uuid_in_seq(UINT8 *p, UINT32 seq_len, UINT8 *p_uuid, UINT16 uuid_len, int nest_level) {
    UINT8 *p_end = p + seq_len;
    UINT8 type;
    UINT32 len;

    if (nest_level > 3) {
        return 0;
    }

    while (p < p_end) {
        type = *p++;
        p = sdpu_get_len_from_type(p, type, &len);
        type = (UINT8)(type >> 3);
        if (type == 3) {
            if (sdpu_compare_uuid_arrays(p, len, p_uuid, uuid_len)) {
                return 1;
            }
        } else if (type == 6) {
            if (find_uuid_in_seq(p, len, p_uuid, uuid_len, nest_level + 1)) {
                return 1;
            }
        }
        p = p + len;
    }

    return 0;
}

tSDP_RECORD *sdp_db_find_record(UINT32 handle) {
    tSDP_RECORD *p_rec;
    tSDP_RECORD *p_end = &sdp_cb.server_db.record[sdp_cb.server_db.num_records];

    for (p_rec = &sdp_cb.server_db.record[0]; p_rec < p_end; p_rec++) {
        if (p_rec->record_handle == handle) {
            return p_rec;
        }
    }

    return (tSDP_RECORD *)0;
}

tSDP_ATTRIBUTE *sdp_db_find_attr_in_rec(tSDP_RECORD *p_rec, UINT16 start_attr, UINT16 end_attr) {
    tSDP_ATTRIBUTE *p_at;
    UINT16 xx;

    for (xx = 0, p_at = &p_rec->attribute[0]; xx < p_rec->num_attributes; xx++, p_at++) {
        if ((p_at->id >= start_attr) && (p_at->id <= end_attr)) {
            return p_at;
        }
    }

    return (tSDP_ATTRIBUTE *)0;
}

UINT32 SDP_CreateRecord(void) {
    UINT32 handle;
    UINT8 buf[4];
    tSDP_DB *p_db = &sdp_cb.server_db;

    if (p_db->num_records < 20) {
        memset(&p_db->record[p_db->num_records], 0, sizeof(tSDP_RECORD));

        if (p_db->num_records) {
            handle = p_db->record[p_db->num_records - 1].record_handle + 1;
        } else {
            handle = 0x10000;
        }

        p_db->record[p_db->num_records].record_handle = handle;

        p_db->num_records++;

        buf[0] = (UINT8)(handle >> 24);
        buf[1] = (UINT8)(handle >> 16);
        buf[2] = (UINT8)(handle >> 8);
        buf[3] = (UINT8)(handle);

        SDP_AddAttribute(handle, 0x0000, 1, 4, buf);

        return p_db->record[p_db->num_records - 1].record_handle;
    }

    return 0;
}

BOOLEAN SDP_DeleteRecord(UINT32 handle) {
    UINT16 xx, yy, zz;
    tSDP_RECORD *p_rec = &sdp_cb.server_db.record[0];

    if (handle == 0 || sdp_cb.server_db.num_records == 0) {
        sdp_cb.server_db.num_records = 0;
        sdp_cb.server_db.di_primary_handle = 0;
        sdp_cb.server_db.brcm_mask = 0;
        return 1;
    } else {
        for (xx = 0; xx < sdp_cb.server_db.num_records; xx++, p_rec++) {
            if (p_rec->record_handle == handle) {
                for (yy = xx; yy < sdp_cb.server_db.num_records; yy++, p_rec++) {
                    *p_rec = *(p_rec + 1);
                    for (zz = 0; zz < p_rec->num_attributes; zz++) {
                        p_rec->attribute[zz].value_ptr -= sizeof(tSDP_RECORD);
                    }
                }

                sdp_cb.server_db.num_records--;

                if (sdp_cb.server_db.di_primary_handle == handle) {
                    sdp_cb.server_db.di_primary_handle = 0;
                    sdp_cb.server_db.brcm_mask = 0;
                }

                return 1;
            }
        }
    }

    return 0;
}

BOOLEAN SDP_AddAttribute(UINT32 handle, UINT16 attr_id, UINT8 attr_type, UINT32 attr_len, UINT8 *p_val) {
    UINT16 xx, yy, zz;
    tSDP_RECORD *p_rec = &sdp_cb.server_db.record[0];

    for (zz = 0; zz < sdp_cb.server_db.num_records; zz++, p_rec++) {
        if (p_rec->record_handle == handle) {
            tSDP_ATTRIBUTE *p_attr = &p_rec->attribute[0];

            for (xx = 0; xx < p_rec->num_attributes; xx++, p_attr++) {
                if (p_attr->id == attr_id) {
                    SDP_DeleteAttribute(handle, attr_id);
                    break;
                }
                if (p_attr->id > attr_id) {
                    break;
                }
            }

            if (p_rec->num_attributes == 25) {
                return 0;
            }

            if (xx == p_rec->num_attributes) {
                p_attr = &p_rec->attribute[p_rec->num_attributes];
            } else {
                for (yy = p_rec->num_attributes; yy > xx; yy--) {
                    p_rec->attribute[yy] = p_rec->attribute[yy - 1];
                }
            }

            p_rec->num_attributes++;

            p_attr->id = attr_id;
            p_attr->len = attr_len;
            p_attr->type = attr_type;

            if (p_rec->free_pad_ptr + attr_len >= 350) {
                SDP_TRACE_WARNING2("SDP_AddAttribute: attr_len:%d too long. truncate to (%d)",
                                   attr_len, 350 - p_rec->free_pad_ptr);
                attr_len = 350 - p_rec->free_pad_ptr;
                p_val[350 - p_rec->free_pad_ptr] = 0;
                p_val[350 - p_rec->free_pad_ptr + 1] = 0;
            }

            if ((attr_len > 0) && (p_val != 0)) {
                memcpy(&p_rec->attr_pad[p_rec->free_pad_ptr], p_val, attr_len);
                p_attr->value_ptr = &p_rec->attr_pad[p_rec->free_pad_ptr];
                p_rec->free_pad_ptr += attr_len;
            }

            if ((handle == sdp_cb.server_db.di_primary_handle) && (attr_id == 0x8001)) {
                sdp_cb.server_db.brcm_mask = 1;
            }

            return 1;
        }
    }

    return 0;
}

BOOLEAN SDP_AddUuidSequence(UINT32 handle, UINT16 attr_id, UINT16 num_uuids, UINT16 *p_uuids) {
    UINT16 xx;
    UINT8 buff[160];
    UINT8 *p = buff;

    for (xx = 0; xx < num_uuids; xx++, p_uuids++) {
        *p++ = 0x19;
        *p++ = (UINT8)(*p_uuids >> 8);
        *p++ = (UINT8)(*p_uuids);

        if ((p - buff) > 77) {
            SDP_TRACE_WARNING2("SDP_AddUuidSequence - too long, add %d uuids of %d", xx, num_uuids);
            break;
        }
    }

    return SDP_AddAttribute(handle, attr_id, 6, (UINT32)(p - buff), buff);
}

BOOLEAN SDP_AddServiceClassIdList(UINT32 handle, UINT16 num_services, UINT16 *p_service_uuids) {
    UINT16 xx;
    UINT8 buff[160];
    UINT8 *p = buff;

    for (xx = 0; xx < num_services; xx++, p_service_uuids++) {
        *p++ = 0x19;
        *p++ = (UINT8)(*p_service_uuids >> 8);
        *p++ = (UINT8)(*p_service_uuids);
    }

    return SDP_AddAttribute(handle, 0x0001, 6, (UINT32)(p - buff), buff);
}

BOOLEAN SDP_DeleteAttribute(UINT32 handle, UINT16 attr_id) {
    UINT16 xx, yy;
    tSDP_RECORD *p_rec = &sdp_cb.server_db.record[0];
    UINT8 *pad_ptr;
    UINT32 len;

    for (xx = 0; xx < sdp_cb.server_db.num_records; xx++, p_rec++) {
        if (p_rec->record_handle == handle) {
            tSDP_ATTRIBUTE *p_attr = &p_rec->attribute[0];

            SDP_TRACE_API2("Deleting attr_id 0x%04x for handle 0x%x", attr_id, handle);

            for (xx = 0; xx < p_rec->num_attributes; xx++, p_attr++) {
                if (p_attr->id == attr_id) {
                    pad_ptr = p_attr->value_ptr;
                    len = p_attr->len;

                    if (len) {
                        for (yy = 0; yy < p_rec->num_attributes; yy++) {
                            if (p_rec->attribute[yy].value_ptr > pad_ptr) {
                                p_rec->attribute[yy].value_ptr -= len;
                            }
                        }
                    }

                    p_rec->num_attributes--;

                    for (yy = xx; yy < p_rec->num_attributes; yy++, p_attr++) {
                        *p_attr = *(p_attr + 1);
                    }

                    if (len) {
                        xx = (UINT16)(p_rec->free_pad_ptr - ((pad_ptr + len) - &p_rec->attr_pad[0]));
                        for (yy = 0; yy < xx; yy++, pad_ptr++) {
                            *pad_ptr = *(pad_ptr + len);
                        }
                        p_rec->free_pad_ptr -= len;
                    }

                    return 1;
                }
            }
        }
    }

    return 0;
}
