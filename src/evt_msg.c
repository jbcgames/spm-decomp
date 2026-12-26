#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

extern char lbl_8050f2c0[];
extern char lbl_8050d4c0[];

extern char *strcpy(char *dst, const char *src);
extern s32 sprintf(char *dst, const char *fmt, ...);
extern s32 evtGetValue(u8 *evt, s32 expr);
extern s32 evtSetValue(u8 *evt, s32 expr, s32 val);
extern f32 evtGetFloat(u8 *evt, s32 expr);
extern void msgWindow_ForceClose(const char *name);
extern void msgWindow_Continue(s32 id);
extern void msgWindow_Repeat(s32 id);
extern s32 windowCheckID(s32 id);
extern const char *msgSearch(const char *key);
extern s32 _evt_msg_print(u8 *evt, s32 isFirstCall, s32 a, s32 b, s32 c, s32 d);
extern void msgWindow_Add(const char *msg, s32 id);
extern void evtMsgFmtInt(char *buf, s32 val);
extern void evtMsgFmtStr(char *buf, const char *str);

void evt_msg_init(void);
s32 evt_msg_close(u8 *evt, s32 isFirstCall);
s32 evt_msg_pri(u8 *evt, s32 isFirstCall);
s32 evt_msg_continue(u8 *evt, s32 isFirstCall);
s32 evt_msg_repeat(u8 *evt, s32 isFirstCall);
s32 func_800fdc6c(u8 *evt, s32 isFirstCall);
s32 evt_msg_toge(u8 *evt, s32 isFirstCall);
s32 evt_msg_print(u8 *evt, s32 isFirstCall);
s32 evt_msg_togelr(u8 *evt, s32 isFirstCall);
s32 evt_msg_print_add(u8 *evt, s32 isFirstCall);
s32 evt_msg_fmt_int(u8 *evt, s32 isFirstCall);
s32 evt_msg_fmt_str(u8 *evt, s32 isFirstCall);
s32 evt_msg_print_insert(u8 *evt, s32 isFirstCall);
s32 evt_msg_print_add_insert(u8 *evt, s32 isFirstCall);


void evt_msg_init(void) {
}

s32 evt_msg_close(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;
    msgWindow_ForceClose((const char *)evtGetValue(evt, args[0]));
    return 2;
}

s32 evt_msg_pri(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;
    *(s32 *)(evt + 0x188) = evtGetValue(evt, args[0]);
    return 2;
}

s32 evt_msg_continue(u8 *evt, s32 isFirstCall) {
    if (isFirstCall != 0) {
        msgWindow_Continue(*(s32 *)(evt + 0x170));
    }
    if (windowCheckID(*(s32 *)(evt + 0x170)) != 0) {
        return 0;
    }
    return 2;
}

s32 evt_msg_repeat(u8 *evt, s32 isFirstCall) {
    if (isFirstCall != 0) {
        msgWindow_Repeat(*(s32 *)(evt + 0x170));
    }
    if (windowCheckID(*(s32 *)(evt + 0x170)) != 0) {
        return 0;
    }
    return 2;
}

s32 func_800fdc6c(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    const char *msg = msgSearch((const char *)evtGetValue(evt, args[0]));
    (void)isFirstCall;
    evtSetValue(evt, args[1], (s32)msg);
    return 2;
}

s32 evt_msg_toge(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    u32 val = (u32)evtGetValue(evt, args[0]);
    (void)isFirstCall;
    *(u32 *)(evt + 0x178) = (*(u32 *)(evt + 0x178) & 0xe1000000U) | val;
    *(f32 *)(evt + 0x17c) = evtGetFloat(evt, args[1]);
    *(f32 *)(evt + 0x180) = evtGetFloat(evt, args[2]);
    *(f32 *)(evt + 0x184) = evtGetFloat(evt, args[3]);
    return 2;
}

s32 evt_msg_print(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 a = evtGetValue(evt, args[0]);
    s32 b = evtGetValue(evt, args[1]);
    s32 c = evtGetValue(evt, args[2]);
    s32 d = evtGetValue(evt, args[3]);
    return _evt_msg_print(evt, isFirstCall, a, b, c, d);
}

s32 evt_msg_togelr(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 val = evtGetValue(evt, args[0]);
    (void)isFirstCall;
    *(u32 *)(evt + 0x178) |= 0x80000000U;
    switch (val) {
        case 0:
            break;
        case 1:
            *(u32 *)(evt + 0x178) |= 0x40000000U;
            break;
        case 2:
            *(u32 *)(evt + 0x178) |= 0x20000000U;
            break;
        case 3:
            *(u32 *)(evt + 0x178) |= 0x60000000U;
            break;
    }
    return 2;
}

s32 evt_msg_print_add(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    u32 flags = (u32)evtGetValue(evt, args[0]);
    const char *msg = (const char *)evtGetValue(evt, args[1]);
    if (isFirstCall != 0) {
        if (!(flags & 1U)) {
            msgWindow_Add(msgSearch(msg), *(s32 *)(evt + 0x170));
        } else {
            msgWindow_Add(msg, *(s32 *)(evt + 0x170));
        }
    }
    return windowCheckID(*(s32 *)(evt + 0x170)) ? 0 : 2;
}

s32 evt_msg_fmt_int(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 type = args[0];
    s32 dst = args[1];
    const char *src = (const char *)evtGetValue(evt, args[2]);
    s32 val = evtGetValue(evt, args[3]);
    const char *str;
    (void)isFirstCall;
    switch (type) {
        case 0:
            str = msgSearch(src);
            break;
        case 1:
            str = src;
            break;
    }
    strcpy(lbl_8050f2c0, str);
    evtMsgFmtInt(lbl_8050f2c0, val);
    evtSetValue(evt, dst, (s32)lbl_8050f2c0);
    return 2;
}

s32 evt_msg_fmt_str(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 type = args[0];
    s32 dst = args[1];
    const char *src = (const char *)evtGetValue(evt, args[2]);
    const char *arg = (const char *)evtGetValue(evt, args[3]);
    const char *str;
    (void)isFirstCall;
    switch (type) {
        case 0:
            str = msgSearch(src);
            break;
        case 1:
            str = src;
            break;
    }
    strcpy(lbl_8050d4c0, str);
    evtMsgFmtStr(lbl_8050d4c0, arg);
    evtSetValue(evt, dst, (s32)lbl_8050d4c0);
    return 2;
}


s32 evt_msg_print_insert(u8 *evt, s32 isFirstCall) {
    s32 vals[4];
    char buf[0xa00];
    s32 *args = *(s32 **)(evt + 0x14);
    s32 nExtra = (args[-2] >> 16) - 5;
    s32 flags = evtGetValue(evt, args[0]);
    const char *msg = (const char *)evtGetValue(evt, args[1]);
    s32 *p = args + 2;
    s32 a2 = evtGetValue(evt, p[0]);
    s32 a3 = evtGetValue(evt, p[1]);
    s32 i;
    p += 2;
    for (i = 0; i < nExtra; i++) {
        vals[i] = evtGetValue(evt, *p++);
    }
    if (isFirstCall != 0) {
        if (flags & 1) {
        } else {
            msg = msgSearch(msg);
        }
        switch (nExtra) {
        case 0:
            break;
        case 1:
            sprintf(buf, msg, vals[0]);
            break;
        case 2:
            sprintf(buf, msg, vals[0], vals[1]);
            break;
        case 3:
            sprintf(buf, msg, vals[0], vals[1], vals[2]);
            break;
        case 4:
            sprintf(buf, msg, vals[0], vals[1], vals[2], vals[3]);
            break;
        }
    }
    return _evt_msg_print(evt, isFirstCall, flags | 1, (s32)buf, a2, a3);
}

s32 evt_msg_print_add_insert(u8 *evt, s32 isFirstCall) {
    s32 vals[4];
    char buf[0xa00];
    s32 *args = *(s32 **)(evt + 0x14);
    s32 *p;
    s32 nExtra = (args[-2] >> 16) - 3;
    s32 flags = evtGetValue(evt, args[0]);
    const char *msg;
    s32 i;
    p = args + 2;
    msg = (const char *)evtGetValue(evt, args[1]);
    for (i = 0; i < nExtra; i++) {
        vals[i] = evtGetValue(evt, *p++);
    }
    if (isFirstCall != 0) {
        msg = (flags & 1) ? msg : msgSearch(msg);
        switch (nExtra) {
        case 0:
            break;
        case 1:
            sprintf(buf, msg, vals[0]);
            break;
        case 2:
            sprintf(buf, msg, vals[0], vals[1]);
            break;
        case 3:
            sprintf(buf, msg, vals[0], vals[1], vals[2]);
            break;
        case 4:
            sprintf(buf, msg, vals[0], vals[1], vals[2], vals[3]);
            break;
        }
        msgWindow_Add(buf, *(s32 *)(evt + 0x170));
    }
    if (windowCheckID(*(s32 *)(evt + 0x170)) != 0) {
        return 0;
    }
    return 2;
}

extern const char lbl_80330b38[];
extern s32 msgWindow_Entry(const char *msg, s32 a, s32 b);
extern u8 *windowGetPointer(s32 id);
extern void windowDeleteID(s32 id);

s32 evt_msg_select(u8 *evt, s32 isFirstCall);
s32 evt_msg_select(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 flag = evtGetValue(evt, args[0]);
    const char *msg = (const char *)evtGetValue(evt, args[1]);
    if (isFirstCall) {
        const char *str;
        if (!(flag & 1)) {
            str = msgSearch(msg);
        } else {
            str = msg;
            msg = lbl_80330b38;
        }
        *(s32 *)(evt + 0x174) = msgWindow_Entry(str, 0, 0x14);
        **(const char ***)(*(u8 **)(windowGetPointer(*(s32 *)(evt + 0x174)) + 0x28)) = msg;
    }
    if (windowCheckID(*(s32 *)(evt + 0x174)) != 0) {
        return 0;
    }
    *(s32 *)(evt + 0x98) = *(s8 *)(**(u8 ***)(windowGetPointer(*(s32 *)(evt + 0x174)) + 0x28) + 0xf243);
    windowDeleteID(*(s32 *)(evt + 0x174));
    return 2;
}


extern char *strstr(const char *, const char *);
extern u32 strlen(const char *);
extern char *strncpy(char *, const char *, u32);
extern char *strcat(char *, const char *);
extern char *strncat(char *, const char *, u32);
extern u8 *gp;
extern const char *lbl_8041b950[];
extern char lbl_8050dec0[];
extern char lbl_8050e8c0[];

void evtMsgFmtInt(char *str, s32 val) {
    char *p = strstr(str, lbl_80330b38 + 0x180);
    if (p != NULL) {
        s32 len = (s32)(strlen(str) - strlen(p));
        char numBuf[16];
        char fmtBuf[72];
        strncpy(lbl_8050dec0, str, (u32)len);
        lbl_8050dec0[len] = 0;
        sprintf(numBuf, lbl_80330b38 + 0x186, val);
        if (strlen(numBuf) >= 4U) {
            s32 rem = (s32)(strlen(numBuf) % 3U);
            s32 groups = (s32)(strlen(numBuf) / 3U);
            s32 i;
            if (rem > 0) {
                strncpy(fmtBuf, numBuf, (u32)rem);
                fmtBuf[rem] = 0;
            } else {
                strcpy(fmtBuf, lbl_80330b38 + 0x189);
            }
            for (i = 0; i < groups; i++) {
                if (rem != 0 || i > 0) {
                    strcat(fmtBuf, lbl_8041b950[*(s32 *)(gp + 8)]);
                }
                strncat(fmtBuf, &numBuf[rem + i * 3], 3);
            }
            strcpy(numBuf, fmtBuf);
        }
        strcat(lbl_8050dec0, numBuf);
        strcat(lbl_8050dec0, p + 5);
        switch (*(s32 *)(gp + 8)) {
        case 1:
        case 2:
        case 5:
        case 7:
            p = strstr(lbl_8050dec0, lbl_80330b38 + 0x18a);
            if (p != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                if (val != 1) {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x18e);
                }
                strcat(lbl_8050e8c0, p + 3);
            } else if ((p = strstr(lbl_8050dec0, lbl_80330b38 + 0x190)) != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                if (val != 1) {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x195);
                }
                strcat(lbl_8050e8c0, p + 4);
            } else if ((p = strstr(lbl_8050dec0, lbl_80330b38 + 0xa6)) != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                strcat(lbl_8050e8c0, p + 3);
            } else {
                strcpy(lbl_8050e8c0, lbl_8050dec0);
            }
            break;
        case 4:
            p = strstr(lbl_8050dec0, lbl_80330b38 + 0x198);
            if (p != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                if (val > 1) {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x19c);
                }
                strcat(lbl_8050e8c0, p + 3);
            } else if ((p = strstr(lbl_8050dec0, lbl_80330b38 + 0x18a)) != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                if (val > 1) {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x18e);
                }
                strcat(lbl_8050e8c0, p + 3);
            } else if ((p = strstr(lbl_8050dec0, lbl_80330b38 + 0xa6)) != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                strcat(lbl_8050e8c0, p + 3);
            } else {
                strcpy(lbl_8050e8c0, lbl_8050dec0);
            }
            break;
        case 3:
            p = strstr(lbl_8050dec0, lbl_80330b38 + 0x19e);
            if (p != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                if (val == 1) {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x1a5);
                } else {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x1ab);
                }
                strcat(lbl_8050e8c0, p + 6);
            } else if ((p = strstr(lbl_8050dec0, lbl_80330b38 + 0x1b2)) != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                if (val == 1) {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x1ba);
                } else {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x1c0);
                }
                strcat(lbl_8050e8c0, p + 7);
            } else if ((p = strstr(lbl_8050dec0, lbl_80330b38 + 0x18a)) != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                if (val != 1) {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x18e);
                }
                strcat(lbl_8050e8c0, p + 3);
            } else if ((p = strstr(lbl_8050dec0, lbl_80330b38 + 0x1c7)) != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                if (val != 1) {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x1cb);
                }
                strcat(lbl_8050e8c0, p + 3);
            } else if ((p = strstr(lbl_8050dec0, lbl_80330b38 + 0x1cd)) != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                if (val == 1) {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x18e);
                }
                strcat(lbl_8050e8c0, p + 4);
            } else if ((p = strstr(lbl_8050dec0, lbl_80330b38 + 0xa6)) != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                strcat(lbl_8050e8c0, p + 3);
            } else {
                strcpy(lbl_8050e8c0, lbl_8050dec0);
            }
            break;
        case 6:
            p = strstr(lbl_8050dec0, lbl_80330b38 + 0x19e);
            if (p != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                if (val == 1) {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x1d2);
                } else {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x1d9);
                }
                strcat(lbl_8050e8c0, p + 6);
            } else if ((p = strstr(lbl_8050dec0, lbl_80330b38 + 0x1e0)) != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                if (val == 1) {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x1e8);
                } else {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x1ee);
                }
                strcat(lbl_8050e8c0, p + 7);
            } else if ((p = strstr(lbl_8050dec0, lbl_80330b38 + 0x1b2)) != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                if (val == 1) {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x1f4);
                } else {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x1fa);
                }
                strcat(lbl_8050e8c0, p + 7);
            } else if ((p = strstr(lbl_8050dec0, lbl_80330b38 + 0x200)) != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                if (val == 1) {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x20a);
                } else {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x212);
                }
                strcat(lbl_8050e8c0, p + 9);
            } else if ((p = strstr(lbl_8050dec0, lbl_80330b38 + 0x18a)) != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                if (val != 1) {
                    strcat(lbl_8050e8c0, lbl_80330b38 + 0x18e);
                }
                strcat(lbl_8050e8c0, p + 3);
            } else if ((p = strstr(lbl_8050dec0, lbl_80330b38 + 0xa6)) != NULL) {
                len = (s32)(strlen(lbl_8050dec0) - strlen(p));
                strncpy(lbl_8050e8c0, lbl_8050dec0, (u32)len);
                lbl_8050e8c0[len] = 0;
                strcat(lbl_8050e8c0, p + 3);
            } else {
                strcpy(lbl_8050e8c0, lbl_8050dec0);
            }
            break;
        case 0:
            strcpy(lbl_8050e8c0, str);
            break;
        }
        strcpy(str, lbl_8050e8c0);
    }
}


extern char *strlwr(char *s);
extern void __assert2(const char *file, s32 line, const char *expr, const char *fmt, ...);
extern const char *lbl_8041b798[];

void evtMsgFmtStr(char *str, const char *item) {
    char outBuf[0xa00];
    char lowerBuf[0x100];
    char *p;
    static const char * const art0[6] = { "Ein ", "Eine ", "Ein ", "Die ", "Die ", "Die " };
    static const char * const art1[6] = { "ein ", "eine ", "ein ", "die ", "die ", "die " };
    static const char * const art2[6] = { "Einen ", "Eine ", "Ein ", "Die ", "Die ", "Die " };
    static const char * const art3[6] = { "einen ", "eine ", "ein ", "die ", "die ", "die " };
    static const char * const art4[6] = { "Un ", "Une ", "Les ", "Des ", "Du ", "De la " };
    static const char * const art5[6] = { "un ", "une ", "les ", "des ", "du ", "de la " };
    static const char * const art6[6] = { "Un ", "Una ", "", "", "Unos ", "Unas " };
    static const char * const art7[6] = { "un ", "una ", "", "", "unos ", "unas " };

    switch (*(s32 *)(gp + 8)) {
        case 1:
        case 2:
        case 7: {
            s32 len;
            const char *art;
            switch (item[0]) {
                case 'A':
                case 'E':
                case 'I':
                case 'O':
                case 'U':
                case 'a':
                case 'e':
                case 'i':
                case 'o':
                case 'u':
                    art = lbl_80330b38 + 0x81;
                    break;
                default:
                    art = lbl_80330b38 + 0x85;
                    break;
            }
            char *p1 = strstr(str, lbl_80330b38 + 0x88);
            if (p1 != NULL) {
                len = (s32)(strlen(str) - strlen(p1));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, art);
                strcat(outBuf, p1 + 4);
                strcpy(str, outBuf);
                char *p2 = strstr(str, lbl_80330b38 + 0x8d);
                if (p2 != NULL) {
                    len = (s32)(strlen(str) - strlen(p2));
                    strncpy(outBuf, str, (u32)len);
                    outBuf[len] = 0;
                    strcat(outBuf, item);
                    strcat(outBuf, p2 + 6);
                }
            } else {
                char *p3 = strstr(str, lbl_80330b38 + 0x94);
                if (p3 != NULL) {
                    len = (s32)(strlen(str) - strlen(p3));
                    strncpy(outBuf, str, (u32)len);
                    outBuf[len] = 0;
                    strcat(outBuf, art);
                    strcat(outBuf, item);
                    strcat(outBuf, p3 + 9);
            } else {
                    char *p4 = strstr(str, lbl_80330b38 + 0x8d);
                    if (p4 != NULL) {
                        len = (s32)(strlen(str) - strlen(p4));
                        strncpy(outBuf, str, (u32)len);
                        outBuf[len] = 0;
                        strcat(outBuf, item);
                        strcat(outBuf, p4 + 6);
                    } else {
                        strcpy(outBuf, str);
                    }
                }
            }
            break;
        }

        case 3: {
            s32 gender = 0;
            if (strstr(item, lbl_80330b38 + 0x9e) != NULL) {
                gender = 0;
            } else if (strstr(item, lbl_80330b38 + 0xa2) != NULL) {
                gender = 1;
            } else if (strstr(item, lbl_80330b38 + 0xa6) != NULL) {
                gender = 2;
            } else if (strstr(item, lbl_80330b38 + 0xaa) != NULL) {
                gender = 3;
            } else if (strstr(item, lbl_80330b38 + 0xb3) != NULL) {
                gender = 4;
            } else if (strstr(item, lbl_80330b38 + 0xbc) != NULL) {
                gender = 5;
            }
            p = strstr(str, lbl_80330b38 + 0xc5);
            if (p != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, art2[gender]);
                strcat(outBuf, p + 7);
                strcpy(str, outBuf);
                p = strstr(str, lbl_80330b38 + 0x8d);
                if (p != NULL) {
                    s32 len = (s32)(strlen(str) - strlen(p));
                    strncpy(outBuf, str, (u32)len);
                    outBuf[len] = 0;
                    strcat(outBuf, item);
                    strcat(outBuf, p + 6);
                }
            } else if ((p = strstr(str, lbl_80330b38 + 0xcd)) != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, art0[gender]);
                strcat(outBuf, item);
                strcat(outBuf, p + 10);
            } else if ((p = strstr(str, lbl_80330b38 + 0xd8)) != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, art1[gender]);
                strcat(outBuf, item);
                strcat(outBuf, p + 10);
            } else if ((p = strstr(str, lbl_80330b38 + 0xe3)) != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, art2[gender]);
                strcat(outBuf, item);
                strcat(outBuf, p + 12);
            } else if ((p = strstr(str, lbl_80330b38 + 0xf0)) != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, art3[gender]);
                strcat(outBuf, item);
                strcat(outBuf, p + 12);
            } else if ((p = strstr(str, lbl_80330b38 + 0x8d)) != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, item);
                strcat(outBuf, p + 6);
            } else {
                strcpy(outBuf, str);
            }
            break;
        }

        case 4: {
            s32 gender = 0;
            if (strstr(item, lbl_80330b38 + 0x9e) != NULL) {
                gender = 0;
            } else if (strstr(item, lbl_80330b38 + 0xa2) != NULL) {
                gender = 1;
            } else if (strstr(item, lbl_80330b38 + 0xfd) != NULL) {
                gender = 2;
            } else if (strstr(item, lbl_80330b38 + 0x105) != NULL) {
                gender = 3;
            } else if (strstr(item, lbl_80330b38 + 0x10d) != NULL) {
                gender = 4;
            } else if (strstr(item, lbl_80330b38 + 0x114) != NULL) {
                gender = 5;
            }
            p = strstr(str, lbl_80330b38 + 0x11d);
            if (p != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, art5[gender]);
                strcat(outBuf, p + 4);
                strcpy(str, outBuf);
                p = strstr(str, lbl_80330b38 + 0x8d);
                if (p != NULL) {
                    s32 len = (s32)(strlen(str) - strlen(p));
                    strncpy(outBuf, str, (u32)len);
                    outBuf[len] = 0;
                    strcat(outBuf, item);
                    strcat(outBuf, p + 6);
                }
            } else if ((p = strstr(str, lbl_80330b38 + 0x122)) != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, art4[gender]);
                strcat(outBuf, item);
                strcat(outBuf, p + 9);
            } else if ((p = strstr(str, lbl_80330b38 + 0x12c)) != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, art5[gender]);
                strcat(outBuf, item);
                strcat(outBuf, p + 9);
            } else if ((p = strstr(str, lbl_80330b38 + 0x8d)) != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, item);
                strcat(outBuf, p + 6);
            } else {
                strcpy(outBuf, str);
            }
            break;
        }

        case 5: {
            s32 gender = 0;
            if (strstr(item, lbl_80330b38 + 0x9e) != NULL) {
                gender = 0;
            } else if (strstr(item, lbl_80330b38 + 0xa2) != NULL) {
                gender = 1;
            } else if (strstr(item, lbl_80330b38 + 0x136) != NULL) {
                gender = 2;
            } else if (strstr(item, lbl_80330b38 + 0x13c) != NULL) {
                gender = 3;
            } else if (strstr(item, lbl_80330b38 + 0x142) != NULL) {
                gender = 4;
            } else if (strstr(item, lbl_80330b38 + 0x14b) != NULL) {
                gender = 5;
            }
            p = strstr(item, lbl_80330b38 + 0x154);
            if (p != NULL) {
                s32 n = (s32)(p - item) + 2;
                if (n >= 0x100) {
                    __assert2(lbl_80330b38 + 0x156, 0x3c2, lbl_80330b38 + 0x160, lbl_80330b38 + 0x168);
                }
                strncpy(lowerBuf, item, (u32)n);
                lowerBuf[n] = 0;
                strlwr(lowerBuf);
                strcat(lowerBuf, item + n);
            } else {
                strncpy(lowerBuf, item, 1);
                lowerBuf[1] = 0;
                strlwr(lowerBuf);
                strcat(lowerBuf, item + 1);
            }
            p = strstr(str, lbl_80330b38 + 0x11d);
            if (p != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, art7[gender]);
                strcat(outBuf, p + 4);
                strcpy(str, outBuf);
                p = strstr(str, lbl_80330b38 + 0x8d);
                if (p != NULL) {
                    s32 len = (s32)(strlen(str) - strlen(p));
                    strncpy(outBuf, str, (u32)len);
                    outBuf[len] = 0;
                    strcat(outBuf, item);
                    strcat(outBuf, p + 6);
                } else if ((p = strstr(str, lbl_80330b38 + 0x16f)) != NULL) {
                    s32 len = (s32)(strlen(str) - strlen(p));
                    strncpy(outBuf, str, (u32)len);
                    outBuf[len] = 0;
                    strcat(outBuf, lowerBuf);
                    strcat(outBuf, p + 6);
                }
            } else if ((p = strstr(str, lbl_80330b38 + 0x122)) != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, art6[gender]);
                strcat(outBuf, item);
                strcat(outBuf, p + 9);
            } else if ((p = strstr(str, lbl_80330b38 + 0x176)) != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, art6[gender]);
                strcat(outBuf, lowerBuf);
                strcat(outBuf, p + 9);
            } else if ((p = strstr(str, lbl_80330b38 + 0x12c)) != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, art7[gender]);
                strcat(outBuf, item);
                strcat(outBuf, p + 9);
            } else if ((p = strstr(str, lbl_80330b38 + 0x12c)) != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, art7[gender]);
                strcat(outBuf, lowerBuf);
                strcat(outBuf, p + 9);
            } else if ((p = strstr(str, lbl_80330b38 + 0x8d)) != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, item);
                strcat(outBuf, p + 6);
            } else if ((p = strstr(str, lbl_80330b38 + 0x16f)) != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, lowerBuf);
                strcat(outBuf, p + 6);
            } else {
                strcpy(outBuf, str);
            }
            break;
        }

        case 6: {
            p = strstr(str, lbl_80330b38 + 0x8d);
            if (p != NULL) {
                s32 len = (s32)(strlen(str) - strlen(p));
                strncpy(outBuf, str, (u32)len);
                outBuf[len] = 0;
                strcat(outBuf, item);
                strcat(outBuf, p + 6);
            } else {
                strcpy(outBuf, str);
            }
            break;
        }

        case 0:
            return;
    }

    strcpy(str, outBuf);
}


extern s32 strcmp(const char *a, const char *b);
extern void *guideGetWork(void);
extern void *fairyIdToPtr(s32 id);
extern void *fairyGetExtra(void);
extern void *marioGetPtr(void);
extern void *itemNameToPtr(const char *name);
extern void *evtNpcNameToPtr(void *evt, const char *name);
extern f32 func_801318f8(void);
extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern f32 func_801c38b4(void *npc);
extern void PSVECAdd(const void *a, const void *b, void *dst);
extern void getScreenPoint(const void *worldPos, void *screenPos);
extern void *camGetPtr(s32 id);

s32 _evt_msg_print(u8 *evt, s32 isFirstCall, s32 a, s32 b, s32 c, s32 d) {
    u32 flags = (u32)a;
    const char *msg = (const char *)b;
    s32 unk7 = c;
    const char *speaker = (const char *)d;
    u8 *mario = NULL;
    u8 *guide = NULL;
    u8 *fairy = NULL;
    u8 *tmr = NULL;
    u8 *item = NULL;

    if (isFirstCall != 0) {
        const char *text;
        const char *tag;
        s32 winId;
        u8 *win;
        u8 *npc;
        u32 posMode;

        if (!(flags & 1U)) {
            text = msgSearch(msg);
            tag = msg;
        } else {
            text = msg;
            tag = "DIRECT";
        }

        winId = msgWindow_Entry(text, unk7, (s16)*(s32 *)(evt + 0x188));
        *(s32 *)(evt + 0x170) = winId;
        *(s32 *)(evt + 0x188) = 0;

        win = (u8 *)windowGetPointer(winId);
        *(const char **)(**(u8 ***)(win + 0x28)) = tag;
        *(u8 **)(**(u8 ***)(win + 0x28) + 0xf200) = evt;

        npc = *(u8 **)(evt + 0x168);
        if (speaker != NULL && strcmp(speaker, "__guide__") == 0) {
            guide = (u8 *)guideGetWork();
        } else if (speaker != NULL && strcmp(speaker, "__fairy__") == 0) {
            fairy = (u8 *)fairyIdToPtr(0);
        } else if (speaker != NULL && strcmp(speaker, "__tmr__") == 0) {
            tmr = (u8 *)fairyGetExtra();
        } else if (speaker != NULL && strcmp(speaker, "__mario__") == 0) {
            mario = (u8 *)marioGetPtr();
        } else if (speaker != NULL && (flags & 2U)) {
            item = (u8 *)itemNameToPtr(speaker);
        } else {
            npc = (speaker != NULL) ? (u8 *)evtNpcNameToPtr(evt, speaker) : NULL;
        }

        posMode = *(u32 *)(evt + 0x178) & 0x1effffffU;
        if (posMode == 4U) {
            posMode = 0U;
        }

        if (guide != NULL) {
            if (posMode == 0U) {
                *(f32 *)(win + 0x30) = *(f32 *)(guide + 0x40);
                *(f32 *)(win + 0x34) = *(f32 *)(guide + 0x44);
                *(f32 *)(win + 0x38) = *(f32 *)(guide + 0x48);
                *(f32 *)(win + 0x34) += 20.0f;
            }
            strcpy(**(char ***)(win + 0x28) + 0xf204, "__guide__");
        } else if (fairy != NULL) {
            if (posMode == 0U) {
                *(f32 *)(win + 0x30) = *(f32 *)(fairy + 0x48);
                *(f32 *)(win + 0x34) = *(f32 *)(fairy + 0x4c);
                *(f32 *)(win + 0x38) = *(f32 *)(fairy + 0x50);
                *(f32 *)(win + 0x34) += 32.0f;
            }
            strcpy(**(char ***)(win + 0x28) + 0xf204, "__fairy__");
        } else if (tmr != NULL) {
            if (posMode == 0U) {
                *(f32 *)(win + 0x30) = *(f32 *)(tmr + 0x48);
                *(f32 *)(win + 0x34) = *(f32 *)(tmr + 0x4c);
                *(f32 *)(win + 0x38) = *(f32 *)(tmr + 0x50);
                *(f32 *)(win + 0x34) += 32.0f;
            }
            strcpy(**(char ***)(win + 0x28) + 0xf204, "__tmr__");
        } else if (mario != NULL) {
            if (posMode == 0U) {
                *(f32 *)(win + 0x30) = *(f32 *)(mario + 0x5c);
                *(f32 *)(win + 0x34) = *(f32 *)(mario + 0x60);
                *(f32 *)(win + 0x38) = *(f32 *)(mario + 0x64);
                *(f32 *)(win + 0x34) += func_801318f8();
                if ((s32)*(u8 *)(mario + 0x38) == 2) {
                    *(f32 *)(win + 0x30) += 30.0f * (f32)sin(0.01745329238474369f * *(f32 *)(mario + 0x180));
                    *(f32 *)(win + 0x38) += -30.0f * (f32)cos(0.01745329238474369f * *(f32 *)(mario + 0x180));
                }
            }
            strcpy(**(char ***)(win + 0x28) + 0xf204, "__mario__");
        } else if (item != NULL) {
            if (posMode == 0U) {
                f32 ipos[3];
                ipos[0] = *(f32 *)(item + 0x14);
                ipos[1] = *(f32 *)(item + 0x18);
                ipos[2] = *(f32 *)(item + 0x1c);
                *(f32 *)(win + 0x30) = ipos[0];
                *(f32 *)(win + 0x34) = ipos[1];
                *(f32 *)(win + 0x38) = ipos[2];
                *(f32 *)(win + 0x34) += 18.0f;
            }
            sprintf(**(char ***)(win + 0x28) + 0xf204, "__item__%s", (const char *)(item + 4));
        } else if (npc != NULL) {
            if (posMode == 0U) {
                if (*(void (**)(u8 *, void *))(npc + 0x6cc) != NULL) {
                    (*(void (**)(u8 *, void *))(npc + 0x6cc))(npc, win + 0x30);
                } else {
                    *(f32 *)(win + 0x30) = *(f32 *)(npc + 0x2a0);
                    *(f32 *)(win + 0x34) = *(f32 *)(npc + 0x2a4);
                    *(f32 *)(win + 0x38) = *(f32 *)(npc + 0x2a8);
                    *(f32 *)(win + 0x34) += func_801c38b4(npc);
                }
                if (strcmp((const char *)(npc + 0x48), "p_wii_kuppa") == 0 ||
                    strcmp((const char *)(npc + 0x48), "p_wii_kuppa_e") == 0 ||
                    strcmp((const char *)(npc + 0x48), "p_wii_kuppa_w") == 0) {
                    *(f32 *)(win + 0x30) += 30.0f * (f32)*(s32 *)(npc + 0x508);
                } else if (strcmp((const char *)(npc + 0x48), "e_kamere") == 0) {
                    *(f32 *)(win + 0x30) += 40.0f * (f32)*(s32 *)(npc + 0x508);
                } else if (strcmp((const char *)(npc + 0x48), "e_smrb1") == 0 ||
                           strcmp((const char *)(npc + 0x48), "e_smrb2") == 0 ||
                           strcmp((const char *)(npc + 0x48), "e_smrb3") == 0) {
                    *(f32 *)(win + 0x34) -= (func_801c38b4(npc) > 100.0f) ? 80.0f : 0.0f;
                }
            }
            strcpy(**(char ***)(win + 0x28) + 0xf204, (const char *)(npc + 0x24));
        }

        switch (*(u32 *)(evt + 0x178) & 0x1effffffU) {
            case 0:
            case 4:
                if (npc != NULL || guide != NULL || fairy != NULL || tmr != NULL || mario != NULL || item != NULL) {
                    u8 *mp = (u8 *)marioGetPtr();
                    f32 sp[3];
                    if ((*(u32 *)(evt + 0x178) & 0x1effffffU) == 4U) {
                        PSVECAdd(win + 0x30, evt + 0x17c, win + 0x30);
                    }
                    getScreenPoint(win + 0x30, sp);
                    if (*(s32 *)(win + 8) == 1) {
                        *(s16 *)(win + 0x2c) = 7;
                    } else {
                        u8 *cam = (u8 *)camGetPtr(11);
                        if (__fabsf(sp[0]) >= 300.0f * ((f32)*(u16 *)((u8 *)gp + 0x1a) * *(f32 *)(cam + 0x18c) / 608.0f)) {
                            *(s16 *)(win + 0x2c) = 2;
                        } else {
                            f32 msp[3];
                            getScreenPoint(mp + 0x5c, msp);
                            if (sp[0] < msp[0]) {
                                *(s16 *)(win + 0x2c) = 3;
                            } else {
                                *(s16 *)(win + 0x2c) = 7;
                            }
                        }
                    }
                }
                break;
            case 1:
                *(s16 *)(win + 0x2c) = 0;
                break;
            case 2:
                *(s16 *)(win + 0x2c) = 7;
                *(f32 *)(win + 0x30) = *(f32 *)(evt + 0x17c);
                *(f32 *)(win + 0x34) = *(f32 *)(evt + 0x180);
                *(f32 *)(win + 0x38) = *(f32 *)(evt + 0x184);
                break;
            case 3:
                *(s16 *)(win + 0x2c) = 2;
                *(f32 *)(win + 0x30) = *(f32 *)(evt + 0x17c);
                *(f32 *)(win + 0x34) = *(f32 *)(evt + 0x180);
                *(f32 *)(win + 0x38) = *(f32 *)(evt + 0x184);
                break;
        }

        if (*(u32 *)(evt + 0x178) & 0x80000000U) {
            *(s16 *)(win + 0x2c) = 3;
            if (*(u32 *)(evt + 0x178) & 0x40000000U) {
                *(s16 *)(win + 0x2c) |= 4;
            }
            if (*(u32 *)(evt + 0x178) & 0x20000000U) {
                *(s16 *)(win + 0x2c) |= 8;
            }
        }
        if (*(u32 *)(evt + 0x178) & 0x01000000U) {
            *(s16 *)(win + 0x2c) |= 0x10;
        }
        *(u32 *)(evt + 0x178) = 0;
    }

    if (windowCheckID(*(s32 *)(evt + 0x170)) != 0) {
        return 0;
    }
    return 2;
}

#ifdef __cplusplus
}
#endif
