/* ROM 0x0A02E6: Draw a scaled sprite followed by two groups of linked strips. */
#include "gl_auto.h"

static uint32_t divs_word(uint32_t n, int16_t d)
{
    int64_t q = (int64_t)(int32_t)n / d;
    if (q < -32768 || q > 32767) return n;
    return ((uint32_t)((int64_t)(int32_t)n % d) << 16) | (uint16_t)q;
}

int Gl_0A02E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t *a = r->a, *d = r->d, o = a[4];
    if (!(uint16_t)d[5]) return -1;
    for (int i = 4; i >= 1; --i) push_long(m, r, a[i]); /* 0x0A02E6 */
    for (int i = 7; i >= 5; --i) push_long(m, r, d[i]);
    d[2] = divs_word(rd32(m, o + 8) - d[6], d[5]); /* 0x0A02EA..0x0A02F0 */
    d[3] = divs_word(rd32(m, o + 12), d[5]); /* 0x0A02F2..0x0A02F6 */
    d[4] = set_word(d[4], rd16(m, o + 0x44)); /* 0x0A02F8 */
    d[5] = set_word(d[5], rd16(m, o + 0x46)); /* 0x0A02FC */
    a[1] = 0xc4ae0; /* 0x0A0300 */
    push_long(m, r, 0x0A030C); /* 0x0A0306 */
    if (Gl_032686(m, r)) return -1;
    for (int i = 5; i <= 7; ++i, a[7] += 4) d[i] = rd32(m, a[7]); /* 0x0A030C */
    for (int i = 1; i <= 4; ++i, a[7] += 4) a[i] = rd32(m, a[7]);

    for (int second = 0; second <= 1; ++second) {
        if (!second) {
            if (!rd32(m, o + 0x60)) continue; /* 0x0A0310..0x0A0314 */
            a[2] = 0xd0014; d[7] = 2; /* 0x0A0318..0x0A031E */
            d[2] = rd32(m, o + 8) + 0x1000 - d[6]; /* 0x0A0320..0x0A032E */
            d[1] = rd32(m, o + 0x60) >> 2; /* 0x0A032A, 0x0A0330 */
        } else {
            if (rd8(m, o + 0x43) & 2) break; /* 0x0A03AA..0x0A03B0 */
            a[2] = 0xd0000; d[7] = rd32(m, o + 0x64) ? 2 : 0; /* 0x0A03B4..0x0A03C2 */
            d[2] = (rd32(m, o + 8) & ~255u) - 0x1000 - d[6]; /* 0x0A03C4..0x0A03D4 */
            d[1] = rd32(m, o + 0x64) >> 2; /* 0x0A03D0, 0x0A03D6 */
            d[4] = (rd32(m, o + 12) & ~255u) + 0x1000; /* 0x0A03D8..0x0A03DE */
        }
        do {
            if (a[0] <= a[1]) goto done; /* 0x0A0332..0x0A0334, 0x0A03E4..0x0A03E6 */
            /* 0x0A0338..0x0A0370, 0x0A03EA..0x0A0446 */
            static const uint16_t links[][8] = {
                {0x7600,0xce00,0x7e00,0xce00,0x7e00},
                {0x7400,0x7c00,0xcc00,0x7c00,0x7c00,0xcc00,0x7c00,0x7c00}
            };
            static const unsigned first_offsets[] = {8,10,4,6,0};
            for (unsigned i = 0; i < (second ? 8u : 5u); ++i) {
                wr16(m, a[0] -= 8, links[second][i]);
                unsigned off = second ? 16 - 2*i : first_offsets[i];
                wr16(m, a[0] -= 8, rd16(m, a[2] + off));
            }
            /* 0x0A0372..0x0A037C, 0x0A044A..0x0A0454 */
            wr16(m, a[0] -= 8, rd16(m, o + (second ? 0x2e : 0x2c)) + (second ? 0x800 : 0xa00));
            /* 0x0A037E..0x0A038C, 0x0A0456..0x0A0464 */
            d[2] = second ? d[2] - d[1] : d[2] + d[1];
            wr16(m, a[0] -= 2, (divs_word(d[2], d[5]) - rd16(m, a[6] + (second ? 6 : 4))) & 4095);
            /* 0x0A038E..0x0A03A2, 0x0A0466..0x0A047A */
            if (second) d[4] += d[1];
            d[0] = divs_word(second ? d[4] : rd32(m, o + 12), d[5]);
            d[0] = set_word(d[0], (d[0] - rd16(m, a[6] + 6)) & 4095);
            wr16(m, a[0] -= 2, d[0]);
            wr16(m, a[0] -= 2, rd16(m, o + 0x44));
            wr16(m, a[0] -= 2, rd16(m, a[2] + (second ? 0 : 2)));
            d[7] = (uint16_t)(d[7] - 1); /* 0x0A03A6, 0x0A047C */
        } while (d[7] != 65535);
    }
done:
    a[6] = rd32(m, a[7]); /* 0x0A0480, 0x09FF48 */
    a[7] += 8; /* 0x0A0482, 0x09FF4A */
    return 0;
}
