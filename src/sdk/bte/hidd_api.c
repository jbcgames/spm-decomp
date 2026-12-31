typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];

typedef struct {
    u8 pad0[0x2C];
    UINT32 repage_timer_param;
    u8 pad1[0xCA - 0x30];
    BOOLEAN l2cap_cfg_mtu_present;
    u8 pad2[1];
    UINT16 l2cap_cfg_mtu;
    u8 pad3[0x106 - 0xCE];
    BOOLEAN l2cap_int_cfg_mtu_present;
    u8 pad4[1];
    UINT16 l2cap_int_cfg_mtu;
    u8 pad5[0x141 - 0x10A];
    UINT8 trace_level;
    u8 pad6[2];
} tHID_DEV_CTB;

extern tHID_DEV_CTB lbl_8059cd90;
extern void *memset(void *, int, unsigned long);
extern void hidd_proc_repage_timeout(void);

void HID_DevInit(void);

void HID_DevInit(void) {
    memset(&lbl_8059cd90, 0, sizeof(tHID_DEV_CTB));
    lbl_8059cd90.l2cap_cfg_mtu_present = 1;
    lbl_8059cd90.l2cap_cfg_mtu = 64;
    lbl_8059cd90.l2cap_int_cfg_mtu_present = 1;
    lbl_8059cd90.l2cap_int_cfg_mtu = 64;
    lbl_8059cd90.repage_timer_param = (UINT32)hidd_proc_repage_timeout;
    lbl_8059cd90.trace_level = 0;
}
