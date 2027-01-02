#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern void func_80063198(u8 *work);
extern void func_800631ac(u8 *work);
extern void *func_8005fc64(const char *a0, const char *a1);
extern s32 func_8005fe84(void);
extern void func_800a8784(void);
extern void func_800a83bc(void);
extern const char lbl_8032a170[];
extern const char *lbl_804092f8[];

u8 *func_800a82c0(s32 type);

u8 *func_800a82c0(s32 type)
{
    u8 *entry = effEntry();
    u8 *work;

    *(const char **)(entry + 0x14) = lbl_8032a170;
    work = (u8 *)__memAlloc(4, 0x68);
    *(u8 **)(entry + 0xc) = work;
    *(void **)(entry + 0x10) = (type <= 1) ? (void *)func_800a83bc : (void *)func_800a8784;
    *(u16 *)entry |= 2U;
    *(s16 *)(work + 0x1c) = (s16)type;
    func_80063198(work);
    func_800631ac(work);
    *(void **)(work + 0x20) = func_8005fc64(lbl_8032a170, lbl_804092f8[type]);
    *(s32 *)(work + 0x24) = 0;
    *(s32 *)(work + 0x30) = 0;
    *(s32 *)(work + 0x34) = 0;
    *(s32 *)(work + 0x5c) = func_8005fe84();
    *(s32 *)(work + 0x64) = -1;
    return entry;
}

} // extern "C"
