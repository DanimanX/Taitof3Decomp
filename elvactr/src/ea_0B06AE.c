/* ROM 0x0B06AE: thin-out test for a spawner — D0 = Ea_001338(m) & 0x7F, then
 * look up the threshold word for the index at A5-0x60CA in the PC-relative
 * table at 0x0B06D2. Returns D0.w = 0xFFFF when the threshold is >= the roll,
 * 0 when the roll is above it (i.e. 0xFFFF means "fire").
 *
 *   0B06AE  jsr $1338 ; andi.w #$7f,d0
 *   0B06B8  d1.w = A5-0x60CA ; d1.w = w[$b06d2(pc,d1.w*2)] ; nop ; nop
 *   0B06C4  cmp.w d0,d1 ; blt $b06ce
 *   0B06C8  move.w #$ffff,d0 ; rts
 *   0B06CE  clr.w d0 ; rts
 */
#include "ea_auto.h"

int Ea_0B06AE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t idx, thr;

    push_long(m, r, 0x0B06B4u);                    /* 0x0B06AE jsr $1338.l */
    (void)Ea_001338(m, r);
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x7Fu)); /* 0x0B06B4 andi.w */

    idx = rd16(m, a5 - 0x60CAu);                   /* 0x0B06B8 move.w -$60ca(a5),d1 */
    thr = rd16(m, 0x000B06D2u + (uint32_t)((int32_t)(int16_t)idx * 2));
                                                   /* 0x0B06BC move.w $b06d2(pc,d1.w*2),d1 */
    r->d[1] = set_word(r->d[1], thr);

    if ((int16_t)thr >= (int16_t)(uint16_t)r->d[0]) /* 0x0B06C4 cmp.w d0,d1 ; blt */
        r->d[0] = set_word(r->d[0], 0xFFFFu);      /* 0x0B06C8 move.w #$ffff,d0 */
    else
        r->d[0] = set_word(r->d[0], 0u);           /* 0x0B06CE clr.w d0 */

    r->a[7] += 4u;                                 /* 0x0B06D0 / 0x0B06CC rts */
    return 0;
}
