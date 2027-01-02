#define animPoseSetLocalTime animPoseSetLocalTime_unused
#define func_80043b90 func_80043b90_unused
#define OSTicksToCalendarTime OSTicksToCalendarTime_unused
#include <common.h>
#include <evt_cmd.h>
#include <wii/mtx.h>
#include <wii/os.h>
#include <spm/animdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mapdrv.h>
#include <spm/memory.h>
#include <spm/msgdrv.h>
#include <spm/npcdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/stdio.h>
#include <msl/string.h>
#undef OSTicksToCalendarTime
#undef func_80043b90
#undef animPoseSetLocalTime

extern "C" {
char *strncat(char *, const char *, size_t);

struct MyOSCalendarTime {
    s32 sec;
    s32 min;
    s32 hour;
    s32 mday;
    s32 mon;
    s32 year;
    s32 wday;
    s32 yday;
    s32 msec;
    s32 usec;
};

void OSTicksToCalendarTime(s64 ticks, struct MyOSCalendarTime *td);
f32 PSVecMag(const Vec3 *);

extern const char *lbl_80d5a678[];
extern const char *lbl_80d5ae18[];
extern char lbl_80f644f0[];
extern const char lbl_80cbd5c0[];
extern const f32 lbl_80cbd5e8[];

void func_80043b90(s32);
void animPoseSetLocalTime(s32, f32);
s32 func_80c52ed8(void);
s32 rand(void);

struct RelBa1cWork {
    f32 grav;
    f32 vy;
    f32 speed;
    f32 angle;
    s32 frames;
    s32 bounces;
};

s32 func_80c51318(EvtEntry *evt, bool isFirstCall);
s32 func_80c5153c(EvtEntry *evt, bool isFirstCall);
s32 func_80c5159c(EvtEntry *evt, bool isFirstCall);
s32 func_80c517e4(EvtEntry *evt, bool isFirstCall);
s32 func_80c51b50(EvtEntry *evt, bool isFirstCall);

s32 func_80c51318(EvtEntry *evt, bool isFirstCall) {
    s32 idx = evtGetValue(evt, evt->pCurData[0]);
    struct RelBa1cWork *w;
    if (isFirstCall) {
        w = (struct RelBa1cWork *)__memAlloc(1, sizeof(struct RelBa1cWork));
        memset(w, 0, sizeof(struct RelBa1cWork));
        w->speed = lbl_80cbd5e8[0x00 / 4] + frand(lbl_80cbd5e8[0x04 / 4]);
        w->angle = frand(lbl_80cbd5e8[0x08 / 4]);
        w->grav = lbl_80cbd5e8[0x0c / 4] + frand(lbl_80cbd5e8[0x10 / 4]);
        w->frames = (rand() % 20) + 50;
        f32 vy0 = w->grav * (f32)w->frames;
        w->vy = vy0 * lbl_80cbd5e8[0x14 / 4];
        *(struct RelBa1cWork **)((u8 *)evt + 0x74) = w;
    }

    w = *(struct RelBa1cWork **)((u8 *)evt + 0x74);
    NPCEntry *npc = npcNameToPtr(lbl_80d5a678[idx]);
    Vec3 vel;
    vel.x = w->speed * (f32)cos(lbl_80cbd5e8[0x18 / 4] * w->angle);
    vel.z = w->speed * -(f32)sin(lbl_80cbd5e8[0x18 / 4] * w->angle);
    vel.y = w->vy;
    PSVecMag(&vel);

    if (*(f32 *)((u8 *)npc + 0x2a4) + w->vy < lbl_80cbd5e8[0x20 / 4]) {
        w->vy *= -(lbl_80cbd5e8[0x0c / 4] + frand(lbl_80cbd5e8[0x24 / 4]));
        w->bounces++;
        if (w->bounces > 10) {
            __memFree(1, w);
            return 2;
        }
    }

    *(f32 *)((u8 *)npc + 0x2a0) += vel.x;
    *(f32 *)((u8 *)npc + 0x2a8) += vel.z;
    *(f32 *)((u8 *)npc + 0x2a4) += w->vy;
    w->vy -= w->grav;
    return 0;
}

s32 func_80c5153c(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    NPCEntry *npc = npcNameToPtr(lbl_80cbd5c0);
    func_80043b90(*(s32 *)((u8 *)npc + 0x44));
    animPoseSetLocalTime(*(s32 *)((u8 *)npc + 0x44), lbl_80cbd5e8[0x28 / 4]);
    *(u32 *)((u8 *)npc + 0x88) |= 0x20000000;
    return 2;
}

s32 func_80c5159c(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtScriptCode *args = evt->pCurData;
    const char *msg;
    if (evtGetValue(evt, args[0]) == 0) {
        msg = msgSearch((const char *)evtGetValue(evt, (args += 2)[-1]));
    } else {
        msg = (const char *)evtGetValue(evt, (args += 2)[-1]);
    }
    s32 num = evtGetValue(evt, args[0]);

    char fmt[2560];
    strcpy(fmt, msg);
    char *p = (char *)strstr(fmt, lbl_80cbd5c0 + 0x7);
    if (p != NULL) {
        p[1] = 's';
    } else {
        p = (char *)strstr(fmt, lbl_80cbd5c0 + 0xa);
        if (p != NULL) {
            p[0] = '%';
            p[1] = 's';
            p[2] = '\0';
            strcat(fmt, strstr(msg, lbl_80cbd5c0 + 0xa) + 5);
        } else {
            evtSetValue(evt, args[1], (s32)msg);
            return 2;
        }
    }

    char numStr[64];
    char outStr[64];
    sprintf(numStr, lbl_80cbd5c0 + 0x7, num);
    if (strlen(numStr) >= 4) {
        s32 rem = (s32)(strlen(numStr) % 3);
        s32 groups = (s32)(strlen(numStr) / 3);
        if (rem > 0) {
            strncpy(outStr, numStr, (size_t)rem);
            outStr[rem] = '\0';
        } else {
            strcpy(outStr, lbl_80cbd5c0 + 0x10);
        }
        s32 pos = rem;
        for (s32 i = 0; i < groups; i++) {
            if (rem != 0 || i > 0) {
                strcat(outStr, lbl_80d5ae18[*(s32 *)((u8 *)gp + 8)]);
            }
            strncat(outStr, numStr + pos, 3);
            pos += 3;
        }
    } else {
        strcpy(outStr, numStr);
    }

    sprintf(lbl_80f644f0, fmt, outStr);
    evtSetValue(evt, args[1], (s32)lbl_80f644f0);
    return 2;
}

s32 func_80c517e4(EvtEntry *evt, bool isFirstCall) {
    s32 i, j;
    if (isFirstCall) {
        *(s32 *)((u8 *)evt + 0x74) = func_80c52ed8();
        *(s32 *)((u8 *)evt + 0x78) = -1;
    }

    s32 cur = *(s32 *)((u8 *)evt + 0x74);
    s32 target = func_80c52ed8();
    s32 diff = target - cur;
    if (diff != 0) {
        diff /= 10;
        if (diff == 0) {
            diff = target > cur ? 1 : -1;
        }
    }
    *(s32 *)((u8 *)evt + 0x74) += diff;

    char buf[256];
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 10; j++) {
            sprintf(buf, lbl_80cbd5c0 + 0x11, i + 1, j);
            mapGrpFlagOn(0, buf, 1);
        }
    }

    s32 val = *(s32 *)((u8 *)evt + 0x74);
    s32 d7 = val / 1000000;
    val %= 1000000;
    s32 d6 = val / 100000;
    val %= 100000;
    s32 d5 = val / 10000;
    val %= 10000;
    s32 d4 = val / 1000;
    val %= 1000;
    s32 d3 = val / 100;
    val %= 100;
    s32 d2 = val / 10;
    s32 d1 = val % 10;

    if (evtGetValue(NULL, (s32)0xfaa2b58b) != 0) {
        sprintf(buf, lbl_80cbd5c0 + 0x11, 7, d7);
        mapGrpFlagOff(0, buf, 1);
        sprintf(buf, lbl_80cbd5c0 + 0x11, 6, d6);
        mapGrpFlagOff(0, buf, 1);
        sprintf(buf, lbl_80cbd5c0 + 0x11, 5, d5);
        mapGrpFlagOff(0, buf, 1);
        sprintf(buf, lbl_80cbd5c0 + 0x11, 4, d4);
        mapGrpFlagOff(0, buf, 1);
        sprintf(buf, lbl_80cbd5c0 + 0x11, 3, d3);
        mapGrpFlagOff(0, buf, 1);
        sprintf(buf, lbl_80cbd5c0 + 0x11, 2, d2);
        mapGrpFlagOff(0, buf, 1);
        sprintf(buf, lbl_80cbd5c0 + 0x11, 1, d1);
        mapGrpFlagOff(0, buf, 1);
    }

    if (*(s32 *)((u8 *)evt + 0x74) == func_80c52ed8()) {
        evtSetValue(NULL, (s32)0xfaa2b58a, 0);
    } else {
        evtSetValue(NULL, (s32)0xfaa2b58a, 1);
    }
    return 0;
}

s32 func_80c51b50(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    struct MyOSCalendarTime ct;
    OSTicksToCalendarTime(OSGetTime(), &ct);
    f32 sec = (f32)(ct.sec + ct.min * 60 + ct.hour * 3600);
    mapObjRotate(lbl_80cbd5c0 + 0x1f, lbl_80cbd5e8[0x20 / 4], lbl_80cbd5e8[0x20 / 4], lbl_80cbd5e8[0x08 / 4] * (-sec / lbl_80cbd5e8[0x2c / 4] / lbl_80cbd5e8[0x2c / 4]) / lbl_80cbd5e8[0x30 / 4]);
    mapObjRotate(lbl_80cbd5c0 + 0x23, lbl_80cbd5e8[0x20 / 4], lbl_80cbd5e8[0x20 / 4], lbl_80cbd5e8[0x08 / 4] * (-sec / lbl_80cbd5e8[0x2c / 4]) / lbl_80cbd5e8[0x2c / 4]);
    return 0;
}

}
