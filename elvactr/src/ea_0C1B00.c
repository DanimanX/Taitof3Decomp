/* ROM 0x0C1B00: nudge the object's +0xA0 offset by the ground/ceiling probe
 * delta. When the +0x80 word is set and bit 12 of ((long A4+0x9C)+0x20) is
 * set, take the template X/Y pair (0x0BFA46, index 5, +0x6A flip flag), add
 * the +0xA0/+0xA4 offsets, probe the collision map at the resulting point
 * (0x0BD9C8 without the flip flag, 0x0BD8A4 with it) and subtract the
 * distance beyond the hit key from +0xA0.
 *
 *   0C1B00  word A4+0x80 == 0, or bit 12 of ((long A4+0x9C)+0x20) clear: rts
 *   0C1B12  push the +0x6A flip flag, index 5 and the template; 0BFA46 returns
 *           the packed pair in the argument long: D2 = X, D3 = Y
 *   0C1B2A  D0 = A4+0xA0 + A4+0xE2, D2 += A4+0xA0, D3 += A4+0xA4
 *   0C1B38  probe; the answer is the hit key in D0
 *   0C1B60  +0xA0 -= (D2 - (key +/- 1)) when the key is on the expected side */
#include "ea_auto.h"

int Ea_0C1B00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t ea;

    if (rd16(m, a4 + 0x80u) == 0u)                     /* 0x0C1B00 tst.w ; 0x0C1B04 beq */
        goto done;

    /* 0x0C1B06 bftst ([$9c,a4],$20){12:1}: bit 12 of the byte string at
     * (long A4+0x9C)+0x20 = bit 4 of its second byte. */
    ea = rd32(m, a4 + 0x9Cu) + 0x20u;
    if ((rd8(m, ea + 1u) & 0x08u) == 0u)               /* 0x0C1B10 beq */
        goto done;

    /* 0x0C1B12..0x0C1B28: jsr 0x0BFA46 (flip flag, index 5, template) and pop
     * the packed pair it wrote over the pushed template long: D2 = X, D3 = Y. */
    push_word(m, r, rd16(m, a4 + 0x6Au));
    push_word(m, r, 5u);
    push_long(m, r, rd32(m, a4 + 0x9Cu));
    push_long(m, r, 0x0C1B24u);
    Ea_0BFA46(m, r);
    d2 = set_word(d2, rd16(m, r->a[7]));
    r->a[7] += 2u;                                     /* 0x0C1B24 move.w (a7)+,d2 */
    d3 = set_word(d3, rd16(m, r->a[7]));
    r->a[7] += 2u;                                     /* 0x0C1B26 move.w (a7)+,d3 */
    r->a[7] += 4u;                                     /* 0x0C1B28 addq.w #4,a7 */

    d0 = set_word(d0, rd16(m, a4 + 0x0A0u));           /* 0x0C1B2A move.w $a0(a4),d0 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d0));         /* 0x0C1B2E */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a4 + 0x0A4u))); /* 0x0C1B30 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0E2u))); /* 0x0C1B34 */

    r->d[2] = d2;
    r->d[3] = d3;
    if (rd16(m, a4 + 0x6Au) == 0u) {                   /* 0x0C1B38 tst.w ; bne */
        d1 = set_word(d1, (uint16_t)d0);               /* 0x0C1B3E move.w d0,d1 */
        r->d[1] = d1;
        d0 = set_word(d0, (uint16_t)d3);               /* 0x0C1B40 move.w d3,d0 */
        r->d[0] = d0;
        push_long(m, r, 0x0C1B48u);                    /* 0x0C1B42 jsr $bd9c8.l */
        Ea_0BD9C8(m, r);
        d0 = r->d[0];
        if ((int16_t)(uint16_t)d2 < (int16_t)(uint16_t)d0) /* 0x0C1B48 cmp.w ; blt */
            goto done;
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x0C1B4C subq.w #1,d0 */
    } else {
        d1 = set_word(d1, (uint16_t)d0);               /* 0x0C1B50 move.w d0,d1 */
        r->d[1] = d1;
        d0 = set_word(d0, (uint16_t)d3);               /* 0x0C1B52 move.w d3,d0 */
        r->d[0] = d0;
        push_long(m, r, 0x0C1B5Au);                    /* 0x0C1B54 jsr $bd8a4.l */
        Ea_0BD8A4(m, r);
        d0 = r->d[0];
        if ((int16_t)(uint16_t)d2 > (int16_t)(uint16_t)d0) /* 0x0C1B5A cmp.w ; bgt */
            goto done;
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u)); /* 0x0C1B5E addq.w #1,d0 */
    }

    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d0));        /* 0x0C1B60 */
    wr16(m, a4 + 0x0A0u,                               /* 0x0C1B62 sub.w d2,$a0(a4) */
         (uint16_t)(rd16(m, a4 + 0x0A0u) - (uint16_t)d2));

done:
    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] += 4u;                                     /* 0x0C1B66 rts */
    return 0;
}
