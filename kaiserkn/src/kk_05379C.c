/* ROM 0x05379C: game-over / continue / result wait task (yields via jsr $A86 at 0x0537A0, 0x0537D0, and 0x053812). */
#include "kk_auto.h"

/* 0x096D0A (no capture reaches it yet, not counted): fast-exit check when A5+0x1398 >= 0 and A5+0x3156 bit 6 is clear, or A5+0x13C6 != 0. */
static int helper_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 + 0x1398u) >= 0 &&                       /* 0x096D0A..0x096D0E tst.b $1398(a5) ; bmi.b $96d1a */
        (rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {                    /* 0x096D10..0x096D16 btst.b #$6, $3156(a5) ; bne.b $96d1a */
        r->a[7] += 4u;                                             /* 0x096D18 rts */
        return 0;
    }
    if (rd8(m, a5 + 0x13C6u) != 0u) {                              /* 0x096D1A..0x096D1E tst.b $13c6(a5) ; beq.b $96d22 */
        r->a[7] += 4u;                                             /* 0x096D20 rts */
        return 0;
    }
    /* 0x096D22 (no capture reaches it yet, not counted) */
    return -1;
}

/* 0x054220 (no capture reaches it yet, not counted): set A5-0x1E96 to 0x0101 if (~A1[1] & 7) != 0 or (~A0[1] & 0xF0) != 0. */
static void helper_054220(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d0b;

    push_long(m, r, r->d[0]);                                      /* 0x054220 movem.l d0, -(a7) */
    d0b = (uint8_t)((uint8_t)(~rd8(m, r->a[1] + 1u)) & 0x07u);     /* 0x054224..0x05422A */
    if (d0b == 0u) {                                               /* 0x05422E bne.b $5423c */
        d0b = (uint8_t)((uint8_t)(~rd8(m, r->a[0] + 1u)) & 0xF0u); /* 0x054230..0x054236 */
        if (d0b != 0u) {                                           /* 0x05423A beq.b $54242 */
            wr16(m, a5 - 0x1E96u, 0x0101u);                        /* 0x05423C move.w #$101, -$1e96(a5) */
        }
    } else {
        wr16(m, a5 - 0x1E96u, 0x0101u);                            /* 0x05423C move.w #$101, -$1e96(a5) */
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x054242 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x054246 rts */
}

/* 0x05414A (no capture reaches it yet, not counted): clear A5-0x1E96 and poll input pairs (A2,A3) then (A0,A1) via 0x054220. */
static void helper_05414A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x1E96u, 0u);                                     /* 0x05414A clr.w -$1e96(a5) */
    push_long(m, r, r->a[1]);                                      /* 0x05414E movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    r->a[1] = r->a[3];                                             /* 0x054152 movea.l a3, a1 */
    r->a[0] = r->a[2];                                             /* 0x054154 movea.l a2, a0 */
    push_long(m, r, 0x0005415Au);                                  /* 0x054156 jsr $54220(pc) */
    helper_054220(m, r);
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x05415A movem.l (a7)+, a0-a1 */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    wr16(m, a5 - 0x1E96u, 0u);                                     /* 0x05415E clr.w -$1e96(a5) */
    push_long(m, r, 0x00054166u);                                  /* 0x054162 jsr $54220(pc) */
    helper_054220(m, r);
    r->a[7] += 4u;                                                 /* 0x054166 rts */
}

int Kk_05379C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0005379Cu: goto L_05379C;
    case 0x000537A4u: goto L_0537A4;
    case 0x000537D4u: goto L_0537D4;
    case 0x00053816u: goto L_053816;
    default: return -1;
    }

L_05379C:
    push_word(m, r, 0x001Eu);                                      /* 0x05379C move.w #$1e, -(a7) */
    push_long(m, r, 0x000537A4u);                                  /* 0x0537A0 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0537A4:
    r->a[7] += 2u;                                                 /* 0x0537A4 addq.l #$2, a7 */
    wr16(m, a5 + 0x6364u, 0x0202u);                                /* 0x0537A6 move.w #$202, $6364(a5) */
    push_word(m, r, rd16(m, a5 + 0x6364u));                        /* 0x0537AC move.w $6364(a5), -(a7) */
    push_long(m, r, 0x000537B6u);                                  /* 0x0537B0 jsr $96d0a.l */
    if (helper_096D0A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x0537B6 addq.l #$2, a7 */
    r->a[2] = a5 + 0x138Au;                                        /* 0x0537B8 lea.l $138a(a5), a2 */
    r->a[3] = a5 + 0x138Eu;                                        /* 0x0537BC lea.l $138e(a5), a3 */
    r->a[0] = a5 + 0x138Cu;                                        /* 0x0537C0 lea.l $138c(a5), a0 */
    r->a[1] = a5 + 0x1390u;                                        /* 0x0537C4 lea.l $1390(a5), a1 */
    goto L_0537CC;                                                 /* 0x0537C8 bra.w $537cc */

L_0537CC:
    push_word(m, r, 0x0001u);                                      /* 0x0537CC move.w #$1, -(a7) */
    push_long(m, r, 0x000537D4u);                                  /* 0x0537D0 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0537D4:
    r->a[7] += 2u;                                                 /* 0x0537D4 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x04u) != 0u) {                    /* 0x0537D6..0x0537DC btst.b #$2, $6316(a5) ; bne.w $537cc */
        goto L_0537CC;
    }
    if (r->a[0] != 0x0041138Au) {                                  /* 0x0537E0..0x0537E6 cmpa.l #$41138a, a0 ; beq.b $537f8 */
        wr8(m, a5 + 0x13CFu, 0xFFu);                               /* 0x0537E8 st.b $13cf(a5) */
        push_word(m, r, 0x0011u);                                  /* 0x0537EC move.w #$11, -(a7) */
        push_long(m, r, 0x000537F4u);                              /* 0x0537F0 jsr $c4c.w */
        if (Kk_000C4C(m, r) < 0) return -1;
        r->a[7] += 2u;                                             /* 0x0537F4 addq.l #$2, a7 */
        goto L_05380E;                                             /* 0x0537F6 bra.b $5380e */
    }
    if (rd8(m, a5 - 0x7EF5u) == 0u) {                              /* 0x0537F8..0x0537FC tst.b -$7ef5(a5) ; bne.w $5380e */
        wr8(m, a5 + 0x13CFu, 0xFFu);                               /* 0x053800 st.b $13cf(a5) */
        push_word(m, r, 0x0012u);                                  /* 0x053804 move.w #$12, -(a7) */
        push_long(m, r, 0x0005380Cu);                              /* 0x053808 jsr $c4c.w */
        if (Kk_000C4C(m, r) < 0) return -1;
        r->a[7] += 2u;                                             /* 0x05380C addq.l #$2, a7 */
    }

L_05380E:
    push_word(m, r, 0x0001u);                                      /* 0x05380E move.w #$1, -(a7) */
    push_long(m, r, 0x00053816u);                                  /* 0x053812 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_053816:
    r->a[7] += 2u;                                                 /* 0x053816 addq.l #$2, a7 */
    if (rd16(m, a5 - 0x1E96u) == 0u) {                             /* 0x053818..0x05381C tst.w -$1e96(a5) ; bne.b $53822 */
        push_long(m, r, 0x00053822u);                              /* 0x05381E jsr $5414a(pc) */
        helper_05414A(m, r);
    }
    push_long(m, r, 0x00053826u);                                  /* 0x053822 jsr $53d94(pc) */
    if (Kk_053D94(m, r) < 0) return -1;
    if ((uint8_t)r->d[7] != 0u) {                                  /* 0x053826 bne.w $53ee0 */
        r->pc = 0x00053EE0u;
        return 0;
    }
    if ((rd8(m, a5 + 0x6316u) & 0x80u) != 0u) {                    /* 0x05382A..0x053830 btst.b #$7, $6316(a5) ; bne.w $53588 */
        r->pc = 0x00053588u;
        return 0;
    }
    goto L_05380E;                                                 /* 0x053834 bra.w $5380e */
}
