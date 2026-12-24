/* ROM 0x0022A0: print the string after the jsr as words, one map row (0x80 bytes) per character, and return after it. Nothing known calls it.
 * Entries: 0x0022A0, 0x0022AE (unused branch to the end of the routine, exit r->pc = 0x0022BC) */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint32_t b) { return (reg & 0xFFFFFF00u) | (b & 0xFFu); }

int Kk_0022A0(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0022BCu) {
        const uint32_t next = (r->a[1] + 1u) & ~1u;                  /* 0x0022BC exg d6, a1 ; 0x0022BE addq.l #$1, d6 ; 0x0022C0 bclr.b #$0, d6 */

        wr32(m, r->a[7], next);                                      /* 0x0022C4 move.l d6, (a7) */
        r->a[1] = next;                                              /* 0x0022C6 exg d6, a1 */
        r->pc = next;                                                /* 0x0022C8 rts */
        r->a[7] += 4u;
        return 0;
    }
    if (r->pc == 0x0022AEu) {
        r->pc = 0x0022BCu;                                           /* 0x0022AE bra.w $22bc */
        return 0;
    }
    r->a[1] = rd32(m, r->a[7]);                                      /* 0x0022A0 movea.l (a7), a1 */
    for (;;) {
        r->d[6] = set_byte(r->d[6], rd8(m, r->a[1]));                /* 0x0022A2 move.b (a1)+, d6 */
        r->a[1] += 1u;
        if ((uint8_t)r->d[6] == 0u) break;                           /* 0x0022A4 beq.b $22bc */
        wr16(m, r->a[0], (uint16_t)r->d[6]);                         /* 0x0022A6 move.w d6, (a0) */
        r->a[0] += 0x80u;                                            /* 0x0022A8 adda.w #$80, a0 ; 0x0022AC bra.b $22a2 */
    }
    r->pc = 0x0022BCu;
    return 0;
}
