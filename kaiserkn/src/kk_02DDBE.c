/* ROM 0x02DDBE: */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02DDBE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02DDEEu: goto L_02DDEE;
    default: break;
    }
L_02DDBE:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02DDD4; /* 0x02DDBE tst.w ([$2c, a3], $1) ; 0x02DDC6 bmi.b $2ddd4 */
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) { r->pc = 0x02D4D8u; return 0; } /* 0x02DDC8 tst.w ([$30, a3], $1) ; 0x02DDD0 bpl.w $2d4d8 */
L_02DDD4:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 1u)));    /* 0x02DDD4 move.b $1(a2), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 3u));            /* 0x02DDD8 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_02DDE2;                       /* 0x02DDDC beq.b $2dde2 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02DDDE clr.w $58(a2) */
L_02DDE2:
    CALL(Kk_02A770, 0x02A770u, 0x02DDE8u);                           /* 0x02DDE2 jsr $2a770.l */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02DDEEu);                           /* 0x02DDE8 jsr $2a8a2.l */
L_02DDEE:
    goto L_02DDBE;                                                   /* 0x02DDEE bra.b $2ddbe */
}
