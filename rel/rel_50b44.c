#include <common.h>
#include <wii/mtx.h>

extern "C" {

typedef struct Rel50b44Entry {
    u8 pad_00[0x0c];
    s32 score;
    u8 pad_10[0x30];
} Rel50b44Entry;

typedef struct Rel50b44Evt {
    u8 pad_00[0x14];
    s32 * lwData;
} Rel50b44Evt;

extern u8 * lbl_80f65bbc;
extern s32 lbl_80f65bc4;
extern const Rel50b44Entry lbl_80e58370[];
extern const Vec3 lbl_80cf1e24;

void func_80ca3dc4(void * param1, s32 score);
void func_80ca6ca0(void * param1, Vec3 pos, s32 score);
void evtSetValue(Rel50b44Evt * evt, s32 var, s32 val);

void func_80c96440(void);
void func_80c96564(void);
void func_80c96568(void);
void func_80c9656c(void);
s32 func_80c96570(Rel50b44Evt * evt, s32 isFirstCall);

void func_80c96440(void) {
    u8 * w = lbl_80f65bbc;
    s32 count = *(s32 *)(w + 0x7188);
    s32 mult;
    s32 type = *(s32 *)(w + 0x718c);
    s32 pts;

    if (count <= 5) {
        mult = 5;
    } else if (count <= 6) {
        mult = 6;
    } else if (count <= 7) {
        mult = 7;
    } else if (count <= 8) {
        mult = 8;
    } else if (count <= 9) {
        mult = 9;
    } else {
        mult = 10;
    }

    pts = lbl_80e58370[type].score * mult;
    *(s32 *)(w + 0x90) += pts;
    func_80ca3dc4(lbl_80f65bbc + 0x6864, *(s32 *)(w + 0x90));

    {
        Vec3 p2;
        Vec3 pos = lbl_80cf1e24;
        p2.x = pos.x;
        p2.y = pos.y;
        p2.z = pos.z;
        func_80ca6ca0(lbl_80f65bbc + 0x6958, p2, pts);
    }
}

void func_80c96564(void) {
}

void func_80c96568(void) {
}

void func_80c9656c(void) {
}

s32 func_80c96570(Rel50b44Evt * evt, s32 isFirstCall) {
    (void)isFirstCall;
    evtSetValue(evt, evt->lwData[0], lbl_80f65bc4);
    return 2;
}

}
