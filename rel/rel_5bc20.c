#include <common.h>
typedef struct {
    u8 r, g, b, a;
} GXColor;
typedef f32 Mtx34[3][4];

extern "C" {

typedef struct {
    u8 pad_00[0x08];
    f32 x;
    f32 y;
    f32 angle;
    const char *msgName;
} ArcadeGameEntry; // size 0x18

typedef struct {
    u8 pad_00[0xa4];
    void **tplPtr;
} ArcadeTplHolder;

typedef struct {
    u8 pad_00[0x04];
    s32 selected;
    ArcadeTplHolder *tplHolder;
    ArcadeGameEntry *entries;
    s32 count;
    s32 delay[4];
    f32 scale[4];
    f32 bannerYOff;
    u8 pad_38[0x10];
    s32 tokens;
} ArcadeMenuWork;

typedef struct {
    u32 flags;
} CamStub;

typedef struct {
    u8 pad_00[0x08];
    s32 charId;
    u8 pad_0c[0x08];
    u32 frameCount;
} GameWorkStub;

extern ArcadeMenuWork *lbl_80f65be0;
extern GameWorkStub *gp;
extern const s32 lbl_80cf3ad8[];
extern const f32 lbl_80cf3dc0[];
extern const char lbl_80cf3cb4[];

void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx34 m, f32 x, f32 y, f32 z);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
void GXSetScissor(u32 x, u32 y, u32 w, u32 h);
CamStub *camGetPtr(s32 id);
void gxsubInit_Tpl(void *tpl);
f32 gxsubGetTexWidth(s32 idx);
f32 gxsubGetTexHeight(s32 idx);
void gxsubEnableTexAlpha(void);
void gxsubDrawTextureMtx(s32 idx, Mtx34 mtx, GXColor col);
void func_80193888(u16 x, u16 y, u16 w, u16 h);
void FontDrawStart(void);
void FontDrawEdge(void);
void FontDrawColor(GXColor col);
const char *msgSearch(const char *name);
u16 FontGetMessageWidth(const char *str);
void FontDrawStringMtx(Mtx34 mtx, const char *str);
void iconDispGxCol(Mtx34 mtx, s32 flags, u16 iconId, GXColor col);
void iconNumberDispGx(Mtx34 mtx, s32 num, s32 digits, s32 flag, GXColor col, s32 unk);
f32 intplGetValue(s32 mode, f32 start, f32 end, u32 cur, u32 max);

#define F(off) (lbl_80cf3dc0[(off) / 4])

void func_80ca151c(s32 camId);
void func_80ca151c(s32 camId) {
    Mtx34 transMtx;
    Mtx34 scaleMtx;
    Mtx34 rotMtx;

    camGetPtr(camId);
    GXColor white = { 255, 255, 255, 255 };
    const char *msg;
    if (lbl_80f65be0->tplHolder == NULL) {
        return;
    }

    gxsubInit_Tpl(*lbl_80f65be0->tplHolder->tplPtr);
    f32 w = gxsubGetTexWidth(0);
    gxsubGetTexHeight(0);

    PSMTXTrans(transMtx, -w * F(0x00), F(0x04), F(0x04));
    gxsubEnableTexAlpha();
    gxsubDrawTextureMtx(0, transMtx, white);

    PSMTXTrans(transMtx, w * F(0x00), F(0x04), F(0x04));
    PSMTXScale(scaleMtx, F(0x08), F(0x0c), F(0x0c));
    PSMTXConcat(transMtx, scaleMtx, transMtx);
    gxsubEnableTexAlpha();
    gxsubDrawTextureMtx(0, transMtx, white);

    for (s32 i = 0; i < lbl_80f65be0->count; i++) {
        ArcadeGameEntry *entry = &lbl_80f65be0->entries[i];
        GXColor col;
        if (i == lbl_80f65be0->selected) {
            GXColor c = { 255, 255, 255, 255 };
            col = c;
        } else {
            GXColor c = { 85, 85, 85, 255 };
            col = c;
        }

        if (lbl_80f65be0->delay[i] != 0) {
            lbl_80f65be0->delay[i]--;
        } else {
            if (lbl_80f65be0->scale[i] < F(0x0c)) {
                lbl_80f65be0->scale[i] += F(0x10);
                if (lbl_80f65be0->scale[i] >= F(0x0c)) {
                    lbl_80f65be0->scale[i] = F(0x0c);
                }
            }

            gxsubInit_Tpl(*lbl_80f65be0->tplHolder->tplPtr);
            f32 tw = F(0x14) + gxsubGetTexWidth(i + 4);
            f32 th = F(0x14) + gxsubGetTexHeight(i + 4);
            f32 sx = entry->x - tw * F(0x00);
            f32 sy = entry->y + th * F(0x00);
            f32 sw = tw * lbl_80f65be0->scale[i];
            f32 sh = th * lbl_80f65be0->scale[i];
            if (F(0x04) != sw && F(0x04) != sh) {
                sx = F(0x18) + sx; sy = F(0x1c) - sy; func_80193888((u16)sx, (u16)sy, (u16)sw, (u16)sh);

                PSMTXTrans(transMtx, entry->x, entry->y, F(0x04));
                gxsubEnableTexAlpha();
                gxsubDrawTextureMtx(i + 4, transMtx, col);

                FontDrawStart();
                FontDrawEdge();
                FontDrawColor(col);
                msg = msgSearch(entry->msgName);
                f32 msgW = (f32)FontGetMessageWidth(msg);
                f32 maxW = F(0x20);
                if (msgW > maxW) {
                    PSMTXScale(scaleMtx, maxW / msgW, F(0x0c), F(0x0c));
                    PSMTXTrans(transMtx, entry->x - maxW * F(0x00), F(0x24) + entry->y, F(0x04));
                    PSMTXConcat(transMtx, scaleMtx, transMtx);
                } else {
                    PSMTXTrans(transMtx, entry->x - msgW * F(0x00), F(0x24) + entry->y, F(0x04));
                }
                FontDrawStringMtx(transMtx, msg);

                PSMTXTrans(transMtx, F(0x28) + entry->x, entry->y - F(0x2c), F(0x04));
                PSMTXScale(scaleMtx, F(0x30), F(0x30), F(0x30));
                PSMTXConcat(transMtx, scaleMtx, transMtx);
                iconDispGxCol(transMtx, 0x10, 0x18b, col);

                PSMTXTrans(transMtx, F(0x34) + entry->x, entry->y - F(0x2c), F(0x04));
                PSMTXScale(scaleMtx, F(0x38), F(0x38), F(0x38));
                PSMTXConcat(transMtx, scaleMtx, transMtx);
                iconDispGxCol(transMtx, 0x10, 0x98, col);

                PSMTXTrans(transMtx, F(0x3c) + entry->x, entry->y - F(0x2c), F(0x04));
                PSMTXScale(scaleMtx, F(0x38), F(0x38), F(0x38));
                PSMTXConcat(transMtx, scaleMtx, transMtx);
                iconNumberDispGx(transMtx, lbl_80cf3ad8[i], 2, 0, col, 0);

                GXSetScissor(0, 0, 608, 480);
            }
        }
    }

    gxsubInit_Tpl(*lbl_80f65be0->tplHolder->tplPtr);
    gxsubGetTexWidth(3);
    f32 h3 = gxsubGetTexHeight(3);
    PSMTXTrans(transMtx, F(0x04), h3 * F(0x00), F(0x04));
    PSMTXRotRad(rotMtx, 'z', F(0x40) * lbl_80f65be0->entries[lbl_80f65be0->selected].angle);
    PSMTXConcat(transMtx, rotMtx, rotMtx);
    PSMTXTrans(transMtx, F(0x04), -h3 * F(0x00), F(0x04));
    PSMTXConcat(rotMtx, transMtx, rotMtx);
    PSMTXTrans(transMtx, F(0x04), F(0x44), F(0x04));
    PSMTXConcat(rotMtx, transMtx, transMtx);
    gxsubEnableTexAlpha();
    {
        GXColor c = { 0xff, 0xf8, 0xc0, 0xff };
        gxsubDrawTextureMtx(3, transMtx, c);
    }

    f32 w1 = gxsubGetTexWidth(1);
    gxsubGetTexHeight(1);
    PSMTXTrans(transMtx, -w1 * F(0x00), F(0x48) + lbl_80f65be0->bannerYOff, F(0x04));
    gxsubEnableTexAlpha();
    gxsubDrawTextureMtx(1, transMtx, white);

    PSMTXTrans(transMtx, w1 * F(0x00), F(0x48) + lbl_80f65be0->bannerYOff, F(0x04));
    PSMTXScale(scaleMtx, F(0x08), F(0x0c), F(0x0c));
    PSMTXConcat(transMtx, scaleMtx, transMtx);
    gxsubEnableTexAlpha();
    gxsubDrawTextureMtx(1, transMtx, white);

    FontDrawStart();
    FontDrawEdge();
    {
        GXColor c = { 255, 255, 255, 255 };
        FontDrawColor(c);
    }
    msg = msgSearch(lbl_80cf3cb4 + 0x56);
    f32 titleW = (f32)FontGetMessageWidth(msg);
    f32 titleMaxW = F(0x4c);
    if (titleW > titleMaxW) {
        PSMTXScale(scaleMtx, titleMaxW / titleW, F(0x0c), F(0x0c));
        PSMTXTrans(transMtx, -titleMaxW * F(0x00), F(0x50) + (F(0x48) + lbl_80f65be0->bannerYOff), F(0x04));
        PSMTXConcat(transMtx, scaleMtx, transMtx);
    } else {
        PSMTXTrans(transMtx, -titleW * F(0x00), F(0x50) + (F(0x48) + lbl_80f65be0->bannerYOff), F(0x04));
    }
    FontDrawStringMtx(transMtx, msg);

    {
        ArcadeGameEntry *sel = &lbl_80f65be0->entries[lbl_80f65be0->selected];
        f32 cx = sel->x;
        f32 cy = sel->y;
        f32 cw = F(0x54);
        f32 ch = F(0x58);
        cw *= intplGetValue(11, F(0x5c), F(0x0c), gp->frameCount, 10);
        ch *= intplGetValue(11, F(0x5c), F(0x0c), gp->frameCount, 10);

        gxsubInit_Tpl(*lbl_80f65be0->tplHolder->tplPtr);

        PSMTXTrans(transMtx, cx - cw * F(0x00), cy + ch * F(0x00), F(0x04));
        {
            GXColor c = { 255, 255, 255, 255 };
            gxsubDrawTextureMtx(2, transMtx, c);
        }

        PSMTXTrans(transMtx, cx - cw * F(0x00), cy - ch * F(0x00), F(0x04));
        PSMTXScale(scaleMtx, F(0x0c), F(0x08), F(0x04));
        PSMTXConcat(transMtx, scaleMtx, transMtx);
        {
            GXColor c = { 255, 255, 255, 255 };
            gxsubDrawTextureMtx(2, transMtx, c);
        }

        PSMTXTrans(transMtx, cx + cw * F(0x00), cy + ch * F(0x00), F(0x04));
        PSMTXScale(scaleMtx, F(0x08), F(0x0c), F(0x04));
        PSMTXConcat(transMtx, scaleMtx, transMtx);
        {
            GXColor c = { 255, 255, 255, 255 };
            gxsubDrawTextureMtx(2, transMtx, c);
        }

        PSMTXTrans(transMtx, cx + cw * F(0x00), cy - ch * F(0x00), F(0x04));
        PSMTXScale(scaleMtx, F(0x08), F(0x08), F(0x04));
        PSMTXConcat(transMtx, scaleMtx, transMtx);
        {
            GXColor c = { 255, 255, 255, 255 };
            gxsubDrawTextureMtx(2, transMtx, c);
        }
    }

    {
        f32 baseX = F(0x04);
        f32 baseY = F(0x60);
        if (camGetPtr(11)->flags & 0x10000000) {
            baseX += F(0x64);
        }

        u16 charIcons[8] = { 0x18c, 0x18d, 0x18d, 0x18e, 0x18f, 0x190, 0x191, 0x18d };
        PSMTXTrans(transMtx, F(0x68) + baseX, baseY, F(0x04));
        iconDispGxCol(transMtx, 0x10, charIcons[gp->charId], white);

        PSMTXTrans(transMtx, F(0x4c) + baseX, F(0x6c) + baseY, F(0x04));
        iconDispGxCol(transMtx, 0x10, 0x99, white);

        PSMTXTrans(transMtx, F(0x70) + (F(0x74) + (F(0x78) + baseX)), F(0x14) + baseY, F(0x04));
        PSMTXScale(scaleMtx, F(0x7c), F(0x7c), F(0x7c));
        PSMTXConcat(transMtx, scaleMtx, transMtx);
        iconNumberDispGx(transMtx, lbl_80f65be0->tokens, 4, 2, white, 0);
    }
}

}
