#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evt_msg.h>
#include <spm/fadedrv.h>
#include <spm/filemgr.h>
#include <spm/fontmgr.h>
#include <spm/gxsub.h>
#include <spm/itemdrv.h>
#include <spm/msgdrv.h>
#include <spm/spmario_snd.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <spm/windowdrv.h>
#include <spm/wpadmgr.h>
#include <msl/string.h>
#include <msl/stdio.h>

extern "C" {

void func_8017e5f8(void * tpl, s32);
extern s32 seqGetSeq(void);

const char * func_80182bdc(void);
void func_80182be8(void);
void func_80182cbc(void);
s32 func_80182cc8(void);
void func_8018385c(s32 camId, void * param);

typedef struct NameEntWork
{
    s32 unk_0;          // 0x00
    s32 state;          // 0x04
    FileEntry * fp;     // 0x08
    s32 cursorIdx;      // 0x0C
    s32 unk_10;         // 0x10
    s32 unk_14;         // 0x14
    f32 targetX;        // 0x18
    f32 targetY;        // 0x1C
    f32 curX;           // 0x20
    f32 curY;           // 0x24
    const char ** table;// 0x28
    s32 nameLen;        // 0x2C
    f32 starY;          // 0x30
    f32 targetStarY;    // 0x34
    EvtEntry * evtEntry;// 0x38
    s32 evtId;          // 0x3C
} NameEntWork;

static NameEntWork nameEntWork;
static NameEntWork * wp = &nameEntWork;
static char nameEntBuf[0x20];

static const char * hiraganaTable[252] = {
    "\x82\xa0", "\x82\xa2", "\x82\xa4", "\x82\xa6", "\x82\xa8", "\x82\xed", "\x81@", "\x82\xf0", "\x81@", "\x82\xf1", "\x82O", "\x82P", "\x82Q", "\x82R",
    "\x82\xa9", "\x82\xab", "\x82\xad", "\x82\xaf", "\x82\xb1", "\x82\xaa", "\x82\xac", "\x82\xae", "\x82\xb0", "\x82\xb2", "\x82S", "\x82T", "\x82U", "\x82V",
    "\x82\xb3", "\x82\xb5", "\x82\xb7", "\x82\xb9", "\x82\xbb", "\x82\xb4", "\x82\xb6", "\x82\xb8", "\x82\xba", "\x82\xbc", "\x82W", "\x82X", "\x81I", "\x81H",
    "\x82\xbd", "\x82\xbf", "\x82\xc2", "\x82\xc4", "\x82\xc6", "\x82\xbe", "\x82\xc0", "\x82\xc3", "\x82\xc5", "\x82\xc7", "\x94\xb5", "\x81\x99", "\x81\xf4", "\x81@",
    "\x82\xc8", "\x82\xc9", "\x82\xca", "\x82\xcb", "\x82\xcc", "\x82\xce", "\x82\xd1", "\x82\xd4", "\x82\xd7", "\x82\xda", NULL, NULL, NULL, NULL,
    "\x82\xcd", "\x82\xd0", "\x82\xd3", "\x82\xd6", "\x82\xd9", "\x82\xcf", "\x82\xd2", "\x82\xd5", "\x82\xd8", "\x82\xdb", NULL, NULL, NULL, NULL,
    "\x82\xdc", "\x82\xdd", "\x82\xde", "\x82\xdf", "\x82\xe0", "\x82\x9f", "\x82\xa1", "\x82\xa3", "\x82\xa5", "\x82\xa7", NULL, NULL, NULL, NULL,
    "\x82\xe2", "\x81@", "\x82\xe4", "\x81@", "\x82\xe6", "\x82\xe1", "\x82\xe3", "\x82\xe5", "\x82\xc1", "\x89L", NULL, NULL, NULL, NULL,
    "\x82\xe7", "\x82\xe8", "\x82\xe9", "\x82\xea", "\x82\xeb", "\x81|", "\x81`", "\\x81\\x45", "\\x81\\x44", "\x81@", NULL, NULL, NULL, NULL,
    "\\x83\\x41", "\\x83\\x43", "\\x83\\x45", "\x83G", "\x83I", "\x83\x8f", "\x81@", "\x83\x92", "\x81@", "\x83\x93", "\x82O", "\x82P", "\x82Q", "\x82R",
    "\x83J", "\x83L", "\x83N", "\x83P", "\x83R", "\x83K", "\x83M", "\x83O", "\x83Q", "\x83S", "\x82S", "\x82T", "\x82U", "\x82V",
    "\x83T", "\x83V", "\x83X", "\x83Z", "\x83\x5c", "\x83U", "\x83W", "\x83Y", "\x83[", "\x83]", "\x82W", "\x82X", "\x81I", "\x81H",
    "\x83^", "\x83`", "\\x83\\x63", "\\x83\\x65", "\x83g", "\x83_", "\\x83\\x61", "\\x83\\x64", "\\x83\\x66", "\x83h", "\x94\xb5", "\x81\x99", "\x81\xf4", "\x81@",
    "\x83i", "\x83j", "\x83k", "\x83l", "\x83m", "\x83o", "\x83r", "\x83u", "\x83x", "\x83{", NULL, NULL, NULL, NULL,
    "\x83n", "\x83q", "\x83t", "\x83w", "\x83z", "\x83p", "\x83s", "\x83v", "\x83y", "\x83|", NULL, NULL, NULL, NULL,
    "\x83}", "\x83~", "\x83\x80", "\x83\x81", "\x83\x82", "\x83@", "\\x83\\x42", "\\x83\\x44", "\\x83\\x46", "\x83H", NULL, NULL, NULL, NULL,
    "\x83\x84", "\x81@", "\x83\x86", "\x81@", "\x83\x88", "\x83\x83", "\x83\x85", "\x83\x87", "\\x83\\x62", "\x83\x94", NULL, NULL, NULL, NULL,
    "\x83\x89", "\x83\x8a", "\x83\x8b", "\x83\x8c", "\x83\x8d", "\x81|", "\x81`", "\\x81\\x45", "\\x81\\x44", "\x81@", NULL, NULL, NULL, NULL
};

static const char * latinTable[126] = {
    "A", "B", "C", "D", "E", "a", "b", "c", "d", "e", "\xfc", "\xfa", "\xf9", "\xfb",
    "F", "G", "H", "I", "J", "f", "g", "h", "i", "j", "\xdf", "-", "/", "&",
    "K", "L", "M", "N", "O", "k", "l", "m", "n", "o", "\xa1", "!", "\xbf", "?",
    "P", "Q", "R", "S", "T", "p", "q", "r", "s", "t", ".", ",", "0", "1",
    "U", "V", "W", "X", "Y", "u", "v", "w", "x", "y", "2", "3", "4", "5",
    "Z", "\xc4", "\xc1", "\xc0", "\xc7", "z", "\xe4", "\xe1", "\xe0", "\xe2", "6", "7", "8", "9",
    "\xc9", "\xc8", "\xcd", "\xcc", "\xd1", "\xe7", "\xeb", "\xe9", "\xe8", "\xea", NULL, NULL, NULL, NULL,
    "\xd6", "\xd3", "\xd2", "\xd4", "\x8c", "\xef", "\xed", "\xec", "\xee", "\xf1", NULL, NULL, NULL, NULL,
    "\xdc", "\xda", "\xd9", "\xd0", " ", "\xf6", "\xf3", "\xf2", "\xf4", "\x9c", NULL, NULL, NULL, NULL
};

static EVT_BEGIN(nameent_confirm_evt)
    SET(GF(0), 0)
    USER_FUNC(evt_msg_print, 0, PTR("nameent_01"), 0, 0)
    USER_FUNC(evt_msg_select, 0, PTR("nameent_02"))
    USER_FUNC(evt_msg_continue)
    IF_EQUAL(LW(0), 0)
        SET(GF(0), 1)
    END_IF()
    RETURN()
EVT_END()

const char * func_80182bdc(void)
{
    return nameEntBuf;
}

void func_80182be8(void)
{
    memset(wp, 0, sizeof(*wp));
    wp->state = 0;
    wp->unk_0 = 0;
    wp->cursorIdx = 0;
    wp->unk_10 = 0;
    wp->unk_14 = 0;
    wp->targetX = -205.0f;
    wp->targetY = 90.0f;
    wp->curX = -205.0f;
    wp->curY = 90.0f;
    wp->nameLen = 0;
    wp->starY = -203.0f;
    wp->targetStarY = -203.0f;
    if (gp->language == 0)
    {
        wp->table = hiraganaTable;
    }
    else
    {
        wp->table = latinTable;
    }
    memset(nameEntBuf, 0, sizeof(nameEntBuf));
}

void func_80182cbc(void)
{
    fileFree(wp->fp);
}

void func_8018385c(s32 camId, void * param);

extern u8 lbl_80429010[];
s32 func_80182cc8(void)
{
    u8 * dataBase = lbl_80429010;
    u32 pressed = wpadGetButtonsPressed(0);
    u32 held = wpadGetButtonsHeldRepeat(0);

    if (distABf(wp->targetX, wp->targetY, wp->curX, wp->curY) > 10.0f)
    {
        held = 0;
        pressed = 0;
    }

    switch (wp->state)
    {
        case 0:
        {
            const char * langs[8] = { "jp", "us", "uk", "ge", "fr", "sp", "it", "uk" };
            if (fileAsyncf(4, 0, "%s/win/%s/nameent.tpl", getSpmarioDVDRoot(), langs[gp->language]))
            {
                wp->fp = fileAllocf(4, "%s/win/%s/nameent.tpl", getSpmarioDVDRoot(), langs[gp->language]);
                {
                    GXColor col = { 0, 0, 0, 255 };
                    fadeEntry(1, 300, col);
                }
                wp->state = 10;
            }
            break;
        }

        case 10:
        {
            s32 oldIdx;
            s32 row;
            s32 col;
            s32 len;

            if (!fadeIsFinish())
            {
                break;
            }

            oldIdx = wp->cursorIdx;
            row = oldIdx / 14;
            col = oldIdx % 14;

            if (held & 8)
            {
                col--;
                if (col < 0)
                {
                    col = 13;
                    if (gp->language == 0)
                    {
                        switch (row)
                        {
                            case 4:
                                col = 10;
                                break;
                            case 5:
                            case 6:
                                col = 10;
                                row = 5;
                                break;
                            case 7:
                                col = 10;
                                row = 6;
                                break;
                            case 8:
                                col = 10;
                                row = 7;
                                break;
                        }
                    }
                    else
                    {
                        switch (row)
                        {
                            case 6:
                                col = 10;
                                row = 6;
                                break;
                            case 7:
                                col = 10;
                                row = 6;
                                break;
                            case 8:
                                col = 10;
                                row = 7;
                                break;
                        }
                    }
                }
                else if (gp->language != 0 && col == 9)
                {
                    switch (row)
                    {
                        case 6:
                            row = 6;
                            break;
                        case 7:
                            row = 8;
                            break;
                    }
                }
            }
            else if (held & 4)
            {
                col++;
                if (col >= 14)
                {
                    col = 0;
                }
                if (col == 10)
                {
                    if (gp->language == 0)
                    {
                        switch (row)
                        {
                            case 5:
                            case 6:
                                row = 5;
                                break;
                            case 7:
                                row = 6;
                                break;
                            case 8:
                                row = 7;
                                break;
                        }
                    }
                    else
                    {
                        switch (row)
                        {
                            case 6:
                                row = 6;
                                break;
                            case 7:
                                row = 6;
                                break;
                            case 8:
                                row = 7;
                                break;
                        }
                    }
                }
                else if (col == 11)
                {
                    if (gp->language == 0)
                    {
                        switch (row)
                        {
                            case 4:
                                col = 0;
                                break;
                            case 5:
                                col = 0;
                                break;
                            case 6:
                                col = 0;
                                row = 7;
                                break;
                            case 7:
                                col = 0;
                                row = 8;
                                break;
                        }
                    }
                    else
                    {
                        switch (row)
                        {
                            case 6:
                                col = 0;
                                row = 7;
                                break;
                            case 7:
                                col = 0;
                                row = 8;
                                break;
                        }
                    }
                }
            }
            else if (held & 2)
            {
                row--;
                if (row < 0)
                {
                    row = 8;
                    if (col >= 10)
                    {
                        col = 10;
                        row = 7;
                    }
                }
            }
            else if (held & 1)
            {
                row++;
                if (row >= 9)
                {
                    row = 0;
                }
                if (col >= 10)
                {
                    if (gp->language == 0)
                    {
                        if (row > 3)
                        {
                            col = 10;
                        }
                    }
                    else
                    {
                        if (row > 5)
                        {
                            col = 10;
                        }
                    }
                    if (row > 7)
                    {
                        row = 0;
                    }
                }
            }
            else if (pressed & 0x100)
            {
                if (col == 10 && row >= (gp->language == 0 ? 4 : 6))
                {
                    switch (row)
                    {
                        case 4:
                            if (wp->table != (const char **)dataBase)
                            {
                                spsndSFXOn("SFX_SYS_FILE_FONT_CHANGE1");
                                wp->table = (const char **)dataBase;
                            }
                            break;
                        case 5:
                            if (wp->table != (const char **)(dataBase + 0x1f8))
                            {
                                spsndSFXOn("SFX_SYS_FILE_FONT_CHANGE1");
                                wp->table = (const char **)(dataBase + 0x1f8);
                            }
                            break;
                        case 6:
                            spsndSFXOn("SFX_SYS_MENU_CANCEL1");
                            wp->state = 200;
                            break;
                        case 7:
                            if (gp->language == 0)
                            {
                                s32 n = (s32)(strlen(nameEntBuf) >> 1);
                                s32 i;
                                for (i = 0; i < n; i++)
                                {
                                    if (strncmp(&nameEntBuf[i << 1], "\x81@", 2) != 0)
                                    {
                                        break;
                                    }
                                }
                                if (i < n)
                                {
                                    spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                                    wp->state = 100;
                                }
                            }
                            else
                            {
                                s32 n = (s32)strlen(nameEntBuf);
                                s32 i;
                                for (i = 0; i < n; i++)
                                {
                                    if (strncmp(&nameEntBuf[i], " ", 1) != 0)
                                    {
                                        break;
                                    }
                                }
                                if (i < n)
                                {
                                    spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                                    wp->state = 100;
                                }
                            }
                            break;
                    }
                }
                else
                {
                    spsndSFXOn("SFX_SYS_FILE_MOJI_SET1");
                    if (wp->nameLen < 8)
                    {
                        if (gp->language == 0)
                        {
                            *(u16 *)&nameEntBuf[wp->nameLen * 2] = *(u16 *)wp->table[wp->cursorIdx];
                        }
                        else
                        {
                            nameEntBuf[wp->nameLen] = *wp->table[wp->cursorIdx];
                        }
                        wp->nameLen++;
                        if (wp->nameLen >= 8)
                        {
                            wp->nameLen = 7;
                            col = 10;
                            row = 7;
                        }
                    }
                    else
                    {
                        col = 10;
                        row = 7;
                    }
                }
            }
            else if (pressed & 0x200)
            {
                if (wp->nameLen == 0 && nameEntBuf[0] == 0)
                {
                    spsndSFXOn("SFX_SYS_MENU_CANCEL1");
                    wp->state = 200;
                }
                else
                {
                    spsndSFXOn("SFX_SYS_FILE_MOJI_DELETE1");
                    if (gp->language == 0)
                    {
                        nameEntBuf[wp->nameLen * 2] = 0;
                        nameEntBuf[wp->nameLen * 2 + 1] = 0;
                    }
                    else
                    {
                        nameEntBuf[wp->nameLen] = 0;
                    }
                    wp->nameLen--;
                    if (wp->nameLen < 0)
                    {
                        wp->nameLen = 0;
                    }
                }
            }

            wp->cursorIdx = row * 14 + col;
            if (oldIdx != wp->cursorIdx)
            {
                spsndSFXOn("SFX_SYS_FILE_CURSOR_MOVE1");
            }

            if (col == 10 && row > 3)
            {
                wp->targetX = 95.0f;
                wp->targetY = -18.0f - (f32)(row - 4) * 36.0f;
                len = wp->nameLen;
                if (len > 7)
                {
                    len = 7;
                }
                wp->targetStarY = (f32)(len * 58 - 203);
            }
            else
            {
                wp->targetX = 55.0f + (-260.0f + (f32)col * 24.0f + (f32)(col / 5) * 30.0f);
                wp->targetY = 120.0f - (f32)row * 28.0f - 30.0f;
                len = wp->nameLen;
                if (len > 7)
                {
                    len = 7;
                }
                wp->targetStarY = (f32)(len * 58 - 203);
            }
            break;
        }

        case 100:
            if (seqGetSeq() == 5)
            {
                wp->evtEntry = evtEntryType((EvtScriptCode *)(dataBase + 0x5e8), 0, 0, 0);
                wp->evtId = wp->evtEntry->id;
                wp->state++;
            }
            else
            {
                GXColor col = { 0, 0, 0, 255 };
                fadeEntry(2, 300, col);
                wp->state = 102;
            }
            break;

        case 101:
            if (!evtCheckID(wp->evtId))
            {
                if (evtGetValue(NULL, GF(0)) != 1)
                {
                    wp->state = 10;
                }
                else
                {
                    GXColor col = { 0, 0, 0, 255 };
                    fadeEntry(2, 300, col);
                    wp->state++;
                }
            }
            break;

        case 102:
            if (fadeIsFinish())
            {
                return 1;
            }
            break;

        case 200:
        {
            GXColor col = { 0, 0, 0, 255 };
            fadeEntry(2, 300, col);
            wp->state++;
            break;
        }

        case 201:
            if (fadeIsFinish())
            {
                return -1;
            }
            break;
    }

    wp->curX += (wp->targetX - wp->curX) * 0.25f;
    wp->curY += (wp->targetY - wp->curY) * 0.25f;
    wp->starY += (wp->targetStarY - wp->starY) * 0.25f;
    dispEntry(CAM_ID_2D, 4, 900.0f, func_8018385c, NULL);
    return 0;
}

void func_8018385c(s32 camId, void * param)
{
    static const f32 starScales[20] = {
        0.0f, 0.25f, 0.5f, 0.75f, 1.0f, 1.25f, 1.5f, 1.75f, 2.0f, 2.25f,
        2.5f, 2.75f, 3.0f, 3.25f, 3.5f, 3.75f, 4.0f, 3.0f, 2.0f, 1.0f
    };
    GXColor quadCol0 = { 255, 255, 255, 255 };
    GXColor quadCol1 = { 12, 68, 155, 255 };
    GXColor quadCol2 = { 32, 227, 239, 255 };
    GXColor boxCol0 = { 255, 255, 255, 255 };
    GXColor boxCol1 = { 255, 255, 255, 96 };
    GXColor texCol = { 255, 255, 255, 255 };
    GXColor iconCol = { 255, 255, 255, 255 };
    Vec3 cursorPos = { 1.0f, 0.0f, 0.0f };
    Mtx34 mtx;
    Mtx34 scaleMtx;
    s32 i;
    s32 row;
    s32 col;
    const char * promptMsg;
    char chBuf[4];

    (void)camId;
    (void)param;

    gxsubInit_Colour();
    gxsubDrawQuadGradient(-304.0f, 240.0f, 608.0f, 480.0f, &quadCol1, &quadCol2);
    if (wp->fp == NULL)
    {
        return;
    }

    func_8017e5f8(wp->fp->sp->data, 4);
    gxsubInit_Tpl((TPLHeader *)wp->fp->sp->data);

    for (i = 0; i < 8; i++)
    {
        PSMTXTrans(mtx, (f32)i * 30.0f - 105.0f, 145.0f, 0.0f);
        gxsubDrawTextureMtx(12, mtx, &texCol);

        FontDrawStart();
        FontDrawScale(0.8f);
        FontDrawColor(&boxCol0);
        if (gp->language == 0)
        {
            if (nameEntBuf[i * 2] != 0)
            {
                chBuf[0] = nameEntBuf[i * 2];
                chBuf[1] = nameEntBuf[i * 2 + 1];
                chBuf[2] = 0;
                FontDrawString((f32)i * 30.0f - 114.0f, 154.0f, chBuf);
            }
        }
        else
        {
            if (nameEntBuf[i] != 0)
            {
                chBuf[0] = nameEntBuf[i];
                chBuf[1] = 0;
                FontDrawString((f32)i * 30.0f - 110.0f, 154.0f, chBuf);
            }
        }
    }

    windowDispGX_ItemBox(0x33, &boxCol0, -248.0f, 118.0f, 344.0f, 286.0f);
    windowDispGX_ItemBox(0x33, &boxCol1, -240.0f, 192.0f, 480.0f, 52.0f);

    if (strcmp(gp->mapName, "gn1_01") == 0)
    {
        promptMsg = msgSearch("nameent_04");
    }
    else if (strcmp(gp->mapName, "gn2_02") == 0)
    {
        promptMsg = msgSearch("nameent_05");
    }
    else
    {
        promptMsg = msgSearch("nameent_03");
    }

    FontDrawStart();
    FontDrawScale(0.75f);
    FontDrawColor(&boxCol0);
    FontDrawString(-220.0f, 180.0f, promptMsg);

    FontDrawStart();
    FontDrawScale(0.8f);
    FontDrawColor(&boxCol0);
    for (row = 0; row < 9; row++)
    {
        for (col = 0; col < 14; col++)
        {
            s32 idx = row * 14 + col;
            const char * ch;
            f32 x;
            f32 y;
            if (wp->unk_10 != 0)
            {
                idx += 126;
            }
            ch = wp->table[idx];
            if (ch != NULL)
            {
                x = (f32)col * 30.0f - 216.0f;
                if (col >= 10)
                {
                    x += 16.0f;
                }
                y = 98.0f - (f32)row * 30.0f;
                FontDrawString(x, y, ch);
            }
        }
    }

    for (i = 0; i < 4; i++)
    {
        if (gp->language != 0 && (i == 0 || i == 1))
        {
            continue;
        }
        if (i == 0)
        {
            PSMTXTrans(mtx, 126.0f, -62.0f, 0.0f);
        }
        else if (i == 1)
        {
            PSMTXTrans(mtx, 126.0f, -92.0f, 0.0f);
        }
        else if (i == 2)
        {
            PSMTXTrans(mtx, 200.0f, -77.0f, 0.0f);
        }
        else
        {
            PSMTXTrans(mtx, 162.0f, -142.0f, 0.0f);
        }
        gxsubDrawTextureMtx((u32)i, mtx, &texCol);
    }

    if (gp->language == 0)
    {
        PSMTXScale(scaleMtx, 0.5f, 0.5f, 0.5f);
        ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx, 'z', starScales[gp->frameCounter % 20]);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, scaleMtx, mtx);
        ((void (*)(Mtx34, Mtx34, f32, f32, f32))PSMTXTransApply)(mtx, mtx, 210.0f, wp->starY, 0.0f);
        iconDispGxCol(mtx, 0x4010, 0x14e, iconCol);
    }

    cursorPos.x = wp->curX;
    cursorPos.y = wp->curY;
    cursorPos.z = 0.0f;
    iconDispGx(1.0f, &cursorPos, 0x14, 0xb3);
}

} // extern "C"
