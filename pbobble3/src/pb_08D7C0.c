/* ROM 0x08D7C0: attempt to accept start button D5 bit 7 for player D6 if credits allow. */
#include "pb_auto.h"

/* partial 0x00280C: check credit/coin availability; returns D0.b = 0xFF (free/ready), remaining coins, or 0. */
static int sub_00280C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x240Eu);             /* 0x00280C move.w -$240e(a5), d0 */

    if (d0 == 0u) {                                 /* 0x002810 beq.b $2822 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  ((rd16(m, a5 - 0x2420u) == 0u) ? 0x00FFu : 0x0000u); /* 0x002822..0x002826 */
        r->a[7] += 4u;                              /* 0x002828 rts */
        return 0;
    }

    d0 = (uint16_t)(d0 - rd16(m, a5 - 0x241Eu));    /* 0x002812 sub.w -$241e(a5), d0 */
    if ((int16_t)d0 <= 0) {                         /* 0x002816 ble.b $281e */
        r->d[0] = 0u;                               /* 0x00281E moveq #$0, d0 */
    } else if (rd16(m, a5 - 0x2420u) != 0u) {       /* 0x002818..0x00281C */
        r->d[0] = 0u;                               /* 0x00281E moveq #$0, d0 */
    } else {
        r->d[0] = set_word(r->d[0], d0);
    }
    r->a[7] += 4u;                                  /* 0x002828 rts */
    return 0;
}

int Pb_08D7C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t mask = (uint8_t)(1u << (r->d[6] & 7u));

    if (rd8(m, a5 + 0x2FCAu) != 0u) {               /* 0x08D7C0..0x08D7C4 tst.b $2fca(a5) ; bne.b $8d826 */
        r->a[7] += 4u;                              /* 0x08D826 rts */
        return 0;
    }

    if (rd16(m, 0x0041F772u) == 0x000Au) {          /* 0x08D7C6..0x08D7CE cmpi.w #$a, $41f772.l ; beq.b $8d800 */
        if (rd8(m, a5 - 0x0690u) == 0u) {           /* 0x08D800..0x08D804 tst.b -$690(a5) ; bne.b $8d810 */
            push_long(m, r, 0x0008D80Cu);           /* 0x08D806 jsr $280c.l */
            sub_00280C(m, r);
            if ((r->d[0] & 0xFFu) != 0u) {          /* 0x08D80C..0x08D80E tst.b d0 ; bne.b $8d826 */
                r->a[7] += 4u;                      /* 0x08D826 rts */
                return 0;
            }
        }
        if ((r->d[5] & 0x80u) != 0u) {              /* 0x08D810..0x08D814 btst.b #$7, d5 ; beq.b $8d826 */
            wr8(m, a5 + 0x2FCAu, (uint8_t)(rd8(m, a5 + 0x2FCAu) | mask)); /* 0x08D816 bset.b d6, $2fca(a5) */
            if (rd8(m, a5 - 0x0690u) == 0u) {       /* 0x08D81A..0x08D81E tst.b -$690(a5) ; bne.b $8d826 */
                push_long(m, r, 0x0008D826u);       /* 0x08D820 jsr $2830.l */
                Pb_002830(m, r);
            }
        }
        r->a[7] += 4u;                              /* 0x08D826 rts */
        return 0;
    }

    if (rd8(m, a5 - 0x0690u) == 0u) {               /* 0x08D7D0..0x08D7D4 tst.b -$690(a5) ; bne.b $8d7e0 */
        push_long(m, r, 0x0008D7DCu);               /* 0x08D7D6 jsr $27e2.l */
        Pb_0027E2(m, r);
        if ((r->d[0] & 0xFFu) != 0u) {              /* 0x08D7DC..0x08D7DE tst.b d0 ; bne.b $8d826 */
            r->a[7] += 4u;                          /* 0x08D826 rts */
            return 0;
        }
    }
    if ((rd8(m, 0x0041F85Eu) & mask) == 0u &&       /* 0x08D7E0..0x08D7E6 btst.l d6, $41f85e.l ; bne.b $8d826 */
        (r->d[5] & 0x80u) != 0u) {                  /* 0x08D7E8..0x08D7EC btst.b #$7, d5 ; beq.b $8d826 */
        if (rd8(m, a5 - 0x0690u) == 0u) {           /* 0x08D7EE..0x08D7F2 tst.b -$690(a5) ; bne.b $8d7fa */
            push_long(m, r, 0x0008D7FAu);           /* 0x08D7F4 jsr $282a.l */
            Pb_00282A(m, r);
        }
        wr8(m, a5 + 0x2FCAu, (uint8_t)(rd8(m, a5 + 0x2FCAu) | mask)); /* 0x08D7FA bset.b d6, $2fca(a5) */
    }
    r->a[7] += 4u;                                  /* 0x08D7FE..0x08D826 bra.b $8d826 ; rts */
    return 0;
}
