/* ROM 0x0BD516: map a screen position (D0.w, D1.w) through the A5 scroll
 * origin/size words at +0x998/+0x99A/+0x99C/+0x99E, fetch the signed word
 * offset from the table pointer at A5+0x994 and test bit 0 of the byte it
 * points at: D0 = 0xFFFF when that bit is set, 0 when clear, 0 when either
 * half of the position is outside the size words. */
#include "ea_auto.h"

int Ea_0BD516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0, ea;
    int32_t off;
    int bit;
    uint16_t b, x_flag;
    int hit;

    d0 = set_word(d0,                                   /* 0x0BD516 sub.w $998(a5),d0 */
                  (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u)));
    x_flag = (((uint16_t)d0 >> 1) & 1u) ? 0x0010u : 0u; /* 0x0BD51A asr.w #2 -> X = bit 1 */
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2)); /* 0x0BD51A asr.w #2 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))          /* 0x0BD51C cmp.w ; 0x0BD520 bcc */
        goto zero;

    d1 = set_word(d1,                                   /* 0x0BD522 sub.w $99a(a5),d1 */
                  (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au)));
    x_flag = ((uint16_t)d1 & 1u) ? 0x0010u : 0u;        /* 0x0BD526 asr.w #1 -> X = bit 0 */
    d1 = set_word(d1, (uint16_t)((int16_t)(uint16_t)d1 >> 1)); /* 0x0BD526 asr.w #1 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu))          /* 0x0BD528 cmp.w ; 0x0BD52C bcc */
        goto zero;

    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;      /* 0x0BD52E ext.l d0 */
    a0 = rd32(m, a5 + 0x0994u);                         /* 0x0BD530 movea.l $994(a5),a0 */
    a0 += (uint32_t)(int32_t)(int16_t)                  /* 0x0BD534 adda.w (a0,d1.w*2),a0 */
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 2u);

    /* 0x0BD538 bftst (a0){D0:1}: extension word 0x0801 selects the dynamic
     * offset (D0, the ext.l'd index) and a width of one bit. EA is A0 +
     * D0/8 and the bit runs from the MSB of that byte. */
    off = (int32_t)d0;
    ea = a0 + (uint32_t)(off / 8);
    bit = off % 8;
    if (bit < 0) {
        bit += 8;
        ea -= 1u;
    }
    hit = (rd8(m, ea) & (0x80u >> (unsigned)bit)) != 0u;
    b = hit ? 0x00FFu : 0x0000u;                        /* Z clear -> SNE gives 0xFF */
    d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)b);    /* 0x0BD53C sne.b ; 0x0BD53E ext.w */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->sr = (uint16_t)((r->sr & ~0x001Fu) | x_flag | (hit ? 0x0008u : 0x0004u)); /* ext.w CCR */
    r->a[7] = sp + 4u;                                  /* 0x0BD540 rts */
    return 0;

zero:
    r->d[0] = 0u;                                       /* 0x0BD542 moveq #0,d0 */
    r->d[1] = d1;
    r->sr = (uint16_t)((r->sr & ~0x001Fu) | x_flag | 0x0004u); /* moveq #0 CCR */
    r->a[7] = sp + 4u;                                  /* 0x0BD544 rts */
    return 0;
}
