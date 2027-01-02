#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void npcFreezeAll(void);
extern const char *msgSearch(const char *name);
extern s32 msgWindow_Entry(const char *msg, s32 a1, s32 a2);
extern s32 windowCheckID(s32 id);
extern void spsndBGMOff_f_d_alt(s32 a0, s32 a1);
extern void fadeSetMapChangeTransition(s32 a0, s32 a1);
extern f32 func_801318f8(void);
extern void func_80066558(f32 x, f32 y, f32 z);
extern void seqSetSeq(s32 seq, const char *p0, const char *p1);
extern char lbl_803428e0[];

s32 func_80221578(u8 *evt, s32 isFirst);

s32 func_80221578(u8 *evt, s32 isFirst) {
    u8 *mario = marioGetPtr();
    if (isFirst) {
        *(s32 *)(evt + 0x74) = 0;
    }
    switch (*(s32 *)(evt + 0x74)) {
        case 0:
            if (*(u16 *)(mario + 0x2c) == 0x18 || *(u16 *)(mario + 0x2c) == 0x1e) {
                break;
            }
            npcFreezeAll();
            *(s32 *)(evt + 0x74) += 1;
            *(s32 *)(evt + 0x78) = msgWindow_Entry(msgSearch(lbl_803428e0), 0, 0);
            break;
        case 1:
            if (windowCheckID(*(s32 *)(evt + 0x78)) == 0) {
                spsndBGMOff_f_d_alt(0, 2000);
                fadeSetMapChangeTransition(8, 1);
                u8 *m1 = marioGetPtr();
                f32 y = *(f32 *)(marioGetPtr() + 0x60) + func_801318f8() / 2.0f;
                func_80066558(*(f32 *)(marioGetPtr() + 0x5c), y, *(f32 *)(m1 + 0x64));
                seqSetSeq(3, lbl_803428e0 + 8, lbl_803428e0 + 0xf);
            }
            break;
    }
    return 0;
}

} // extern "C"
