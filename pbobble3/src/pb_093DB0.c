/* ROM 0x093DB0: draw multi-part sprite frame list from object A4's animation cursor via Pb_002A70. */
#include "pb_auto.h"

int Pb_093DB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 4u);                /* 0x093DB0 movea.l $4(a4), a0 */
    uint16_t d4, d5, d6, d7;

    a0 = rd32(m, a0 + 4u);                          /* 0x093DB4 movea.l $4(a0), a0 */
    d4 = rd16(m, a4 + 0x22u);                       /* 0x093DB8 move.w $22(a4), d4 */
    d5 = rd16(m, a4 + 0x08u);                       /* 0x093DBC move.w $8(a4), d5 */
    d6 = rd16(m, a4 + 0x0Cu);                       /* 0x093DC0 move.w $c(a4), d6 */
    d7 = rd16(m, a4 + 0x20u);                       /* 0x093DC4 move.w $20(a4), d7 */

    r->d[4] = set_word(r->d[4], d4);
    r->d[5] = set_word(r->d[5], d5);
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);

    for (;;) {
        uint32_t d0 = rd32(m, a0);                  /* 0x093DC8 move.l (a0)+, d0 */
        uint32_t a1;
        uint16_t d1, d2, d3, w0;

        a0 += 4u;
        r->d[0] = d0;
        if (d0 == 0u) {                             /* 0x093DCA beq.b $93e14 */
            break;
        }

        a1 = d0;                                    /* 0x093DCC movea.l d0, a1 */
        r->a[1] = a1;
        d1 = rd16(m, a0);                           /* 0x093DCE move.w (a0)+, d1 */
        a0 += 2u;
        d2 = rd16(m, a0);                           /* 0x093DD0 move.w (a0)+, d2 */
        a0 += 2u;

        if (d7 != 0u) {                             /* 0x093DD2..0x093DD4 tst.w d7 ; beq.b $93dd8 */
            d1 = (uint16_t)(-(int16_t)d1);          /* 0x093DD6 neg.w d1 */
        }
        d1 = (uint16_t)(d1 + d5);                   /* 0x093DD8 add.w d5, d1 */
        d2 = (uint16_t)(d2 + d6);                   /* 0x093DDA add.w d6, d2 */

        d0 = rd8(m, a1 + 1u);                       /* 0x093DDC..0x093DDE moveq #$0, d0 ; move.b $1(a1), d0 */
        d0 = set_word(d0, (uint16_t)(d0 + 1u));     /* 0x093DE2 addq.w #$1, d0 */
        d0 = set_word(d0, (uint16_t)(d0 << 3));     /* 0x093DE4 lsl.w #$3, d0 */
        d1 = (uint16_t)(d1 - (uint16_t)d0);         /* 0x093DE6 sub.w d0, d1 */

        d0 = rd8(m, a1);                            /* 0x093DE8..0x093DEA moveq #$0, d0 ; move.b (a1), d0 */
        d0 = set_word(d0, (uint16_t)(d0 + 1u));     /* 0x093DEC addq.w #$1, d0 */
        d0 = set_word(d0, (uint16_t)(d0 << 4));     /* 0x093DEE lsl.w #$4, d0 */
        d2 = (uint16_t)(d2 - (uint16_t)d0);         /* 0x093DF0 sub.w d0, d2 */

        d3 = rd16(m, a0);                           /* 0x093DF2 move.w (a0)+, d3 */
        a0 += 2u;
        d3 ^= d7;                                   /* 0x093DF4 eor.w d7, d3 */
        w0 = rd16(m, a0);                           /* 0x093DF6 move.w (a0)+, d0 */
        a0 += 2u;
        w0 = (uint16_t)(w0 + d4);                   /* 0x093DF8 add.w d4, d0 */
        d0 = set_word(d0, w0);

        push_word(m, r, d3);                        /* 0x093DFA move.w d3, -(a7) */
        push_word(m, r, w0);                        /* 0x093DFC move.w d0, -(a7) */
        push_word(m, r, d2);                        /* 0x093DFE move.w d2, -(a7) */
        push_word(m, r, d1);                        /* 0x093E00 move.w d1, -(a7) */
        push_word(m, r, 0u);                        /* 0x093E02 move.w #$0, -(a7) */
        push_long(m, r, a1);                        /* 0x093E06 move.l a1, -(a7) */

        r->a[0] = a0;
        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], d1);
        r->d[2] = set_word(r->d[2], d2);
        r->d[3] = set_word(r->d[3], d3);

        push_long(m, r, 0x00093E0Eu);               /* 0x093E08 jsr $2a70.l */
        if (Pb_002A70(m, r) != 0) {
            return -1;
        }
        r->a[7] += 0x0Eu;                           /* 0x093E0E lea.l $e(a7), a7 */
        a0 = r->a[0];                               /* 0x093E12 bra.b $93dc8 */
    }

    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x093E14 rts */
    return 0;
}
