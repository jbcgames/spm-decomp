typedef unsigned char u8;
typedef signed short s16;
typedef unsigned long u32;
typedef signed long s32;

void *memset(void *dst, int val, unsigned long size);

typedef struct WENCInfo {
    s32 predictor;
    s32 scale;
    s32 delta;
    s32 diff;
    s32 step2;
    s32 step3;
    s32 padding[2];
} WENCInfo;

s32 WENCGetEncodeData(WENCInfo *info, u32 flag, const s16 *pcm, s32 nsamples, u8 *adpcm);

s32 WENCGetEncodeData(WENCInfo *info, u32 flag, const s16 *pcm, s32 nsamples, u8 *adpcm) {
    double table[8] = {
        0.8984375,
        0.8984375,
        0.8984375,
        0.8984375,
        1.19921875,
        1.59765625,
        2.0,
        2.3984375,
    };
    s32 i;
    s32 sign;
    s32 q1;
    s32 q2;
    s32 q3;
    s32 predictor;
    s32 scale;
    s32 delta;
    s32 diff;
    s32 step2;
    s32 step3;

    memset(adpcm, 0, (unsigned long)((nsamples + 1) / 2));

    if (!(flag & 1)) {
        predictor = 0;
        scale = 127;
        delta = 0;
        diff = 0;
        step2 = 0;
        step3 = 0;
    } else {
        predictor = info->predictor;
        scale = info->scale;
        delta = info->delta;
        diff = info->diff;
        step2 = info->step2;
        step3 = info->step3;
    }

    for (i = 0; i < nsamples; i++) {
        s32 sample = *pcm++;
        q3 = 0;
        q2 = 0;
        q1 = 0;
        sign = 0;

        if (sample < predictor) {
            sign = 1;
        }
        diff = __abs(sample - predictor);

        if (diff >= scale) {
            q1 = 1;
            diff -= scale;
        }
        step2 = scale / 2;
        if (diff >= step2) {
            q2 = 1;
            diff -= step2;
        }
        step3 = step2 / 2;
        if (diff >= step3) {
            q3 = 1;
            diff -= step3;
        }

        delta = (1 - 2 * sign) * (scale * q1 + step2 * q2 + step3 * q3 + step3 / 2);
        if (delta > 65535) {
            delta = 65535;
        }
        if (delta < -65536) {
            delta = -65536;
        }

        predictor += delta;
        if (predictor > 32767) {
            predictor = 32767;
        }
        if (predictor < -32768) {
            predictor = -32768;
        }

        adpcm[i / 2] |= (u8)(sign * 8 + q1 * 4 + q2 * 2 + q3) << (((i & 1) == 0) ? 4 : 0);
        scale = (s32)(scale * table[q1 * 4 + q2 * 2 + q3]);
        if (scale <= 127) {
            scale = 127;
        }
        if (scale >= 0x6000) {
            scale = 0x6000;
        }
    }

    info->predictor = predictor;
    info->scale = scale;
    info->delta = delta;
    info->diff = diff;
    info->step2 = step2;
    info->step3 = step3;

    return nsamples;
}
