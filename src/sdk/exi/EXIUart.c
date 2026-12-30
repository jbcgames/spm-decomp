#include <common.h>
#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

typedef void (*EXICallback)(s32 chan, void *context);

extern BOOL EXILock(s32 chan, u32 dev, EXICallback unlockedCallback);
extern BOOL EXIUnlock(s32 chan);
extern BOOL EXISelect(s32 chan, u32 dev, u32 freq);
extern BOOL EXIDeselect(s32 chan);
extern BOOL EXIImm(s32 chan, void *buf, s32 len, u32 type, EXICallback callback);
extern BOOL EXISync(s32 chan);
extern s32 EXIGetID(s32 chan, u32 dev, u32 *id);
extern BOOL EXIAttach(s32 chan, EXICallback extCallback);
extern BOOL EXIDetach(s32 chan);

static s32 Chan;
static u32 Dev;
static u32 Enabled;
static u32 BarnacleEnabled;

static BOOL ProbeBarnacle(s32 chan, u32 dev, u32 *revision);
void __OSEnableBarnacle(s32 chan, u32 dev);
BOOL EXIWriteReg(s32 chan, u32 dev, u32 exiCmd, void *buf, s32 len);

static BOOL ProbeBarnacle(s32 chan, u32 dev, u32 *revision) {
    BOOL err;
    u32 cmd;

    if (chan != 2 && dev == 0 && !EXIAttach(chan, NULL)) {
        return FALSE;
    }

    err = !EXILock(chan, dev, NULL);
    if (!err) {
        err = !EXISelect(chan, dev, 0);
        if (!err) {
            cmd = 0x20011300;
            err = FALSE;
            err |= !EXIImm(chan, &cmd, 4, 1, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, revision, 4, 0, NULL);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }

    if (chan != 2 && dev == 0) {
        EXIDetach(chan);
    }

    if (err) {
        return FALSE;
    }

    return (*revision != 0xFFFFFFFF) ? TRUE : FALSE;
}

void __OSEnableBarnacle(s32 chan, u32 dev) {
    u32 id;

    if (EXIGetID(chan, dev, &id)) {
        switch (id) {
            case 0xFFFFFFFF:
            case 0x00000004:
            case 0x00000008:
            case 0x00000010:
            case 0x00000020:
            case 0x01010000:
            case 0x01020000:
            case 0x02020000:
            case 0x03010000:
            case 0x04020100:
            case 0x04020200:
            case 0x04020300:
            case 0x04040404:
            case 0x04060000:
            case 0x04120000:
            case 0x04130000:
            case 0x04220000:
            case 0x80000004:
            case 0x80000008:
            case 0x80000010:
            case 0x80000020:
                break;
            default:
                if (ProbeBarnacle(chan, dev, &id)) {
                    Chan = chan;
                    Dev = dev;
                    Enabled = BarnacleEnabled = 0xA5FF005A;
                }
                break;
        }
    }

}

BOOL EXIWriteReg(s32 chan, u32 dev, u32 exiCmd, void *buf, s32 len) {
    BOOL err = FALSE;
    u32 writeVal;

    switch (len) {
        case 1:
            writeVal = (u32)((*(u8 *)buf & 0xFF) << 24);
            break;
        case 2:
            writeVal = (u32)((*(u16 *)buf & 0xFF) << 24) | (u32)((*(u16 *)buf & 0xFF00) << 8);
            break;
        default:
            writeVal = ((*(u32 *)buf & 0xFF000000) >> 24) |
                       ((*(u32 *)buf & 0xFF0000) >> 8) |
                       ((*(u32 *)buf & 0xFF00) << 8) |
                       ((*(u32 *)buf & 0xFF) << 24);
            break;
    }

    err |= !EXILock(chan, dev, NULL);
    if (err) {
        return FALSE;
    }

    err |= !EXISelect(chan, dev, 4);
    if (err) {
        EXIUnlock(chan);
        return FALSE;
    }

    err |= !EXIImm(chan, &exiCmd, 4, 1, NULL);
    err |= !EXISync(chan);
    err |= !EXIImm(chan, &writeVal, 4, 1, NULL);
    err |= !EXISync(chan);
    err |= !EXIDeselect(chan);
    err |= !EXIUnlock(chan);

    return err ? FALSE : TRUE;
}
