/* ROM 0x09CA78: update horizontal-bouncing object A4, draw sprite via 0x09CB3E, and switch state to 0x09CB0A when past player threshold. */
#include "pb_auto.h"

/* ROM 0x09CB3E: draw object A4 sprite with 0x08A5E2 unless suppressed by A5+0x30FE. */
static int sub_09CB3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int rc;

    if (rd8(m, a5 + 0x30FEu) == 0u) {               /* 0x09CB3E..0x09CB42 tst.b $30fe(a5) ; bne.w $9cb82 */
        uint32_t a0 = rd32(m, a4 + 0x04u);          /* 0x09CB46 movea.l $4(a4), a0 */
        uint8_t spl_b;
        uint16_t d0w, d1w, d2w;

        a0 = rd32(m, a0 + 0x04u);                   /* 0x09CB4A movea.l $4(a0), a0 */
        r->a[0] = a0;

        spl_b = ((int16_t)rd16(m, a4 + 0x10u) >= 0) ? 0xFFu : 0x00u; /* 0x09CB4E..0x09CB52 tst.w $10(a4) ; spl.b d0 */
        d0w = (uint16_t)(-(int16_t)(uint16_t)((r->d[0] & 0xFF00u) | spl_b)); /* 0x09CB54 neg.w d0 */
        r->d[0] = set_word(r->d[0], d0w);

        d1w = (uint16_t)(rd16(m, a4 + 0x08u) - 8u); /* 0x09CB56..0x09CB5E */
        d2w = (uint16_t)(rd16(m, a4 + 0x0Cu) - 16u); /* 0x09CB5A..0x09CB60 */
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);

        push_word(m, r, 0x0001u);                   /* 0x09CB64 move.w #$1, -(a7) */
        push_word(m, r, 0x01A2u);                   /* 0x09CB68 move.w #$1a2, -(a7) */
        push_word(m, r, d0w);                       /* 0x09CB6C move.w d0, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09CB6E move.w #$0, -(a7) */
        push_word(m, r, d2w);                       /* 0x09CB72 move.w d2, -(a7) */
        push_word(m, r, d1w);                       /* 0x09CB74 move.w d1, -(a7) */
        push_long(m, r, rd32(m, a0));               /* 0x09CB76 move.l (a0), -(a7) */
        push_long(m, r, 0x0009CB7Eu);               /* 0x09CB78 jsr $8a5e2.l */
        if ((rc = Pb_08A5E2(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 16u;                             /* 0x09CB7E lea.l $10(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x09CB82 rts */
    return 0;
}

int Pb_09CA78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;
    int16_t lo, hi;
    uint8_t flag;
    int rc;

    d0w = rd16(m, a4 + 0x08u);                      /* 0x09CA78 move.w $8(a4), d0 */
    d1w = rd16(m, a4 + 0x10u);                      /* 0x09CA7C move.w $10(a4), d1 */
    d0w = (uint16_t)(d0w + d1w);                    /* 0x09CA80 add.w d1, d0 */

    lo = (int16_t)rd16(m, 0x0009CB94u);             /* 0x09CA82 cmp2.w $9cb94.l, d0 */
    hi = (int16_t)rd16(m, 0x0009CB96u);
    if ((int16_t)d0w < lo || (int16_t)d0w > hi) {   /* 0x09CA8A bcc.w $9ca96 */
        d1w = (uint16_t)(-(int16_t)d1w);            /* 0x09CA8E neg.w d1 */
        d0w = (uint16_t)(d0w + d1w);                /* 0x09CA90 add.w d1, d0 */
        wr16(m, a4 + 0x10u, d1w);                   /* 0x09CA92 move.w d1, $10(a4) */
    }
    wr16(m, a4 + 0x08u, d0w);                       /* 0x09CA96 move.w d0, $8(a4) */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    push_long(m, r, a4);                            /* 0x09CA9A move.l a4, -(a7) */
    push_long(m, r, 0x0009CAA2u);                   /* 0x09CA9C jsr $8a436.l */
    if ((rc = Pb_08A436(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x09CAA2 addq.w #$4, a7 */

    push_long(m, r, 0x0009CAA8u);                   /* 0x09CAA4 bsr.w $9cb3e */
    if ((rc = sub_09CB3E(m, r)) < 0) {
        return rc;
    }

    flag = 0u;                                      /* 0x09CAA8 moveq #$0, d1 */
    r->d[1] = 0u;
    if (rd16(m, a5 + 0x30FAu) == 0u) {              /* 0x09CAAA..0x09CAAE tst.w $30fa(a5) ; bne.b $9caca */
        d0w = rd16(m, a4 + 0x0Cu);                  /* 0x09CAB0 move.w $c(a4), d0 */
        if ((int16_t)d0w >= (int16_t)rd16(m, a5 + 0x3102u)) { /* 0x09CAB4..0x09CAB8 */
            d0w = (uint16_t)(rd16(m, a4 + 0x08u) + 0x0020u); /* 0x09CABA..0x09CABE */
            if ((int16_t)d0w >= (int16_t)rd16(m, a5 + 0x3100u)) { /* 0x09CAC2..0x09CAC6 sge.b d1 */
                flag = 0xFFu;
            }
        }
    } else {
        d0w = rd16(m, a4 + 0x0Cu);                  /* 0x09CACA move.w $c(a4), d0 */
        if ((int16_t)d0w >= (int16_t)rd16(m, a5 + 0x3102u)) { /* 0x09CACE..0x09CAD2 */
            d0w = (uint16_t)(rd16(m, a4 + 0x08u) - 0x0020u); /* 0x09CAD4..0x09CAD8 */
            if ((int16_t)d0w <= (int16_t)rd16(m, a5 + 0x3100u)) { /* 0x09CADC..0x09CAE0 sle.b d1 */
                flag = 0xFFu;
            }
        }
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | flag;

    if (flag == 0u) {                               /* 0x09CAE2..0x09CAE4 tst.b d1 ; beq.b $9ca70 */
        wr32(m, r->a[6], 0x0009CA78u);              /* 0x09CA70 move.l #$9ca78, (a6) */
        r->a[7] += 4u;                              /* 0x09CA76 rts */
        return 0;
    }

    wr32(m, a4 + 0x14u, 0xFFFE8000u);               /* 0x09CAE6 move.l #$fffe8000, $14(a4) */
    wr16(m, a4 + 0x0Eu, 0x0000u);                   /* 0x09CAEE clr.w $e(a4) */
    push_long(m, r, a4);                            /* 0x09CAF2 move.l a4, -(a7) */
    push_long(m, r, 0x0009CC40u);                   /* 0x09CAF4 move.l #$9cc40, -(a7) */
    push_long(m, r, 0x0009CB00u);                   /* 0x09CAFA jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x09CB00 addq.w #$8, a7 */
    wr32(m, r->a[6], 0x0009CB0Au);                  /* 0x09CB02 move.l #$9cb0a, (a6) */
    r->a[7] += 4u;                                  /* 0x09CB08 rts */
    return 0;
}
