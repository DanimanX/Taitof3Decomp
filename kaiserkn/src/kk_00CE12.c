/* ROM 0x00CE12: fighter state handler (A2 = fighter, A4 = its animation script): standing hit: voice, sometimes a spark (effect 0x3F) on the hardest one, then the stop shared with 0x00CE36.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00CE12(const f3mem_t *m, f3regs_t *r)
{
    CALL(Kk_00E66C, 0x00E66Cu, 0x00CE16u);                           /* 0x00CE12 jsr $e66c(pc) */
    if (rd16(m, r->a[2] + 0x1Au) != 3u) { r->pc = 0x00CE58u; return Kk_00CE36(m, r); } /* 0x00CE16 cmpi.w #$3, $1a(a2) ; 0x00CE1C bne.b $ce58 */
    CALL(Kk_001FFA, 0x001FFAu, 0x00CE22u);                           /* 0x00CE1E jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));           /* 0x00CE22 andi.w #$1, d0 */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x00CE58u; return Kk_00CE36(m, r); } /* 0x00CE26 beq.b $ce58 */
    push_long(m, r, r->a[2]);                                        /* 0x00CE28 move.l a2, -(a7) */
    push_word(m, r, 0x3Fu);                                          /* 0x00CE2A move.w #$3f, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00CE32u);                           /* 0x00CE2E jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00CE32 addq.l #$6, a7 */
    r->pc = 0x00CE58u; return Kk_00CE36(m, r);                       /* 0x00CE34 bra.b $ce58 */
}
