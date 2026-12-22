/* ROM 0x02FF5E: check AI active low bits, approach within 0xA0 via Kk_02AC20, roll PRNG & 7, and exit to 0x02FDDE or yield via 0x030100. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02FF5E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02FF7Au: goto L_02FF7A;
    case 0x02FF8Eu: goto L_02FF8E;
    default: break;
    }
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 1u)));    /* 0x02FF5E move.b $1(a2), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 3u));            /* 0x02FF62 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) { r->pc = 0x02FDDEu; return 0; }     /* 0x02FF66 bne.w $2fdde */
    r->d[0] = set_word(r->d[0], 0x3Cu);                              /* 0x02FF6A move.w #$3c, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02FF6E swap d0 */
    r->d[0] = set_word(r->d[0], 0xA0u);                              /* 0x02FF70 move.w #$a0, d0 */
    CALL(Kk_02AC20, 0x02AC20u, 0x02FF7Au);                           /* 0x02FF74 jsr $2ac20.l */
L_02FF7A:
    if (r->d[0] == 0u) { r->pc = 0x02FDDEu; return 0; }              /* 0x02FF7A beq.w $2fdde */
L_02FF7E:
    CALL(Kk_001FFA, 0x001FFAu, 0x02FF82u);                           /* 0x02FF7E jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));           /* 0x02FF82 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) { r->pc = 0x02FDDEu; return 0; }    /* 0x02FF86 bne.w $2fdde */
    CALL(Kk_030100, 0x030100u, 0x02FF8Eu);                           /* 0x02FF8A jsr $30100(pc) */
L_02FF8E:
    goto L_02FF7E;                                                   /* 0x02FF8E bra.b $2ff7e */
}
