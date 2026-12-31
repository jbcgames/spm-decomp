
typedef unsigned char UINT8;

typedef struct {
    UINT8 pad_00[0x27c0];
    UINT8 trace_level;
    UINT8 pad_27c1[3];
} tBTM_CB;

extern tBTM_CB btm_cb;

extern void *memset(void *s, int c, unsigned long n);
extern void btm_inq_db_init(void);
extern void btm_acl_init(void);
extern void btm_sec_init(UINT8 sec_mode);
extern void btm_sco_init(void);
extern void btm_dev_init(void);

void btm_init(void);

void btm_init(void) {
    memset(&btm_cb, 0, sizeof(tBTM_CB));
    btm_cb.trace_level = 0;

    btm_inq_db_init();
    btm_acl_init();
    btm_sec_init(2);
    btm_sco_init();
    btm_dev_init();
}
