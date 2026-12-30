/* ROM 0x0959C6: draw mode-select cursor and arrows for left player using 0x095A8E mask table via 0x0959DC. */
#include "pb_auto.h"

int Pb_0959C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1, d2, d3;
    uint32_t prod;
    int rc;

    r->a[0] = 0x00095A8Eu;                          /* 0x0959C6 lea.l $95a8e(pc), a0 ; bra.w $959dc */

    r->a[1] = 0x00095A94u;                          /* 0x0959DC lea.l $95a94(pc), a1 */
    if (d0 != 0u) {                                 /* 0x0959E0..0x0959E2 tst.w d0 ; beq.b $959ee (no capture reaches it yet, not counted) */
        d1 = rd16(m, a5 - 0x0622u) & 4u;
        r->d[1] = set_word(r->d[1], d1);
        r->a[1] += (uint32_t)(int32_t)(int16_t)d1;
    }

    r->a[2] = 0x00095A9Cu;                          /* 0x0959EE lea.l $95a9c(pc), a2 */
    d1 = rd16(m, a5 - 0x0622u) & 4u;                /* 0x0959F2..0x0959F6 */
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] += (uint32_t)(int32_t)(int16_t)d1;      /* 0x0959FA adda.w d1, a2 */

    d1 = rd16(m, a5 + 0x3038u);                     /* 0x0959FC move.w $3038(a5), d1 */
    d3 = d1;                                        /* 0x095A00 move.w d1, d3 */
    r->d[3] = set_word(r->d[3], d3);
    prod = (uint32_t)d1 * (uint32_t)rd16(m, a5 + 0x3034u); /* 0x095A02 mulu.w $3034(a5), d1 */
    d1 = (uint16_t)((uint16_t)prod + rd16(m, a5 + 0x3030u)); /* 0x095A06 add.w $3030(a5), d1 */
    r->d[1] = (prod & 0xFFFF0000u) | d1;
    d2 = rd16(m, a5 + 0x3032u);                     /* 0x095A0A move.w $3032(a5), d2 */
    d1 = (uint16_t)(d1 - 4u);                       /* 0x095A0E subq.w #$4, d1 */
    r->d[1] = set_word(r->d[1], d1);
    d2 = (uint16_t)(d2 - 0x18u);                    /* 0x095A10 subi.w #$18, d2 */
    r->d[2] = set_word(r->d[2], d2);

    if (d0 == 0u || (rd8(m, a5 - 0x0621u) & 1u) == 0u) { /* 0x095A14..0x095A1E */
        push_word(m, r, 0x01A2u);                   /* 0x095A20 move.w #$1a2, -(a7) */
        push_word(m, r, 0u);                        /* 0x095A24 move.w #$0, -(a7) */
        push_word(m, r, 0u);                        /* 0x095A28 move.w #$0, -(a7) */
        push_word(m, r, d2);                        /* 0x095A2C move.w d2, -(a7) */
        push_word(m, r, d1);                        /* 0x095A2E move.w d1, -(a7) */
        push_long(m, r, rd32(m, r->a[1]));          /* 0x095A30 move.l (a1), -(a7) */
        push_long(m, r, 0x00095A36u);               /* 0x095A32 bsr.w $9499c */
        if ((rc = Pb_09499C(m, r)) < 0) return rc;
        r->a[7] += 0x0Eu;                           /* 0x095A36 lea.l $e(a7), a7 */
    }

    if (d0 == 0u) {                                 /* 0x095A3A..0x095A3C tst.w d0 ; bne.b $95a8c */
        d1 = (uint16_t)(d1 - 8u);                   /* 0x095A3E subq.w #$8, d1 */
        r->d[1] = set_word(r->d[1], d1);
        d2 = (uint16_t)(d2 + 0x40u);                /* 0x095A40 addi.w #$40, d2 */
        r->d[2] = set_word(r->d[2], d2);

        if ((rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d3) & 2u) != 0u) { /* 0x095A44..0x095A4A */
            push_word(m, r, 0x01A2u);               /* 0x095A4C */
            push_word(m, r, 1u);                    /* 0x095A50 */
            push_word(m, r, 0u);                    /* 0x095A54 */
            push_word(m, r, d2);                    /* 0x095A58 */
            push_word(m, r, d1);                    /* 0x095A5A */
            push_long(m, r, rd32(m, r->a[2]));      /* 0x095A5C */
            push_long(m, r, 0x00095A62u);           /* 0x095A5E bsr.w $9499c */
            if ((rc = Pb_09499C(m, r)) < 0) return rc;
            r->a[7] += 0x0Eu;                       /* 0x095A62 lea.l $e(a7), a7 */
        }

        d1 = (uint16_t)(d1 + 0x60u);                /* 0x095A66 addi.w #$60, d1 */
        r->d[1] = set_word(r->d[1], d1);
        if ((rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d3) & 1u) != 0u) { /* 0x095A6A..0x095A70 */
            push_word(m, r, 0x01A2u);               /* 0x095A72 */
            push_word(m, r, 0u);                    /* 0x095A76 */
            push_word(m, r, 0u);                    /* 0x095A7A */
            push_word(m, r, d2);                    /* 0x095A7E */
            push_word(m, r, d1);                    /* 0x095A80 */
            push_long(m, r, rd32(m, r->a[2]));      /* 0x095A82 */
            push_long(m, r, 0x00095A88u);           /* 0x095A84 bsr.w $9499c */
            if ((rc = Pb_09499C(m, r)) < 0) return rc;
            r->a[7] += 0x0Eu;                       /* 0x095A88 lea.l $e(a7), a7 */
        }
    }

    r->a[7] += 4u;                                  /* 0x095A8C rts */
    return 0;
}
