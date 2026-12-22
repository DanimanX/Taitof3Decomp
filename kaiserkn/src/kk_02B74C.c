/* ROM 0x02B74C: */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02B74C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02B78Au: goto L_02B78A;
    case 0x02B7B2u: goto L_02B7B2;
    default: break;
    }
    CALL(Kk_02ADD8, 0x02ADD8u, 0x02B752u);                           /* 0x02B74C jsr $2add8.l */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                  /* 0x02B752 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0xCu));         /* 0x02B754 addi.w #$c, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                  /* 0x02B758 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 8u));           /* 0x02B75A subq.w #$8, d5 */
L_02B75C:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02B772; /* 0x02B75C tst.b ([$2c, a3], $1) ; 0x02B764 bmi.b $2b772 */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) { r->pc = 0x02AE64u; return 0; } /* 0x02B766 tst.b ([$30, a3], $1) ; 0x02B76E bpl.w $2ae64 */
L_02B772:
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02B778u);                           /* 0x02B772 jsr $2acb4.l */
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) { r->pc = 0x02B71Au; return 0; } /* 0x02B778 cmp.w d5, d0 ; 0x02B77A ble.b $2b71a */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_02B78C;         /* 0x02B77C cmp.w d4, d0 ; 0x02B77E ble.b $2b78c */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02B780 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02B78Au);                           /* 0x02B784 jsr $2a8a2.l */
L_02B78A:
    goto L_02B75C;                                                   /* 0x02B78A bra.b $2b75c */
L_02B78C:
    CALL(Kk_001FFA, 0x001FFAu, 0x02B790u);                           /* 0x02B78C jsr $1ffa.w */
    r->d[0] &= 3u;                                                   /* 0x02B790 andi.l #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x21u));        /* 0x02B796 addi.w #$21, d0 */
    r->d[0] |= 0x40000u;                                             /* 0x02B79A ori.l #$40000, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02B7A0 move.l #$900030, d1 */
    r->d[4] = 0x800048u;                                             /* 0x02B7A6 move.l #$800048, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02B7B2u);                           /* 0x02B7AC jsr $2aab8.l */
L_02B7B2:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02B7B2 bra.w $2ae64 */
}
