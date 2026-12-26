#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <msl/math.h>

typedef struct EffScoreWork {
    s32 type;
    Vec3 pos;
    Vec3 curPos;
    Vec3 targetPos;
    f32 scale;
    s16 angle;
    s16 frame;
    s16 unk_30;
    s16 delay;
    s16 glyph;
    s16 alpha;
} EffScoreWork;

static u16 glyphMasks[12] = {
    0x7B6F, 0x2492, 0x73E7, 0x72CF,
    0x5BC9, 0x79CF, 0x79EF, 0x7B49,
    0x7BEF, 0x7BCF, 0x01C0, 0x0AA8
};

extern "C" {

EffEntry * func_800d17c8(s32 type, s32 val1, s32 val2, f32 x, f32 y, f32 z);
void func_800d1a54(EffEntry * entry);
void func_800d1c80(s32 cameraId, void * param);

EffEntry * func_800d17c8(s32 type, s32 val1, s32 val2, f32 x, f32 y, f32 z) {
    char buf[32];
    EffEntry * entry;
    EffScoreWork * wp;
    s32 count;
    s32 i;
    f32 totalWidth;
    f32 curX;

    entry = effEntry();
    if (val2 > 1) {
        sprintf(buf, "%dx%d", val1, val2);
    } else {
        sprintf(buf, "%d", val1);
    }

    count = (s32)strlen(buf) + 1;
    *(const char **)entry->unknown_0x14 = "Score";
    *(s32 *)entry->unknown_0x8 = count;

    wp = (EffScoreWork *)__memAlloc(HEAP_EFFECT, count * sizeof(EffScoreWork));
    entry->userWork = wp;
    entry->mainFunc = func_800d1a54;

    wp->type = type;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->unk_30 = 0;
    wp->frame = 0;
    wp->scale = 0.375f;
    wp++;

    totalWidth = 0.0f;
    for (i = 1; i < *(s32 *)entry->unknown_0x8; i++) {
        switch (buf[i - 1]) {
            case '1':
                totalWidth += 16.0f;
                break;
            default:
                totalWidth += 48.0f;
                break;
        }
        if (i != *(s32 *)entry->unknown_0x8 - 1) {
            totalWidth += 5.0f;
        }
    }

    curX = 0.0f;
    for (i = 1; i < *(s32 *)entry->unknown_0x8; i++, wp++) {
        f32 charW = 48.0f;
        switch (buf[i - 1]) {
            case '-':
                wp->glyph = 10;
                break;
            case 'x':
                wp->glyph = 11;
                break;
            case '1':
                charW = 16.0f;
                wp->glyph = (s16)(buf[i - 1] - '0');
                break;
            default:
                wp->glyph = (s16)(buf[i - 1] - '0');
                break;
        }

        wp->pos.x = (-totalWidth / 2.0f + curX) + charW / 2.0f;
        wp->pos.y = -40.0f;
        wp->pos.z = 0.0f;

        wp->targetPos.x = 0.0f;
        wp->targetPos.y = 210.0f;
        wp->targetPos.z = 0.0f;

        wp->angle = 0;
        wp->unk_30 = 0;
        wp->frame = 0;
        wp->delay = (s16)((i - 1) * 5);
        wp->alpha = 0xFF;

        curX += charW;
        curX += 5.0f;
    }

    return entry;
}

void func_800d1a54(EffEntry * entry) {
    EffScoreWork * wp = (EffScoreWork *)entry->userWork;
    Vec3 worldPos;
    Vec3 screenPos;
    s32 i;

    worldPos = wp->pos;
    getScreenPoint(&worldPos, &screenPos);
    wp->frame++;
    wp++;

    for (i = 1; i < *(s32 *)entry->unknown_0x8; i++, wp++) {
        if (wp->delay != 0) {
            wp->delay--;
        } else {
            f32 off;
            wp->frame++;
            if (wp->frame < 10) {
                off = intplGetValue(12, 0.0f, 40.0f, wp->frame, 10);
            } else {
                off = 40.0f;
            }
            wp->curPos.x = screenPos.x + off;
            wp->curPos.y = screenPos.y + off;
            wp->curPos.z = 0.0f;

            if (wp->frame >= 60 + i * 5) {
                s32 subFrame = wp->frame - (60 + i * 5);
                f32 t = intplGetValue(11, 0.0f, 1.0f, subFrame, 60);
                wp->angle += 10.0f;
                wp->curPos.x = wp->targetPos.x * t + (1.0f - t) * wp->curPos.x;
                wp->curPos.y = wp->targetPos.y * t + (1.0f - t) * wp->curPos.y;
                wp->curPos.z = wp->targetPos.z * t + (1.0f - t) * wp->curPos.z;
                wp->alpha -= 4;
                if (wp->alpha < 0) {
                    wp->alpha = 0;
                }
                if (subFrame >= 60) {
                    effDelete(entry);
                    return;
                }
            }
        }
    }

    dispEntry(CAM_ID_2D, 4, 1000.0f, func_800d1c80, entry);
}

void func_800d1c80(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffScoreWork * wp = (EffScoreWork *)entry->userWork;
    GXTexObj texObj;
    CamEntry * cam;
    GXColor color;
    Mtx34 transMtx;
    Mtx34 scaleMtx;
    Mtx34 rotMtx;
    Mtx34 viewMtx;
    Mtx34 cellMtx;
    f32 scale;
    s32 i;
    s32 r, c;

    cam = camGetPtr(cameraId);
    scale = wp->scale;

    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(1, 3, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumTexGens(1);
    ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTexCoordGen2)(0, 1, 4, 0x3c, 0, 0x7d);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXSetCullMode(0);

    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xd, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);

    effGetTexObj(0x26, &texObj);
    ((void (*)(GXTexObj *, s32))GXLoadTexObj)(&texObj, 0);

    if (wp[1].glyph == 10) {
        GXColor red = { 0xFF, 0x00, 0x00, 0xFF };
        color.r = red.r;
        color.g = red.g;
        color.b = red.b;
    } else {
        GXColor white = { 0xFF, 0xFF, 0xFF, 0xFF };
        color.r = white.r;
        color.g = white.g;
        color.b = white.b;
    }

    f32 size = 16.0f;
    wp++;
    for (i = 1; i < *(s32 *)entry->unknown_0x8; i++, wp++) {
        s32 frame = wp->frame;
        color.a = (u8)wp->alpha;
        ((void (*)(s32, GXColor))GXSetChanMatColor)(4, color);

        PSMTXTrans(transMtx, wp->curPos.x, wp->curPos.y, wp->curPos.z);
        ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotMtx, 'y', 0.017453292f * -camGetPtr(cameraId)->targetAngle);
        PSMTXScale(scaleMtx, scale, scale, scale);
        ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(transMtx, rotMtx, transMtx);
        ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(transMtx, scaleMtx, transMtx);
        ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(cam->viewMtx, transMtx, viewMtx);

        PSMTXTrans(transMtx, wp->pos.x, wp->pos.y, wp->pos.z);
        ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotMtx, 'z', 0.017453292f * wp->angle);
        ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(transMtx, rotMtx, transMtx);
        ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(viewMtx, transMtx, transMtx);
        for (r = 0; r < frame && r < 3; r++) {
            for (c = 0; c < frame && c < 5; c++) {
                if (glyphMasks[wp->glyph] & (1 << ((4 - c) * 3 + (2 - r)))) {
                    PSMTXTrans(cellMtx, (r - 1) * size, -(c - 2) * size, 0.0f);
                    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(transMtx, cellMtx, cellMtx);
                    GXLoadPosMtxImm(cellMtx, 0);
                    GXSetCurrentMtx(0);

                    GXBegin(0x80, 0, 4);
                    *(volatile f32 *)0xCC008000 = -size / 2.0f;
                    *(volatile f32 *)0xCC008000 = size / 2.0f;
                    *(volatile f32 *)0xCC008000 = 0.0f;
                    *(volatile f32 *)0xCC008000 = 0.0f;
                    *(volatile f32 *)0xCC008000 = 0.0f;

                    *(volatile f32 *)0xCC008000 = size / 2.0f;
                    *(volatile f32 *)0xCC008000 = size / 2.0f;
                    *(volatile f32 *)0xCC008000 = 0.0f;
                    *(volatile f32 *)0xCC008000 = 1.0f;
                    *(volatile f32 *)0xCC008000 = 0.0f;

                    *(volatile f32 *)0xCC008000 = size / 2.0f;
                    *(volatile f32 *)0xCC008000 = -size / 2.0f;
                    *(volatile f32 *)0xCC008000 = 0.0f;
                    *(volatile f32 *)0xCC008000 = 1.0f;
                    *(volatile f32 *)0xCC008000 = 1.0f;

                    *(volatile f32 *)0xCC008000 = -size / 2.0f;
                    *(volatile f32 *)0xCC008000 = -size / 2.0f;
                    *(volatile f32 *)0xCC008000 = 0.0f;
                    *(volatile f32 *)0xCC008000 = 0.0f;
                    *(volatile f32 *)0xCC008000 = 1.0f;
                    GXEnd();
                }
            }
        }
    }
}

}
