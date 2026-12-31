typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct {
    UINT8 pad0[0x10];
    UINT32 param;
} TIMER_LIST_ENT;

typedef struct {
    UINT8 con_state;
    UINT8 pad0[0x08 - 0x01];
    TIMER_LIST_ENT timer_entry;
    UINT8 pad1[0x22 - (0x08 + 0x14)];
    UINT16 connection_id;
    UINT8 pad2[0x478 - 0x24];
} tCONN_CB;

typedef struct {
    UINT8 pad0[0x3C];
    tCONN_CB ccb[4];
    UINT8 pad1[0x4630 - (0x3C + 4 * 0x478)];
    UINT8 trace_level;
} tSDP_CB;

typedef struct {
    UINT32 len;
    UINT8 *value_ptr;
    UINT16 id;
    UINT8 type;
} tSDP_ATTRIBUTE;

typedef struct {
    UINT16 len;
    UINT8 value[16];
} tSDP_UUID_ENTRY;

typedef struct {
    UINT16 num_uids;
    tSDP_UUID_ENTRY uuid_entry[16];
} tSDP_UUID_SEQ;

typedef struct {
    UINT16 start;
    UINT16 end;
} tSDP_ATTR_ENTRY;

typedef struct {
    UINT16 num_attr;
    tSDP_ATTR_ENTRY attr_entry[16];
} tSDP_ATTR_SEQ;

typedef struct {
    UINT16 len;
    union {
        UINT16 uuid16;
        UINT32 uuid32;
        UINT8 uuid128[16];
    } uu;
} tBT_UUID;

typedef struct {
    UINT8 pad0[0x06];
    UINT16 attr_len_type;
    union {
        UINT16 u16;
        UINT32 u32;
        UINT8 array[16];
    } v;
} tSDP_DISC_ATTR;

typedef struct {
    UINT8 pad0[0x4E];
    UINT16 attr_filters[12];
} tSDP_DISCOVERY_DB;

extern tSDP_CB sdp_cb;

extern void *memset(void *s, int c, unsigned long n);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern int memcmp(const void *s1, const void *s2, unsigned long n);
extern unsigned long strlen(const char *s);
extern void btu_stop_timer(TIMER_LIST_ENT *p_tle);
extern void *GKI_getpoolbuf(UINT8 pool_id);
extern UINT8 L2CA_DataWrite(UINT16 cid, BT_HDR *p_data);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);

#define SDP_TRACE_ERROR0(m) { if (sdp_cb.trace_level >= 1) LogMsg_0(0x000A0000, m); }
#define SDP_TRACE_WARNING2(m, p1, p2) { if (sdp_cb.trace_level >= 2) LogMsg_2(0x000A0001, m, (UINT32)(p1), (UINT32)(p2)); }

#define UINT16_TO_BE_STREAM(p, u16) { *(p)++ = (UINT8)((u16) >> 8); *(p)++ = (UINT8)(u16); }
#define BE_STREAM_TO_UINT16(u16, p) { (u16) = (UINT16)(((UINT16)(*(p)) << 8) + (UINT16)(*((p) + 1))); (p) += 2; }
#define BE_STREAM_TO_UINT32(u32, p) { (u32) = ((((UINT32)(*(p)) << 24) + ((UINT32)(*((p) + 1)) << 16)) + ((UINT32)(*((p) + 3)) + ((UINT32)(*((p) + 2)) << 8))); (p) += 4; }

static const UINT8 sdp_base_uuid[16] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00,
    0x80, 0x00, 0x00, 0x80, 0x5F, 0x9B, 0x34, 0xFB
};

tCONN_CB *sdpu_find_ccb_by_cid(UINT16 cid);
tCONN_CB *sdpu_allocate_ccb(void);
void sdpu_release_ccb(tCONN_CB *p_ccb);
UINT8 *sdpu_build_attrib_seq(UINT8 *p_out, UINT16 *p_attr, UINT16 num_attrs);
UINT8 *sdpu_build_attrib_entry(UINT8 *p_out, tSDP_ATTRIBUTE *p_attr);
void sdpu_build_n_send_error(tCONN_CB *p_ccb, UINT16 trans_num, UINT16 error_code, char *p_error_text);
UINT8 *sdpu_extract_uid_seq(UINT8 *p, UINT16 param_len, tSDP_UUID_SEQ *p_seq);
UINT8 *sdpu_extract_attr_seq(UINT8 *p, UINT16 param_len, tSDP_ATTR_SEQ *p_seq);
UINT8 *sdpu_get_len_from_type(UINT8 *p, UINT8 type, UINT32 *p_len);
BOOLEAN sdpu_is_base_uuid(UINT8 *p_uuid);
BOOLEAN sdpu_compare_uuid_arrays(UINT8 *p_uuid1, UINT32 len1, UINT8 *p_uuid2, UINT16 len2);
BOOLEAN sdpu_compare_uuid_with_attr(tBT_UUID *p_btuuid, tSDP_DISC_ATTR *p_attr);
void sdpu_sort_attr_list(UINT16 num_attr, tSDP_DISCOVERY_DB *p_db);

tCONN_CB *sdpu_find_ccb_by_cid(UINT16 cid) {
    UINT16 xx;
    tCONN_CB *p_ccb;

    for (xx = 0, p_ccb = sdp_cb.ccb; xx < 4; xx++, p_ccb++) {
        if ((p_ccb->con_state != 0) && (p_ccb->connection_id == cid))
            return p_ccb;
    }

    return 0;
}

tCONN_CB *sdpu_allocate_ccb(void) {
    UINT16 xx;
    tCONN_CB *p_ccb;

    for (xx = 0, p_ccb = sdp_cb.ccb; xx < 4; xx++, p_ccb++) {
        if (p_ccb->con_state == 0) {
            memset(p_ccb, 0, sizeof(tCONN_CB));
            p_ccb->timer_entry.param = (UINT32)p_ccb;
            return p_ccb;
        }
    }

    return 0;
}

void sdpu_release_ccb(tCONN_CB *p_ccb) {
    btu_stop_timer(&p_ccb->timer_entry);
    p_ccb->con_state = 0;
}

UINT8 *sdpu_build_attrib_seq(UINT8 *p_out, UINT16 *p_attr, UINT16 num_attrs) {
    UINT16 xx;

    if (!p_attr)
        xx = 5;
    else
        xx = (UINT16)(num_attrs * 3);

    if (xx > 255) {
        *p_out++ = (6 << 3) | 6;
        UINT16_TO_BE_STREAM(p_out, xx);
    } else {
        *p_out++ = (6 << 3) | 5;
        *p_out++ = (UINT8)xx;
    }

    if (!p_attr) {
        *p_out++ = (1 << 3) | 2;
        UINT16_TO_BE_STREAM(p_out, 0);
        UINT16_TO_BE_STREAM(p_out, 0xFFFF);
    } else {
        for (xx = 0; xx < num_attrs; xx++) {
            *p_out++ = (1 << 3) | 1;
            UINT16_TO_BE_STREAM(p_out, *p_attr);
            p_attr++;
        }
    }

    return p_out;
}

UINT8 *sdpu_build_attrib_entry(UINT8 *p_out, tSDP_ATTRIBUTE *p_attr) {
    int xx;

    *p_out++ = (1 << 3) | 1;
    UINT16_TO_BE_STREAM(p_out, p_attr->id);

    switch (p_attr->type) {
        case 4:
        case 6:
        case 7:
        case 8:
            *p_out++ = (UINT8)((p_attr->type << 3) | 5);
            *p_out++ = (UINT8)p_attr->len;

            for (xx = 0; xx < (int)p_attr->len; xx++) {
                *p_out++ = p_attr->value_ptr[xx];
            }

            return p_out;
        default:
            break;
    }

    switch (p_attr->len) {
        case 1:
            *p_out++ = (UINT8)((p_attr->type << 3) | 0);
            break;
        case 2:
            *p_out++ = (UINT8)((p_attr->type << 3) | 1);
            break;
        case 4:
            *p_out++ = (UINT8)((p_attr->type << 3) | 2);
            break;
        case 8:
            *p_out++ = (UINT8)((p_attr->type << 3) | 3);
            break;
        case 16:
            *p_out++ = (UINT8)((p_attr->type << 3) | 4);
            break;
        default:
            *p_out++ = (UINT8)((p_attr->type << 3) | 5);
            *p_out++ = (UINT8)p_attr->len;
            break;
    }

    for (xx = 0; xx < (int)p_attr->len; xx++) {
        *p_out++ = p_attr->value_ptr[xx];
    }

    return p_out;
}

void sdpu_build_n_send_error(tCONN_CB *p_ccb, UINT16 trans_num, UINT16 error_code, char *p_error_text) {
    UINT8 *p_rsp;
    UINT8 *p_rsp_start;
    UINT8 *p_rsp_param_len;
    UINT16 rsp_param_len;
    BT_HDR *p_buf;
    int xx;

    SDP_TRACE_WARNING2("SDP - sdpu_build_n_send_error  code: 0x%x  CID: 0x%x", error_code, p_ccb->connection_id);

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(2)) == 0) {
        SDP_TRACE_ERROR0("SDP - no buf for err msg");
        return;
    }

    p_buf->offset = 9;
    p_rsp = p_rsp_start = (UINT8 *)(p_buf + 1) + 9;

    *p_rsp++ = 1;
    UINT16_TO_BE_STREAM(p_rsp, trans_num);

    p_rsp_param_len = p_rsp;
    p_rsp += 2;

    UINT16_TO_BE_STREAM(p_rsp, error_code);

    if (p_error_text) {
        for (xx = 0; xx < (int)strlen(p_error_text); xx++) {
            *p_rsp++ = (UINT8)p_error_text[xx];
        }
    }

    rsp_param_len = (UINT16)(p_rsp - p_rsp_param_len - 2);
    UINT16_TO_BE_STREAM(p_rsp_param_len, rsp_param_len);

    p_buf->len = (UINT16)(p_rsp - p_rsp_start);

    L2CA_DataWrite(p_ccb->connection_id, p_buf);
}

UINT8 *sdpu_extract_uid_seq(UINT8 *p, UINT16 param_len, tSDP_UUID_SEQ *p_seq) {
    UINT8 *p_seq_end;
    UINT8 descr;
    UINT8 type;
    UINT8 size;
    UINT32 seq_len;
    UINT32 uuid_len;
    int xx;

    p_seq->num_uids = 0;

    descr = *p++;
    type = (UINT8)(descr >> 3);
    size = (UINT8)(descr & 7);

    if (type != 6)
        return 0;

    switch (size) {
        case 1:
            seq_len = 2;
            break;
        case 2:
            seq_len = 4;
            break;
        case 4:
            seq_len = 16;
            break;
        case 5:
            seq_len = *p++;
            break;
        case 6:
            BE_STREAM_TO_UINT16(seq_len, p);
            break;
        case 7:
            BE_STREAM_TO_UINT32(seq_len, p);
            break;
        default:
            return 0;
    }

    if (seq_len >= param_len)
        return 0;

    p_seq_end = p + seq_len;

    while (p < p_seq_end) {
        descr = *p++;
        type = (UINT8)(descr >> 3);
        size = (UINT8)(descr & 7);

        if (type != 3)
            return 0;

        switch (size) {
            case 1:
                uuid_len = 2;
                break;
            case 2:
                uuid_len = 4;
                break;
            case 4:
                uuid_len = 16;
                break;
            case 5:
                uuid_len = *p++;
                break;
            case 6:
                BE_STREAM_TO_UINT16(uuid_len, p);
                break;
            case 7:
                BE_STREAM_TO_UINT32(uuid_len, p);
                break;
            default:
                return 0;
        }

        if ((uuid_len == 2) || (uuid_len == 4) || (uuid_len == 16)) {
            p_seq->uuid_entry[p_seq->num_uids].len = (UINT16)uuid_len;

            for (xx = 0; xx < (int)uuid_len; xx++)
                p_seq->uuid_entry[p_seq->num_uids].value[xx] = *p++;

            p_seq->num_uids++;
        } else {
            return 0;
        }

        if (p_seq->num_uids >= 16)
            return 0;
    }

    if (p != p_seq_end)
        return 0;

    return p;
}

UINT8 *sdpu_extract_attr_seq(UINT8 *p, UINT16 param_len, tSDP_ATTR_SEQ *p_seq) {
    UINT8 *p_end_list;
    UINT8 descr;
    UINT8 type;
    UINT8 size;
    UINT32 list_len;
    UINT32 attr_len;

    p_seq->num_attr = 0;

    descr = *p++;
    type = (UINT8)(descr >> 3);
    size = (UINT8)(descr & 7);

    if (type != 6)
        return p;

    switch (size) {
        case 5:
            list_len = *p++;
            break;
        case 6:
            BE_STREAM_TO_UINT16(list_len, p);
            break;
        case 7:
            BE_STREAM_TO_UINT32(list_len, p);
            break;
        default:
            return p;
    }

    if (list_len > param_len)
        return p;

    p_end_list = p + list_len;

    while (p < p_end_list) {
        descr = *p++;
        type = (UINT8)(descr >> 3);
        size = (UINT8)(descr & 7);

        if (type != 1)
            return p;

        switch (size) {
            case 1:
                attr_len = 2;
                break;
            case 2:
                attr_len = 4;
                break;
            case 5:
                attr_len = *p++;
                break;
            case 6:
                BE_STREAM_TO_UINT16(attr_len, p);
                break;
            case 7:
                BE_STREAM_TO_UINT32(attr_len, p);
                break;
            default:
                return 0;
        }

        if (attr_len == 2) {
            BE_STREAM_TO_UINT16(p_seq->attr_entry[p_seq->num_attr].start, p);
            p_seq->attr_entry[p_seq->num_attr].end = p_seq->attr_entry[p_seq->num_attr].start;
        } else if (attr_len == 4) {
            BE_STREAM_TO_UINT16(p_seq->attr_entry[p_seq->num_attr].start, p);
            BE_STREAM_TO_UINT16(p_seq->attr_entry[p_seq->num_attr].end, p);
        } else {
            return 0;
        }

        p_seq->num_attr++;

        if (p_seq->num_attr >= 16)
            return 0;
    }

    return p;
}

UINT8 *sdpu_get_len_from_type(UINT8 *p, UINT8 type, UINT32 *p_len) {
    UINT8 u8;
    UINT16 u16;
    UINT32 u32;

    switch (type & 7) {
        case 0:
            *p_len = 1;
            break;
        case 1:
            *p_len = 2;
            break;
        case 2:
            *p_len = 4;
            break;
        case 3:
            *p_len = 8;
            break;
        case 4:
            *p_len = 16;
            break;
        case 5:
            u8 = *p++;
            *p_len = u8;
            break;
        case 6:
            BE_STREAM_TO_UINT16(u16, p);
            *p_len = u16;
            break;
        case 7:
            BE_STREAM_TO_UINT32(u32, p);
            *p_len = (UINT16)u32;
            break;
    }

    return p;
}

BOOLEAN sdpu_is_base_uuid(UINT8 *p_uuid) {
    UINT16 xx;

    for (xx = 4; xx < 16; xx++) {
        if (p_uuid[xx] != sdp_base_uuid[xx])
            return 0;
    }

    return 1;
}

BOOLEAN sdpu_compare_uuid_arrays(UINT8 *p_uuid1, UINT32 len1, UINT8 *p_uuid2, UINT16 len2) {
    UINT8 nu1[16];
    UINT8 nu2[16];

    if (len1 == len2) {
        if (len1 == 2)
            return (BOOLEAN)((p_uuid1[0] == p_uuid2[0]) && (p_uuid1[1] == p_uuid2[1]));
        if (len1 == 4)
            return (BOOLEAN)((p_uuid1[0] == p_uuid2[0]) && (p_uuid1[1] == p_uuid2[1]) &&
                             (p_uuid1[2] == p_uuid2[2]) && (p_uuid1[3] == p_uuid2[3]));
        return (BOOLEAN)(memcmp(p_uuid1, p_uuid2, len1) == 0);
    } else if (len1 > len2) {
        if (len1 == 4)
            return (BOOLEAN)((p_uuid1[0] == 0) && (p_uuid1[1] == 0) &&
                             (p_uuid1[2] == p_uuid2[0]) && (p_uuid1[3] == p_uuid2[1]));

        memcpy(nu1, p_uuid1, 16);
        memcpy(nu2, sdp_base_uuid, 16);

        if (len2 == 4)
            memcpy(nu2, p_uuid2, len2);
        else
            memcpy(nu2 + 2, p_uuid2, len2);

        return (BOOLEAN)(memcmp(nu1, nu2, 16) == 0);
    } else {
        if (len2 == 4)
            return (BOOLEAN)((p_uuid2[0] == 0) && (p_uuid2[1] == 0) &&
                             (p_uuid2[2] == p_uuid1[0]) && (p_uuid2[3] == p_uuid1[1]));

        memcpy(nu2, p_uuid2, 16);
        memcpy(nu1, sdp_base_uuid, 16);

        if (len1 == 4)
            memcpy(nu1, p_uuid1, len1);
        else
            memcpy(nu1 + 2, p_uuid1, len1);

        return (BOOLEAN)(memcmp(nu1, nu2, 16) == 0);
    }
}

BOOLEAN sdpu_compare_uuid_with_attr(tBT_UUID *p_btuuid, tSDP_DISC_ATTR *p_attr) {
    UINT16 attr_len = (UINT16)(p_attr->attr_len_type & 0x0FFF);

    if (p_btuuid->len != attr_len)
        return 0;

    if (p_btuuid->len == 2)
        return (BOOLEAN)(p_btuuid->uu.uuid16 == p_attr->v.u16);
    else if (p_btuuid->len == 4)
        return (BOOLEAN)(p_btuuid->uu.uuid32 == p_attr->v.u32);
    else if (memcmp(p_btuuid->uu.uuid128, p_attr->v.array, 16) == 0)
        return 1;

    return 0;
}

void sdpu_sort_attr_list(UINT16 num_attr, tSDP_DISCOVERY_DB *p_db) {
    UINT16 i;
    UINT16 x;

    if (num_attr <= 1)
        return;

    for (i = 0; i < num_attr - 1; i++) {
        if (p_db->attr_filters[i] > p_db->attr_filters[i + 1]) {
            x = p_db->attr_filters[i];
            p_db->attr_filters[i] = p_db->attr_filters[i + 1];
            p_db->attr_filters[i + 1] = x;

            i = 0xFFFF;
        }
    }
}
