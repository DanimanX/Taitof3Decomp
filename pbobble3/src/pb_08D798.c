/* ROM 0x08D798: check start button presses for P2 (if A5-0x696 != 0) and P1 when bit 0 of A5-0x46A is set. */
#include "pb_auto.h"

/* 0x00280C (no capture reaches it yet, not counted) */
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

/* 0x00282A (no capture reaches it yet, not counted) */
static int sub_00282A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    wr16(m, a5 - 0x2420u, (uint16_t)(rd16(m, a5 - 0x2420u) - 1u)); /* 0x00282A subq.w #$1, -$2420(a5) */
    r->a[7] += 4u;                                  /* 0x00282E rts */
    return 0;
}

/* 0x002830 (no capture reaches it yet, not counted) */
static int sub_002830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x240Eu);             /* 0x002830 move.w -$240e(a5), d0 */

    if (d0 == 0u) {                                 /* 0x002834 beq.b $285e */
        wr16(m, a5 - 0x2420u, (uint16_t)(rd16(m, a5 - 0x2420u) - 1u)); /* 0x00285E subq.w #$1, -$2420(a5) */
        r->d[0] = set_word(r->d[0], d0);
        r->a[7] += 4u;                              /* 0x002862 rts */
        return 0;
    }

    r->sr |= 0x0700u;                               /* 0x002836 ori.w #$700, sr */
    if ((int16_t)d0 > (int16_t)rd16(m, a5 - 0x241Eu)) { /* 0x00283A..0x00283E cmp.w -$241e(a5), d0 ; ble.b $2854 */
        wr16(m, a5 - 0x2420u, (uint16_t)(rd16(m, a5 - 0x2420u) - 1u)); /* 0x002840 */
        d0 = (uint16_t)(d0 - rd16(m, a5 - 0x240Cu)); /* 0x002844 */
        d0 = (uint16_t)(~d0);                       /* 0x002848 */
        d0 = (uint16_t)(d0 + 1u);                   /* 0x00284A */
        wr16(m, a5 - 0x241Eu, (uint16_t)(rd16(m, a5 - 0x241Eu) + d0)); /* 0x00284E */
    } else {
        wr16(m, a5 - 0x241Eu, (uint16_t)(rd16(m, a5 - 0x241Eu) - d0)); /* 0x002854 */
    }
    r->d[0] = set_word(r->d[0], d0);
    r->sr &= 0xF0FFu;                               /* 0x002858 andi.w #$f0ff, sr */
    r->a[7] += 4u;                                  /* 0x002862 rts */
    return 0;
}

/* ROM 0x08D7C0: attempt to accept start button D5 bit 7 for player D6 if credits allow. */
static int sub_08D7C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t mask = (uint8_t)(1u << (r->d[6] & 7u));

    if (rd8(m, a5 + 0x2FCAu) != 0u) {               /* 0x08D7C0..0x08D7C4 tst.b $2fca(a5) ; bne.b $8d826 */
        r->a[7] += 4u;
        return 0;
    }

    if (rd16(m, 0x0041F772u) == 0x000Au) {          /* 0x08D7C6..0x08D7CE */
        if (rd8(m, a5 - 0x0690u) == 0u) {           /* 0x08D800..0x08D804 */
            push_long(m, r, 0x0008D80Cu);           /* 0x08D806 jsr $280c.l */
            sub_00280C(m, r);
            if ((r->d[0] & 0xFFu) != 0u) {          /* 0x08D80C..0x08D80E */
                r->a[7] += 4u;
                return 0;
            }
        }
        if ((r->d[5] & 0x80u) != 0u) {              /* 0x08D810..0x08D814 */
            wr8(m, a5 + 0x2FCAu, (uint8_t)(rd8(m, a5 + 0x2FCAu) | mask)); /* 0x08D816 */
            if (rd8(m, a5 - 0x0690u) == 0u) {       /* 0x08D81A..0x08D81E */
                push_long(m, r, 0x0008D826u);       /* 0x08D820 jsr $2830.l */
                sub_002830(m, r);
            }
        }
        r->a[7] += 4u;                              /* 0x08D826 rts */
        return 0;
    }

    if (rd8(m, a5 - 0x0690u) == 0u) {               /* 0x08D7D0..0x08D7D4 */
        push_long(m, r, 0x0008D7DCu);               /* 0x08D7D6 jsr $27e2.l */
        Pb_0027E2(m, r);
        if ((r->d[0] & 0xFFu) != 0u) {              /* 0x08D7DC..0x08D7DE */
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((rd8(m, 0x0041F85Eu) & mask) == 0u &&       /* 0x08D7E0..0x08D7E6 */
        (r->d[5] & 0x80u) != 0u) {                  /* 0x08D7E8..0x08D7EC */
        if (rd8(m, a5 - 0x0690u) == 0u) {           /* 0x08D7EE..0x08D7F2 */
            push_long(m, r, 0x0008D7FAu);           /* 0x08D7F4 jsr $282a.l */
            sub_00282A(m, r);
        }
        wr8(m, a5 + 0x2FCAu, (uint8_t)(rd8(m, a5 + 0x2FCAu) | mask)); /* 0x08D7FA */
    }
    r->a[7] += 4u;                                  /* 0x08D826 rts */
    return 0;
}

int Pb_08D798(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((rd8(m, a5 - 0x046Au) & 0x01u) != 0u) {     /* 0x08D798..0x08D79E btst.b #$0, -$46a(a5) ; beq.b $8d7be */
        if (rd8(m, a5 - 0x0696u) != 0u) {           /* 0x08D7A0..0x08D7A4 tst.b -$696(a5) ; beq.b $8d7b2 */
            r->d[6] = set_word(r->d[6], 1u);        /* 0x08D7A6 move.w #$1, d6 */
            r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a5 - 0x06A7u); /* 0x08D7AA move.b -$6a7(a5), d5 */
            push_long(m, r, 0x0008D7B2u);           /* 0x08D7AE bsr.w $8d7c0 */
            sub_08D7C0(m, r);
        }
        r->d[6] = set_word(r->d[6], 0u);            /* 0x08D7B2 move.w #$0, d6 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a5 - 0x06ABu); /* 0x08D7B6 move.b -$6ab(a5), d5 */
        push_long(m, r, 0x0008D7BEu);               /* 0x08D7BA bsr.w $8d7c0 */
        sub_08D7C0(m, r);
    }

    r->a[7] += 4u;                                  /* 0x08D7BE rts */
    return 0;
}
