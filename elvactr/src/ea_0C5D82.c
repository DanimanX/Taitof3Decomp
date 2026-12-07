/* ROM 0x0C5D82: one frame of the stage-camera / scrolling layer update. It
 * publishes the four layer scroll words (0x0C6516), advances the scroll ramp
 * step and reaps the pending spawn list (0x0C60C8 -> 0x0BE0E8), applies the
 * vertical scroll velocity (0x0C60FA), integrates the tile strip deltas
 * (0x0C61D2), decodes the two 2-bit strip flags (0x0C6254), drives the four
 * 0x3C-byte layer blocks (0x0C6238 -> 0x0C6590 + 0x0C6548), refreshes the
 * camera window (0x0C668A) and clamps it (0x0C62AA). Finally the two status
 * words A5+0x34FA and A5+0x1C30 are OR-ed into A5+0x1BEE. */
#include "ea_auto.h"

int Ea_0C5D82(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0;

    push_long(m, r, 0x000C5D86u);                /* 0x0C5D82 bsr.w $c6516 */
    (void)Ea_0C6516(m, r);
    push_long(m, r, 0x000C5D8Au);                /* 0x0C5D86 bsr.w $c60c8 */
    (void)Ea_0C60C8(m, r);
    push_long(m, r, 0x000C5D8Eu);                /* 0x0C5D8A bsr.w $c60fa */
    (void)Ea_0C60FA(m, r);
    push_long(m, r, 0x000C5D92u);                /* 0x0C5D8E bsr.w $c61d2 */
    (void)Ea_0C61D2(m, r);
    push_long(m, r, 0x000C5D96u);                /* 0x0C5D92 bsr.w $c6254 */
    (void)Ea_0C6254(m, r);
    push_long(m, r, 0x000C5D9Au);                /* 0x0C5D96 bsr.w $c6238 */
    (void)Ea_0C6238(m, r);
    push_long(m, r, 0x000C5D9Eu);                /* 0x0C5D9A bsr.w $c668a */
    (void)Ea_0C668A(m, r);
    push_long(m, r, 0x000C5DA2u);                /* 0x0C5D9E bsr.w $c62aa */
    (void)Ea_0C62AA(m, r);

    d0 = rd16(m, r->a[5] + 0x34FAu);             /* 0x0C5DA2 move.w $34fa(a5),d0 */
    d0 = (uint16_t)(d0 | rd16(m, r->a[5] + 0x1C30u)); /* 0x0C5DA6 or.w $1c30(a5),d0 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, r->a[5] + 0x1BEEu, d0);              /* 0x0C5DAA move.w d0,$1bee(a5) */
    r->a[7] += 4u;                               /* 0x0C5DAE rts */
    return 0;
}
