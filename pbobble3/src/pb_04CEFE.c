/* ROM 0x04CEFE: select table entry pointer in A0 from 0x12236A/0x12238E by index D0/D1 (or 0x12EA92 if D0.w == 0). */
#include "pb_auto.h"

int Pb_04CEFE(const f3mem_t *m, f3regs_t *r)
{
    int16_t d0w = (int16_t)r->d[0];
    int16_t d1w = (int16_t)r->d[1];
    uint32_t a0;

    if (d0w == 0) {                                 /* 0x04CEFE..0x04CF00 tst.w d0 ; beq.b $4cf1e */
        a0 = 0x0012EA92u;                           /* 0x04CF1E movea.l #$12ea92, a0 */
    } else {
        if (d0w < 0) {                              /* 0x04CF02 bpl.b $4cf06 */
            d0w = d1w;                              /* 0x04CF04 move.w d1, d0 */
            r->d[0] = set_word(r->d[0], (uint16_t)d0w);
        }
        a0 = 0x0012236Au;                           /* 0x04CF06 lea.l $12236a.l, a0 */
        if (d0w == d1w) {                           /* 0x04CF0C..0x04CF0E cmp.w d1, d0 ; bne.b $4cf16 */
            a0 = 0x0012238Eu;                       /* 0x04CF10 lea.l $12238e.l, a0 */
        }
        d0w = (int16_t)(d0w - 1);                   /* 0x04CF16 subq.w #$1, d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)d0w);
        a0 = rd32(m, a0 + (uint32_t)((int32_t)d0w * 4)); /* 0x04CF18 movea.l (a0, d0.w * 4), a0 */
    }

    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x04CF24 rts */
    return 0;
}
