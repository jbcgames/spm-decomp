typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned char UINT8;
typedef signed char INT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef int INT32;
#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)

typedef UINT8 BOOLEAN;

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef void (*tBTA_DM_ACTION)(void *p_data);

typedef struct {
    u8 pad[0x18];
    UINT16 state;
} tBTA_DM_SEARCH_CB;

extern const tBTA_DM_ACTION lbl_803f2ee0[];
extern const UINT8 lbl_803f2f14[][3];
extern const tBTA_DM_ACTION lbl_803f2f40[];
extern const UINT8 (* const lbl_803f2ff8[])[3];
extern tBTA_DM_SEARCH_CB lbl_80599e38;

BOOLEAN bta_dm_sm_execute(BT_HDR *p_msg);
BOOLEAN bta_dm_search_sm_execute(BT_HDR *p_msg);

BOOLEAN bta_dm_sm_execute(BT_HDR *p_msg) {
    const UINT8 (*state_table)[3] = lbl_803f2f14;
    UINT8 action;
    int i;

    for (i = 0; i < 2; i++) {
        action = state_table[p_msg->event & 0xFF][i];
        if (action != 0x0D) {
            lbl_803f2ee0[action](p_msg);
        } else {
            break;
        }
    }

    return TRUE;
}

BOOLEAN bta_dm_search_sm_execute(BT_HDR *p_msg) {
    const UINT8 (*state_table)[3];
    UINT8 action;
    int i;

    state_table = lbl_803f2ff8[lbl_80599e38.state];
    lbl_80599e38.state = state_table[p_msg->event & 0xFF][2];

    for (i = 0; i < 2; i++) {
        action = state_table[p_msg->event & 0xFF][i];
        if (action != 0x12) {
            lbl_803f2f40[action](p_msg);
        } else {
            break;
        }
    }

    return TRUE;
}
