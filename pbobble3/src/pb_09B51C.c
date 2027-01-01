/* ROM 0x09B51C: cycle palette frame A4+0x2A (0..14) every 3 ticks from 0x09B588 via Pb_09B55E until A5-0x3F6 >= 4, then clear task slot (A6). */
#include "pb_auto.h"

int Pb_09B51C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t t28;
    int rc;

    t28 = (uint16_t)(rd16(m, a4 + 0x28u) - 1u);     /* 0x09B51C subq.w #$1, $28(a4) */
    wr16(m, a4 + 0x28u, t28);
    if ((int16_t)t28 < 0) {                         /* 0x09B520 bpl.b $9b552 */
        uint16_t t2a;

        wr16(m, a4 + 0x28u, 0x0002u);               /* 0x09B522 move.w #$2, $28(a4) */
        t2a = (uint16_t)(rd16(m, a4 + 0x2Au) + 1u); /* 0x09B528 addq.w #$1, $2a(a4) */
        wr16(m, a4 + 0x2Au, t2a);
        if ((int16_t)t2a >= 0x000F) {               /* 0x09B52C..0x09B532 cmpi.w #$f, $2a(a4) ; blt.b $9b538 */
            wr16(m, a4 + 0x2Au, 0u);                /* 0x09B534 clr.w $2a(a4) */
        }

        r->a[0] = 0x0009B588u;                      /* 0x09B538 lea.l $9b588.l, a0 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x2Au)); /* 0x09B53E move.w $2a(a4), d0 */
        r->d[1] = set_word(r->d[1], 0x000Fu);       /* 0x09B542 move.w #$f, d1 */
        r->d[2] = set_word(r->d[2], 0x01A6u);       /* 0x09B546 move.w #$1a6, d2 */
        r->d[3] = set_word(r->d[3], 0x0001u);       /* 0x09B54A move.w #$1, d3 */
        push_long(m, r, 0x0009B552u);               /* 0x09B54E bsr.w $9b55e */
        if ((rc = Pb_09B55E(m, r)) < 0) {
            return rc;
        }
    }

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 0x0004) {  /* 0x09B552..0x09B558 cmpi.w #$4, -$3f6(a5) ; blt.b $9b514 */
        wr32(m, r->a[6], 0x0009B51Cu);              /* $9b514: keep state at $9b51c and return */
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, r->a[6], 0u);                           /* 0x09B55A clr.l (a6) */
    r->a[7] += 4u;                                  /* 0x09B55C rts */
    return 0;
}
