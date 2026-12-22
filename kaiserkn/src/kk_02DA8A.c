/* ROM 0x02DA8A: update fighter status byte via Kk_02A770 and decrement timer A2+0x11E. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02DA8A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02DACAu: goto L_02DACA;
    default: break;
    }
    if (rd8(m, r->a[2] + 0x67u) == 0xFFu) goto L_02DAA8;             /* 0x02DA8A cmpi.b #$ff, $67(a2) ; 0x02DA90 beq.b $2daa8 */
    if (rd8(m, r->a[2] + 0x67u) == 0xF7u) goto L_02DAA8;             /* 0x02DA92 cmpi.b #$f7, $67(a2) ; 0x02DA98 beq.b $2daa8 */
    if (rd8(m, r->a[2] + 0x67u) == 0xFBu) goto L_02DAA8;             /* 0x02DA9A cmpi.b #$fb, $67(a2) ; 0x02DAA0 beq.b $2daa8 */
    CALL(Kk_02A770, 0x02A770u, 0x02DAA8u);                           /* 0x02DAA2 jsr $2a770.l */
L_02DAA8:
    if (rd16(m, r->a[2] + 0x11Eu) == 0u) goto L_02DAB2;              /* 0x02DAA8 tst.w $11e(a2) ; 0x02DAAC beq.b $2dab2 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, r->a[2] + 0x11Eu) - 1u);       /* 0x02DAAE subq.w #$1, $11e(a2) */
L_02DAB2:
    if ((int8_t)rd8(m, r->a[2]) < 0) goto L_02DACE;                  /* 0x02DAB2 tst.b $0(a2) ; 0x02DAB6 bmi.b $2dace */
    if (rd8(m, r->a[5] + 0x139Au) == 0u) goto L_02DACE;              /* 0x02DAB8 tst.b $139a(a5) ; 0x02DABC beq.b $2dace */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02DABE clr.w $58(a2) */
L_02DAC2:
    push_word(m, r, 1u);                                             /* 0x02DAC2 move.w #$1, -(a7) */
    push_long(m, r, 0x02DACAu);                                      /* 0x02DAC6 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_02DACA:
    r->a[7] += 2u;                                                   /* 0x02DACA addq.l #$2, a7 */
    goto L_02DAC2;                                                   /* 0x02DACC bra.b $2dac2 */
L_02DACE:
    r->pc = rd32(m, r->a[7]);                                        /* 0x02DACE rts */
    r->a[7] += 4u;
    return 0;
}
