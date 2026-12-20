/* ROM 0x039304: choose AI reaction code in D1 (D0=0) from opponent state A3, flag D7, and distance D2.w, falling through to Kk_039440 */
#include "kk_auto.h"

int Kk_039304(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d7 = r->d[7];
    uint16_t d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t s5c;

    /* 0x039304: tst.w $11e(a2) ; 0x039308: bne.w $39440 */
    if (rd16(m, a2 + 0x011Eu) != 0u) {
        return Kk_039440(m, r);
    }

    s5c = rd16(m, a3 + 0x5Cu);
    /* 0x03930C..0x039318: btst.b #$1d, d7 ; bne.b $39322 ; cmpi.w #$1, $5c(a3) ; bne.w $39322 */
    if ((d7 & (1u << 29)) == 0u && s5c == 1u) {
        r->d[1] = 0u;                                              /* 0x03931C: moveq #$0, d1 */
        r->d[0] = 0u;                                              /* 0x03931E: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x039320: rts */
        return 0;
    }
    /* 0x039322..0x03932E: cmpi.w #$6, $5c(a3) ; bne.b $39330 */
    if (s5c == 6u) {
        r->d[1] = 0xFFFFFFF7u;                                     /* 0x03932A: moveq #$f7, d1 */
        r->d[0] = 0u;                                              /* 0x03932C: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x03932E: rts */
        return 0;
    }
    /* 0x039330..0x03933C: cmpi.w #$7, $5c(a3) ; bne.b $3933e */
    if (s5c == 7u) {
        r->d[1] = 0xFFFFFFF7u;                                     /* 0x039338: moveq #$f7, d1 */
        r->d[0] = 0u;                                              /* 0x03933A: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x03933C: rts */
        return 0;
    }
    /* 0x03933E..0x03934A: cmpi.w #$8, $5c(a3) ; bne.b $3934c */
    if (s5c == 8u) {
        r->d[1] = 0xFFFFFFF7u;                                     /* 0x039346: moveq #$f7, d1 */
        r->d[0] = 0u;                                              /* 0x039348: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x03934A: rts */
        return 0;
    }
    /* 0x03934C..0x03935E: cmpi.w #$a0, d2 ; bhi.b $39360 ; cmpi.w #$3, $5c(a3) ; bne.b $39360 */
    if (d2w <= 0x00A0u && s5c == 3u) {
        r->d[1] = 0xFFFFFFFCu;                                     /* 0x03935A: moveq #$fc, d1 */
        r->d[0] = 0u;                                              /* 0x03935C: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x03935E: rts */
        return 0;
    }
    /* 0x039360..0x03936C: cmpi.w #$4, $5c(a3) ; bne.b $3936e */
    if (s5c == 4u) {
        r->d[1] = 0xFFFFFFFAu;                                     /* 0x039368: moveq #$fa, d1 */
        r->d[0] = 0u;                                              /* 0x03936A: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x03936C: rts */
        return 0;
    }
    /* 0x03936E..0x039386: cmpi.w #$9, $5c(a3) ; cmpi.w #$c8, d2 ; bhi ; cmpi.w #$50, d2 ; bcs */
    if (s5c == 9u && d2w <= 0x00C8u && d2w >= 0x0050u) {
        r->d[1] = 0xFFFFFFF6u;                                     /* 0x039382: moveq #$f6, d1 */
        r->d[0] = 0u;                                              /* 0x039384: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x039386: rts */
        return 0;
    }
    /* 0x039388..0x0393A0: cmpi.w #$a, $5c(a3) ; cmpi.w #$9c, d2 ; bhi ; cmpi.w #$46, d2 ; bcs */
    if (s5c == 10u && d2w <= 0x009Cu && d2w >= 0x0046u) {
        r->d[1] = 0xFFFFFFF5u;                                     /* 0x03939C: moveq #$f5, d1 */
        r->d[0] = 0u;                                              /* 0x03939E: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x0393A0: rts */
        return 0;
    }
    /* 0x0393A2..0x0393BA: cmpi.w #$c, $5c(a3) ; cmpi.w #$c8, d2 ; bhi ; cmpi.w #$50, d2 ; bcs */
    if (s5c == 12u && d2w <= 0x00C8u && d2w >= 0x0050u) {
        r->d[1] = 0xFFFFFFF6u;                                     /* 0x0393B6: moveq #$f6, d1 */
        r->d[0] = 0u;                                              /* 0x0393B8: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x0393BA: rts */
        return 0;
    }
    /* 0x0393BC..0x0393D0: cmpi.w #$80, d2 ; bhi.b $393d2 ; cmpi.w #$d, $5c(a3) ; bne.b $393d2 */
    if (d2w <= 0x0080u && s5c == 13u) {
        r->d[1] = set_word(r->d[1], 0xFFF2u);                      /* 0x0393CA: move.w #$fff2, d1 */
        r->d[0] = 0u;                                              /* 0x0393CE: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x0393D0: rts */
        return 0;
    }
    /* 0x0393D2..0x0393E2: tst.w d2 ; bmi.b $393e4 ; cmpi.w #$44, d2 ; bhi.b $393e4 */
    if ((int16_t)d2w >= 0 && d2w <= 0x0044u) {
        r->d[1] = set_word(r->d[1], 0xFFF4u);                      /* 0x0393DC: move.w #$fff4, d1 */
        r->d[0] = 0u;                                              /* 0x0393E0: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x0393E2: rts */
        return 0;
    }
    /* 0x0393E4..0x0393F2: cmpi.w #$e, $5c(a3) ; bne.b $393f4 */
    if (s5c == 14u) {
        r->d[1] = set_word(r->d[1], 0xFFF1u);                      /* 0x0393EC: move.w #$fff1, d1 */
        r->d[0] = 0u;                                              /* 0x0393F0: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x0393F2: rts */
        return 0;
    }
    /* 0x0393F4..0x039408: cmpi.w #$f, $5c(a3) ; cmpi.w #$70, d2 ; bhi */
    if (s5c == 15u && d2w <= 0x0070u) {
        r->d[1] = set_word(r->d[1], 0xFFF0u);                      /* 0x039402: move.w #$fff0, d1 */
        r->d[0] = 0u;                                              /* 0x039406: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x039408: rts */
        return 0;
    }
    /* 0x03940A..0x03941C: cmpi.w #$2, $5c(a3) ; cmpi.w #$a0, d2 ; bhi */
    if (s5c == 2u && d2w <= 0x00A0u) {
        r->d[1] = 0xFFFFFFFEu;                                     /* 0x039418: moveq #$fe, d1 */
        r->d[0] = 0u;                                              /* 0x03941A: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x03941C: rts */
        return 0;
    }
    /* 0x03941E..0x03942A: cmpi.w #$5, $5c(a3) ; bne.b $3942c */
    if (s5c == 5u) {
        r->d[1] = 0xFFFFFFF9u;                                     /* 0x039426: moveq #$f9, d1 */
        r->d[0] = 0u;                                              /* 0x039428: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x03942A: rts */
        return 0;
    }
    /* 0x03942C..0x03943E: cmpi.w #$1, $5a(a3) ; cmpi.w #$72, d2 ; bhi */
    if (rd16(m, a3 + 0x5Au) == 1u && d2w <= 0x0072u) {
        r->d[1] = 0xFFFFFFF8u;                                     /* 0x03943A: moveq #$f8, d1 */
        r->d[0] = 0u;                                              /* 0x03943C: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x03943E: rts */
        return 0;
    }

    /* 0x039440: fallthrough to Kk_039440 */
    return Kk_039440(m, r);
}
