/* ROM 0x02C5A8: update fighter status byte via Kk_02A770 and decrement timer A2+0x11E. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C5A8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02C5E8u: goto L_02C5E8;
    default: break;
    }
    if (rd8(m, r->a[2] + 0x67u) == 0xFFu) goto L_02C5C6;             /* 0x02C5A8 cmpi.b #$ff, $67(a2) ; 0x02C5AE beq.b $2c5c6 */
    if (rd8(m, r->a[2] + 0x67u) == 0xF7u) goto L_02C5C6;             /* 0x02C5B0 cmpi.b #$f7, $67(a2) ; 0x02C5B6 beq.b $2c5c6 */
    if (rd8(m, r->a[2] + 0x67u) == 0xFBu) goto L_02C5C6;             /* 0x02C5B8 cmpi.b #$fb, $67(a2) ; 0x02C5BE beq.b $2c5c6 */
    CALL(Kk_02A770, 0x02A770u, 0x02C5C6u);                           /* 0x02C5C0 jsr $2a770.l */
L_02C5C6:
    if (rd16(m, r->a[2] + 0x11Eu) == 0u) goto L_02C5D0;              /* 0x02C5C6 tst.w $11e(a2) ; 0x02C5CA beq.b $2c5d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, r->a[2] + 0x11Eu) - 1u);       /* 0x02C5CC subq.w #$1, $11e(a2) */
L_02C5D0:
    if ((int8_t)rd8(m, r->a[2]) < 0) goto L_02C5EC;                  /* 0x02C5D0 tst.b $0(a2) ; 0x02C5D4 bmi.b $2c5ec */
    if (rd8(m, r->a[5] + 0x139Au) == 0u) goto L_02C5EC;              /* 0x02C5D6 tst.b $139a(a5) ; 0x02C5DA beq.b $2c5ec */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02C5DC clr.w $58(a2) */
L_02C5E0:
    push_word(m, r, 1u);                                             /* 0x02C5E0 move.w #$1, -(a7) */
    push_long(m, r, 0x02C5E8u);                                      /* 0x02C5E4 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_02C5E8:
    r->a[7] += 2u;                                                   /* 0x02C5E8 addq.l #$2, a7 */
    goto L_02C5E0;                                                   /* 0x02C5EA bra.b $2c5e0 */
L_02C5EC:
    r->pc = rd32(m, r->a[7]);                                        /* 0x02C5EC rts */
    r->a[7] += 4u;
    return 0;
}
