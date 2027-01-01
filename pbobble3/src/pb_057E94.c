/* ROM 0x057E94: queue palette entry from table 0x0153CA via Pb_002E7E and ping-pong A4+0x24 by A4+0x26 within [0, *(0x01544E) - 1]. */
#include "pb_auto.h"

int Pb_057E94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, d0;
    uint16_t d0w, d1w;
    int rc;

    a0 = 0x000153CAu;                               /* 0x057E94 lea.l $153ca.l, a0 */
    d0w = rd16(m, a4 + 0x24u);                      /* 0x057E9A move.w $24(a4), d0 */
    d0 = set_word(r->d[0], d0w);
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x057E9E movea.l (a0, d0.w * 4), a0 */

    push_long(m, r, d0);                            /* 0x057EA2 movem.l d0, -(a7) */
    d1w = rd16(m, a4 + 0x22u);                      /* 0x057EA6 move.w $22(a4), d1 */
    d1w = (uint16_t)(d1w + 1u);                     /* 0x057EAA addq.w #$1, d1 */

    push_word(m, r, 0x0010u);                       /* 0x057EAC move.w #$10, -(a7) */
    push_word(m, r, d1w);                           /* 0x057EB0 move.w d1, -(a7) */
    push_long(m, r, a0);                            /* 0x057EB2 move.l a0, -(a7) */
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    push_long(m, r, 0x00057EBAu);                   /* 0x057EB4 jsr $2e7e.l */
    if ((rc = Pb_002E7E(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x057EBA lea.l $8(a7), a7 */

    d0 = rd32(m, r->a[7]);                          /* 0x057EBE movem.l (a7)+, d0 */
    r->a[7] += 4u;

    d0w = (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x26u)); /* 0x057EC2 add.w $26(a4), d0 */
    d0 = set_word(d0, d0w);
    if ((int16_t)d0w < 0) {                         /* 0x057EC6 bpl.b $57ece */
        wr16(m, a4 + 0x26u, (uint16_t)(0u - rd16(m, a4 + 0x26u))); /* 0x057EC8 neg.w $26(a4) */
        d0 = 0u;                                    /* 0x057ECC moveq #$0, d0 */
        d0w = 0u;
    }

    d1w = rd16(m, 0x0001544Eu);                     /* 0x057ECE move.w $1544e.l, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if ((int16_t)d0w >= (int16_t)d1w) {             /* 0x057ED4..0x057ED6 cmp.w d1, d0 ; blt.b $57ee0 */
        wr16(m, a4 + 0x26u, (uint16_t)(0u - rd16(m, a4 + 0x26u))); /* 0x057ED8 neg.w $26(a4) */
        d0w = d1w;                                  /* 0x057EDC move.w d1, d0 */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x057EDE subq.w #$1, d0 */
        d0 = set_word(d0, d0w);
    }

    wr16(m, a4 + 0x24u, d0w);                       /* 0x057EE0 move.w d0, $24(a4) */
    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x057EE4 rts */
    return 0;
}
