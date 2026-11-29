/* ROM 0x15FA5E: take the next pseudo-random value (0x001338), mask it to
 * 3 bits into the object's +0x44 word and point its +0x08 long at the code
 * block 0x0A6220:
 *
 *   15FA5E  jsr $1338.w
 *   15FA62  andi.w #$7,d0
 *   15FA66  move.w d0,$44(a4)
 *   15FA6A  move.l #$A6220,$8(a4)
 *   15FA72  rts
 *
 * Only D0.w (0..7) and the two object fields change. */
#include "ea_auto.h"

int Ea_15FA5E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x15FA62u);                     /* 0x15FA5E jsr $1338.w */
    Ea_001338(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00000007u); /* 0x15FA62 */
    wr16(m, r->a[4] + 0x44u, (uint16_t)r->d[0]);    /* 0x15FA66 */
    wr32(m, r->a[4] + 0x08u, 0x000A6220u);          /* 0x15FA6A */
    r->a[7] += 4u;                                  /* 0x15FA72 rts */
    return 0;
}
