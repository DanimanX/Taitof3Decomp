/* ROM 0x0ED8F6: run the 64 queued memory copies at A5-0x7D5C (0x10 bytes
 * each: +0 armed, +2 hold (skip while set), +3/+4 signed source/destination
 * steps, +5 unit size (1, 2 or 4), +6 count, +8 source, +0xC destination);
 * an armed job is disarmed (word +0 cleared) and done at once. */
#include "bb_auto.h"

int Bb_0ED8F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x7D5Cu, a1, a2;
    int j;

    r->d[7] = 0x3Fu;                           /* 0x0ED8FA moveq #$3f,d7 */
    for (j = 0x3F; ; j--) {
        if (rd8(m, a0) != 0u && rd8(m, a0 + 2u) == 0u) { /* 0x0ED8FC / 0x0ED900 */
            uint16_t d3;
            uint8_t d4;
            int16_t s1, s2;

            wr16(m, a0, 0u);                   /* 0x0ED906 clr.w (a0)+ ; addq.l #1,a0 */
            s1 = (int8_t)rd8(m, a0 + 3u);      /* 0x0ED90A move.b ; ext.w */
            s2 = (int8_t)rd8(m, a0 + 4u);      /* 0x0ED90E */
            d4 = rd8(m, a0 + 5u);              /* 0x0ED912 */
            d3 = rd16(m, a0 + 6u);             /* 0x0ED914 */
            a1 = rd32(m, a0 + 8u);             /* 0x0ED916 */
            a2 = rd32(m, a0 + 0x0Cu);          /* 0x0ED918 */
            a0 += 0x10u;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)s1;
            r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)s2;
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
            d3 = (uint16_t)(d3 - 1u);          /* 0x0ED91A subq.w #1,d3 */
            for (;;) {                         /* 0x0ED928 / 0x0ED938 / 0x0ED948 */
                if (d4 == 2u)
                    wr16(m, a2, rd16(m, a1));
                else if (d4 == 4u)
                    wr32(m, a2, rd32(m, a1));
                else
                    wr8(m, a2, rd8(m, a1));
                a1 += (uint32_t)(int32_t)s1;   /* adda.w d1,a1 */
                a2 += (uint32_t)(int32_t)s2;   /* adda.w d2,a2 */
                d3 = (uint16_t)(d3 - 1u);      /* dbra d3 */
                if (d3 == 0xFFFFu)
                    break;
            }
            r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
            r->a[1] = a1;
            r->a[2] = a2;
        } else {
            a0 += 0x10u;                       /* 0x0ED958 */
        }
        if (j == 0)                            /* dbra d7 */
            break;
    }
    r->d[7] = 0x0000FFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;                             /* rts */
    return 0;
}
