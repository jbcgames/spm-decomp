#include <common.h>
#include <msl/math.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/gx.h>
#include <wii/mtx.h>

typedef union {
    u8 u8v;
    f32 f32v;
} GXWGFifo_t;

#define GXWGFifo (*(volatile GXWGFifo_t *)0xCC008000)

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 vx;
    /* 0x14 */ f32 vy;
    /* 0x18 */ u32 pad18;
    /* 0x1C */ s32 i1c;
    /* 0x20 */ s32 i20;
    /* 0x24 */ s32 i24;
    /* 0x28 */ s32 i28;
    /* 0x2C */ s32 i2c;
    /* 0x30 */ s32 i30;
    /* 0x34 */ s32 i34;
    /* 0x38 */ s32 i38;
    /* 0x3C */ f32 f3c;
    /* 0x40 */ s16 s40;
    /* 0x42 */ s16 s42;
    /* 0x44 */ f32 f44;
    /* 0x48 */ f32 f48;
    /* 0x4C */ EffEntry * child;
    /* 0x50 */ f32 f50;
    /* 0x54 */ f32 f54;
} Work800c63a0;

extern "C" {

extern GXColor * lbl_8040a044[];

extern void * camGetPtr(s32 camId);
extern void effGetTexObj(s32 id, GXTexObj * obj);
extern void func_800c5f98(Work800c63a0 * wp, s32 idx, s32 type);
extern f32 intplGetValue(s32 mode, f32 start, f32 end, s32 step, s32 maxStep);

EffEntry * func_800c63a0(s32 type, f32 x, f32 y, f32 z, f32 scale, s32 life);
void func_800c65c0(EffEntry * entry);
void func_800c6e78(s32 camId, void * param);

EffEntry * func_800c63a0(s32 type, f32 x, f32 y, f32 z, f32 scale, s32 life) {
    EffEntry * entry = effEntry();
    s32 count;
    switch (type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            count = 33;
            break;
        case 7:
            count = 17;
            break;
        case 8:
            count = 9;
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            count = 65;
            break;
    }

    *(const char **)entry->unknown_0x14 = "GonbabaBreath";
    *(s32 *)entry->unknown_0x8 = count;
    Work800c63a0 * wp = (Work800c63a0 *)__memAlloc(4, count * sizeof(Work800c63a0));
    entry->userWork = wp;
    entry->mainFunc = func_800c65c0;
    entry->flags |= 2;

    wp->type = type;
    wp->x = x;
    wp->y = y;
    wp->z = z;
    wp->f3c = scale;
    wp->i38 = 0xff;
    if (life <= 0) {
        wp->i1c = 1000;
    } else {
        wp->i1c = life;
    }
    wp->f44 = 0.0f;
    wp->f48 = 0.0f;
    wp->child = NULL;

    if (type < 10) {
        wp->child = func_800c63a0(type + 10, x, y, z, scale, life);
        ((Work800c63a0 *)wp->child->userWork)->f44 = wp->f44;
        if (((Work800c63a0 *)wp->child->userWork)->child != NULL) {
            ((Work800c63a0 *)((Work800c63a0 *)wp->child->userWork)->child->userWork)->f44 = wp->f44;
        }
        ((Work800c63a0 *)wp->child->userWork)->f48 = wp->f48;
        if (((Work800c63a0 *)wp->child->userWork)->child != NULL) {
            ((Work800c63a0 *)((Work800c63a0 *)wp->child->userWork)->child->userWork)->f48 = wp->f48;
        }
    }

    wp++;
    for (s32 i = 1; i < count; i++, wp++) {
        func_800c5f98(wp, i, type);
    }

    ((Work800c63a0 *)entry->userWork)->s42 = 0;
    return entry;
}

void func_800c65c0(EffEntry * entry) {
    s32 life;
    s32 i;
    Work800c63a0 * wp = (Work800c63a0 *)entry->userWork;
    Vec3 pos;
    pos.x = wp->x;
    pos.y = wp->y;
    pos.z = wp->z;

    if (entry->flags & 4) {
        entry->flags &= ~4;
        if (wp->type == 8 || wp->type == 18) {
            wp->i1c = 24;
        } else {
            wp->i1c = 32;
        }
        if (wp->child != NULL) {
            effSoftDelete(wp->child);
        }
    }

    if (wp->i1c < 1000) {
        wp->i1c--;
    }
    if (wp->i1c < 32) {
        wp->i38 = wp->i1c * 8;
    }

    life = wp->i1c;
    if (wp->type != 8 && life < 0) {
        effDelete(entry);
        return;
    }

    wp++;
    for (i = 1; i < *(s32 *)entry->unknown_0x8; i++, wp++) {
        if (wp->s40 != 0) {
            if ((wp->type == 8 || wp->type == 18) && life < 24) {
                wp->i1c = 0;
                wp->s40 = 1;
            }
            wp->s40--;
            continue;
        }

        switch (wp->type) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                if (wp->i1c == 0) {
                    func_800c5f98(wp, i, wp->type);
                    continue;
                }
                wp->i1c--;
                if (wp->i1c < 32) {
                    wp->i38 = wp->i1c * 8;
                }
                if (wp->f3c < 1.4f) {
                    wp->f3c += (1.5f - wp->f3c) * 0.25f;
                } else {
                    wp->f3c *= 1.05f;
                }
                wp->vx *= 0.995f;
                wp->vy *= 1.05f;
                wp->x += wp->vx;
                wp->y += wp->vy;
                break;

            case 7:
                if (wp->i1c == 0) {
                    func_800c5f98(wp, 0, wp->type);
                    continue;
                }
                wp->i1c--;
                if (wp->i1c < 32) {
                    wp->i38 = wp->i1c * 8;
                }
                if (wp->f3c < 1.4f) {
                    wp->f3c += (1.5f - wp->f3c) * 0.25f;
                } else {
                    wp->f3c *= 1.03f;
                }
                wp->vx *= 0.995f;
                wp->vy *= 1.05f;
                wp->x += wp->vx;
                wp->y += wp->vy;
                break;

            case 8:
                if (life > 24) {
                    if (wp->i1c == 0) {
                        func_800c5f98(wp, 0, wp->type);
                        continue;
                    }
                } else {
                    if (wp->i1c == 0) {
                        continue;
                    }
                }
                wp->i1c--;
                if (wp->i38 > 0 && wp->i1c < 21) {
                    wp->i38 = wp->i1c * 12;
                }
                if (wp->f3c < 1.4f) {
                    wp->f3c += (1.5f - wp->f3c) / 2.6f;
                } else {
                    wp->f3c *= 1.035f;
                }
                if (wp->i38 == 0) {
                    wp->f50 += wp->f54;
                    continue;
                }
                wp->vx *= 0.993f;
                if (wp->vy < 0.1f) {
                    wp->vy += 0.144f;
                } else if (wp->vy < 1.0f) {
                    wp->vy *= 1.08f;
                } else {
                    wp->vy *= 1.015f;
                }
                wp->x += wp->vx;
                wp->y += wp->vy;
                break;

            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
                if (wp->i1c == 0) {
                    func_800c5f98(wp, i, wp->type);
                    continue;
                }
                wp->i1c--;
                if (wp->i1c < 16) {
                    wp->i38 = wp->i1c * 16;
                }
                if (wp->f3c < 1.4f) {
                    wp->f3c += (1.5f - wp->f3c) * 0.125f;
                } else {
                    wp->f3c *= 1.03f;
                }
                wp->vx *= 0.9f;
                wp->vy *= 0.9f;
                wp->x += wp->vx;
                wp->y += wp->vy;
                wp->i20 = (s32)intplGetValue(11, (f32)wp->i20, (f32)wp->i2c, 30 - wp->i1c, 30);
                wp->i24 = (s32)intplGetValue(11, (f32)wp->i24, (f32)wp->i30, 30 - wp->i1c, 30);
                wp->i28 = (s32)intplGetValue(11, (f32)wp->i28, (f32)wp->i34, 30 - wp->i1c, 30);
                break;

            case 17:
            case 18:
                if (wp->type == 18 && life <= 24 && wp->i1c == 0) {
                    continue;
                }
                if (wp->i1c == 0) {
                    func_800c5f98(wp, 0, wp->type);
                    continue;
                }
                wp->i1c--;
                if (wp->i1c < 32) {
                    wp->i38 = wp->i1c * 8;
                }
                if (wp->f3c < 1.4f) {
                    wp->f3c += (1.5f - wp->f3c) * 0.125f;
                } else {
                    wp->f3c *= 1.03f;
                }
                wp->vx *= 0.9f;
                wp->vy *= 0.9f;
                wp->x += wp->vx;
                wp->y += wp->vy;
                wp->i20 = (s32)intplGetValue(11, (f32)wp->i20, (f32)wp->i2c, 60 - wp->i1c, 60);
                wp->i24 = (s32)intplGetValue(11, (f32)wp->i24, (f32)wp->i30, 60 - wp->i1c, 60);
                wp->i28 = (s32)intplGetValue(11, (f32)wp->i28, (f32)wp->i34, 60 - wp->i1c, 60);
                break;
        }
        wp->f50 += wp->f54;
    }

    wp = (Work800c63a0 *)entry->userWork;
    if (wp->type == 8) {
        if (wp->i1c < 24) {
            s32 dead = 1;
            Work800c63a0 * p = wp + 1;
            for (s32 i = 1; i < *(s32 *)entry->unknown_0x8; i++, p++) {
                if (p->i1c == 0) {
                    dead++;
                }
            }
            if (dead == *(s32 *)entry->unknown_0x8) {
                effDelete(entry);
                return;
            }
        }
        dispEntry(5, 7, ((f32 (*)(Vec3 *))dispCalcZ)(&pos), func_800c6e78, entry);
    } else {
        dispEntry(5, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&pos), func_800c6e78, entry);
    }
}

void func_800c6e78(s32 camId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    Work800c63a0 * wp = (Work800c63a0 *)entry->userWork;
    u8 * cam = (u8 *)camGetPtr(camId);
    s32 type = wp->type;
    s32 baseAlpha = wp->i38;

    Mtx34 transMtx;
    Mtx34 rotYMtx;
    Mtx34 scaleMtx;
    Mtx34 rotZMtx;
    Mtx34 baseMtx;
    Mtx34 partMtx;
    GXTexObj texObj;

    if (type == 8) {
        f32 c = (f32)cos(0.017453292f * *(f32 *)((u8 *)camGetPtr(5) + 0x180));
        f32 s = (f32)sin(0.017453292f * *(f32 *)((u8 *)camGetPtr(5) + 0x180));
        PSMTXTrans(transMtx, wp->x - 5.0f * s, wp->y, wp->z + 5.0f * c);
    } else if (type < 10) {
        PSMTXTrans(transMtx, wp->x, wp->y, wp->z);
    } else {
        f32 c = (f32)cos(0.017453292f * *(f32 *)((u8 *)camGetPtr(5) + 0x180));
        f32 s = (f32)sin(0.017453292f * *(f32 *)((u8 *)camGetPtr(5) + 0x180));
        PSMTXTrans(transMtx, wp->x - 2.0f * s, wp->y, wp->z + 2.0f * c);
    }

    if (wp->s42 != 0) {
        ((void (*)(Mtx34, s8, f32))PSMTXRotRad)(rotYMtx, 'y', 0.017453292f * wp->f44);
    } else {
        ((void (*)(Mtx34, s8, f32))PSMTXRotRad)(rotYMtx, 'y', 0.017453292f * (wp->f44 + -*(f32 *)((u8 *)camGetPtr(camId) + 0x180)));
    }

    ((void (*)(Mtx34, s8, f32))PSMTXRotRad)(rotZMtx, 'z', 0.017453292f * wp->f48);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(rotZMtx, rotYMtx, rotYMtx);

    if (wp->f44 > 90.0f && wp->f44 < 270.0f) {
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scaleMtx, wp->f3c, wp->f3c, -wp->f3c);
    } else {
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scaleMtx, wp->f3c, wp->f3c, wp->f3c);
    }

    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(transMtx, rotYMtx, transMtx);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(transMtx, scaleMtx, baseMtx);

    ((void (*)(u8))GXSetNumChans)(1);
    ((void (*)(s32, s32, s32, s32, u32, s32, s32))GXSetChanCtrl)(4, 0, 0, 0, 0, 0, 2);
    ((void (*)(u8))GXSetNumTexGens)(1);
    ((void (*)(s32, s32, s32, u32, s32, u32))GXSetTexCoordGen2)(0, 1, 4, 60, 0, 125);
    ((void (*)(u8))GXSetNumTevStages)(1);
    ((void (*)(s32, s32, s32, s32))GXSetTevOrder)(0, 0, 0, 4);
    ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevColorOp)(0, 0, 0, 0, 1, 0);
    ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevAlphaOp)(0, 0, 0, 0, 1, 0);
    ((void (*)(s32, s32, s32, s32, s32))GXSetTevColorIn)(0, 15, 15, 15, 8);
    ((void (*)(s32, s32, s32, s32, s32))GXSetTevAlphaIn)(0, 7, 5, 4, 7);
    ((void (*)(s32))GXSetCullMode)(0);
    ((void (*)(void))GXClearVtxDesc)();
    ((void (*)(s32, s32))GXSetVtxDesc)(9, 1);
    ((void (*)(s32, s32))GXSetVtxDesc)(13, 1);
    ((void (*)(s32, s32, s32, s32, u8))GXSetVtxAttrFmt)(0, 9, 1, 4, 0);
    ((void (*)(s32, s32, s32, s32, u8))GXSetVtxAttrFmt)(0, 13, 1, 4, 0);

    s32 colorSet = type % 10;
    s32 quadIdx = 0;
    wp++;
    for (s32 i = 1; i < *(s32 *)entry->unknown_0x8; i++, wp++) {
        if (wp->s40 != 0) {
            continue;
        }
        PSMTXTrans(transMtx, wp->x, wp->y, wp->z);
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scaleMtx, wp->f3c, wp->f3c, wp->f3c);
        ((void (*)(Mtx34, s8, f32))PSMTXRotRad)(rotYMtx, 'z', 0.017453292f * wp->f50);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(transMtx, scaleMtx, transMtx);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(transMtx, rotYMtx, transMtx);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(baseMtx, transMtx, partMtx);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(*(Mtx34 *)(cam + 0x54), partMtx, transMtx);
        ((void (*)(Mtx34, u32))GXLoadPosMtxImm)(transMtx, 0);
        ((void (*)(u32))GXSetCurrentMtx)(0);

        switch (wp->type) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8: {
                effGetTexObj(25, &texObj);
                ((void (*)(GXTexObj *, s32))GXLoadTexObj)(&texObj, 0);
                if (wp->type == 8) {
                    if (wp->i1c == 0) {
                        continue;
                    }
                    if (wp->i1c > 0 && wp->i38 == 0) {
                        continue;
                    }
                    lbl_8040a044[colorSet]->a = 0xff;
                } else {
                    lbl_8040a044[colorSet]->a = (u8)((wp->i38 * baseAlpha) / 255);
                }
                ((void (*)(s32, GXColor))GXSetChanMatColor)(4, *lbl_8040a044[colorSet]);
                ((void (*)(u8, s32, u16))GXBegin)(0x80, 0, 4);
                f32 w = 16.0f - (f32)quadIdx * 4.0f;
                f32 h = 16.0f - (f32)quadIdx * 4.0f;
                GXWGFifo.f32v = -w * 0.5f;
                GXWGFifo.f32v = h * 0.5f;
                GXWGFifo.f32v = 0.0f;
                GXWGFifo.f32v = 0.0f;
                GXWGFifo.f32v = 0.0f;

                GXWGFifo.f32v = w * 0.5f;
                GXWGFifo.f32v = h * 0.5f;
                GXWGFifo.f32v = 0.0f;
                GXWGFifo.f32v = 1.0f;
                GXWGFifo.f32v = 0.0f;

                GXWGFifo.f32v = w * 0.5f;
                GXWGFifo.f32v = -h * 0.5f;
                GXWGFifo.f32v = 0.0f;
                GXWGFifo.f32v = 1.0f;
                GXWGFifo.f32v = 1.0f;

                GXWGFifo.f32v = -w * 0.5f;
                GXWGFifo.f32v = -h * 0.5f;
                GXWGFifo.f32v = 0.0f;
                GXWGFifo.f32v = 0.0f;
                GXWGFifo.f32v = 1.0f;
                break;
            }
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18: {
                effGetTexObj(26, &texObj);
                ((void (*)(GXTexObj *, s32))GXLoadTexObj)(&texObj, 0);
                GXColor col;
                col.r = (u8)wp->i20;
                col.g = (u8)wp->i24;
                col.b = (u8)wp->i28;
                if (wp->type == 18 && wp->i1c == 0) {
                    continue;
                }
                col.a = (u8)((wp->i38 * baseAlpha) / 255);
                ((void (*)(s32, GXColor))GXSetChanMatColor)(4, col);
                ((void (*)(u8, s32, u16))GXBegin)(0x80, 0, 4);
                f32 sz = 4.0f;
                GXWGFifo.f32v = -sz * 0.5f;
                GXWGFifo.f32v = sz * 0.5f;
                GXWGFifo.f32v = 0.0f;
                GXWGFifo.f32v = 0.0f;
                GXWGFifo.f32v = 0.0f;

                GXWGFifo.f32v = sz * 0.5f;
                GXWGFifo.f32v = sz * 0.5f;
                GXWGFifo.f32v = 0.0f;
                GXWGFifo.f32v = 1.0f;
                GXWGFifo.f32v = 0.0f;

                GXWGFifo.f32v = sz * 0.5f;
                GXWGFifo.f32v = -sz * 0.5f;
                GXWGFifo.f32v = 0.0f;
                GXWGFifo.f32v = 1.0f;
                GXWGFifo.f32v = 1.0f;

                GXWGFifo.f32v = -sz * 0.5f;
                GXWGFifo.f32v = -sz * 0.5f;
                GXWGFifo.f32v = 0.0f;
                GXWGFifo.f32v = 0.0f;
                GXWGFifo.f32v = 1.0f;
                break;
            }
        }
    }
}

}
