/* ROM 0x00D736: continue overlay state 4 - slide overlay back out by
 * subtracting A6+0x1A<<8 from A6+0x2E while timer A6+0x1C >= 0 (running
 * 0x00D754); on expiry clear player state word A5+0x184+D7*2 to 0. */
#include "bb_auto.h"

/* ROM 0x00E824: sprite animation step (using corrected beq sense at 0x00E852:
 * (0,0) chains to the following script, (0,n!=0) sets bit 7 of +2 and loops). */
static void h_00E824(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = rd32(m, a6 + 0x1Eu);
    uint16_t d0, t;

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x80u)); /* 0x00E828 */
    for (;;) {
        t = (uint16_t)(rd16(m, a6 + 0x24u) - 1u);
        wr16(m, a6 + 0x24u, t);                /* 0x00E82E subq.w #1 ; bmi */
        if (!(t & 0x8000u))
            break;
        for (;;) {
            d0 = (uint16_t)(rd16(m, a6 + 0x22u) + 1u); /* 0x00E836-0x00E83A */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u) != 0u) { /* 0x00E83C */
                wr16(m, a6 + 0x22u, d0);       /* 0x00E842 */
                wr16(m, a6 + 0x24u, rd16(m, a0 + 2u + (uint32_t)(int32_t)(int16_t)d0 * 4u)); /* 0x00E846 */
                break;                         /* 0x00E84C bra 0x00E82E */
            }
            if (rd16(m, a0 + 2u + (uint32_t)(int32_t)(int16_t)d0 * 4u) != 0u) { /* 0x00E84E ; beq $e85c */
                wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x80u)); /* 0x00E854 */
            } else {
                a0 = a0 + 4u + (uint32_t)(int32_t)(int16_t)d0 * 4u; /* 0x00E85C */
                wr32(m, a6 + 0x1Eu, a0);       /* 0x00E860 */
            }
            wr16(m, a6 + 0x22u, 0xFFFFu);      /* 0x00E864 ; bra 0x00E836 */
        }
    }
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x00E834 rts */
}

/* ROM 0x00D754: run the continue overlay animation and sprite updates. */
static int h_00D754(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000D758u);
    h_00E824(m, r);
    push_long(m, r, 0x0000D75Cu);
    if (Bb_00D766(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000D760u);
    if (Bb_00D88E(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000D764u);
    if (Bb_00D92C(m, r) < 0)
        return -1;
    r->a[7] += 4u;
    return 0;
}

int Bb_00D736(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    int32_t d7_s = (int32_t)(int16_t)r->d[7];
    uint16_t t = (uint16_t)(rd16(m, a6 + 0x1Cu) - 1u); /* 0x00D736 subq.w #1,$1c(a6) */

    wr16(m, a6 + 0x1Cu, t);
    if ((t & 0x8000u) == 0u) {                         /* 0x00D73A bmi */
        uint32_t step = (uint32_t)((int32_t)(int16_t)rd16(m, a6 + 0x1Au) << 8); /* 0x00D73C-0x00D742 */
        r->d[0] = step;
        wr32(m, a6 + 0x2Eu, rd32(m, a6 + 0x2Eu) - step); /* 0x00D744 */
        return h_00D754(m, r);                         /* 0x00D748 bra.b $d754 */
    }
    wr16(m, a5 + 0x0184u + (uint32_t)(d7_s * 2), 0u);  /* 0x00D74A */
    r->a[7] += 4u;                                     /* 0x00D752 rts */
    return 0;
}
