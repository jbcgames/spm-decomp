#include <common.h>
#undef UNKNOWN_FUNCTION
#define UNKNOWN_FUNCTION(name)
#include <spm/casedrv.h>
#undef UNKNOWN_FUNCTION
#define UNKNOWN_FUNCTION(name) void name(void);
#include <spm/camdrv.h>
#include <spm/evtmgr.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <msl/string.h>

extern "C" {

extern s32 func_801177e4(void);
extern s32 func_801707a8(void);
extern void func_80070790(const char * name, Vec3 * v1, Vec3 * v2);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 func_801318f8(void);
extern s32 func_8014701c(void);
extern void marioGetGravUnitDown(Vec3 * out);
extern s32 marioGetGravity(void);
s32 func_80059268(HitObj * a, HitObj * b);
void func_8005adec(s32 id);
void func_8005ae08(s32 id);
void func_8005ae24(void);
void func_8005ae64(void);

CaseWork casedrv_work;
CaseWork * casedrv_wp = &casedrv_work;

void caseInit(void) {
    casedrv_wp->n = 0x80;
    casedrv_wp->entries = (CaseEntry *)__memAlloc(HEAP_MAIN, casedrv_wp->n * sizeof(CaseEntry));
    casedrv_wp->unknown_0x8[0] = 0;
}

void caseReInit(void) {
    CaseEntry * entry = casedrv_wp->entries;
    s32 i;
    for (i = 0; i < casedrv_wp->n; i++, entry++) {
        entry->flags &= ~1;
    }
    casedrv_wp->unknown_0x8[0] = 0;
}

s32 caseEntry(CaseEntDef * def) {
    CaseEntry * entry = casedrv_wp->entries;
    s32 i;

    for (i = 0; i < casedrv_wp->n; i++, entry++) {
        if (!(entry->flags & 1)) {
            break;
        }
    }

    if (i >= casedrv_wp->n) {
        __assert2("casedrv.c", 0x4f, "i < wp->n", "casedrv:Entry Over\n");
    }

    memset(entry, 0, sizeof(CaseEntry));
    entry->id = i;
    entry->flags = 0;
    entry->type = def->flags & ~0xc700;
    if (def->flags & 0x8000) {
        entry->flags |= 2;
    }
    if (def->flags & 0x4000) {
        entry->flags |= 0x40;
    }
    if (def->flags & 0x100) {
        entry->flags |= 0x100;
    }
    if (def->flags & 0x200) {
        entry->flags |= 0x200;
    }
    if (def->flags & 0x400) {
        entry->flags |= 0x400;
    }
    entry->flags |= 1;

    if (def->name != NULL) {
        if (strlen(def->name) >= 64) {
            __assert2("casedrv.c", 0x63, "strlen(ent->name) < 64", "\x96\xbc\x91\x4f\x92\xb7\x82\xb7\x82\xac\n");
        }
        strcpy(entry->name, def->name);
        if (hitNameToPtr(def->name) != NULL) {
            hitNameToPtr(def->name);
        }
    }

    if (def->name2 != NULL) {
        if (strlen(def->name2) >= 64) {
            __assert2("casedrv.c", 0x6c, "strlen(ent->name2) < 64", "\x96\xbc\x91\x4f\x92\xb7\x82\xb7\x82\xac\n");
        }
        strcpy(entry->name2, def->name2);
        if (hitNameToPtr(def->name2) != NULL) {
            hitNameToPtr(def->name2);
        }
    }

    entry->def_0xc = *(u32 *)def->unknown_0xc;
    entry->script = def->script;
    entry->scriptPriority = def->scriptPriority;
    entry->evtId = 0;
    memcpy(entry->lw, def->lw, sizeof(entry->lw));

    switch (entry->type) {
        case 2:
        case 5:
            if (strlen(entry->name) != 0) {
                hitObjAttrOn(0, entry->name, 0x8000000);
            }
            if (strlen(entry->name2) != 0) {
                hitObjAttrOn(0, entry->name2, 0x8000000);
            }
            break;
        case 14:
            if (strlen(entry->name) != 0) {
                hitObjAttrOn(0, entry->name, 0x80);
                if (hitGetAttr(hitNameToPtr(entry->name)) & 0x40000000) {
                    hitObjAttrOn(0, entry->name, 1);
                }
            }
            if (strlen(entry->name2) != 0) {
                hitObjAttrOn(0, entry->name2, 0x80);
                if (hitGetAttr(hitNameToPtr(entry->name2)) & 0x40000000) {
                    hitObjAttrOn(0, entry->name2, 1);
                }
            }
            break;
    }

    return i;
}

void caseDelete(s32 id) {
    CaseEntry * entry = &casedrv_wp->entries[id];
    s32 i;
    CaseEntry * ep;

    if (!(entry->flags & 1)) {
        return;
    }
    entry->flags &= ~1;

    if (strlen(entry->name) != 0) {
        ep = casedrv_wp->entries;
        for (i = 0; i < casedrv_wp->n; i++, ep++) {
            if ((ep->flags & 1) && entry != ep &&
                (strcmp(entry->name, ep->name) == 0 ||
                 strcmp(entry->name, ep->name2) == 0)) {
                break;
            }
        }
        if (i >= casedrv_wp->n) {
            hitObjAttrOff(0, entry->name, 0x08000000);
        }
    }

    if (strlen(entry->name2) != 0) {
        ep = casedrv_wp->entries;
        for (i = 0; i < casedrv_wp->n; i++, ep++) {
            if ((ep->flags & 1) && entry != ep &&
                (strcmp(entry->name2, ep->name2) == 0 ||
                 strcmp(entry->name2, ep->name) == 0)) {
                break;
            }
        }
        if (i >= casedrv_wp->n) {
            hitObjAttrOff(0, entry->name2, 0x08000000);
        }
    }
}

s32 func_80059268(HitObj * a, HitObj * b) {
    if (a == NULL || b == NULL) {
        return 0;
    }
    if (a->joint != NULL && b->joint != NULL && strcmp(a->joint->name, b->joint->name) == 0) {
        return 1;
    }
    if (a->child != NULL) {
        return func_80059268(a->child, b);
    }
    if (a->nextSibling != NULL) {
        return func_80059268(a->nextSibling, b);
    }
    return 0;
}

static inline u32 getCaseBtnMask(void) {
    if (!(marioGetPtr()->flags & 0x10)) {
        switch (marioGetGravity()) {
            case 0: return 2;
            case 1: return 1;
            case 2: return 4;
            default: return 8;
        }
    } else {
        switch (marioGetGravity()) {
            case 0: return 1;
            case 1: return 2;
            case 2: return 8;
            default: return 4;
        }
    }
}

void caseMain(void) {
    MarioWork * mp;
    u16 btn;
    s8 joyY;
    HitObj * h1c;
    Vec3 grav;
    Vec3 pos;
    Vec3 v1, v2;
    s32 i, j, k;
    CaseEntry * entry;
    const char * name;
    HitObj * h1;
    HitObj * h2;
    s32 val;
    EvtEntry * evt;

    if (spmarioGetSystemLevel() != 0 || gp->unknown_0xe0 != 0) {
        return;
    }

    mp = marioGetPtr();
    btn = *(u16 *)((u8 *)mp + 0x314);
    joyY = (s8)mp->pseudoJoystickY;
    h1c = *(HitObj **)((u8 *)mp + 0x1cc);

    if ((mp->character != 0 && mp->character != 1 && mp->character != 2 &&
         mp->character != 0x46 && mp->character != 0x12) ||
        func_801177e4() != 0 || ((s32 (*)(s32))func_801c3bb8)(0) != 0 || (mp->flags & 0x40000000)) {
        btn = 0;
        h1c = NULL;
        if (joyY > 0) {
            joyY = 0;
        }
    }

    if (*(s32 *)((u8 *)mp + 0x3b0) != 0 || camUnusedCheck() != 0) {
        return;
    }

    marioGetGravUnitDown(&grav);

    for (i = 0; i < casedrv_wp->n; i++) {
        entry = &casedrv_wp->entries[i];
        if (!(entry->flags & 1) || (entry->flags & 0x10) || (entry->flags & 0x20)) {
            continue;
        }

        for (k = 0; k < 2; k++) {
            name = (k == 0) ? entry->name : entry->name2;
            if (name[0] == '\0') {
                continue;
            }

            switch (marioGetGravity()) {
                case 1:
                    if (!(entry->flags & 0x100)) {
                        continue;
                    }
                    break;
                case 2:
                    if (!(entry->flags & 0x200)) {
                        continue;
                    }
                    break;
                case 3:
                    if (!(entry->flags & 0x400)) {
                        continue;
                    }
                    break;
                default:
                    if (entry->flags & 0x700) {
                        continue;
                    }
                    break;
            }

            switch (entry->type) {
                case 0:
                    for (j = 0; j < mp->numHitObjRideArray; j++) {
                        if (mp->hitObjRideArray[j] != NULL &&
                            strcmp(hitGetName(mp->hitObjRideArray[j]), name) == 0) {
                            entry->flags |= 0x10;
                        }
                    }
                    break;
                case 1:
                    for (j = 0; j < mp->numHitObjRideArray; j++) {
                        if (mp->hitObjRideArray[j] != NULL &&
                            strcmp(hitGetName(mp->hitObjRideArray[j]),
                                   camCheck3d(5) ? entry->name2 : entry->name) == 0) {
                            break;
                        }
                    }
                    if (j >= mp->numHitObjRideArray) {
                        entry->flags |= 0x10;
                    }
                    break;
                case 2:
                    for (j = 0; j < mp->numHitObjRideArray; j++) {
                        if (mp->hitObjRideArray[j] != NULL &&
                            strcmp(hitGetName(mp->hitObjRideArray[j]), name) == 0 &&
                            (btn & getCaseBtnMask()) &&
                            !(btn & ~getCaseBtnMask())) {
                            entry->flags |= 0x10;
                        }
                    }
                    break;
                case 3:
                    for (j = 0; j < mp->numHitObjRideArray; j++) {
                        if (mp->hitObjRideArray[j] != NULL &&
                            strcmp(hitGetName(mp->hitObjRideArray[j]), name) == 0) {
                            if (grav.y < 0.0f) {
                                if (joyY > 60) {
                                    entry->flags |= 0x10;
                                }
                            } else {
                                if (joyY < -60) {
                                    entry->flags |= 0x10;
                                }
                            }
                        }
                    }
                    break;
                case 4:
                    if (mp->hitObjs1[0] != NULL &&
                        strcmp(hitGetName(mp->hitObjs1[0]), name) == 0) {
                        entry->flags |= 0x10;
                    }
                    break;
                case 5:
                    if (camCheck3d(mp->camId) == 0) {
                        if (btn & getCaseBtnMask()) {
                            if (mp->hitObjs1[0] != NULL &&
                                strcmp(hitGetName(mp->hitObjs1[0]), name) == 0) {
                                entry->flags |= 0x10;
                            }
                            if (*(HitObj **)((u8 *)mp + 0x1f8) != NULL &&
                                strcmp(hitGetName(*(HitObj **)((u8 *)mp + 0x1f8)), name) == 0) {
                                entry->flags |= 0x10;
                            }
                            if (*(HitObj **)((u8 *)mp + 0x1f4) != NULL &&
                                strcmp(hitGetName(*(HitObj **)((u8 *)mp + 0x1f4)), name) == 0) {
                                entry->flags |= 0x10;
                            }
                        }
                    } else {
                        if (h1c != NULL && strcmp(hitGetName(h1c), name) == 0) {
                            entry->flags |= 0x10;
                        }
                    }
                    break;
                case 6:
                    for (j = 0; j < mp->numHitObjHeadArray; j++) {
                        if (mp->hitObjHeadArray[j] != NULL &&
                            strcmp(hitGetName(mp->hitObjHeadArray[j]), name) == 0) {
                            entry->flags |= 0x10;
                        }
                    }
                    break;
                case 7:
                    for (j = 0; j < mp->numHitObjHeadArray; j++) {
                        if (mp->hitObjHeadArray[j] != NULL &&
                            strcmp(hitGetName(mp->hitObjHeadArray[j]), name) == 0) {
                            if (grav.y < 0.0f) {
                                if (joyY < -60) {
                                    entry->flags |= 0x10;
                                }
                            } else {
                                if (joyY > 60) {
                                    entry->flags |= 0x10;
                                }
                            }
                        }
                    }
                    break;
                case 8:
                    for (j = 0; j < mp->hitobj_related1; j++) {
                        if (mp->hitObj9Array[j] != NULL &&
                            strcmp(hitGetName(mp->hitObj9Array[j]), name) == 0) {
                            entry->flags |= 0x10;
                        }
                    }
                    break;
                case 9:
                    if (mp->cudgeFloorHitObj != NULL &&
                        strcmp(hitGetName(mp->cudgeFloorHitObj), name) == 0) {
                        entry->flags |= 0x10;
                    }
                    break;
                case 10:
                    if (h1c != NULL && strcmp(hitGetName(h1c), name) == 0) {
                        entry->flags |= 0x10;
                    }
                    break;
                case 11:
                    for (j = 0; j < *(s32 *)((u8 *)mp + 0xcbc); j++) {
                        if (*(HitObj **)((u8 *)mp + 0xc44 + j * 4) != NULL &&
                            strcmp(hitGetName(*(HitObj **)((u8 *)mp + 0xc44 + j * 4)), name) == 0) {
                            entry->flags |= 0x10;
                        }
                    }
                    break;
                case 12:
                    if (*(HitObj **)((u8 *)mp + 0x200) != NULL &&
                        strcmp(hitGetName(*(HitObj **)((u8 *)mp + 0x200)), name) == 0) {
                        entry->flags |= 0x10;
                    }
                    break;
                case 13:
                    for (j = 0; j < mp->numHitObjRideArray; j++) {
                        if (mp->hitObjRideArray[j] != NULL &&
                            strcmp(hitGetName(mp->hitObjRideArray[j]), name) == 0 &&
                            func_801707a8() != 0) {
                            entry->flags |= 0x10;
                        }
                    }
                    break;
                case 14:
                    if (mp->hitObjs1[1] != NULL &&
                        strcmp(hitGetName(mp->hitObjs1[1]), name) == 0) {
                        entry->flags |= 0x10;
                    }
                    if (!(entry->flags & 0x10)) {
                        for (j = 0; j < mp->numHitObjRideArray; j++) {
                            if (mp->hitObjRideArray[j] != NULL &&
                                strcmp(hitGetName(mp->hitObjRideArray[j]), name) == 0) {
                                entry->flags |= 0x10;
                            }
                        }
                    }
                    if (!(entry->flags & 0x10)) {
                        for (j = 0; j < mp->numHitObjHeadArray; j++) {
                            if (mp->hitObjHeadArray[j] != NULL &&
                                strcmp(hitGetName(mp->hitObjHeadArray[j]), name) == 0) {
                                entry->flags |= 0x10;
                            }
                        }
                    }
                    if (!(entry->flags & 0x10) && camCheck3d(5) == 0) {
                        if (!(hitNameToPtr(name)->flags & 0x81)) {
                            f32 d1;
                            hitObjGetPos(name, &pos);
                            func_80070790(name, &v1, &v2);
                            d1 = distABf(pos.x, pos.y, v2.x, v2.y);
                            if (d1 > distABf(pos.x, pos.y, mp->position.x, mp->position.y + func_801318f8() * 0.5f)) {
                                entry->flags |= 0x10;
                            }
                        }
                    }
                    if (!func_8014701c()) {
                        entry->flags &= ~0x10;
                    }
                    if (strcmp(gp->mapName, "sp1_06") == 0) {
                        if (strcmp("A2D_h_BH_3", name) == 0) {
                            if (mp->flags & 0x02000000) {
                                entry->flags &= ~0x10;
                            }
                        } else {
                            if (!(mp->flags & 0x02000000)) {
                                entry->flags &= ~0x10;
                            }
                        }
                    }
                    break;
                case 15:
                    if (mp->hitObjs1[1] != NULL &&
                        strcmp(hitGetName(mp->hitObjs1[1]), name) == 0) {
                        entry->flags |= 0x10;
                    }
                    if (!(entry->flags & 0x10)) {
                        for (j = 0; j < mp->numHitObjRideArray; j++) {
                            if (mp->hitObjRideArray[j] != NULL &&
                                strcmp(hitGetName(mp->hitObjRideArray[j]), name) == 0) {
                                entry->flags |= 0x10;
                            }
                        }
                    }
                    if (!(entry->flags & 0x10)) {
                        for (j = 0; j < mp->numHitObjHeadArray; j++) {
                            if (mp->hitObjHeadArray[j] != NULL &&
                                strcmp(hitGetName(mp->hitObjHeadArray[j]), name) == 0) {
                                entry->flags |= 0x10;
                            }
                        }
                    }
                    break;
                case 16:
                case 17:
                    h1 = hitNameToPtr(name);
                    h2 = hitNameToPtr((k == 0) ? entry->name2 : entry->name);
                    val = 0;
                    if (h1 != NULL) {
                        val = *(s16 *)((u8 *)h1 + 0xe0);
                    }
                    if (h2 != NULL) {
                        val += *(s16 *)((u8 *)h2 + 0xe0);
                    }
                    if (entry->type == 16) {
                        if (val >= 0x40) {
                            entry->flags |= 0x10;
                        }
                    } else {
                        if (val >= 0x100) {
                            entry->flags |= 0x10;
                        }
                    }
                    break;
                case 18:
                    if (mp->flags & 0x40000000) {
                        for (j = 0; j < mp->numHitObjRideArray; j++) {
                            if (func_80059268(hitNameToPtr(name), mp->hitObjInteractArray[j]) != 0) {
                                entry->flags |= 0x10;
                                break;
                            }
                        }
                    }
                    break;
                case 19:
                    if (camCheck3d(mp->camId) == 0 && casedrv_wp->unknown_0x8[0] != 0) {
                        entry->flags |= 0x10;
                        casedrv_wp->unknown_0x8[0] = 0;
                    }
                    break;
                case 20:
                    if (camCheck3d(mp->camId) != 0 && casedrv_wp->unknown_0x8[0] == 0) {
                        entry->flags |= 0x10;
                        casedrv_wp->unknown_0x8[0] = 1;
                    }
                    break;
            }
        }
    }

    for (i = 0; i < casedrv_wp->n; i++) {
        entry = &casedrv_wp->entries[i];
        if ((entry->flags & 1) && (entry->flags & 0x10)) {
            if (!evtCheckID(entry->evtId)) {
                entry->evtId = 0;
            }
            if (entry->evtId == 0) {
                evt = evtEntry(entry->script, (u32)entry->scriptPriority, 0x20);
                *(s32 *)((u8 *)evt + 0x164) = entry->id;
                entry->evtId = evt->id;
                memcpy(evt->lw, entry->lw, 0x40);
            }
            entry->flags &= ~0x10;
        }
    }
}

CaseEntry * caseCheckHitObj(HitObj * hitObj) {
    CaseEntry * entry = casedrv_wp->entries;
    s32 i;

    for (i = 0; i < casedrv_wp->n; i++, entry++) {
        if ((entry->flags & 1) && !(entry->flags & 0x20)) {
            switch (marioGetGravity()) {
                case 1:
                    if (!(entry->flags & 0x100)) {
                        continue;
                    }
                    break;
                case 2:
                    if (!(entry->flags & 0x200)) {
                        continue;
                    }
                    break;
                case 3:
                    if (!(entry->flags & 0x400)) {
                        continue;
                    }
                    break;
                default:
                    if (entry->flags & 0x700) {
                        continue;
                    }
                    break;
            }
            if (strcmp(hitGetName(hitObj), entry->name) == 0 ||
                strcmp(hitGetName(hitObj), entry->name2) == 0) {
                return entry;
            }
        }
    }
    return NULL;
}

CaseEntry * caseCheckHitObj2(HitObj * hitObj) {
    CaseEntry * entry = casedrv_wp->entries;
    s32 i;

    for (i = 0; i < casedrv_wp->n; i++, entry++) {
        if ((entry->flags & 1) && !(entry->flags & 0x20)) {
            if (entry->type == 0 || entry->type == 2 || entry->type == 3 || entry->type == 13) {
                if (strcmp(hitGetName(hitObj), entry->name) == 0 ||
                    strcmp(hitGetName(hitObj), entry->name2) == 0) {
                    return entry;
                }
            }
        }
    }
    return NULL;
}

CaseEntry * caseIdToPtr(s32 id) {
    CaseEntry * entry = &casedrv_wp->entries[id];
    if (entry->flags & 1) {
        return entry;
    }
    return NULL;
}

void func_8005adec(s32 id) {
    casedrv_wp->entries[id].flags |= 0x20;
}

void func_8005ae08(s32 id) {
    casedrv_wp->entries[id].flags &= ~0x20;
}

void func_8005ae24(void) {
    CaseEntry * entry = casedrv_wp->entries;
    s32 i;

    for (i = 0; i < casedrv_wp->n; i++, entry++) {
        if (entry->flags & 1) {
            entry->flags |= 0x20;
        }
    }
}

void func_8005ae64(void) {
    CaseEntry * entry = casedrv_wp->entries;
    s32 i;

    for (i = 0; i < casedrv_wp->n; i++, entry++) {
        if (entry->flags & 1) {
            entry->flags &= ~0x20;
        }
    }
}

}
