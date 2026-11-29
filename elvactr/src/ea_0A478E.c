/* ROM 0x0A478E: gate on bit (D1&7) of the byte at A5-0x6105.  With the bit
 * clear it returns Ea_000AD6's byte through D1 unless A5-0x7F2D is set (then
 * D1 = 0); with the bit set it presets D0.W = -1 and, when A5-0x7F2E is set
 * and A5-0x7F2D clear, returns Ea_000B00's byte through D1. */
#include "ea_auto.h"

int Ea_0A478E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t  b;

    b = rd8(m, a5 - 0x6105u);                      /* 0x0A478E btst.l d1,mem */
    if ((b >> (r->d[1] & 7u)) & 1u)                /* 0x0A4792 bne $a47a4 */
        goto bit_set;

    if (rd8(m, a5 - 0x7F2Du) != 0)                 /* 0x0A4794 tst.b / bne */
        goto zero_both;

    push_long(m, r, 0x000A47A0u);                  /* 0x0A479A jsr $ad6 */
    Ea_000AD6(m, r);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0]; /* 0x0A47A0 move.b */
    goto done;                                     /* 0x0A47A2 rts */

bit_set:
    r->d[0] = set_word(r->d[0], 0xFFFFu);          /* 0x0A47A4 move.w #$ffff */
    if (rd8(m, a5 - 0x7F2Eu) == 0)                 /* 0x0A47A8 tst.b / beq */
        goto to_d1;
    if (rd8(m, a5 - 0x7F2Du) != 0)                 /* 0x0A47AE tst.b / bne */
        goto zero_both;

    push_long(m, r, 0x000A47BAu);                  /* 0x0A47B4 jsr $b00 */
    Ea_000B00(m, r);

to_d1:                                             /* 0x0A47BA */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];
    goto done;                                     /* 0x0A47BC rts */

zero_both:                                         /* 0x0A47BE */
    r->d[0] = set_word(r->d[0], 0x0000u);
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x0A47C2 move.w d0,d1 */

done:
    r->a[7] += 4u;                                 /* 0x0A47C4 rts */
    return 0;
}
