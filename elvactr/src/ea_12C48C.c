/* ROM 0x12C48C: measure the text at A1 (sum of the +8 word of each 16-byte
 * glyph record indexed by (char-0x20) at A0), scale it by the complement of
 * the A6+0x12 attribute, subtract >>9 of it from A6+0x0C, then tail-jump
 * into 0x12C40A to queue the display entries. */
#include "ea_auto.h"

int Ea_12C48C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a6 = r->a[6];
    uint32_t a2 = r->a[1];                          /* 0x12C48C movea.l a1,a2 */
    uint32_t d0 = set_word(r->d[0], 0u);            /* 0x12C48E clr.w d0 */
    uint32_t d1 = r->d[1];
    uint32_t d2;
    uint8_t c;

    /* 0x12C490..0x12C4A2: sum the words at +8 of the glyph records. */
    for (;;) {
        c = rd8(m, a2);                             /* 0x12C490 move.b (a2)+,d1 */
        a2 += 1u;
        d1 = (d1 & 0xFFFFFF00u) | (uint32_t)c;
        if (c == 0u)                                /* 0x12C492 beq.w $12c4a4 */
            break;
        d1 = set_word(d1, (uint16_t)(int16_t)(int8_t)c);        /* 0x12C496 ext.w */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 0x0020u));  /* 0x12C498 subi.w #$20 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 4));       /* 0x12C49C lsl.w #4 */
        d2 = set_word(0u, rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 + 8u));
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d2)); /* 0x12C49E add.w */
    }

    d1 = set_word(d1, rd16(m, a6 + 0x0012u));       /* 0x12C4A4 move.w $12(a6),d1 */
    d1 = set_word(d1, (uint16_t)~(uint16_t)d1);     /* 0x12C4A8 not.w d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 & 0x00FFu)); /* 0x12C4AA andi.w #$ff */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u));      /* 0x12C4AE addq.w #1 */

    d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 *     /* 0x12C4B0 muls.w d1,d0 */
                    (int32_t)(int16_t)(uint16_t)d1);
    d0 = (uint32_t)((int32_t)d0 >> 8);              /* 0x12C4B2 asr.l #8 */
    d0 = (uint32_t)((int32_t)d0 >> 1);              /* 0x12C4B4 asr.l #1 */
    wr16(m, a6 + 0x000Cu, (uint16_t)(rd16(m, a6 + 0x000Cu) - (uint16_t)d0));

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[2] = a2;
    return Ea_12C40A(m, r);                         /* 0x12C4BA bra.w $12c40a */
}
