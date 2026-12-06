/* ROM 0x0061E2: drafted by Strata (scripts/strata_game.py), bit-exact on its capture. */ /* Fixed (stack pass 2): move.w $12(a7),d1 kept live for the 0x0062D4 frame. */
/* ROM 0x000061E2: one 2-digit counter display (case of the 0x00606A dispatcher):
 * Fixed: SP - the capture stops at the 0x00620A rts, so the last pop is 12 not 16.
 * render the word at SP+0x12 into the two digit records at 0x00405A38 with the
 * glyph table at 0x0000625C, then restore d0-d1/a0 from the caller's frame.
 *
 *   0061E2  moveq #0,d1 ; move.w $12(a7),d1
 *           push 0x00405A38 (dest), 0x0000625C (glyphs), word 2 (digits), d1, word 0
 *           bsr.w 0x0062D4 ; adda.w #$10,a7 ; movem.l (a7)+,d0-d1/a0 ; rts
 *
 * Entered from the 0x00606A jump table, so the movem pops the frame 0x00606A
 * pushed; entered directly it pops whatever is above SP. */
#include "bb_auto.h"

int Bb_0061E2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t val = rd16(m, r->a[7] + 0x12u);    /* 0x0061E2 */

    r->d[1] = val;        /* Whalefix: 0x0061E2 moveq #0,d1 ; move.w $12(a7),d1 (live into 0062D4) */

    r->a[7] -= 4u; wr32(m, r->a[7], 0x00405A38);    /* dest */
    r->a[7] -= 4u; wr32(m, r->a[7], 0x0000625C);    /* glyph table */
    r->a[7] -= 2u; wr16(m, r->a[7], 2u);        /* 2 digits */
    r->a[7] -= 4u; wr32(m, r->a[7], val);       /* value */
    r->a[7] -= 2u; wr16(m, r->a[7], 0u);        /* attribute */
    push_long(m, r, 0x00006202);                  /* bsr.w 0x0062D4 */
    Bb_0062D4_draw(m, r);
    r->a[7] += 16u;                              /* adda.w #$10,a7 */

    r->d[0] = rd32(m, r->a[7]);                  /* movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;                              /* 0x00620A: capture stops at the rts (no return-address pop) */
    return 0;
}
