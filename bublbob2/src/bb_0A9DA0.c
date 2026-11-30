/* ROM 0x0A9DA0: bonus condition test, entry D5 of the table A6 (word +0
 * bonus value, word +2 counter offset into A5+0x6A68, byte +4 low bits 1 =
 * byte counter / else word, byte +5 bit 7 = freezes enemies): carry set
 * (r->sr bit 0) when the counter has reached the goal (A4)+D5: the value goes
 * to A5+0x6A50, the counter is cleared, A5+0x6A61 bit 1 set if asked. */
#include "bb_auto.h"

int Bb_0A9DA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[5] + 0x6A68u, a6 = r->a[6];
    uint32_t i = (uint32_t)(int32_t)(int16_t)r->d[5];
    uint16_t d1, d2, d3, d0;

    r->a[3] = a3;                              /* 0x0A9DA0 */
    d1 = rd16(m, a6 + 2u + i);                 /* 0x0A9DA4 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d0 = (uint16_t)((rd8(m, a6 + 4u + i) & 3u) - 1u); /* 0x0A9DA8-0x0A9DB0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == 0u)                              /* 0x0A9DB2 bne */
        d2 = rd8(m, a3 + (uint32_t)(int32_t)(int16_t)d1); /* 0x0A9DB4-0x0A9DB8 */
    else
        d2 = rd16(m, a3 + (uint32_t)(int32_t)(int16_t)d1); /* 0x0A9DBE */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    d3 = rd16(m, r->a[4] + i);                 /* 0x0A9DC2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    if (d2 < d3) {                             /* 0x0A9DC6 cmp.w d3,d2 ; bcc */
        r->sr = (uint16_t)(r->sr & ~1u);       /* 0x0A9DCA andi.b #$fe,ccr */
        goto out;
    }
    wr16(m, r->a[5] + 0x6A50u, rd16(m, a6 + i)); /* 0x0A9DD0 */
    if (d0 == 0u)                              /* 0x0A9DD6 */
        wr8(m, a3 + (uint32_t)(int32_t)(int16_t)d1, 0u); /* 0x0A9DDA */
    else
        wr16(m, a3 + (uint32_t)(int32_t)(int16_t)d1, 0u); /* 0x0A9DE0 */
    if (rd8(m, a6 + 5u + i) & 0x80u)           /* 0x0A9DE4 */
        wr8(m, r->a[5] + 0x6A61u, (uint8_t)(rd8(m, r->a[5] + 0x6A61u) | 0x02u)); /* 0x0A9DEC */
    r->sr = (uint16_t)(r->sr | 1u);            /* 0x0A9DF2 ori.b #1,ccr */
out:
    r->a[7] += 4u;                             /* rts */
    return 0;
}
