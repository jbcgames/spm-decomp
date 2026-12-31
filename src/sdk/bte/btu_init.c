typedef unsigned short UINT16;
typedef unsigned char UINT8;

extern void *memset(void *s, int c, unsigned long n);
extern void btm_init(void);
extern void l2c_init(void);
extern void sdp_init(void);
extern void btm_discovery_db_init(void);

typedef struct {
    UINT8 pad[0x7E];
    UINT16 hci_cmd_pool_id;
    UINT16 hci_acl_pool_id;
    UINT8 pad2[2];
} tBTU_CB;

extern tBTU_CB btu_cb;

void btu_init_core(void);
void BTE_Init(void);

void btu_init_core(void) {
    btm_init();
    l2c_init();
    sdp_init();
    btm_discovery_db_init();
}

void BTE_Init(void) {
    memset(&btu_cb, 0, sizeof(tBTU_CB));
    btu_cb.hci_cmd_pool_id = 0x02A4;
    btu_cb.hci_acl_pool_id = 1;
}
