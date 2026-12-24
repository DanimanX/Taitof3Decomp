/* ROM 0x05379C: game-over / continue / result wait task (yields via jsr $A86 at 0x0537A0, 0x0537D0, and 0x053812). */
#include "kk_auto.h"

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
    if (Kk_096D0A(m, r) < 0) {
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
        if (Kk_05414A(m, r) < 0) return -1;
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
