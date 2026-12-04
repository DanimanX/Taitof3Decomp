/* ROM 0x01761A: chunk entry, not an instruction boundary of the surrounding
 * routine. 0x017618/0x01761A are a 2-word constant table (0x0100, 0x0200)
 * read PC-relatively by `move.w $40(a16,d0.w*2),...` at 0x0175D8 (base
 * 0x01761A + d0.w*2, d0 = seq.b ext.w = 0/-1). The real function prologue is
 * `movem.l d0-d1/a0,-(a7)` (48E7 C080) at 0x01761C; entered at 0x01761A the
 * CPU takes that 0x48E7 word as the (full-word) immediate of `andi.b`, skips
 * the prologue, and the tail's `movem.l (a7)+,d0-d1/a0` therefore pops the
 * caller's frame, leaving SP at entry+16 (3 longs + the rts long).
 * Effect: re-seed both player objects (A5-0x36B8, 0x80 apart) +6 (x high
 * word) and +0xA (y high word) from the word table at 0x017860:
 * (x,y) = (0x0020,0x00D4) and (0x0120,0x00D4).
 * Translated exactly as the bytes decode from 0x01761A:
 *   0x01761A 0200 48E7 andi.b #$e7,d0
 *   0x01761E c080      and.l d0,d0     (flags only)
 *   0x017620 41ed c948 lea -$36b8(a5),a0
 *   0x017624 7001      moveq #1,d0
 *   0x017626 7200      moveq #0,d1
 *   0x017628 317b 1520 0236 0006 move.w $236(a16,d1.w*4),$6(a0)
 *   0x017630 317b 1520 0230 000a move.w $230(a16,d1.w*4),$a(a0)
 *   0x017638 d0fc 0080 adda.w #$80,a0
 *   0x01763c 5281      addq.l #1,d1
 *   0x01763e 51c8 ffe8 dbra d0,$17628
 *   0x017642 4cdf 0103 movem.l (a7)+,d0-d1/a0
 *   0x017646 4e75      rts
 * The full-format extension word 0x1520 is index D1.w * 4 with a word base
 * displacement: EA = (addr of the ext word) + d16 + D1.w*4, i.e. 0x01762A +
 * 0x236 = 0x017860 for x and 0x017632 + 0x230 = 0x017862 for y. */
#include "bb_auto.h"

int Bb_01761A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t a0;
    uint16_t cnt, d1;

    /* 0x01761A andi.b #$e7,d0 (opcode 0x0200, immediate word 0x48E7: byte) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((uint32_t)r->d[0] & 0xE7u);
    /* 0x01761E and.l d0,d0: N/Z from D0, value unchanged */

    a0 = a5 - 0x36B8u;                          /* 0x017620 lea -$36b8(a5),a0 */
    r->d[0] = 1u;                               /* 0x017624 moveq #1,d0 */
    cnt = 1;
    d1 = 0;                                     /* 0x017626 moveq #0,d1 */
    for (;;) {
        /* 0x017628 move.w $236(a16,d1.w*4),$6(a0) */
        wr16(m, a0 + 6u, rd16(m, 0x017860u + (uint32_t)(int32_t)(int16_t)d1 * 4u));
        /* 0x017630 move.w $230(a16,d1.w*4),$a(a0) */
        wr16(m, a0 + 0xAu, rd16(m, 0x017862u + (uint32_t)(int32_t)(int16_t)d1 * 4u));
        a0 += 0x80u;                            /* 0x017638 adda.w #$80,a0 */
        d1 = (uint16_t)(d1 + 1u);               /* 0x01763C addq.l #1,d1 */
        cnt = (uint16_t)(cnt - 1u);             /* 0x01763E dbra d0,$17628 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | cnt;
        if (cnt == 0xFFFFu)
            break;
    }

    /* 0x017642 movem.l (a7)+,d0-d1/a0: pops the frame the skipped prologue
     * at 0x01761C would have pushed (D0, D1, A0 in that order). */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    a0 = rd32(m, sp + 8u);
    r->a[0] = a0;
    r->a[7] = sp + 16u;                         /* 0x017646 rts (SP+12 -> PC) */
    return 0;
}
