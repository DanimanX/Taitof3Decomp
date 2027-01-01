/* ROM 0x09FA5E: if A5+0x30FE == 0, draw sprite from A4->+4->+4 with flip flag from $10(A4) >= 0 via Pb_08A5E2. */
#include "pb_auto.h"

int Pb_09FA5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d0w, d1w, d2w;
    uint8_t d0b;
    int rc;

    if (rd8(m, a5 + 0x30FEu) != 0u) {               /* 0x09FA5E tst.b $30fe(a5) ; 0x09FA62 bne.w $9faa2 */
        r->a[7] += 4u;                              /* 0x09FAA2 rts */
        return 0;
    }

    a0 = rd32(m, a4 + 4u);                          /* 0x09FA66 movea.l $4(a4), a0 */
    a0 = rd32(m, a0 + 4u);                          /* 0x09FA6A movea.l $4(a0), a0 */
    r->a[0] = a0;

    d0b = ((int16_t)rd16(m, a4 + 0x10u) >= 0) ? 0xFFu : 0x00u; /* 0x09FA6E..0x09FA72 tst.w $10(a4) ; spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    d0w = (uint16_t)(0u - (uint16_t)r->d[0]);       /* 0x09FA74 neg.w d0 */
    r->d[0] = set_word(r->d[0], d0w);

    d1w = (uint16_t)(rd16(m, a4 + 8u) - 8u);        /* 0x09FA76 move.w $8(a4), d1 ; 0x09FA7E subq.w #$8, d1 */
    d2w = (uint16_t)(rd16(m, a4 + 0x0Cu) - 0x10u);  /* 0x09FA7A move.w $c(a4), d2 ; 0x09FA80 subi.w #$10, d2 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    push_word(m, r, 0x0007u);                       /* 0x09FA84 move.w #$7, -(a7) */
    push_word(m, r, 0x01A2u);                       /* 0x09FA88 move.w #$1a2, -(a7) */
    push_word(m, r, d0w);                           /* 0x09FA8C move.w d0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09FA8E move.w #$0, -(a7) */
    push_word(m, r, d2w);                           /* 0x09FA92 move.w d2, -(a7) */
    push_word(m, r, d1w);                           /* 0x09FA94 move.w d1, -(a7) */
    push_long(m, r, rd32(m, a0));                   /* 0x09FA96 move.l (a0), -(a7) */
    push_long(m, r, 0x0009FA9Eu);                   /* 0x09FA98 jsr $8a5e2.l */
    if ((rc = Pb_08A5E2(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x09FA9E lea.l $10(a7), a7 */
    r->a[7] += 4u;                                  /* 0x09FAA2 rts */
    return 0;
}
