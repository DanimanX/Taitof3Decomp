/* ROM 0x0BC38C: on-screen sector test for the actor at A4; enters the
 * "0x0BC406" state when 0x0049F2 reports the actor is outside the sector,
 * then hands control to the actor's current step through the state thunks.
 *
 *   0BC38C  jsr 0x49F2                  ; D0.w = 0xFFFF / 1 / 0
 *   0BC392  tst.w D0 ; 0BC394 beq.b 0BC3AA
 *   0BC396  l[A4+0x1C] = 0x0BC406       ; next script
 *   0BC39E  A0 = A4+0x34 ; l[A4+0x20] = A0 ; w[A4+0x44] = 0
 *   0BC3AA  jmp 0x3A9A.w                ; A0 = l[A4+0x10] ; jmp (A0)
 *
 * 0x3A9A/0x3AA0/0x3AA6/0x3AAA are the four tail thunks that jump through
 * A4+0x10/+0x14/+0x18/+0x1C, so the dispatch is resolved here before the
 * jump into the already verified 0x3AAC state step. */
#include "ea_auto.h"

int Ea_0BC38C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    push_long(m, r, 0x000BC392u);                   /* 0x0BC38C jsr 0x49F2.l */
    Ea_0049F2(m, r);
    if ((uint16_t)r->d[0] != 0u) {                  /* 0x0BC392 tst.w d0 ; 0x0BC394 beq */
        wr32(m, a4 + 0x001Cu, 0x000BC406u);         /* 0x0BC396 */
        r->a[0] = a4 + 0x0034u;                     /* 0x0BC39E lea $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);             /* 0x0BC3A2 */
        wr16(m, a4 + 0x0044u, 0u);                  /* 0x0BC3A6 clr.w $44(a4) */
    }

    /* 0x0BC3AA jmp 0x3A9A.w */
    a0 = rd32(m, a4 + 0x0010u);                     /* 0x003A9A movea.l $10(a4),a0 */
    for (;;) {
        r->a[0] = a0;
        if (a0 == 0x00003AA0u)                      /* 0x003AA0 movea.l $14(a4),a0 */
            a0 = rd32(m, a4 + 0x0014u);
        else if (a0 == 0x00003AA6u)                 /* 0x003AA6 movea.l $18(a4),a0 */
            a0 = rd32(m, a4 + 0x0018u);
        else if (a0 == 0x00003AAAu)                 /* 0x003AAA movea.l $1c(a4),a0 */
            a0 = rd32(m, a4 + 0x001Cu);
        else if (a0 == 0x00003A9Au)                 /* 0x003A9A movea.l $10(a4),a0 */
            a0 = rd32(m, a4 + 0x0010u);
        else
            break;
    }
    r->a[0] = a0;
    if (a0 == 0x00003AACu) {                        /* 0x003AAC: verified step */
        Ea_003AAC(m, r);
        return 0;
    }
    return -1;                                      /* jmp (A0): handler not decompiled */
}
