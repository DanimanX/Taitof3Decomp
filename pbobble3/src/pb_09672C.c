/* ROM 0x09672C: initialize stage palette/level state, clear round counters, and load player/stage config via 0x096A20. */
#include "pb_auto.h"

/* ROM 0x096A20: map 0x41F85E and 0x41F77E to A5+0x308A and A5+0x3070 via lookup tables. */
static int sub_096A20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = 0u;                           /* 0x096A20 moveq #$0, d0 */
    uint32_t d1 = 0u;

    d0 = (d0 & 0xFFFFFF00u) | rd8(m, 0x0041F85Eu); /* 0x096A22 move.b $41f85e.l, d0 */
    wr8(m, a5 + 0x308Au, rd8(m, 0x00096A40u + (uint32_t)(int32_t)(int16_t)d0)); /* 0x096A28 */
    d0 = set_word(d0, rd16(m, 0x0041F77Eu));    /* 0x096A2E move.w $41f77e.l, d0 */
    d1 = 0u;                                    /* 0x096A34 moveq #$0, d1 */
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, 0x00096A45u + (uint32_t)(int32_t)(int16_t)d0); /* 0x096A36 */
    wr16(m, a5 + 0x3070u, (uint16_t)d1);        /* 0x096A3A move.w d1, $3070(a5) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                              /* 0x096A3E rts */
    return 0;
}

int Pb_09672C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x00096732u);               /* 0x09672C jsr $96154.l */
    if ((rc = Pb_096154(m, r)) < 0) {
        return rc;
    }

    wr16(m, a5 + 0x3084u, 0u);                  /* 0x096732 clr.w $3084(a5) */
    wr8(m, a5 + 0x308Du, 0u);                   /* 0x096736 sf.b $308d(a5) */

    push_long(m, r, 0x0009673Eu);               /* 0x09673A bsr.w $96a20 */
    if ((rc = sub_096A20(m, r)) < 0) {
        return rc;
    }

    /* 0x09673E tst.w $41f77e.l ; 0x096744 smi.b $30c9(a5) */
    wr8(m, a5 + 0x30C9u, ((int16_t)rd16(m, 0x0041F77Eu) < 0) ? 0xFFu : 0x00u);
    r->a[7] += 4u;                              /* 0x096748 rts */
    return 0;
}
