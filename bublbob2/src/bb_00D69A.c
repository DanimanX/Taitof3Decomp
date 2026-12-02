/* ROM 0x00D69A: continue overlay state 1 - set sprite visible bit 2 on A6,
 * decrement timer A6+0x1C: while >= 0 advance X position A6+0x2E by A6+0x1A<<8
 * and run 0x00D754; on expiry advance state A5+0x185+D7*2 to 2 with script 0xDA14. */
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
    push_long(m, r, 0x0000D758u);              /* 0x00D754 bsr.w $e824 */
    h_00E824(m, r);
    push_long(m, r, 0x0000D75Cu);              /* 0x00D758 bsr.w $d766 */
    if (Bb_00D766(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000D760u);              /* 0x00D75C bsr.w $d88e */
    if (Bb_00D88E(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000D764u);              /* 0x00D760 bsr.w $d92c */
    if (Bb_00D92C(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x00D764 rts */
    return 0;
}

int Bb_00D69A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    int32_t d7_s = (int32_t)(int16_t)r->d[7];
    uint16_t t;

    wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u)); /* 0x00D69A bset #2,(a6) */
    t = (uint16_t)(rd16(m, a6 + 0x1Cu) - 1u);  /* 0x00D69E subq.w #1,$1c(a6) */
    wr16(m, a6 + 0x1Cu, t);
    if ((t & 0x8000u) == 0u) {                 /* 0x00D6A2 bmi */
        uint32_t step = (uint32_t)((int32_t)(int16_t)rd16(m, a6 + 0x1Au) << 8); /* 0x00D6A4-0x00D6AA */
        r->d[0] = step;
        wr32(m, a6 + 0x2Eu, rd32(m, a6 + 0x2Eu) + step); /* 0x00D6AC */
        return h_00D754(m, r);                 /* 0x00D6B0 bra.w $d754 */
    }
    wr8(m, a5 + 0x0185u + (uint32_t)(d7_s * 2), 2u); /* 0x00D6B4 */
    wr16(m, a6 + 0x1Cu, 0x00B4u);              /* 0x00D6BC */
    wr32(m, a6 + 0x1Eu, 0x0000DA14u);          /* 0x00D6C2 */
    wr16(m, a6 + 0x24u, 0u);                   /* 0x00D6CA */
    wr16(m, a6 + 0x22u, 0xFFFFu);              /* 0x00D6D0 */
    r->a[7] += 4u;                             /* 0x00D6D6 rts */
    return 0;
}
