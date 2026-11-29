/* ROM 0x0D00F0: hand the sound/effect slot selected by A4 to the dispatcher
 * 0x0BF810: index = bits 6-8 of the word at A4+0x10 picks the word in the
 * table whose base pointer sits at A4+0x12 (word index, scale 2), which becomes
 * the dispatcher's index argument; A4+0x1A is its object pointer.
 *
 *   0D00F0  move.w $10(a4),d0 ; lsr.w #$6,d0 ; andi.w #$7,d0
 *   0D00FA  move.w ([$12,a4],d0.w*2),d0
 *   0D0100  move.w d0,-(a7) ; 0D0102 move.l $1a(a4),-(a7)
 *   0D0106  jsr $bf810.l ; 0D010C addq.w #$6,a7
 *
 * 0x0D010C has no rts: the code falls through into 0x0D010E, the animation
 * step of the same object, which ends the call (0x0D013C pops the return
 * address). Ea_0D010E already carries that tail. */
#include "ea_auto.h"

int Ea_0D00F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0;

    d0 = rd16(m, a4 + 0x0010u);                  /* 0x0D00F0 move.w $10(a4),d0 */
    d0 = (uint16_t)(d0 >> 6);                    /* 0x0D00F4 lsr.w #$6,d0 */
    d0 = (uint16_t)(d0 & 0x0007u);               /* 0x0D00F6 andi.w #$7,d0 */
    r->d[0] = set_word(r->d[0], d0);

    /* 0x0D00FA move.w ([$12,a4],d0.w*2),d0 -- memory-indirect post-indexed: the
     * long at A4+0x12 is the base of the word table, D0.w*2 indexes it. */
    d0 = rd16(m, rd32(m, a4 + 0x0012u) + (uint32_t)d0 * 2u);
    r->d[0] = set_word(r->d[0], d0);

    push_word(m, r, d0);                         /* 0x0D0100 move.w d0,-(a7) */
    push_long(m, r, rd32(m, a4 + 0x001Au));      /* 0x0D0102 move.l $1a(a4),-(a7) */
    push_long(m, r, 0x000D010Cu);                /* 0x0D0106 jsr $bf810.l */
    (void)Ea_0BF810(m, r);

    r->a[7] += 6u;                               /* 0x0D010C addq.w #$6,a7 */
    return Ea_0D010E(m, r);                      /* 0x0D010E falls through */
}
