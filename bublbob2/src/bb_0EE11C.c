/* ROM 0x0EE11C: fill a line-RAM column (caller's frame A6: +0xC count, +0xE
 * start line, +0x10 value, +0x12 section 0-7) with the value or'ed with the
 * section's control bits (0x0EE170): section s is at 0x620000 + 0x200*s, the
 * lines 2 bytes apart from +0x3E (flipped screen: backwards from +0x1C0).
 * d1-d3 are saved and restored as words (sign-extended). */
#include "bb_auto.h"

int Bb_0EE11C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0;
    uint16_t s1 = (uint16_t)r->d[1], s2 = (uint16_t)r->d[2], s3 = (uint16_t)r->d[3];
    uint16_t d0, d1, d2, d3;

    r->a[7] -= 6u;                             /* 0x0EE11C movem.w d1-d3,-(a7) */
    wr16(m, r->a[7], s1); wr16(m, r->a[7] + 2u, s2); wr16(m, r->a[7] + 4u, s3);
    d0 = (uint16_t)((rd16(m, a6 + 0x12u) & 7u) * 2u); /* 0x0EE120-0x0EE128 */
    d1 = d0;                                   /* 0x0EE12A */
    d0 = (uint16_t)(rd16(m, 0x000EE170u + d0) | rd16(m, a6 + 0x10u)); /* 0x0EE12C-0x0EE130 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    a0 = 0x00620000u + (uint32_t)(int32_t)(int16_t)(uint16_t)(d1 << 8); /* 0x0EE134-0x0EE13C */
    d1 = 2u; d2 = 0x3Eu;                       /* 0x0EE13E-0x0EE140 */
    d3 = (uint16_t)(rd16(m, a6 + 0x0Eu) * 2u); /* 0x0EE142-0x0EE146 */
    if (rd16(m, r->a[5] - 0x8000u) != 0u) {    /* 0x0EE148 */
        d1 = (uint16_t)-d1;                    /* 0x0EE14E */
        d2 = 0x01C0u;                          /* 0x0EE150 */
        d3 = (uint16_t)-d3;                    /* 0x0EE154 */
    }
    a0 += (uint32_t)(int32_t)(int16_t)d2;      /* 0x0EE156 */
    a0 += (uint32_t)(int32_t)(int16_t)d3;      /* 0x0EE158 */
    d2 = (uint16_t)(rd16(m, a6 + 0x0Cu) - 1u); /* 0x0EE15A-0x0EE15E */
    if (!(d2 & 0x8000u)) {                     /* bmi */
        for (;;) {
            wr16(m, a0, d0);                   /* 0x0EE162 */
            a0 += (uint32_t)(int32_t)(int16_t)d1; /* 0x0EE164 */
            d2 = (uint16_t)(d2 - 1u);          /* 0x0EE166 dbra */
            if (d2 == 0xFFFFu)
                break;
        }
    }
    r->a[0] = a0;
    r->d[1] = (uint32_t)(int32_t)(int16_t)s1;  /* 0x0EE16A movem.w (a7)+,d1-d3 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)s2;
    r->d[3] = (uint32_t)(int32_t)(int16_t)s3;
    r->a[7] += 6u + 4u;                        /* 0x0EE16E rts */
    return 0;
}
