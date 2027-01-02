#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <msl/string.h>

extern "C" {
extern u8 lbl_80da1b30[];
extern u8 lbl_80da1960[];
extern u8 lbl_80da1978[];
extern u8 lbl_80da19ac[];
extern u8 lbl_80da1a10[];
extern u8 lbl_80da1a48[];
extern u8 lbl_80da1ae8[];
void *effNameToPtr(const char *);
void func_80095288(void *, u8);
void *func_800af9d8(const char *);
void func_800afaec(void *, f32, f32, f32, f32, f32, f32);

const char *func_80c5c3e0(const char *name);
s32 func_80c5c454(EvtEntry *evt, bool isFirstCall);
s32 func_80c5c4e0(EvtEntry *evt, bool isFirstCall);
s32 func_80c5c5c0(EvtEntry *evt, bool isFirstCall);
s32 func_80c5c624(EvtEntry *evt, bool isFirstCall);
s32 func_80c5c684(EvtEntry *evt, bool isFirstCall);
s32 func_80c5c6e4(EvtEntry *evt, bool isFirstCall);

const char *func_80c5c3e0(const char *name) {
    if (strcmp(name, "T_1") == 0) {
        return "T_1G";
    }
    if (strcmp(name, "S_1") != 0) {
        return name;
    }
    return "S_1F";
}

s32 func_80c5c454(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    f32 alpha = evtGetFloat(evt, args[1]);
    (void)isFirstCall;
    func_80095288(effNameToPtr(name), (u8)(255.0f * alpha));
    return 2;
}

s32 func_80c5c4e0(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    f32 a = evtGetFloat(evt, args[1]);
    f32 b = evtGetFloat(evt, args[2]);
    f32 c = evtGetFloat(evt, args[3]);
    f32 d = evtGetFloat(evt, args[4]);
    f32 e = evtGetFloat(evt, args[5]);
    f32 f = evtGetFloat(evt, args[6]);
    (void)isFirstCall;
    func_800afaec(func_800af9d8(name), a, b, c, d, e, f);
    return 2;
}

s32 func_80c5c5c0(EvtEntry *evt, bool isFirstCall) {
    u8 *p = lbl_80da1b30;
    (void)evt;
    (void)isFirstCall;
    if (evtGetValue(NULL, -170000000) < 0xb5) {
        *(void **)(p + 0x44) = lbl_80da1960;
    } else {
        *(void **)(p + 0x44) = lbl_80da1978;
    }
    return 2;
}

s32 func_80c5c624(EvtEntry *evt, bool isFirstCall) {
    u8 *p = lbl_80da1b30;
    (void)evt;
    (void)isFirstCall;
    if (evtGetValue(NULL, -170000000) < 0xdd) {
        *(void **)(p + 0x9c) = NULL;
    } else {
        *(void **)(p + 0x9c) = lbl_80da19ac;
    }
    return 2;
}

s32 func_80c5c684(EvtEntry *evt, bool isFirstCall) {
    u8 *p = lbl_80da1b30;
    (void)evt;
    (void)isFirstCall;
    if (evtGetValue(NULL, -170000000) < 0xdd) {
        *(void **)(p + 0x14c) = NULL;
    } else {
        *(void **)(p + 0x14c) = lbl_80da1a10;
    }
    return 2;
}

s32 func_80c5c6e4(EvtEntry *evt, bool isFirstCall) {
    u8 *p = lbl_80da1b30;
    (void)evt;
    (void)isFirstCall;
    if (evtGetValue(NULL, -170000000) < 0xb5) {
        *(void **)(p + 0x1a4) = lbl_80da1a48;
    } else {
        *(void **)(p + 0x1a4) = lbl_80da1ae8;
    }
    return 2;
}
}
