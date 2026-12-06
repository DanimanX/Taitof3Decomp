/* ROM 0x0061B8: drafted by Strata (scripts/strata_game.py), bit-exact on its capture. */
/* ROM 0x000061B8: one 2-digit counter display (case of the 0x00606A dispatcher):
 * render the word at SP+0x12 into the two digit records at 0x004052FE with the
 * glyph table at 0x00006284, then restore d0-d1/a0 from the caller's frame.
 *
 *   0061B8  moveq #0,d1 ; move.w $12(a7),d1
 *           push 0x004052FE (dest), 0x00006284 (glyphs), word 2 (digits), d1, word 0
 *           bsr.w 0x0062D4 ; adda.w #$10,a7 ; movem.l (a7)+,d0-d1/a0 ; rts
 *
 * Entered from the 0x00606A jump table, so the movem pops the frame 0x00606A
 * pushed; entered directly it pops whatever is above SP. */
#include "bb_auto.h"

int Bb_0061B8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t val = rd16(m, r->a[7] + 0x12u);    /* 0x0061B8 */

    r->d[1] = val;                              /* 0x0061B8 moveq #0,d1 ; 0x0061BA move.w $12(a7),d1 */

    r->a[7] -= 4u; wr32(m, r->a[7], 0x004052FE);    /* dest */
    r->a[7] -= 4u; wr32(m, r->a[7], 0x00006284);    /* glyph table */
    r->a[7] -= 2u; wr16(m, r->a[7], 2u);        /* 2 digits */
    r->a[7] -= 4u; wr32(m, r->a[7], val);       /* value */
    r->a[7] -= 2u; wr16(m, r->a[7], 0u);        /* attribute */
    push_long(m, r, 0x000061D8);                  /* bsr.w 0x0062D4 */
    Bb_0062D4_draw(m, r);
    r->a[7] += 16u;                              /* adda.w #$10,a7 */

    r->d[0] = rd32(m, r->a[7]);                  /* movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;                              /* the movem pops 3 longs */
    /* 0x0061D8 rts: the capture is aborted AT the rts, so its post SP is the one
     * the movem left (entry + 0xC); the return-address pop is not modelled. */
    return 0;
}
