/* ROM 0x02C916: projectile-watch loop; if either projectile slot has bit 7 at +1 set, clear A2+0x58 when (A2+1)&3 != 0, call Kk_02A770, and yield via 0x02A8A2 -> 0x000A86; else exit to 0x02C068. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C916(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02C946u: goto L_02C946;
    default: break;
    }
L_02C916:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02C92C; /* 0x02C916 tst.w ([$2c, a3], $1) ; 0x02C91E bmi.b $2c92c */
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) { r->pc = 0x02C068u; return 0; } /* 0x02C920 tst.w ([$30, a3], $1) ; 0x02C928 bpl.w $2c068 */
L_02C92C:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 1u)));    /* 0x02C92C move.b $1(a2), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 3u));            /* 0x02C930 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_02C93A;                       /* 0x02C934 beq.b $2c93a */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02C936 clr.w $58(a2) */
L_02C93A:
    CALL(Kk_02A770, 0x02A770u, 0x02C940u);                           /* 0x02C93A jsr $2a770.l */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02C946u);                           /* 0x02C940 jsr $2a8a2.l */
L_02C946:
    goto L_02C916;                                                   /* 0x02C946 bra.b $2c916 */
}
