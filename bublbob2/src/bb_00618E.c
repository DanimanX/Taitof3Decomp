/* ROM 0x00618E: one 2-digit counter display (case 8 of the 0x00606A
 * dispatcher): render the word at SP+0x12 into the two digit records at
 * 0x4052E8 with the glyph table at 0x00620C, then restore d0-d1/a0 from the
 * caller's frame and return.
 *
 *   00618E  moveq #0,d1 ; move.w $12(a7),d1
 *   006194  push 0x4052E8 (dest), 0x620C (glyphs), word 2 (digits), d1, word 0
 *   0061AA  bsr.w 0x0062D4 ; adda.w #$10,a7
 *   0061B2  movem.l (a7)+,d0-d1/a0 ; rts
 *
 * Entered from the 0x00606A jump table, so the movem at 0x0061B2 pops the
 * frame 0x00606A pushed; entered directly it pops whatever is above SP.
 *
 * Fixed (full-register check): the capture's post state is taken at the rts
 * 0x0061B6, so the return-address pop is NOT part of the pair (SP ends +12).
 * Round 2: d1 = the SP+0x12 word (moveq/w) is also kept in the register, so
 * the callee 0x0062D4 saves that value (stack byte at SP-0x2d). */
#include "bb_auto.h"

int Bb_00618E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t val = rd16(m, r->a[7] + 0x12u);    /* 0x00618E-0x006192 */
    r->d[1] = val;                              /* 0x00618E moveq #0,d1 ; move.w $12(a7),d1 */

    r->a[7] -= 4u; wr32(m, r->a[7], 0x004052E8u); /* 0x006194 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0x0000620Cu); /* 0x00619A */
    r->a[7] -= 2u; wr16(m, r->a[7], 2u);          /* 0x0061A0 */
    r->a[7] -= 4u; wr32(m, r->a[7], val);         /* 0x0061A4 */
    r->a[7] -= 2u; wr16(m, r->a[7], 0u);          /* 0x0061A6 */
    push_long(m, r, 0x0061AEu);                   /* 0x0061AA bsr.w 0062D4 */
    Bb_0062D4_draw(m, r);
    r->a[7] += 16u;                               /* 0x0061AE adda.w #$10,a7 */

    r->d[0] = rd32(m, r->a[7]);                   /* 0x0061B2 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0x0061B6 rts: the capture's post state is taken at the rts itself, so the
     * return-address pop is not part of the pair. */
    return 0;
}
