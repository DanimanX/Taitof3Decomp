/* ROM 0x0A865C: roll the shared LCG once (0x1338) and compare its low 7 bits
 * against a per-type threshold taken from the 4-entry word table at 0x0A8680,
 * indexed by the word at A5-0x60CA. D0 = 0xFFFF when the threshold is at or
 * above the roll, 0 when the roll is above it.
 *
 *   0A865C  jsr $1338.l
 *   0A8662  andi.w #$7f,d0
 *   0A8666  move.w -$60ca(a5),d1
 *   0A866A  move.w $a8680(pc,d1.w),d1    ; brief ext 0x1214: D1.w*2 + 0x14
 *   0A866E  nop ; 0A8670 nop
 *   0A8672  cmp.w d0,d1 ; 0A8674 blt.b 0x0A867C
 *   0A8676  move.w #$ffff,d0 ; 0A867A rts
 *   0A867C  clr.w d0 ; 0A867E rts
 *
 * The brief-format PC base is the extension word 0x0A866C, so the table sits at
 * 0x0A866C + 0x14 = 0x0A8680 and holds {0x7F,0x3F,0x2A,0x2A}. */
#include "ea_auto.h"

int Ea_0A865C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    push_long(m, r, 0x000A8662u);                  /* 0x0A865C jsr $1338.l */
    Ea_001338(m, r);

    d0 = set_word(r->d[0], (uint16_t)(r->d[0] & 0x007Fu)); /* 0x0A8662 andi.w */
    d1 = set_word(r->d[1], rd16(m, a5 - 0x60CAu));        /* 0x0A8666 */

    /* 0x0A866A move.w $a8680(pc,d1.w),d1 -- signed word index, scale 2 */
    d1 = set_word(d1, rd16(m, 0x000A8680u +
                           (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 2)));

    /* 0x0A8672 cmp.w d0,d1 ; 0x0A8674 blt.b 0x0A867C */
    if ((int16_t)(uint16_t)d1 < (int16_t)(uint16_t)d0)
        d0 = set_word(d0, 0u);                     /* 0x0A867C clr.w d0 */
    else
        d0 = set_word(d0, 0xFFFFu);                /* 0x0A8676 move.w #$ffff */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                 /* 0x0A867A / 0x0A867E rts */
    return 0;
}
