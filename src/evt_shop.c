#include <common.h>

#ifdef __cplusplus
extern "C" {
extern const char lbl_80332a30[];
#endif

typedef struct {
    s32 points;
    s32 itemId;
} ShopPointReward;

extern u8 itemDataTable[];
extern ShopPointReward lbl_8041e0b0[];
extern s32 lbl_8050fec8[];
extern s32 lbl_8050fe88[];
extern s32 lbl_8050ff8c[];

extern u8 *pouchGetPtr(void);
extern s32 evtGetValue(u8 *evt, s32 expr);
extern s32 evtSetValue(u8 *evt, s32 expr, s32 val);
extern u8 *evtNpcNameToPtr(u8 *evt, s32 name);
extern void evtStopID(s32 id);
extern const char *msgSearch(const char *key);
extern s32 pouchCountMapsOwned(void);
extern s32 irand(s32 max);
extern u32 pouchCheckRecipeKnown(s32 id);
extern void pouchRegisterRecipeKnown(s32 id);

s32 evt_shop_clear_shop_points(u8 *evt, s32 isFirstCall);
s32 evt_shop_add_shop_point(u8 *evt, s32 isFirstCall);
s32 func_8010d2b8(u8 *evt, s32 isFirstCall);
s32 evt_shop_get_shop_points(u8 *evt, s32 isFirstCall);
s32 evt_shop_get_buy_price(u8 *evt, s32 isFirstCall);
s32 func_8010ea10(u8 *evt, s32 isFirstCall);
s32 evt_shop_check_all_maps_owned(u8 *evt, s32 isFirstCall);
s32 func_8010db80(u8 *evt, s32 isFirstCall);
s32 func_8010e110(u8 *evt, s32 isFirstCall);
s32 evt_shop_set_point_reward_collected(u8 *evt, s32 isFirstCall);
s32 evt_shop_add_charm(u8 *evt, s32 isFirstCall);
s32 func_8010ea78(u8 *evt, s32 isFirstCall);
s32 evt_shop_get_point_reward(u8 *evt, s32 isFirstCall);
s32 evt_shop_get_card_give_info(u8 *evt, s32 isFirstCall);
s32 func_801103b8(u8 *evt, s32 isFirstCall);
s32 evt_shop_count_cards(u8 *evt, s32 isFirstCall);
s32 evt_shop_remove_item(u8 *evt, s32 isFirstCall);

s32 evt_shop_clear_shop_points(u8 *evt, s32 isFirstCall) {
    u8 *pouch = pouchGetPtr();
    (void)evt;
    (void)isFirstCall;
    *(s32 *)(pouch + 0x104) = 0;
    *(u32 *)(pouch + 0x108) = 0;
    return 2;
}

s32 evt_shop_add_shop_point(u8 *evt, s32 isFirstCall) {
    u8 *pouch = pouchGetPtr();
    (void)evt;
    (void)isFirstCall;
    *(s32 *)(pouch + 0x104) += 1;
    if (*(s32 *)(pouch + 0x104) > 300) {
        *(s32 *)(pouch + 0x104) = 300;
    }
    return 2;
}

s32 func_8010d2b8(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 name = evtGetValue(evt, args[0]);
    u8 *npc = evtNpcNameToPtr(evt, name);
    (void)isFirstCall;
    evtStopID(*(s32 *)(npc + 0x394));
    return 2;
}

s32 evt_shop_get_shop_points(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *pouch = pouchGetPtr();
    (void)isFirstCall;
    evtSetValue(evt, args[0], *(s32 *)(pouch + 0x104));
    return 2;
}

s32 evt_shop_get_buy_price(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 itemId = evtGetValue(evt, args[0]);
    (void)isFirstCall;
    evtSetValue(evt, args[1], (s32)*(u16 *)(itemDataTable + itemId * 0x2c + 0x18));
    return 2;
}

s32 func_8010ea10(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 itemId = evtGetValue(evt, args[0]);
    const char *msg = msgSearch(*(const char **)(itemDataTable + itemId * 0x2c + 0x10));
    (void)isFirstCall;
    evtSetValue(evt, args[1], (s32)msg);
    return 2;
}

s32 evt_shop_check_all_maps_owned(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;
    if (pouchCountMapsOwned() == 0x30) {
        evtSetValue(evt, args[0], 1);
    } else {
        evtSetValue(evt, args[0], 0);
    }
    return 2;
}

s32 func_8010db80(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 a = evtGetValue(evt, args[0]);
    s32 b = evtGetValue(evt, args[1]);
    (void)isFirstCall;
    if (a == 0) {
        evtSetValue(evt, b - 129999975, 1);
    } else {
        evtSetValue(evt, b - 129999942, 1);
    }
    return 2;
}

s32 func_8010e110(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 a = evtGetValue(evt, args[0]);
    s32 b = evtGetValue(evt, args[1]);
    (void)isFirstCall;
    if (a == 0) {
        evtSetValue(evt, b - 129999909, 1);
    } else {
        evtSetValue(evt, b - 129999876, 1);
    }
    return 2;
}

s32 evt_shop_set_point_reward_collected(u8 *evt, s32 isFirstCall) {
    ShopPointReward *p = lbl_8041e0b0;
    u8 *pouch = pouchGetPtr();
    s32 pts = *(s32 *)(pouch + 0x104);
    s32 i = 0;
    u32 mask = *(u32 *)(pouch + 0x108);
    (void)evt;
    (void)isFirstCall;
    while (p->points != -1) {
        if (p->points <= pts) {
            u32 bit = 1U << i;
            if (!(mask & bit)) {
                *(u32 *)(pouch + 0x108) |= bit;
                return 2;
            }
        }
        i++;
        p++;
    }
    return 2;
}

s32 evt_shop_add_charm(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 tier = evtGetValue(evt, args[0]);
    u8 *pouch = pouchGetPtr();
    (void)isFirstCall;
    switch (tier) {
        case 0:
            *(s32 *)(pouch + 0x348) = 5;
            break;
        case 1:
            *(s32 *)(pouch + 0x348) = 10;
            break;
        case 2:
            *(s32 *)(pouch + 0x348) = 15;
            break;
    }
    *(s32 *)(pouch + 0x34c) = irand(50) + 20;
    return 2;
}

s32 func_8010ea78(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 itemId = evtGetValue(evt, args[0]);
    (void)isFirstCall;
    if (itemId < 0x78) {
        evtSetValue(evt, args[1], 0);
        return 2;
    }
    if (pouchCheckRecipeKnown(itemId) == 1U) {
        evtSetValue(evt, args[1], 0);
    } else {
        evtSetValue(evt, args[1], 1);
    }
    pouchRegisterRecipeKnown(itemId);
    return 2;
}

s32 evt_shop_get_point_reward(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    ShopPointReward *p = lbl_8041e0b0;
    u8 *pouch = pouchGetPtr();
    s32 i = 0;
    s32 pts = *(s32 *)(pouch + 0x104);
    u32 mask = *(u32 *)(pouch + 0x108);
    (void)isFirstCall;
    while (p->points != -1) {
        if (p->points <= pts) {
            if (!(mask & (1U << i))) {
                evtSetValue(evt, args[0], p->itemId);
                evtSetValue(evt, args[1], (s32)msgSearch(*(const char **)(itemDataTable + p->itemId * 0x2c + 0x10)));
                return 2;
            }
        }
        i++;
        p++;
    }
    evtSetValue(evt, args[0], 0);
    return 2;
}

s32 evt_shop_get_card_give_info(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 itemId = evtGetValue(evt, args[0]);
    u8 *item = itemDataTable + itemId * 0x2c;
    (void)isFirstCall;
    if (((u8 *)pouchGetPtr())[itemId - 0xe] >= 99) {
        evtSetValue(evt, args[1], 1);
        evtSetValue(evt, args[2], (s32)msgSearch(*(const char **)(item + 0x10)));
        evtSetValue(evt, args[3], (s32)*(u16 *)(item + 4) - 0x87);
        evtSetValue(evt, args[4], (s32)*(u16 *)(item + 0x1a));
        return 2;
    }
    evtSetValue(evt, args[1], 0);
    evtSetValue(evt, args[2], (s32)msgSearch(*(const char **)(item + 0x10)));
    evtSetValue(evt, args[3], (s32)*(u16 *)(item + 4) - 0x87);
    evtSetValue(evt, args[4], 0);
    return 2;
}


s32 func_801103b8(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 val = evtGetValue(evt, args[0]);
    s32 i;
    (void)isFirstCall;
    for (i = 0; i < 0x30; i++) {
        if (lbl_8050fec8[i] == -1 || lbl_8050fec8[i] == val) {
            break;
        }
    }
    if (lbl_8050fec8[i] != -1) {
        for (; i < 0x30; i++) {
            lbl_8050fec8[i] = lbl_8050fec8[i + 1];
        }
    }
    return 2;
}

s32 evt_shop_count_cards(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 mode = evtGetValue(evt, args[0]);
    u8 *pouch = pouchGetPtr();
    s32 count = 0;
    (void)isFirstCall;
    switch (mode) {
        case 0: {
            s32 i;
            for (i = 0; i < 15; i++) {
                if (lbl_8050fe88[i] == -1) {
                    break;
                }
                count++;
            }
            break;
        }
        case 1: {
            s32 i;
            for (i = 0; i < 256; i++) {
                if (pouch[0x10c + i] != 0) {
                    count++;
                }
            }
            break;
        }
    }
    evtSetValue(evt, args[1], count);
    return 2;
}

s32 evt_shop_remove_item(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 val = evtGetValue(evt, args[0]);
    s32 i;
    (void)isFirstCall;
    evtGetValue(evt, args[1]);
    for (i = 0; i < 8; i++) {
        if (lbl_8050ff8c[i] == -1 || lbl_8050ff8c[i] == val) {
            break;
        }
    }
    if (lbl_8050ff8c[i] != -1) {
        for (; i < 8; i++) {
            lbl_8050ff8c[i] = lbl_8050ff8c[i + 1];
        }
    }
    evtSetValue(evt, args[2], 0);
    return 2;
}


extern s32 pouchCheckHaveItem(s32 id);

s32 evt_shop_remove_card(u8 *evt, s32 isFirstCall);
s32 evt_shop_build_map_table(u8 *evt, s32 isFirstCall);

s32 evt_shop_remove_card(u8 *evt, s32 isFirstCall) {
    s32 cardId;
    s32 mode;
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *pouch;
    mode = evtGetValue(evt, args[0]);
    cardId = evtGetValue(evt, args[1]);
    pouch = pouchGetPtr();
    (void)isFirstCall;
    switch (mode) {
        case 0: {
            s32 i;
            pouch[cardId + 0xf2]--;
            for (i = 0; i < 15; i++) {
                if (lbl_8050fe88[i] == -1 || lbl_8050fe88[i] == cardId) {
                    break;
                }
            }
            if (lbl_8050fe88[i] != -1) {
                for (; i < 15; i++) {
                    lbl_8050fe88[i] = lbl_8050fe88[i + 1];
                }
            }
            /* fallthrough */
        }
        case -1: {
            s32 i;
            for (i = 0; i < 15; i++) {
                evtSetValue(evt, -170000000 + 0x19 + i * 2, lbl_8050fe88[i] >> 8);
                evtSetValue(evt, -170000000 + 0x1a + i * 2, lbl_8050fe88[i] & 0xff);
            }
            break;
        }
        case 1:
            pouch[cardId - 0xe]--;
            pouch[cardId + 0xf2]++;
            if (pouch[cardId + 0xf2] > 99) {
                pouch[cardId + 0xf2] = 99;
            }
            break;
    }
    return 2;
}

s32 evt_shop_build_map_table(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 *out;
    s32 limit, count, i;
    s32 seq = evtGetValue(evt, -170000000);
    (void)isFirstCall;
    if (seq < 0xb) limit = 6;
    else if (seq < 0x42) limit = 8;
    else if (seq < 0x65) limit = 9;
    else if (seq < 0x81) limit = 10;
    else if (seq < 0xb3) limit = 8;
    else if (seq < 0xe1) limit = 9;
    else if (seq < 0x124) limit = 12;
    else if (seq < 0x167) limit = 8;
    else limit = (seq < 0x1a5) ? 11 : 12;

    if (evtGetValue(evt, -130000000 + 14) == 0) {
        evtSetValue(evt, -170000000 + 2, 6);
    }
    if (evtGetValue(evt, -130000000 + 0x1c7) != 0) {
        limit = evtGetValue(evt, -170000000 + 2);
    } else {
        if (limit < evtGetValue(evt, -170000000 + 2)) {
            limit = evtGetValue(evt, -170000000 + 2);
        }
        evtSetValue(evt, -130000000 + 0x1c7, 1);
    }

    out = lbl_8050fec8;
    count = 0;
    i = 0;
    while (count < limit) {
        if (i >= 0x30) {
            break;
        }
        if (pouchCheckHaveItem(i + 0xea)) {
            i++;
            continue;
        }
        if (*(u16 *)(itemDataTable + i * 0x2c + 0x285c) > evtGetValue(evt, -170000000)) {
            i++;
            continue;
        }
        *out++ = i + 0xea;
        count++;
        i++;
    }
    lbl_8050fec8[count] = -1;
    if (evtGetValue(evt, -170000000 + 2) < count) {
        evtSetValue(evt, *args++, 1);
    } else {
        evtSetValue(evt, *args++, 0);
    }
    evtSetValue(evt, -170000000 + 2, count);
    evtSetValue(evt, *args, count);
    return 2;
}


extern u8 * itemNameToPtr(const char * name);
extern void iconFlagOn(const char * name, s32 flag);
extern f32 evtGetFloat(u8 * evt, s32 expr);
extern void * func_800bcfc0(s32 a, f32 x, f32 y, f32 z);
extern void effSetName(void * eff, const char * name);
extern void * effNameToPtr(const char * name);
extern void itemDelete(const char * name);
extern u8 * itemEntry(const char * name, s32 id, s32 mode, f32 x, f32 y, f32 z, s32 a6, s32 a7);
extern char * strncpy(char * dst, const char * src, u32 n);
extern s32 sscanf(const char * str, const char * fmt, ...);
extern s32 sprintf(char * dst, const char * fmt, ...);
extern char * strstr(const char * hay, const char * needle);
extern const char * lbl_804065e8[];
extern char lbl_8050fcd0[];
extern s32 func_8003bc78(s32 * tbl, s32 a1, s32 a2);
extern void spsndSFXOn(const char * name);
extern s32 func_8003c8a8(s32 id);
extern void func_8003c90c(s32 id);
extern s32 pouchGetCoin(void);
extern s32 spsndSFX_chkName(const char * name);
extern u8 * lbl_805ae030;
extern u8 lbl_805ae940;

s32 evt_shop_handle_roten_item_flag(u8 * evt, s32 isFirstCall);
s32 evt_shop_init_card_item_flags(u8 * evt, s32 isFirstCall);
s32 func_8010eb1c(u8 * evt, s32 isFirstCall);
s32 func_801108f4(u8 * evt, s32 isFirstCall);
s32 func_80111334(u8 * evt, s32 isFirstCall);
s32 func_8010d5b8(u8 * evt, s32 isFirstCall);
s32 func_8010d3d4(u8 * evt, s32 isFirstCall);
s32 func_8010da90(u8 * evt, s32 isFirstCall);
s32 func_8010e020(u8 * evt, s32 isFirstCall);
s32 evt_shop_get_fortune_message(u8 * evt, s32 isFirstCall);
s32 evt_shop_flimm_select_item(u8 * evt, s32 isFirstCall);
s32 evt_shop_get_map_info(u8 * evt, s32 isFirstCall);
s32 evt_shop_select_item(u8 * evt, s32 isFirstCall);
s32 evt_shop_wait_coin_sfx(u8 * evt, s32 isFirstCall);

s32 evt_shop_handle_roten_item_flag(u8 * evt, s32 isFirstCall) {
    u8 * item = itemNameToPtr(lbl_80332a30 + 0x217);
    (void)evt; (void)isFirstCall;
    if (item != NULL) {
        iconFlagOn((const char *)(item + 4), 0x40);
    }
    return 2;
}

s32 evt_shop_init_card_item_flags(u8 * evt, s32 isFirstCall) {
    u8 * item = itemNameToPtr((lbl_80332a30 + 0x1d7));
    (void)evt; (void)isFirstCall;
    if (item != NULL) {
        iconFlagOn((const char *)(item + 4), 0x40);
    }
    return 2;
}

s32 func_8010eb1c(u8 * evt, s32 isFirstCall) {
    u8 * item = itemNameToPtr((lbl_80332a30 + 0x166));
    (void)evt; (void)isFirstCall;
    if (item != NULL) {
        iconFlagOn((const char *)(item + 4), 0x40);
    }
    return 2;
}

s32 func_801108f4(u8 * evt, s32 isFirstCall) {
    u8 * item = itemNameToPtr((lbl_80332a30 + 0x1e1));
    (void)evt; (void)isFirstCall;
    if (item != NULL) {
        iconFlagOn((const char *)(item + 4), 0x40);
    }
    return 2;
}

s32 func_80111334(u8 * evt, s32 isFirstCall) {
    u8 * item = itemNameToPtr(lbl_80332a30 + 0x217);
    (void)evt; (void)isFirstCall;
    if (item != NULL) {
        iconFlagOn((const char *)(item + 4), 0x40);
    }
    return 2;
}

s32 func_8010d5b8(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    if (isFirstCall) {
        f32 x = evtGetFloat(evt, args[0]);
        f32 y = evtGetFloat(evt, args[1]);
        f32 z = evtGetFloat(evt, args[2]);
        effSetName(func_800bcfc0(3, x, y, z), (lbl_80332a30 + 0x77));
    }
    if (effNameToPtr((lbl_80332a30 + 0x77)) != NULL) {
        return 0;
    }
    return 2;
}

s32 func_8010d3d4(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    s32 id = evtGetValue(evt, args[0]);
    s32 itemId;
    u8 * item;
    (void)isFirstCall;
    if (itemNameToPtr((lbl_80332a30 + 0x4b)) != NULL) {
        itemDelete((lbl_80332a30 + 0x4b));
    }
    switch (id) {
        case 0: itemId = 0x53; break;
        case 1: itemId = 0x64; break;
        case 2: itemId = 0x63; break;
        default: itemId = 0x62; break;
    }
    item = itemEntry((lbl_80332a30 + 0x4b), itemId, 2, -265.0f, 20.0f, -540.0f, 0, 0);
    if (item != NULL) {
        iconFlagOn((const char *)(item + 4), 0x40);
    }
    return 2;
}

s32 func_8010da90(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    s32 idx = evtGetValue(evt, args[0]);
    const char * str = (const char *)evtGetValue(evt, args[1]);
    char buf[0x80];
    char tmp[0x80];
    s32 val;
    s32 i;
    (void)isFirstCall;
    strncpy(buf, str, 0x7f);
    for (i = 0; i < 0x7f; i++) {
        if (buf[i] == ',') {
            buf[i] = ' ';
        }
    }
    buf[i] = '\0';
    sscanf(buf, (lbl_80332a30 + 0x9b), tmp, &val);
    sprintf(buf, (lbl_80332a30 + 0xa1), idx);
    evtSetValue(evt, args[2], (s32)msgSearch(buf));
    evtSetValue(evt, args[3], val);
    return 2;
}

s32 func_8010e020(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    s32 idx = evtGetValue(evt, args[0]);
    const char * str = (const char *)evtGetValue(evt, args[1]);
    char buf[0x80];
    char tmp[0x80];
    s32 val;
    s32 i;
    (void)isFirstCall;
    strncpy(buf, str, 0x7f);
    for (i = 0; i < 0x7f; i++) {
        if (buf[i] == ',') {
            buf[i] = ' ';
        }
    }
    buf[i] = '\0';
    sscanf(buf, (lbl_80332a30 + 0x9b), tmp, &val);
    sprintf(buf, (lbl_80332a30 + 0xc8), idx);
    evtSetValue(evt, args[2], (s32)msgSearch(buf));
    evtSetValue(evt, args[3], val);
    return 2;
}

s32 evt_shop_get_fortune_message(u8 * evt, s32 isFirstCall) {
    u8 * pouch = pouchGetPtr();
    const char * enddata = lbl_80332a30 + 0x55;
    s32 * args = *(s32 **)(evt + 0x14);
    s32 idx = 0;
    (void)isFirstCall;
    while (1) {
        const char * msg;
        s32 i;
        sprintf(lbl_8050fcd0, lbl_80332a30 + 0x5d, idx++);
        msg = msgSearch(lbl_8050fcd0);
        if (strstr(msg, enddata) != NULL) {
            break;
        }
        for (i = 0; i < 0x1aa; i++) {
            char tag[0x28];
            sprintf(tag, lbl_80332a30 + 0x71, lbl_804065e8[i]);
            if (strstr(msg, tag) != NULL) {
                break;
            }
        }
        if (i >= evtGetValue(evt, -170000000)) {
            break;
        }
    }
    evtSetValue(evt, args[0], (s32)lbl_8050fcd0);
    evtSetValue(evt, args[1], *(s32 *)(pouch + 4) * 5);
    return 2;
}

s32 evt_shop_flimm_select_item(u8 * evt, s32 isFirstCall) {
    typedef struct { u8 pad0[0x10]; const char * nameMsg; u8 pad1[4]; u16 price; u8 pad2[0x12]; } ShopItem;
    ShopItem * tbl;
    s32 * args = *(s32 **)(evt + 0x14);
    s32 res;
    if (isFirstCall) {
        *(s32 *)(evt + 0x74) = func_8003bc78(lbl_8050ff8c, 0, 0x101);
        spsndSFXOn(lbl_80332a30 + 0xde);
    }
    res = func_8003c8a8(*(s32 *)(evt + 0x74));
    if (res == 0) {
        return 0;
    }
    func_8003c90c(*(s32 *)(evt + 0x74));
    if (res == -1) {
        evtSetValue(evt, args[0], -1);
        evtSetValue(evt, args[1], -1);
        evtSetValue(evt, args[2], -1);
    } else {
        evtSetValue(evt, args[0], res);
        tbl = (ShopItem *)itemDataTable;
        evtSetValue(evt, args[1], (s32)msgSearch(tbl[res].nameMsg));
        evtSetValue(evt, args[2], tbl[res].price);
    }
    return 2;
}

s32 evt_shop_get_map_info(u8 * evt, s32 isFirstCall) {
    typedef struct { u8 pad0[0x10]; const char * nameMsg; u8 pad1[4]; u16 price; u8 pad2[0x12]; } ShopItem;
    ShopItem * tbl;
    s32 * args = *(s32 **)(evt + 0x14);
    s32 res;
    if (isFirstCall) {
        *(s32 *)(evt + 0x74) = func_8003bc78(lbl_8050fec8, 0, 5);
        spsndSFXOn(lbl_80332a30 + 0xde);
    }
    res = func_8003c8a8(*(s32 *)(evt + 0x74));
    if (res == 0) {
        return 0;
    }
    func_8003c90c(*(s32 *)(evt + 0x74));
    if (res == -1) {
        evtSetValue(evt, args[0], -1);
        evtSetValue(evt, args[1], -1);
        evtSetValue(evt, args[2], -1);
    } else {
        evtSetValue(evt, args[0], res);
        tbl = (ShopItem *)itemDataTable;
        evtSetValue(evt, args[1], (s32)msgSearch(tbl[res].nameMsg));
        evtSetValue(evt, args[2], tbl[res].price);
    }
    return 2;
}

s32 evt_shop_select_item(u8 * evt, s32 isFirstCall) {
    typedef struct { u8 pad0[0x10]; const char * nameMsg; u8 pad1[4]; u16 price; u8 pad2[0x12]; } ShopItem;
    ShopItem * tbl;
    s32 * args = *(s32 **)(evt + 0x14);
    s32 res;
    if (isFirstCall) {
        *(s32 *)(evt + 0x74) = func_8003bc78(lbl_8050ff8c, 0, 0x101);
        spsndSFXOn(lbl_80332a30 + 0xde);
    }
    res = func_8003c8a8(*(s32 *)(evt + 0x74));
    if (res == 0) {
        return 0;
    }
    func_8003c90c(*(s32 *)(evt + 0x74));
    if (res == -1) {
        evtSetValue(evt, args[0], -1);
        evtSetValue(evt, args[1], -1);
        evtSetValue(evt, args[2], -1);
    } else {
        evtSetValue(evt, args[0], res);
        tbl = (ShopItem *)itemDataTable;
        evtSetValue(evt, args[1], (s32)msgSearch(tbl[res].nameMsg));
        evtSetValue(evt, args[2], tbl[res].price);
    }
    return 2;
}

s32 evt_shop_wait_coin_sfx(u8 * evt, s32 isFirstCall) {
    (void)evt;
    if (isFirstCall) {
        *(s32 *)(lbl_805ae030 + 8) = 0;
        *(s32 *)(lbl_805ae030 + 0xc) = 0;
        if (pouchGetCoin() >= 999) {
            spsndSFXOn(lbl_80332a30);
            lbl_805ae940 = 0;
            return 2;
        }
    }
    switch (*(s32 *)(lbl_805ae030 + 8)) {
        case 0:
            if (spsndSFX_chkName(lbl_80332a30 + 0x12)) {
                *(s32 *)(lbl_805ae030 + 8) += 1;
            }
            break;
        case 1:
            if (!spsndSFX_chkName(lbl_80332a30 + 0x12)) {
                if (lbl_805ae940 != 0) {
                    spsndSFXOn(lbl_80332a30);
                    lbl_805ae940 = 0;
                    return 2;
                }
                *(s32 *)(lbl_805ae030 + 0xc) += 1;
                if (*(s32 *)(lbl_805ae030 + 0xc) > 15) {
                    return 2;
                }
            } else {
                *(s32 *)(lbl_805ae030 + 0xc) = 0;
            }
            break;
    }
    return 0;
}


extern s32 lbl_8050ff8c[];
s32 func_80111074(u8 *evt, s32 isFirstCall);

s32 func_80111074(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 itemId = evtGetValue(evt, args[0]);
    s32 *list = (s32 *)evtGetValue(evt, args[1]);
    s32 *list2 = list;
    s32 i;
    (void)isFirstCall;

    for (i = 0; i < 8; i++) {
        if (lbl_8050ff8c[i] == -1 || lbl_8050ff8c[i] == itemId) {
            break;
        }
    }
    if (lbl_8050ff8c[i] != -1) {
        for (; i < 8; i++) {
            lbl_8050ff8c[i] = lbl_8050ff8c[i + 1];
        }
    }
    for (i = 0; i < 8; i++) {
        evtSetValue(evt, -0x0a21fe7c + i * 2, lbl_8050ff8c[i] >> 8);
        evtSetValue(evt, -0x0a21fe7b + i * 2, lbl_8050ff8c[i] & 0xff);
    }
    i = 0;
    while (list[0] != -1) {
        if (list[0] == itemId && evtGetValue(evt, -0x07bfa3e3 + i) == 0) {
            evtSetValue(evt, -0x07bfa3e3 + i, 1);
            break;
        }
        list += 3;
        i++;
    }
    i = 0;
    while (list2[0] != -1) {
        if (evtGetValue(evt, -0x07bfa3e3 + i) == 0) {
            break;
        }
        list2 += 3;
        i++;
    }
    if (list2[0] == -1) {
        evtSetValue(evt, args[2], 1);
    } else {
        evtSetValue(evt, args[2], 0);
    }
    return 2;
}


extern u8 *pouchGetPtr(void);
extern s32 pouchCheckCardKnown(s32 id);
extern s32 irand(s32 max);
extern s32 lbl_8050fe88[];

typedef struct ShopItemData {
    u8 pad0[0x21];
    u8 weight;
    u16 minCh;
    u16 minStory;
    u8 reqKnown;
    u8 pad27[3];
    u16 sortKey;
} ShopItemData; // size 0x2c

s32 evt_shop_init_flopside_cards(u8 *evt, s32 isFirstCall);

s32 evt_shop_init_flopside_cards(u8 *evt, s32 isFirstCall) {
    u16 pool[256];
    s32 i, j, poolCount, totalWeight, numCards, ch, story, cnt, outCnt;
    u8 *pouch = pouchGetPtr();
    s32 *args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;

    if (evtGetValue(evt, -0x07bfa46d) == 0) {
        {
            ShopItemData *tbl = (ShopItemData *)itemDataTable;
            for (i = 0; i < 0x100; i++, tbl++) {
                if (pouch[0x20c + i] != 0) {
                    if (tbl[0x11a].reqKnown == 0 || !pouchCheckCardKnown(i + 0x11a)) {
                        pouch[0x20c + i] = 0;
                    }
                }
            }
        }
        numCards = irand(5) + 10;
        story = evtGetValue(evt, -0x0a21fe80);
        if (story < 0xb) ch = 0;
        else if (story < 0x12) ch = 0xb;
        else if (story < 0x1d) ch = 0xc;
        else if (story < 0x26) ch = 0xd;
        else if (story < 0x42) ch = 0xe;
        else if (story < 0x4d) ch = 0x15;
        else if (story < 0x53) ch = 0x16;
        else if (story < 0x59) ch = 0x17;
        else if (story < 0x65) ch = 0x18;
        else if (story < 0x6a) ch = 0x1f;
        else if (story < 0x70) ch = 0x20;
        else if (story < 0x76) ch = 0x21;
        else if (story < 0x81) ch = 0x22;
        else if (story < 0x8b) ch = 0x29;
        else if (story < 0x96) ch = 0x2a;
        else if (story < 0xa1) ch = 0x2a;
        else if (story < 0xb3) ch = 0x2c;
        else if (story < 0xbb) ch = 0x33;
        else if (story < 0xc3) ch = 0x34;
        else if (story < 0xcb) ch = 0x35;
        else if (story < 0xe1) ch = 0x36;
        else if (story < 0x110) ch = 0x3d;
        else if (story < 0x122) ch = 0x3e;
        else if (story < 0x123) ch = 0x3f;
        else if (story < 0x124) ch = 0x40;
        else if (story < 0x133) ch = 0x47;
        else if (story < 0x148) ch = 0x48;
        else if (story < 0x148) ch = 0x49;
        else if (story < 0x167) ch = 0x4a;
        else if (story < 0x173) ch = 0x51;
        else if (story < 0x183) ch = 0x52;
        else if (story < 0x195) ch = 0x53;
        else if (story < 0x1a5) ch = 0x54;
        else ch = 0x5a;

        totalWeight = 0;
        poolCount = 0;
        for (i = 0; i < 0x100; i++) {
            if (((ShopItemData *)itemDataTable)[0x11a + i].weight != 0) {
                if (((ShopItemData *)itemDataTable)[0x11a + i].reqKnown != 0 && pouchCheckCardKnown(i + 0x11a)) {
                    continue;
                }
                if (((ShopItemData *)itemDataTable)[0x11a + i].minStory > story) {
                    continue;
                }
                {
                    u8 w = ((ShopItemData *)itemDataTable)[0x11a + i].weight;
                    if (w != 0) {
                        if (pouch[0x10c + i] == 0) {
                            if (((ShopItemData *)itemDataTable)[0x11a + i].minCh <= ch) {
                                totalWeight += w * 30;
                            } else {
                                totalWeight += w * 3;
                            }
                        } else {
                            if (((ShopItemData *)itemDataTable)[0x11a + i].minCh <= ch) {
                                totalWeight += w * 10;
                            } else {
                                totalWeight += w;
                            }
                        }
                        pool[poolCount++] = (u16)(i + 0x11a);
                    }
                }
            }
        }
        if (poolCount == 0) {
            lbl_8050fe88[0] = -1;
            evtSetValue(evt, args[0], 0);
            return 2;
        }
        for (i = 0; i < 100; i++) {
            s32 r = irand(totalWeight - 1);
            s32 acc = 0;
            for (j = 0; j < poolCount; j++) {
                u16 id = pool[j];
                if (pouch[id - 0xe] == 0) {
                    if (((ShopItemData *)itemDataTable)[id].minCh <= ch) {
                        acc += ((ShopItemData *)itemDataTable)[id].weight * 30;
                    } else {
                        acc += ((ShopItemData *)itemDataTable)[id].weight * 3;
                    }
                } else {
                    if (((ShopItemData *)itemDataTable)[id].minCh <= ch) {
                        acc += ((ShopItemData *)itemDataTable)[id].weight * 10;
                    } else {
                        acc += ((ShopItemData *)itemDataTable)[id].weight;
                    }
                }
                if (r < acc) {
                    break;
                }
            }
            if ((pool[j] + pouch)[0xf2] == 0) {
                (pool[j] + pouch)[0xf2]++;
            }
        }
        cnt = 0;
        {
            u16 *p = pool;
            for (i = 0; i < 0x100; i++) {
                if (pouch[0x20c + i] != 0) {
                    *p++ = (u16)i;
                    cnt++;
                }
            }
        }
        for (i = 0; i < 1000; i++) {
            s32 a = irand(cnt - 1);
            s32 b = irand(cnt - 1);
            u16 tmp = pool[a];
            pool[a] = pool[b];
            pool[b] = tmp;
        }
        outCnt = 0;
        {
            u16 *p = pool;
            s32 *out = lbl_8050fe88;
            for (i = 0; i < cnt; i++) {
                if (outCnt >= numCards) {
                    break;
                }
                *out++ = *p++ + 0x11a;
                outCnt++;
            }
        }
        lbl_8050fe88[outCnt] = -1;
        for (i = 0; i < outCnt - 1; i++) {
            for (j = i + 1; j < outCnt; j++) {
                if (((ShopItemData *)itemDataTable)[lbl_8050fe88[i]].sortKey > ((ShopItemData *)itemDataTable)[lbl_8050fe88[j]].sortKey) {
                    s32 tmp = lbl_8050fe88[i];
                    lbl_8050fe88[i] = lbl_8050fe88[j];
                    lbl_8050fe88[j] = tmp;
                }
            }
        }
        evtSetValue(evt, args[0], 1);
        evtSetValue(evt, -0x07bfa46d, 1);
    } else {
        s32 i;
        for (i = 0; i < 15; i++) {
            s32 lo = evtGetValue(evt, -0x0a21fe66 + i * 2);
            s32 hi = evtGetValue(evt, -0x0a21fe67 + i * 2);
            s32 val = (hi << 8) | lo;
            lbl_8050fe88[i] = val;
            if (val == 0xffff) {
                break;
            }
        }
        lbl_8050fe88[i] = -1;
        evtSetValue(evt, args[0], 0);
    }
    return 2;
}


extern s32 func_8003bc78(s32 *list, s32 a, s32 b);
extern s32 func_8003c8a8(s32 id);
extern void func_8003c90c(s32 id);
extern void __assert2(const char *file, s32 line, const char *cond, const char *msg, ...);

typedef struct ShopItemData2 {
    u8 pad0[0x10];
    const char *nameMsg;
    u8 pad14[4];
    u16 price;
    u8 pad1a[6];
    u8 bagWeight;
    u8 shopWeight;
    u16 minCh;
    u16 minStory;
    u8 reqKnown;
    u8 pad27[3];
    u16 sortKey;
} ShopItemData2; // size 0x2c

s32 evt_shop_get_card_bag(u8 *evt, s32 isFirstCall);
s32 evt_shop_filter_flimm_flipside_items(u8 *evt, s32 isFirstCall);
s32 evt_shop_filter_flimm_pit_items(u8 *evt, s32 isFirstCall);

s32 evt_shop_get_card_bag(u8 *evt, s32 isFirstCall) {
    u16 pool[256];
    ShopItemData2 *tbl;
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *pouch = pouchGetPtr();
    s32 sel;

    if (isFirstCall != 0) {
        lbl_8050fe88[0] = 0xe9;
        lbl_8050fe88[1] = 0xe9;
        lbl_8050fe88[2] = 0xe9;
        lbl_8050fe88[3] = 0xe9;
        lbl_8050fe88[4] = 0xe9;
        lbl_8050fe88[5] = 0xe9;
        lbl_8050fe88[6] = 0xe9;
        lbl_8050fe88[7] = 0xe9;
        lbl_8050fe88[8] = -1;
        *(s32 *)(evt + 0x74) = func_8003bc78(lbl_8050fe88, 0, 9);
        spsndSFXOn("SFX_SYS_MENU_OPEN1");
    }
    sel = func_8003c8a8(*(s32 *)(evt + 0x74));
    if (sel == 0) {
        return 0;
    }
    func_8003c90c(*(s32 *)(evt + 0x74));
    if (sel == -1) {
        evtSetValue(evt, args[0], -1);
        evtSetValue(evt, args[1], -1);
        evtSetValue(evt, args[2], -1);
        evtSetValue(evt, args[3], -1);
    } else {
        s32 story, ch, totalWeight, poolCount, i;
        evtSetValue(evt, args[0], sel);
        tbl = (ShopItemData2 *)itemDataTable;
        evtSetValue(evt, args[1], (s32)msgSearch(tbl[sel].nameMsg));
        evtSetValue(evt, args[2], tbl[sel].price);

        story = evtGetValue(evt, -0x0a21fe80);
        if (story < 0xb) ch = 0;
        else if (story < 0x12) ch = 0xb;
        else if (story < 0x1d) ch = 0xc;
        else if (story < 0x26) ch = 0xd;
        else if (story < 0x42) ch = 0xe;
        else if (story < 0x4d) ch = 0x15;
        else if (story < 0x53) ch = 0x16;
        else if (story < 0x59) ch = 0x17;
        else if (story < 0x65) ch = 0x18;
        else if (story < 0x6a) ch = 0x1f;
        else if (story < 0x70) ch = 0x20;
        else if (story < 0x76) ch = 0x21;
        else if (story < 0x81) ch = 0x22;
        else if (story < 0x8b) ch = 0x29;
        else if (story < 0x96) ch = 0x2a;
        else if (story < 0xa1) ch = 0x2a;
        else if (story < 0xb3) ch = 0x2c;
        else if (story < 0xbb) ch = 0x33;
        else if (story < 0xc3) ch = 0x34;
        else if (story < 0xcb) ch = 0x35;
        else if (story < 0xe1) ch = 0x36;
        else if (story < 0x110) ch = 0x3d;
        else if (story < 0x122) ch = 0x3e;
        else if (story < 0x123) ch = 0x3f;
        else if (story < 0x124) ch = 0x40;
        else if (story < 0x133) ch = 0x47;
        else if (story < 0x148) ch = 0x48;
        else if (story < 0x148) ch = 0x49;
        else if (story < 0x167) ch = 0x4a;
        else if (story < 0x173) ch = 0x51;
        else if (story < 0x183) ch = 0x52;
        else if (story < 0x195) ch = 0x53;
        else if (story < 0x1a5) ch = 0x54;
        else ch = 0x5a;

        totalWeight = 0;
        poolCount = 0;
        for (i = 0; i < 0x100; i++) {
            if (((ShopItemData2 *)itemDataTable)[0x11a + i].bagWeight != 0) {
                if (((ShopItemData2 *)itemDataTable)[0x11a + i].reqKnown != 0 && pouchCheckCardKnown(i + 0x11a)) {
                    continue;
                }
                if (((ShopItemData2 *)itemDataTable)[0x11a + i].minStory > evtGetValue(evt, -0x0a21fe80)) {
                    continue;
                }
                {
                    u8 w = ((ShopItemData2 *)itemDataTable)[0x11a + i].bagWeight;
                    if (w != 0) {
                        if (pouch[0x10c + i] == 0) {
                            if (((ShopItemData2 *)itemDataTable)[0x11a + i].minCh <= ch) {
                                totalWeight += w * 30;
                            } else {
                                totalWeight += w * 3;
                            }
                        } else {
                            if (((ShopItemData2 *)itemDataTable)[0x11a + i].minCh <= ch) {
                                totalWeight += w * 10;
                            } else {
                                totalWeight += w;
                            }
                        }
                        pool[poolCount++] = (u16)(i + 0x11a);
                    }
                }
            }
        }
        s32 cardId;
        if (poolCount == 0) {
            cardId = 0x11a;
        } else {
            s32 r = irand(totalWeight - 1);
            s32 acc = 0;
            for (i = 0; i < poolCount; i++) {
                u16 id = pool[i];
                if (pouch[id - 0xe] == 0) {
                    if (((ShopItemData2 *)itemDataTable)[id].minCh <= ch) {
                        acc += ((ShopItemData2 *)itemDataTable)[id].bagWeight * 30;
                    } else {
                        acc += ((ShopItemData2 *)itemDataTable)[id].bagWeight * 3;
                    }
                } else {
                    if (((ShopItemData2 *)itemDataTable)[id].minCh <= ch) {
                        acc += ((ShopItemData2 *)itemDataTable)[id].bagWeight * 10;
                    } else {
                        acc += ((ShopItemData2 *)itemDataTable)[id].bagWeight;
                    }
                }
                if (r < acc) {
                    break;
                }
            }
            cardId = pool[i];
        }
        evtSetValue(evt, args[3], cardId);
    }
    return 2;
}

s32 evt_shop_filter_flimm_flipside_items(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 *list = (s32 *)evtGetValue(evt, args[0]);
    (void)isFirstCall;

    if (evtGetValue(evt, -0x07bfa470) == 0) {
        s32 *out = lbl_8050ff8c;
        s32 count = 0;
        s32 skipped = 0;
        s32 i = 0;
        while (list[0] != -1) {
            if (i >= 32) {
                __assert2(lbl_80332a30 + 0x26, 0x165d, lbl_80332a30 + 0x1ea, lbl_80332a30 + 0x1f1);
            }
            if (evtGetValue(evt, -0x07bfa3e3 + i) != 0) {
                i++;
                list += 3;
                continue;
            }
            {
                s32 req = list[2];
                if (req >= evtGetValue(evt, -0x0a21fe80)) {
                    skipped = 1;
                    i++;
                    list += 3;
                    continue;
                }
            }
            *out++ = list[0];
            list += 3;
            count++;
            i++;
        }
        if (count > 1) {
            for (i = 0; i < 100; i++) {
                s32 a = irand(count - 1);
                s32 b = irand(count - 1);
                s32 tmp = lbl_8050ff8c[a];
                lbl_8050ff8c[a] = lbl_8050ff8c[b];
                lbl_8050ff8c[b] = tmp;
            }
        }
        if (count >= 8) {
            count = 8;
            lbl_8050ff8c[8] = -1;
        } else {
            lbl_8050ff8c[count] = -1;
        }
        {
            s32 j;
            for (i = 0; i < count - 1; i++) {
                for (j = i + 1; j < count; j++) {
                    if (((ShopItemData2 *)itemDataTable)[lbl_8050ff8c[i]].sortKey > ((ShopItemData2 *)itemDataTable)[lbl_8050ff8c[j]].sortKey) {
                        s32 tmp = lbl_8050ff8c[i];
                        lbl_8050ff8c[i] = lbl_8050ff8c[j];
                        lbl_8050ff8c[j] = tmp;
                    }
                }
            }
        }
        evtSetValue(evt, args[1], count);
        if (count == 0 && skipped == 0) {
            evtSetValue(evt, args[2], 1);
        } else {
            evtSetValue(evt, args[2], 0);
        }
        evtSetValue(evt, -0x07bfa470, 1);
    } else {
        s32 i;
        for (i = 0; i < 8; i++) {
            s32 lo = evtGetValue(evt, -0x0a21fe7b + i * 2);
            s32 hi = evtGetValue(evt, -0x0a21fe7c + i * 2);
            s32 val = (hi << 8) | lo;
            lbl_8050ff8c[i] = val;
            if (val == 0xffff) {
                break;
            }
        }
        lbl_8050ff8c[i] = -1;
        evtSetValue(evt, args[1], i);
        i = 0;
        while (list[0] != -1) {
            if (evtGetValue(evt, -0x07bfa3e3 + i) == 0) {
                break;
            }
            list += 3;
            i++;
        }
        if (list[0] == -1) {
            evtSetValue(evt, args[2], 1);
        } else {
            evtSetValue(evt, args[2], 0);
        }
    }
    return 2;
}

s32 evt_shop_filter_flimm_pit_items(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 *list = (s32 *)evtGetValue(evt, args[0]);
    s32 count;
    s32 skipped;
    s32 *out;
    s32 i;
    s32 j;
    s32 floor = evtGetValue(evt, -0x0a21fe7f);
    (void)isFirstCall;

    if (floor >= 100) {
        floor -= 100;
    }
    if (evtGetValue(evt, -0x07bfa469) == 0) {
        out = lbl_8050ff8c;
        skipped = 0;
        count = 0;
        i = 0;
        while (list[0] != -1) {
            if (i >= 32) {
                __assert2(lbl_80332a30 + 0x26, 0x1808, lbl_80332a30 + 0x1ea, lbl_80332a30 + 0x222);
            }
            if (list[2] >= floor) {
                skipped = 1;
                i++;
                list += 3;
                continue;
            }
            *out++ = list[0];
            list += 3;
            count++;
            i++;
        }
        if (count > 1) {
            for (i = 0; i < 100; i++) {
                s32 a = irand(count - 1);
                s32 b = irand(count - 1);
                s32 tmp = lbl_8050ff8c[a];
                lbl_8050ff8c[a] = lbl_8050ff8c[b];
                lbl_8050ff8c[b] = tmp;
            }
        }
        if (count >= 8) {
            count = 8;
            lbl_8050ff8c[8] = -1;
        } else {
            lbl_8050ff8c[count] = -1;
        }
        evtSetValue(evt, args[1], count);
        {
            for (i = 0; i < count - 1; i++) {
                for (j = i + 1; j < count; j++) {
                    if (((ShopItemData2 *)itemDataTable)[lbl_8050ff8c[i]].sortKey > ((ShopItemData2 *)itemDataTable)[lbl_8050ff8c[j]].sortKey) {
                        s32 tmp = lbl_8050ff8c[i];
                        lbl_8050ff8c[i] = lbl_8050ff8c[j];
                        lbl_8050ff8c[j] = tmp;
                    }
                }
            }
        }
        if (count == 0 && skipped == 0) {
            evtSetValue(evt, args[2], 1);
        } else {
            evtSetValue(evt, args[2], 0);
        }
        evtSetValue(evt, -0x07bfa469, 1);
    } else {
        s32 i;
        for (i = 0; i < 8; i++) {
            if (lbl_8050ff8c[i] == -1) {
                break;
            }
        }
        evtSetValue(evt, args[1], i);
        evtSetValue(evt, args[2], 0);
    }
    return 2;
}


extern s32 strcmp(const char *, const char *);
extern s32 lbl_8050fe58[];
extern s32 lbl_8050fdd4[];
extern char lbl_80510010[];
extern u8 lbl_805339f0[];
extern u8 *lbl_805aea18;
extern s32 func_8003c9d0(s32 id);
extern s32 irand(s32 max);

s32 func_8010ed70(u8 *evt, s32 isFirstCall);
s32 evt_shop_howzit_select_item(u8 *evt, s32 isFirstCall);
s32 evt_shop_select_card(u8 *evt, s32 isFirstCall);
s32 evt_shop_get_otoya_bgm(u8 *evt, s32 isFirstCall);

s32 func_8010ed70(u8 *evt, s32 isFirstCall) {
    s32 *args = (s32 *)*(s32 **)(evt + 0x14);
    s32 sel, selIdx;
    u8 *pouch = (u8 *)pouchGetPtr();
    s32 skipIdx = evtGetValue(evt, args[0]);

    if (isFirstCall != 0) {
        s32 i;
        s32 count = 0;
        for (i = 0; i < 10; i++) {
            if (count == skipIdx) {
                skipIdx = -1;
            } else {
                u16 item = *(u16 *)(pouch + i * 2 + 0x60);
                if (item != 0 && count != skipIdx) {
                    lbl_8050fe58[count++] = item;
                }
            }
        }
        lbl_8050fe58[count] = -1;
        *(s32 *)(evt + 0x74) = func_8003bc78(lbl_8050fe58, 0, 1);
        spsndSFXOn(lbl_80332a30 + 0xde);
    }

    sel = func_8003c8a8(*(s32 *)(evt + 0x74));
    if (sel == 0) {
        return 0;
    }
    selIdx = func_8003c9d0(*(s32 *)(evt + 0x74));
    func_8003c90c(*(s32 *)(evt + 0x74));
    if (sel == -1) {
        evtSetValue(evt, args[1], -1);
        evtSetValue(evt, args[2], -1);
    } else {
        evtSetValue(evt, args[1], sel);
        evtSetValue(evt, args[2], selIdx);
    }
    return 2;
}

s32 evt_shop_howzit_select_item(u8 *evt, s32 isFirstCall) {
    s32 sel;
    s32 selIdx;
    ShopItemData2 *tbl;
    s32 *args = (s32 *)*(s32 **)(evt + 0x14);
    s32 mode = evtGetValue(evt, args[0]);
    pouchGetPtr();

    if (isFirstCall != 0) {
        switch (mode) {
            case 0:
                *(s32 *)(evt + 0x74) = func_8003bc78(lbl_8050fdd4, 0, 3);
                break;
            case 1:
                *(s32 *)(evt + 0x74) = func_8003bc78((s32 *)2, 0, 1);
                break;
            case 2:
                *(s32 *)(evt + 0x74) = func_8003bc78((s32 *)3, 0, 1);
                break;
            case 3:
                *(s32 *)(evt + 0x74) = func_8003bc78((s32 *)4, 0, 1);
                break;
        }
        spsndSFXOn(lbl_80332a30 + 0xde);
    }

    sel = func_8003c8a8(*(s32 *)(evt + 0x74));
    if (sel == 0) {
        return 0;
    }
    selIdx = func_8003c9d0(*(s32 *)(evt + 0x74));
    func_8003c90c(*(s32 *)(evt + 0x74));
    if (sel == -1) {
        evtSetValue(evt, args[1], -1);
        evtSetValue(evt, args[2], -1);
        evtSetValue(evt, args[3], -1);
        evtSetValue(evt, args[4], -1);
        evtSetValue(evt, args[5], -1);
    } else {
        evtSetValue(evt, args[1], selIdx);
        evtSetValue(evt, args[2], sel);
        tbl = (ShopItemData2 *)itemDataTable;
        evtSetValue(evt, args[3], (s32)msgSearch(tbl[sel].nameMsg));
        evtSetValue(evt, args[4], (s32)tbl[sel].price);
        evtSetValue(evt, args[5], (s32)*(u16 *)((u8 *)tbl + sel * 0x2c + 0x1a));
    }
    return 2;
}

s32 evt_shop_select_card(u8 *evt, s32 isFirstCall) {
    s32 mode;
    u8 *defs;
    s32 i;
    s32 numDefs;
    s32 *args;
    u8 *owner;
    s32 sel;
    args = (s32 *)*(s32 **)(evt + 0x14);
    mode = evtGetValue(evt, args[0]);
    pouchGetPtr();

    defs = *(u8 **)lbl_805ae030;
    numDefs = *(s32 *)(lbl_805ae030 + 4);
    owner = *(u8 **)(evt + 0x168);
    for (i = 0; i < numDefs; i++, defs += 0x14) {
        if (strcmp(*(const char **)(defs + 4), (const char *)(owner + 0x24)) == 0) {
            break;
        }
    }

    if (isFirstCall != 0) {
        switch (mode) {
            case 0:
                *(s32 *)(evt + 0x74) = func_8003bc78(lbl_8050fe88, 0, 9);
                break;
            case 1:
                *(s32 *)(evt + 0x74) = func_8003bc78((s32 *)6, 0, 9);
                break;
        }
        spsndSFXOn(lbl_80332a30 + 0xde);
    }

    sel = func_8003c8a8(*(s32 *)(evt + 0x74));
    if (sel == 0) {
        return 0;
    }
    func_8003c90c(*(s32 *)(evt + 0x74));
    if (sel == -1) {
        evtSetValue(evt, args[1], -1);
        evtSetValue(evt, args[2], -1);
        evtSetValue(evt, args[3], -1);
        evtSetValue(evt, args[4], -1);
    } else {
        u8 *item = itemDataTable + sel * 0x2c;
        evtSetValue(evt, args[1], sel);
        evtSetValue(evt, args[2], (s32)msgSearch(*(const char **)(item + 0x10)));
        evtSetValue(evt, args[3], (s32)*(u16 *)(item + 4) - 0x87);
        switch (mode) {
            case 0:
                evtSetValue(evt, args[4], (s32)*(u16 *)(item + 0x18));
                break;
            case 1:
                evtSetValue(evt, args[4], (s32)*(u16 *)(item + 0x1a));
                break;
        }
    }
    return 2;
}

s32 evt_shop_get_otoya_bgm(u8 *evt, s32 isFirstCall) {
    u8 candidates[0x80];
    u8 *dst;
    s32 i;
    s32 *args;
    u8 *entry;
    u8 *p;
    s32 f;
    s32 count;
    (void)isFirstCall;
    args = (s32 *)*(s32 **)(evt + 0x14);

    while (1) {
        if (evtGetValue(evt, -0x07bfa381) == 0) {
            evtSetValue(evt, -0x07bfa381, 1);
            for (f = -0x07bfa380; f < -0x07bfa301; f++) {
                evtSetValue(evt, f, 0);
            }
        }
        {
            dst = candidates;
            p = lbl_805aea18;
            count = 0;
            i = 0;
            for (; i < *(u16 *)(lbl_805339f0 + 0x60); i++, p += 0xc) {
                if (*(s32 *)p != 0 && p[0xb] != 0) {
                    if (evtGetValue(evt, (s32)p[0xb] - 0x07bfa381) == 0) {
                        *dst++ = (u8)i;
                        count++;
                    }
                }
            }
        }
        if (count != 0) {
            break;
        }
        evtSetValue(evt, -0x07bfa381, 0);
    }

    {
        s32 idx = candidates[irand(count - 1)];
        entry = lbl_805aea18 + idx * 0xc;
    }
    evtSetValue(evt, (s32)entry[0xb] - 0x07bfa381, 1);
    sprintf(lbl_80510010, lbl_80332a30 + 0x248, (s32)entry[0xb]);
    evtSetValue(evt, args[0], (s32)msgSearch(lbl_80510010));
    evtSetValue(evt, args[1], 0);
    evtSetValue(evt, args[2], *(s32 *)entry);
    return 2;
}


extern "C" {
extern u16 lbl_8050fd50[];
extern u8 lbl_8050fcc0[];
extern u8 lbl_8041c2c8[];
extern void *npcNameToPtr(const char *name);
extern void func_800e0d78(s32 a, s32 b, s32 c, s32 d, void *e, void *f);


s32 evt_shop_build_howzit_item_table(u8 *evt, s32 isFirstCall);
s32 evt_shop_build_flimm_pit_item_tables(u8 *evt, s32 isFirstCall);
s32 func_80110ac4(u8 *evt, s32 isFirstCall);
s32 evt_shop_set_defs(u8 *evt, s32 isFirstCall);

s32 evt_shop_build_howzit_item_table(u8 *evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    s32 *ptr = (s32 *)evtGetValue(evt, args[0]);
    u16 *priceBackup = lbl_8050fd50;
    s32 count = 0;
    s32 n = 0;

    while (*ptr != -1) {
        s32 id = *(volatile s32 *)ptr;
        u8 *it;
        lbl_8050fdd4[n++] = id;
        it = (u8 *)itemDataTable + id * 0x2c;
        *priceBackup++ = *(u16 *)(it + 0x18);
        if (ptr[1] != -1) {
            *(u16 *)(it + 0x18) = (u16)ptr[1];
        }
        count++;
        ptr += 2;
        if (count >= 0x21) {
            __assert2(lbl_80332a30 + 0x26, 0x5eb, lbl_80332a30 + 0xf1, lbl_80332a30 + 0xf6);
        }
    }
    lbl_8050fdd4[n] = -1;
    ptr++;
    while (ptr[0] != -1) {
        s32 id = *(volatile s32 *)ptr;
        u8 *it = (u8 *)itemDataTable + id * 0x2c;
        *priceBackup++ = *(u16 *)(it + 0x1a);
        if (ptr[1] != -1) {
            *(u16 *)(it + 0x1a) = (u16)ptr[1];
        }
        count++;
        ptr += 2;
        if (count >= 0x21) {
            __assert2(lbl_80332a30 + 0x26, 0x5f8, lbl_80332a30 + 0xf1, lbl_80332a30 + 0xf6);
        }
    }
    return 2;
}

s32 evt_shop_build_flimm_pit_item_tables(u8 *evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    s32 *ptr = (s32 *)evtGetValue(evt, args[0]);
    u16 *priceBackup = lbl_8050fd50;
    s32 floor = evtGetValue(evt, -0x0a21fe7f);
    s32 count = 0;
    s32 n = 0;

    while (*ptr != -1) {
        s32 item = ptr[0];
        u8 *it;
        lbl_8050fdd4[n++] = item;
        it = (u8 *)itemDataTable + item * 0x2c;
        u16 orig = *(u16 *)(it + 0x18);
        *priceBackup++ = orig;
        if (ptr[1] != -1) {
            *(u16 *)(it + 0x18) = (u16)ptr[1];
        } else {
            s32 price = orig;
            if (floor > 100) {
                if (evtGetValue(evt, -0x0a21fe68) >= 1) {
                    price = *(u16 *)(it + 0x18) * 2;
                } else {
                    price = *(u16 *)(it + 0x18);
                }
            }
            if (price > 999) {
                price = 999;
            }
            *(u16 *)(it + 0x18) = (u16)price;
        }
        count++;
        ptr += 3;
        if (count >= 0x21) {
            __assert2(lbl_80332a30 + 0x26, 0x17d6, lbl_80332a30 + 0xf1, lbl_80332a30 + 0xf6);
        }
    }
    lbl_8050fdd4[n] = -1;
    return 2;
}

s32 func_80110ac4(u8 *evt, s32 isFirstCall) {
    u8 *work = lbl_8050fcc0;
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    s32 *ptr = (s32 *)evtGetValue(evt, args[0]);
    u16 *priceBackup = (u16 *)(work + 0x90);
    s32 *slot = (s32 *)(work + 0x2cc);
    s32 i;
    s32 count;
    (void)isFirstCall;

    for (i = 0; i < 8; i++, slot++) {
        evtSetValue(evt, -0x0a21fe7c + i * 2, *slot >> 8);
        evtSetValue(evt, -0x0a21fe7b + i * 2, *slot & 0xff);
    }

    count = 0;
    while (ptr[0] != -1) {
        s32 *p2 = (s32 *)(work + 0x114);
        s32 j;
        s32 item = *(volatile s32 *)ptr;
        for (j = 0; j < count; j++, p2++) {
            if (item == *p2) {
                break;
            }
        }
        if (j >= count) {
            *(u16 *)((u8 *)itemDataTable + item * 0x2c + 0x18) = *priceBackup;
        }
        count++;
        ptr += 3;
        priceBackup++;
        if (count >= 0x21) {
            __assert2(lbl_80332a30 + 0x26, 0x1645, lbl_80332a30 + 0xf1, lbl_80332a30 + 0xf6);
        }
    }
    return 2;
}

s32 evt_shop_set_defs(u8 *evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    u8 *defs = (u8 *)evtGetValue(evt, args[0]);
    s32 count = evtGetValue(evt, args[1]);
    s32 i;

    *(u8 **)((u8 *)lbl_805ae030 + 0) = defs;
    *(s32 *)((u8 *)lbl_805ae030 + 4) = count;

    for (i = 0; i < count; i++, defs += 0x14) {
        u8 *cur = defs;
        if (*(const char **)(defs + 4) != NULL) {
            u8 *npc = (u8 *)npcNameToPtr(*(const char **)(defs + 4));
            switch (*(s32 *)defs) {
                case 0: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x0; break;
                case 1: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x540; break;
                case 2: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0xfd8; break;
                case 3: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x179c; break;
                case 4: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x1ac0; break;
                case 5: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x1e40; break;
                case 6: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x30b0; break;
                case 7: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x5618; break;
                case 8: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x5e08; break;
                case 9: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x6b98; break;
                case 10: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x7434; break;
                case 11: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x8228; break;
                case 12: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x8d60; break;
                case 13: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x9248; break;
                case 14: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x9798; break;
                case 15: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x9cb0; break;
                case 16: *(void **)(npc + 0x380) = lbl_8041c2c8 + 0x0; break;
                default:
                    __assert2(lbl_80332a30 + 0x26, 0x1a03, lbl_80332a30 + 0x31, lbl_80332a30 + 0x258);
                    break;
            }
        }
        switch (*(s32 *)defs) {
            case 2:
                if (*(s32 *)(defs + 0xc) != 0) {
                    func_800e0d78(5, 1, *(s32 *)(defs + 0xc), 0, lbl_8041c2c8 + 0xac0, &cur);
                }
                if (*(s32 *)(defs + 0x10) != 0) {
                    func_800e0d78(5, 1, *(s32 *)(defs + 0x10), 0, lbl_8041c2c8 + 0xac0, &cur);
                }
                break;
            case 7:
                if (*(s32 *)(defs + 0xc) != 0) {
                    func_800e0d78(5, 1, *(s32 *)(defs + 0xc), 0, lbl_8041c2c8 + 0x4f10, &cur);
                }
                if (*(s32 *)(defs + 0x10) != 0) {
                    func_800e0d78(5, 1, *(s32 *)(defs + 0x10), 0, lbl_8041c2c8 + 0x4f10, &cur);
                }
                break;
            case 16:
                if (*(s32 *)(defs + 0xc) != 0) {
                    func_800e0d78(5, 1, *(s32 *)(defs + 0xc), 0, lbl_8041c2c8 + 0x4318, &cur);
                }
                if (*(s32 *)(defs + 0x10) != 0) {
                    func_800e0d78(5, 1, *(s32 *)(defs + 0x10), 0, lbl_8041c2c8 + 0x4318, &cur);
                }
                break;
            case 0: case 1: case 3: case 4: case 5: case 6:
            case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
                break;
            default:
                __assert2(lbl_80332a30 + 0x26, 0x1a5d, lbl_80332a30 + 0x31, lbl_80332a30 + 0x258);
                break;
        }
    }
    return 2;
}


static inline u8 *_findShopDefByName(const char *name) {
    u8 *defs = *(u8 **)((u8 *)lbl_805ae030 + 0);
    s32 count = *(s32 *)((u8 *)lbl_805ae030 + 4);
    s32 i;
    for (i = 0; i < count; i++, defs += 0x14) {
        if (strcmp(*(const char **)(defs + 4), name) == 0) {
            return defs;
        }
    }
    return NULL;
}

s32 evt_shop_get_name_items(u8 *evt, s32 isFirstCall);
s32 evt_shop_get_name_items(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *def = (u8 *)evtGetValue(evt, args[0]);
    u8 *owner = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    if (owner != NULL) {
        def = _findShopDefByName((const char *)(owner + 0x24));
    }
    if (def == NULL) {
        __assert2(lbl_80332a30 + 0x26, 0x88, lbl_80332a30 + 0x31, lbl_80332a30 + 0x33);
    }
    evtSetValue(evt, args[1], *(s32 *)(def + 4));
    evtSetValue(evt, args[2], *(s32 *)(def + 8));
    return 2;
}


s32 evt_shop_restore_itemdata_prices(u8 *evt, s32 isFirstCall);
s32 evt_shop_restore_itemdata_prices(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 *ptr = (s32 *)evtGetValue(evt, args[0]);
    u16 *priceBackup = lbl_8050fd50;
    s32 count = 0;
    (void)isFirstCall;
    while (*ptr != -1) {
        *(u16 *)((u8 *)itemDataTable + *(volatile s32 *)ptr * 0x2c + 0x18) = *priceBackup++;
        count++;
        ptr += 3;
        if (count >= 0x21) {
            __assert2(lbl_80332a30 + 0x26, 0x17ed, lbl_80332a30 + 0xf1, lbl_80332a30 + 0xf6);
        }
    }
    return 2;
}

#ifdef __cplusplus
}
#endif

extern u16 lbl_8050fd50[];
extern s32 lbl_8050fdd4[];
extern u8 itemDataTable[];
extern const char lbl_80332a30[];
extern void __assert2(const char *, s32, const char *, const char *, ...);

s32 evt_shop_build_flimm_flipside_item_tables(u8 *evt, s32 isFirstCall);
s32 func_8010e700(u8 *evt, s32 isFirstCall);

s32 evt_shop_build_flimm_flipside_item_tables(u8 *evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 *tbl = (s32 *)evtGetValue(evt, *(s32 *)(*(u8 **)(evt + 0x14)));
    u16 *saved = lbl_8050fd50;
    s32 n = 0;
    s32 count = 0;
    while (tbl[0] != -1) {
        s32 item = *(volatile s32 *)tbl;
        u8 *entry;
        u16 price;
        s32 j;
        lbl_8050fdd4[count++] = item;
        entry = itemDataTable + item * 0x2c;
        price = *(u16 *)(entry + 0x18);
        *saved++ = price;
        for (j = 0; j < count - 1; j++) {
            if (item == lbl_8050fdd4[j]) {
                break;
            }
        }
        if (j >= count - 1) {
            if (tbl[1] != -1) {
                *(u16 *)(entry + 0x18) = (u16)tbl[1];
            } else {
                *(u16 *)(entry + 0x18) = (u16)(((s32)(price + 1) * 3) / 4);
            }
        }
        n++;
        tbl += 3;
        if (n >= 0x21) {
            __assert2(lbl_80332a30 + 0x26, 0x1625, lbl_80332a30 + 0xf1, lbl_80332a30 + 0xf6);
        }
    }
    return 2;
}

s32 func_8010e700(u8 *evt, s32 isFirstCall) {
    s32 *tbl = (s32 *)evtGetValue(evt, *(s32 *)(*(u8 **)(evt + 0x14)));
    u16 *saved = lbl_8050fd50;
    s32 n = 0;
    (void)isFirstCall;
    while (tbl[0] != -1) {
        s32 item = *(volatile s32 *)tbl;
        if (tbl[1] != -1) {
            *(u16 *)(itemDataTable + item * 0x2c + 0x18) = *saved++;
        }
        n++;
        tbl += 2;
        if (n >= 0x20) {
            __assert2(lbl_80332a30 + 0x26, 0x60e, lbl_80332a30 + 0x10e, lbl_80332a30 + 0xf6);
        }
    }
    tbl++;
    while (tbl[0] != -1) {
        s32 item = *(volatile s32 *)tbl;
        if (tbl[1] != -1) {
            *(u16 *)(itemDataTable + item * 0x2c + 0x1a) = *saved++;
        }
        n++;
        tbl += 2;
        if (n >= 0x20) {
            __assert2(lbl_80332a30 + 0x26, 0x619, lbl_80332a30 + 0x10e, lbl_80332a30 + 0xf6);
        }
    }
    return 2;
}

}

extern "C" {
extern void *__memAlloc(s32, u32);
extern void __memFree(s32, void *);
extern void *memset(void *, s32, u32);
extern s32 rand(void);
extern const char *lbl_804065e8[];
s32 func_8010d674(u8 *evt, s32 isFirstCall);
s32 func_8010dc04(u8 *evt, s32 isFirstCall);

typedef struct {
    s32 count;
    const char *msg[32];
    s32 id[32];
    s32 newId;
    s32 oldId;
} ShopFortuneWork;

s32 func_8010d674(u8 *evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 *args = *(s32 **)(evt + 0x14);
    s32 idx = 0;
    ShopFortuneWork *wk = (ShopFortuneWork *)__memAlloc(1, 0x10c);
    char msgName[0x80];
    s32 cand[32];
    char tag[0x20];
    s32 i;
    const char *msg;
    s32 j, n;

    memset(wk, 0, 0x10c);
    wk->count = 0;
    while (1) {
        sprintf(msgName, lbl_80332a30 + 0x84, idx);
        msg = msgSearch(msgName);
        if (strstr(msg, lbl_80332a30 + 0x55) != NULL) {
            break;
        }
        for (j = 0; j < 0x1aa; j++) {
            sprintf(tag, lbl_80332a30 + 0x95, lbl_804065e8[j]);
            if (strstr(msg, tag) != NULL) {
                break;
            }
        }
        if (j >= evtGetValue(evt, -170000000)) {
            idx++;
            continue;
        }
        wk->msg[wk->count] = msg;
        wk->id[wk->count] = idx;
        wk->count++;
        if (wk->count >= 0x20) {
            break;
        }
        idx++;
    }

    n = 0;
    for (i = 0; i < wk->count; i++) {
        if (evtGetValue(evt, wk->id[i] - 129999975) == 0) {
            cand[n++] = i;
        }
    }
    if (n != 0) {
        wk->newId = wk->id[cand[0]];
    } else {
        wk->newId = -1;
    }

    for (i = 0; i < wk->count; i++) {
        if (evtGetValue(evt, wk->id[i] - 129999975) != 0) {
            break;
        }
    }
    if (i < wk->count) {
        n = 0;
        for (i = 0; i < wk->count; i++) {
            if (evtGetValue(evt, wk->id[i] - 129999975) != 0 &&
                evtGetValue(evt, wk->id[i] - 129999942) == 0) {
                cand[n++] = i;
            }
        }
        if (n != 0) {
            wk->oldId = wk->id[cand[rand() % n]];
        } else {
            for (i = 0; i < wk->count; i++) {
                if (evtGetValue(evt, wk->id[i] - 129999975) != 0) {
                    evtSetValue(evt, wk->id[i] - 129999942, 0);
                }
            }
            n = 0;
            for (i = 0; i < wk->count; i++) {
                if (evtGetValue(evt, wk->id[i] - 129999975) != 0 &&
                    evtGetValue(evt, wk->id[i] - 129999942) == 0) {
                    cand[n++] = i;
                }
            }
            wk->oldId = wk->id[cand[rand() % n]];
        }
    } else {
        wk->oldId = -1;
    }

    evtSetValue(evt, args[0], wk->newId);
    evtSetValue(evt, args[1], (s32)((wk->newId != -1) ? wk->msg[wk->newId] : NULL));
    evtSetValue(evt, args[2], wk->oldId);
    evtSetValue(evt, args[3], (s32)((wk->oldId != -1) ? wk->msg[wk->oldId] : NULL));
    __memFree(1, wk);
    return 2;
}

s32 func_8010dc04(u8 *evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 *args = *(s32 **)(evt + 0x14);
    s32 idx = 0;
    ShopFortuneWork *wk = (ShopFortuneWork *)__memAlloc(1, 0x10c);
    char msgName[0x80];
    s32 cand[32];
    char tag[0x20];
    s32 i;
    const char *msg;
    s32 j, n;

    memset(wk, 0, 0x10c);
    wk->count = 0;
    while (1) {
        sprintf(msgName, lbl_80332a30 + 0xb3, idx);
        msg = msgSearch(msgName);
        if (strstr(msg, lbl_80332a30 + 0x55) != NULL) {
            break;
        }
        for (j = 0; j < 0x1aa; j++) {
            sprintf(tag, lbl_80332a30 + 0x95, lbl_804065e8[j]);
            if (strstr(msg, tag) != NULL) {
                break;
            }
        }
        if (j >= evtGetValue(evt, -170000000)) {
            idx++;
            continue;
        }
        wk->msg[wk->count] = msg;
        wk->id[wk->count] = idx;
        wk->count++;
        if (wk->count >= 0x20) {
            break;
        }
        idx++;
    }

    n = 0;
    for (i = 0; i < wk->count; i++) {
        if (evtGetValue(evt, wk->id[i] - 129999909) == 0) {
            cand[n++] = i;
        }
    }
    if (n != 0) {
        wk->newId = wk->id[cand[0]];
    } else {
        wk->newId = -1;
    }

    for (i = 0; i < wk->count; i++) {
        if (evtGetValue(evt, wk->id[i] - 129999909) != 0) {
            break;
        }
    }
    if (i < wk->count) {
        n = 0;
        for (i = 0; i < wk->count; i++) {
            if (evtGetValue(evt, wk->id[i] - 129999909) != 0 &&
                evtGetValue(evt, wk->id[i] - 129999876) == 0) {
                cand[n++] = i;
            }
        }
        if (n != 0) {
            wk->oldId = wk->id[cand[rand() % n]];
        } else {
            for (i = 0; i < wk->count; i++) {
                if (evtGetValue(evt, wk->id[i] - 129999909) != 0) {
                    evtSetValue(evt, wk->id[i] - 129999876, 0);
                }
            }
            n = 0;
            for (i = 0; i < wk->count; i++) {
                if (evtGetValue(evt, wk->id[i] - 129999909) != 0 &&
                    evtGetValue(evt, wk->id[i] - 129999876) == 0) {
                    cand[n++] = i;
                }
            }
            wk->oldId = wk->id[cand[rand() % n]];
        }
    } else {
        wk->oldId = -1;
    }

    evtSetValue(evt, args[0], wk->newId);
    evtSetValue(evt, args[1], (s32)((wk->newId != -1) ? wk->msg[wk->newId] : NULL));
    evtSetValue(evt, args[2], wk->oldId);
    evtSetValue(evt, args[3], (s32)((wk->oldId != -1) ? wk->msg[wk->oldId] : NULL));
    __memFree(1, wk);
    return 2;
}

/* === Batch: 2 functions (868 B) === */
typedef struct { f32 x, y, z; } Vec3;
extern void spsndSFXOn_3D(const char *, const Vec3 *);
extern void func_800bdf8c(s32, f32, f32, f32);

s32 func_8010e8bc(u8 *evt, s32 isFirstCall);
s32 func_8010eb60(u8 *evt, s32 isFirstCall);

s32 func_8010e8bc(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    if (isFirstCall != 0) {
        s32 type = evtGetValue(evt, args[0]);
        f32 x = evtGetFloat(evt, args[1]);
        f32 y = evtGetFloat(evt, args[2]);
        f32 z = evtGetFloat(evt, args[3]);
        void *eff = func_800bcfc0(type, x, y, z);
        effSetName(eff, lbl_80332a30 + 0x113);
        switch (type) {
            case 0: {
                Vec3 p;
                p.x = x; p.y = y; p.z = z;
                spsndSFXOn_3D(lbl_80332a30 + 0x121, &p);
                break;
            }
            case 1: {
                Vec3 p;
                p.x = x; p.y = y; p.z = z;
                spsndSFXOn_3D(lbl_80332a30 + 0x138, &p);
                break;
            }
            case 2: {
                Vec3 p;
                p.x = x; p.y = y; p.z = z;
                spsndSFXOn_3D(lbl_80332a30 + 0x14f, &p);
                break;
            }
        }
    }
    return effNameToPtr(lbl_80332a30 + 0x113) != NULL ? 0 : 2;
}

s32 func_8010eb60(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;
    s32 itemId = evtGetValue(evt, args[0]);
    s32 rank;
    f32 x, y, z;
    switch (itemId) {
        case 0x80:
        case 0x91:
        case 0xa2:
        case 0xa8:
        case 0xa9:
        case 0xaa:
        case 0xb4:
        case 0xbe:
        case 0xbf:
        case 0xc0:
        case 0xd5:
            rank = 1;
            break;
        case 0xad:
        case 0xae:
        case 0xaf:
        case 0xb0:
        case 0xb2:
        case 0xb9:
        case 0xc9:
            rank = 2;
            break;
        default:
            rank = 0;
            break;
    }
    x = evtGetFloat(evt, args[1]);
    y = evtGetFloat(evt, args[2]);
    z = evtGetFloat(evt, args[3]);
    func_800bdf8c(rank, x, y, z);
    switch (rank) {
        case 0: {
            Vec3 p;
            p.x = x; p.y = y; p.z = z;
            spsndSFXOn_3D(lbl_80332a30 + 0x170, &p);
            break;
        }
        case 1: {
            Vec3 p1, p2;
            p1.x = x; p1.y = y; p1.z = z;
            spsndSFXOn_3D(lbl_80332a30 + 0x18d, &p1);
            p2.x = x; p2.y = y; p2.z = z;
            spsndSFXOn_3D(lbl_80332a30 + 0x1a8, &p2);
            break;
        }
        case 2: {
            Vec3 p;
            p.x = x; p.y = y; p.z = z;
            spsndSFXOn_3D(lbl_80332a30 + 0x1bf, &p);
            break;
        }
    }
    evtSetValue(evt, args[4], rank);
    return 2;
}

}
