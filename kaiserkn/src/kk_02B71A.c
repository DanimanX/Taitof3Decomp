/* ROM 0x02B71A: */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02B71A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02B74Au: goto L_02B74A;
    default: break;
    }
L_02B71A:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02B730; /* 0x02B71A tst.w ([$2c, a3], $1) ; 0x02B722 bmi.b $2b730 */
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) { r->pc = 0x02AE64u; return 0; } /* 0x02B724 tst.w ([$30, a3], $1) ; 0x02B72C bpl.w $2ae64 */
L_02B730:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 1u)));    /* 0x02B730 move.b $1(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02B734 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02B73E;                      /* 0x02B738 beq.b $2b73e */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02B73A clr.w $58(a2) */
L_02B73E:
    CALL(Kk_02A770, 0x02A770u, 0x02B744u);                           /* 0x02B73E jsr $2a770.l */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02B74Au);                           /* 0x02B744 jsr $2a8a2.l */
L_02B74A:
    goto L_02B71A;                                                   /* 0x02B74A bra.b $2b71a */
}
