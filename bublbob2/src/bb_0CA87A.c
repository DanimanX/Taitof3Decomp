/* ROM 0x0CA87A: per-frame handler of the "chained turn" enemy: advance the
 * frame cursor (0x0CA9D0), run the turn-flip check (0x0CA8A2), step the turn
 * animation (0x0CA950) and when the global countdown A5+0x6EF2 reached the
 * object timer A6+0x60 bump the sub-state A6+0x66 and reload the timer with
 * 0x60. A6+0x6B != 0 disables the whole handler. */
#include "bb_auto.h"

/* ROM 0x0CA950: two-phase turn animation of A6+0x6A (copy of the accepted
 * bb_0CA950.c; kept static here so this draft stands alone). */
static int sub_0CA950(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Au) == 0u) {             /* 0x0CA950 tst.b/beq */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a6 + 0x6Au) != 1u)               /* 0x0CA956 cmpi.b #1/bne */
        goto l_9c0;
    wr8(m, a6 + 0x6Au, 2u);                     /* 0x0CA95E */
    if (rd8(m, a6 + 0x67u) == 0u) {             /* 0x0CA964 tst.b/bne */
        if (rd8(m, a6 + 0x68u) == 0x60u) {      /* 0x0CA96A */
            wr8(m, a6 + 0x68u, 0xE0u);          /* 0x0CA972 */
            wr8(m, a6 + 0x69u, 0x20u);          /* 0x0CA978 */
            goto l_9c0;                         /* 0x0CA97E */
        }
        if (rd8(m, a6 + 0x68u) == 0xE0u) {      /* 0x0CA980 */
            wr8(m, a6 + 0x68u, 0x60u);          /* 0x0CA988 */
            wr8(m, a6 + 0x69u, 0xA0u);          /* 0x0CA98E */
        }
    } else {
        if (rd8(m, a6 + 0x68u) == 0xA0u) {      /* 0x0CA996 */
            wr8(m, a6 + 0x68u, 0x20u);          /* 0x0CA99E */
            wr8(m, a6 + 0x69u, 0xE0u);          /* 0x0CA9A4 */
            goto l_9c0;                         /* 0x0CA9AA */
        }
        if (rd8(m, a6 + 0x68u) == 0x20u) {      /* 0x0CA9AC */
            wr8(m, a6 + 0x68u, 0xA0u);          /* 0x0CA9B4 */
            wr8(m, a6 + 0x69u, 0x60u);          /* 0x0CA9BA */
        }
    }
l_9c0:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a6 + 0x64u); /* 0x0CA9C0 */
    if ((uint8_t)r->d[0] == rd8(m, a6 + 0x69u)) /* 0x0CA9C4 */
        wr8(m, a6 + 0x6Au, 0u);                 /* 0x0CA9CA */
    r->a[7] += 4u;                              /* 0x0CA9CE rts */
    return 0;
}

int Bb_0CA87A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0;

    if (rd8(m, a6 + 0x6Bu) != 0u) {             /* 0x0CA87A tst.b/bne */
        r->a[7] += 4u;                          /* 0x0CA8A0 rts */
        return 0;
    }
    push_long(m, r, 0x0CA884u);                 /* 0x0CA880 bsr $ca9d0 */
    Bb_0CA9D0(m, r);
    push_long(m, r, 0x0CA888u);                 /* 0x0CA884 bsr $ca8a2 */
    Bb_0CA8A2(m, r);
    push_long(m, r, 0x0CA88Cu);                 /* 0x0CA888 bsr $ca950 */
    sub_0CA950(m, r);
    d0 = rd16(m, F3_A5 + 0x6EF2u);              /* 0x0CA88C move.w */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 < (int16_t)rd16(m, a6 + 0x60u)) { /* 0x0CA890 cmp.w/blt */
        r->a[7] += 4u;                          /* 0x0CA8A0 rts */
        return 0;
    }
    wr8(m, a6 + 0x66u, (uint8_t)(rd8(m, a6 + 0x66u) + 1u)); /* 0x0CA896 addq.b */
    wr16(m, a6 + 0x62u, 0x0060u);               /* 0x0CA89A */
    r->a[7] += 4u;                              /* 0x0CA8A0 rts */
    return 0;
}
