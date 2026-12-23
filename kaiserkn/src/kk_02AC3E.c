/* ROM 0x02AC3E: unused CPU waits: 0x02AC3E stands still until the opponent leaves the state of D6 bit 29, 0x02AC52 waits D0 frames and returns -1. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* jsr: push the return address and run the callee; when it yields at 0x000A86, stop here:
 * the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02AC3E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02AC46u: goto L_02AC46;
    case 0x02AC52u: goto L_02AC52;
    case 0x02AC60u: goto L_02AC60;
    default: goto L_02AC3E;
    }
L_02AC3E:
    CALL(Kk_02A770, 0x02A770u, 0x02AC42u);                              /* 0x02AC3E jsr $2a770(pc) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02AC46u);                              /* 0x02AC42 jsr $2a8a2(pc) */
L_02AC46:
    wr16(m, r->a[2] + 0x58u, 0u);                                       /* 0x02AC46 clr.w $58(a2) */
    if ((r->d[6] & 0x20000000u) != 0u) goto L_02AC3E;                   /* 0x02AC4A btst.b #$1d, d6 ; 0x02AC4E bne.b $2ac3e */
    return rts(m, r);                                                   /* 0x02AC50 rts */
L_02AC52:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x02AC52 move.w d0, d1 */
    wr16(m, r->a[2] + 0x58u, 0u);                                       /* 0x02AC54 clr.w $58(a2) */
L_02AC58:
    CALL(Kk_02A770, 0x02A770u, 0x02AC5Cu);                              /* 0x02AC58 jsr $2a770(pc) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02AC60u);                              /* 0x02AC5C jsr $2a8a2(pc) */
L_02AC60:
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x02AC60 subq.w #$1, d1 */
    if ((uint16_t)r->d[1] != 0u) goto L_02AC58;                         /* 0x02AC62 bne.b $2ac58 */
    return leave(r, 0x02A516u);                                         /* 0x02AC64 bra.w $2a516 */
}
