/* ROM 0x02EEC6: update fighter AI guard/facing via Kk_02A770 unless A2+0x67 is 0xFF/0xF7/0xFB, decrement A2+0x11E if non-zero, and return unless A2+0 >= 0 and A5+0x139A != 0 (yield loop via 0x000A86). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02EEC6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02EF06u: goto L_02EF06;
    default: break;
    }
    if (rd8(m, r->a[2] + 0x67u) == 0xFFu) goto L_02EEE4;             /* 0x02EEC6 cmpi.b #$ff, $67(a2) ; 0x02EECC beq.b $2eee4 */
    if (rd8(m, r->a[2] + 0x67u) == 0xF7u) goto L_02EEE4;             /* 0x02EECE cmpi.b #$f7, $67(a2) ; 0x02EED4 beq.b $2eee4 */
    if (rd8(m, r->a[2] + 0x67u) == 0xFBu) goto L_02EEE4;             /* 0x02EED6 cmpi.b #$fb, $67(a2) ; 0x02EEDC beq.b $2eee4 */
    CALL(Kk_02A770, 0x02A770u, 0x02EEE4u);                           /* 0x02EEDE jsr $2a770.l */
L_02EEE4:
    if (rd16(m, r->a[2] + 0x11Eu) == 0u) goto L_02EEEE;              /* 0x02EEE4 tst.w $11e(a2) ; 0x02EEE8 beq.b $2eeee */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, r->a[2] + 0x11Eu) - 1u);       /* 0x02EEEA subq.w #$1, $11e(a2) */
L_02EEEE:
    if ((int8_t)rd8(m, r->a[2]) < 0) goto L_02EF0A;                  /* 0x02EEEE tst.b $0(a2) ; 0x02EEF2 bmi.b $2ef0a */
    if (rd8(m, r->a[5] + 0x139Au) == 0u) goto L_02EF0A;              /* 0x02EEF4 tst.b $139a(a5) ; 0x02EEF8 beq.b $2ef0a */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02EEFA clr.w $58(a2) */
L_02EEFE:
    push_word(m, r, 1u);                                             /* 0x02EEFE move.w #$1, -(a7) */
    push_long(m, r, 0x02EF06u);                                      /* 0x02EF02 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_02EF06:
    r->a[7] += 2u;                                                   /* 0x02EF06 addq.l #$2, a7 */
    goto L_02EEFE;                                                   /* 0x02EF08 bra.b $2eefe */
L_02EF0A:
    r->pc = rd32(m, r->a[7]);                                        /* 0x02EF0A rts */
    r->a[7] += 4u;
    return 0;
}
