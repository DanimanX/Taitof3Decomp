/* ROM 0x09CB54: negate D0.w flip flag, offset object A4 coords (-8, -16), and queue sprite (A0) via Pb_08A5E2. */
#include "pb_auto.h"

int Pb_09CB54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w = (uint16_t)(-(int16_t)(uint16_t)r->d[0]); /* 0x09CB54 neg.w d0 */
    uint16_t d1w = (uint16_t)(rd16(m, a4 + 0x08u) - 8u);     /* 0x09CB56..0x09CB5E move.w $8(a4), d1 ; subq.w #$8, d1 */
    uint16_t d2w = (uint16_t)(rd16(m, a4 + 0x0Cu) - 0x10u); /* 0x09CB5A..0x09CB60 move.w $c(a4), d2 ; subi.w #$10, d2 */
    int rc;

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    push_word(m, r, 0x0001u);                       /* 0x09CB64 move.w #$1, -(a7) */
    push_word(m, r, 0x01A2u);                       /* 0x09CB68 move.w #$1a2, -(a7) */
    push_word(m, r, d0w);                           /* 0x09CB6C move.w d0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09CB6E move.w #$0, -(a7) */
    push_word(m, r, d2w);                           /* 0x09CB72 move.w d2, -(a7) */
    push_word(m, r, d1w);                           /* 0x09CB74 move.w d1, -(a7) */
    push_long(m, r, rd32(m, r->a[0]));              /* 0x09CB76 move.l (a0), -(a7) */

    push_long(m, r, 0x0009CB7Eu);                   /* 0x09CB78 jsr $8a5e2.l */
    rc = Pb_08A5E2(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 0x10u;                               /* 0x09CB7E lea.l $10(a7), a7 */
    r->a[7] += 4u;                                  /* 0x09CB82 rts */
    return 0;
}
