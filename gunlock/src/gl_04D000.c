/* ROM 0x04D000: Project a leading sprite and a circular trail of 32 points. */
#include "gl_auto.h"

static uint32_t divs_word(uint32_t n, int16_t d)
{
    int64_t q = (int64_t)(int32_t)n / d;
    if (q < -32768 || q > 32767) return n;
    return ((uint32_t)((int64_t)(int32_t)n % d) << 16) | (uint16_t)q;
}

int Gl_04D000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t *d = r->d, *a = r->a, obj = a[4];
    a[6] = obj + 0x40; /* 0x04D000 */
    d[4] = set_word(d[4], rd16(m, obj + 0x3c)); /* 0x04D004 */
    if ((int16_t)d[4] >= 0) { /* 0x04D008 */
        wr16(m, obj + 0x3c, d[4] - 1); /* 0x04D00A */
        if (a[0] > a[1]) { /* 0x04D00E..0x04D010 */
            wr16(m, a[0] -= 8, d[5]); /* 0x04D012..0x04D014 */
            uint32_t base = rd32(m, obj + 0x30);
            /* 0x04D016..0x04D028 */
            d[1] = (uint32_t)((int32_t)(rd32(m, base + 8) +
                    (uint32_t)(int16_t)rd16(m, obj + 0x2c) * 256u) >> 8);
            d[1] = set_word(d[1], d[1] + 256);
            if (!(uint16_t)d[1]) return -1;
            /* 0x04D02C..0x04D05E */
            for (unsigned i = 0; i < 2; ++i) {
                uint32_t n = (uint32_t)(int16_t)rd16(m, obj + 0x28 + i*2) * 256u
                           + rd32(m, base + i*4) - (i ? 0 : d[6]);
                wr16(m, a[0] -= 2, (divs_word(n, d[1]) - 8) & 4095);
            }
            wr16(m, a[0] -= 2, 0); /* 0x04D060 */
            d[0] = rd8(m, 0x04cc56 + (uint16_t)d[4]); /* 0x04D062..0x04D064 */
            wr16(m, a[0] -= 2, rd16(m, rd32(m, 0x04cc64 + 4*d[0]))); /* 0x04D06A */
        }
    }
    wr8(m, obj + 0x3e, 0); /* 0x04D070 */
    d[7] = 31; /* 0x04D074 */
    do {
        uint32_t p = a[3];
        int outside = 1;
        if (a[0] > a[1]) { /* 0x04D076..0x04D078 */
            d[2] = set_word(d[2], rd16(m, p + 4)); /* 0x04D07A..0x04D07E */
            int scaled = (uint16_t)d[2] != 0;
            /* 0x04D082..0x04D094, 0x04D11A..0x04D12C */
            wr16(m, a[0] -= 8, d[5] + ((rd8(m, p + 9) & 128) ? 512 : 0));
            uint32_t x = rd32(m, p) - d[6];
            uint16_t size = 8;
            if (scaled) {
                /* 0x04D096..0x04D0A8 */
                d[1] = size = rd16(m, a[2] + 2 + rd8(m, p + 8)*64);
                d[0] = divs_word(x, d[2]);
                d[3] = set_word(d[3], d[0]);
            } else {
                d[3] = d[0] = (uint32_t)((int32_t)x >> 8); /* 0x04D12E..0x04D134 */
            }
            /* 0x04D0AA..0x04D0D6, 0x04D136..0x04D15A */
            wr16(m, a[0] -= 2, (d[0] - size) & 4095);
            wr16(m, a[0] -= 2, (rd16(m, p + 6) - size) & 4095);
            wr16(m, a[0] -= 2, scaled ? rd8(m, p + 8)*257 : 0);
            d[0] = set_word(d[0], (rd8(m, p + 9) & 127) + rd16(m, 0xcd35e));
            wr16(m, a[0] -= 2, d[0]);
            if (!scaled && (d[7] & 1) && d[7] >= 11) { /* 0x04D15C..0x04D166 */
                d[0] = rd32(m, p); /* 0x04D168 */
                d[1] = (uint32_t)(int16_t)rd16(m, p + 6) * 256u; /* 0x04D16A..0x04D170 */
                push_long(m, r, 0x04D178); /* 0x04D172 */
                if (Gl_0258D8(m, r)) return -1;
            }
            /* 0x04D0D8..0x04D0EE, 0x04D178..0x04D194 */
            d[3] = set_word(d[3], d[3] + 120);
            if ((uint16_t)d[3] <= 240) {
                d[0] = set_word(d[0], rd16(m, p + 6) + 168);
                outside = (uint16_t)d[0] > 336;
            }
        }
        if (outside) wr8(m, obj + 0x3e, rd8(m, obj + 0x3e) + 1); /* 0x04D0F0 */
        a[3] -= 10; /* 0x04D0F4 */
        if (a[3] < a[6]) a[3] += 320; /* 0x04D0F8..0x04D0FC */
        if (!(d[7] & 1)) d[5] = set_word(d[5], d[5] + 2); /* 0x04D100..0x04D106 */
        d[7] = (uint16_t)(d[7] - 1); /* 0x04D108 */
    } while (d[7] != 65535);
    if (rd8(m, obj + 0x3e) == 32) wr16(m, obj, 0); /* 0x04D10C..0x04D114 */
    a[6] = rd32(m, a[7]); /* 0x04D116 */
    a[7] += 8; /* 0x04D118 */
    return 0;
}
