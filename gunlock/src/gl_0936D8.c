/* ROM 0x0936D8: Generate a winding segment path toward the object target. */
#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t value)
{
    return (reg & 0xFFFFFF00u) | value;
}

static uint32_t rotate_right(uint32_t value, unsigned count)
{
    count &= 31u;
    return (value >> count) | (value << ((32u - count) & 31u));
}

static uint32_t divs_word(uint32_t dividend, uint16_t divisor)
{
    int32_t n = (int32_t)dividend;
    int32_t d = (int16_t)divisor;
    if (!d || (n == INT32_MIN && d == -1))
        return dividend;
    int32_t q = n / d;
    if (q < INT16_MIN || q > INT16_MAX)
        return dividend;
    return ((uint32_t)(uint16_t)(n % d) << 16) | (uint16_t)q;
}

int Gl_0936D8(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u)); /* 0x0936D8 move.w $24(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u)); /* 0x0936DC move.w $26(a4), d1 */
    r->d[0] = (int32_t)(int16_t)r->d[0]; /* 0x0936E0 ext.l d0 */
    r->d[1] = (int32_t)(int16_t)r->d[1]; /* 0x0936E2 ext.l d1 */
    r->d[0] = r->d[0] << 0x8u; /* 0x0936E4 lsl.l #$8, d0 */
    r->d[1] = r->d[1] << 0x8u; /* 0x0936E6 lsl.l #$8, d1 */
    wr32(m, r->a[4] + 0x80u, r->d[0]); /* 0x0936E8 move.l d0, $80(a4) */
    wr32(m, r->a[4] + 0x84u, r->d[1]); /* 0x0936EC move.l d1, $84(a4) */
    r->a[3] = r->a[4] + 0xA0u; /* 0x0936F0 lea.l $a0(a4), a3 */
    r->d[7] = set_word(r->d[7], 0x13u); /* 0x0936F4 move.w #$13, d7 */
    r->d[5] = 0x0u; /* 0x0936F8 moveq #$0, d5 */
    r->d[1] = 0x0u; /* 0x0936FA moveq #$0, d1 */
    r->d[4] = rd32(m, r->a[5] - 0x7F0Au); /* 0x0936FC move.l -$7f0a(a5), d4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x2u)); /* 0x093700 move.w $2(a4), d0 */
    r->d[4] = rotate_right(r->d[4], r->d[0]); /* 0x093704 ror.l d0, d4 */

next_segment:
    push_word(m, r, r->d[3]); /* 0x093706 movem.w d1-d3, -(a7) */
    push_word(m, r, r->d[2]);
    push_word(m, r, r->d[1]);
    r->d[0] = rd32(m, r->a[4] + 0x80u); /* 0x09370A move.l $80(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0x84u); /* 0x09370E move.l $84(a4), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x28u)); /* 0x093712 move.w $28(a4), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x2Cu)); /* 0x093716 move.w $2c(a4), d3 */
    r->d[2] = (int32_t)(int16_t)r->d[2]; /* 0x09371A ext.l d2 */
    r->d[3] = (int32_t)(int16_t)r->d[3]; /* 0x09371C ext.l d3 */
    r->d[2] = r->d[2] << 0x8u; /* 0x09371E lsl.l #$8, d2 */
    r->d[3] = r->d[3] << 0x8u; /* 0x093720 lsl.l #$8, d3 */
    push_long(m, r, 0x93728u); /* 0x093722 jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0)
        return -1;
    r->d[0] = set_byte(r->d[0], r->d[0] + 0x8u); /* 0x093728 addq.b #$8, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)r->d[0] >> 0x4u); /* 0x09372A lsr.b #$4, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFu); /* 0x09372C andi.w #$ff, d0 */
    wr16(m, r->a[4] + 0x8Eu, r->d[0]); /* 0x093730 move.w d0, $8e(a4) */
    wr16(m, r->a[4] + 0x90u, r->d[1]); /* 0x093734 move.w d1, $90(a4) */
    r->d[1] = (int32_t)(int16_t)rd16(m, r->a[7]); /* 0x093738 movem.w (a7)+, d1-d3 */
    r->d[2] = (int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->d[3] = (int32_t)(int16_t)rd16(m, r->a[7] + 4u);
    r->a[7] += 6u;
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x8Eu)); /* 0x09373C move.w $8e(a4), d6 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x90u)); /* 0x093740 move.w $90(a4), d2 */
    r->d[0] = set_word(r->d[0], 0x0u); /* 0x093744 move.w #$0, d0 */
    /* 0x093748 cmpi.w #$40, d2 */
    if ((int16_t)r->d[2] <= (int16_t)0x40u) /* 0x09374C ble.b $93770 */
        goto write_segment;
    r->d[4] = rotate_right(r->d[4], 0x3u); /* 0x09374E ror.l #$3, d4 */
    r->d[0] = r->d[4]; /* 0x093750 move.l d4, d0 */
    r->d[0] = r->d[0] & 0xFFu; /* 0x093752 andi.l #$ff, d0 */
    r->d[0] = divs_word(r->d[0], 0x5u); /* 0x093758 divs.w #$5, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16); /* 0x09375C swap d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - 0x2u); /* 0x09375E subq.w #$2, d0 */
    r->d[5] = set_word(r->d[5], r->d[5] + r->d[0]); /* 0x093760 add.w d0, d5 */
    /* 0x093762 cmp2.w $937a6(pc), d5 */
    if ((int16_t)r->d[5] >= (int16_t)rd16(m, 0x0937A8u) &&
        (int16_t)r->d[5] <= (int16_t)rd16(m, 0x0937AAu)) /* 0x093768 bcc.b $93770 */
        goto write_segment;
    r->d[5] = set_word(r->d[5], r->d[5] - r->d[0]); /* 0x09376A sub.w d0, d5 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]); /* 0x09376C neg.w d0 */
    r->d[5] = set_word(r->d[5], r->d[5] + r->d[0]); /* 0x09376E add.w d0, d5 */

write_segment:
    r->d[6] = set_word(r->d[6], r->d[6] + r->d[0]); /* 0x093770 add.w d0, d6 */
    r->d[6] = set_word(r->d[6], r->d[6] & 0xFu); /* 0x093772 andi.w #$f, d6 */
    wr16(m, r->a[3], r->d[6]); /* 0x093776 move.w d6, (a3) */
    r->d[0] = set_word(r->d[0], rd16(m, 0x939D0u + 4u * (int16_t)r->d[6])); /* 0x093778 move.w $256(a16, d6.w * 4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x939D2u + 4u * (int16_t)r->d[6])); /* 0x09377E move.w $252(a16, d6.w * 4), d1 */
    r->d[0] = (int32_t)(int16_t)r->d[0]; /* 0x093784 ext.l d0 */
    r->d[1] = (int32_t)(int16_t)r->d[1]; /* 0x093786 ext.l d1 */
    wr32(m, r->a[4] + 0x80u, rd32(m, r->a[4] + 0x80u) + r->d[0]); /* 0x093788 add.l d0, $80(a4) */
    wr32(m, r->a[4] + 0x84u, rd32(m, r->a[4] + 0x84u) + r->d[1]); /* 0x09378C add.l d1, $84(a4) */
    /* 0x093790 cmpi.w #$28, d2 */
    if ((int16_t)r->d[2] <= (int16_t)0x28u) /* 0x093794 ble.b $937a0 */
        goto end_path;
    r->a[3] = r->a[3] + 0x2u; /* 0x093796 lea.l $2(a3), a3 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u); /* 0x09379A dbra d7, $93706 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto next_segment;
    r->a[7] += 4u; /* 0x09379E rts */
    return 0;

end_path:
    wr16(m, r->a[3] + 0x2u, 0xFFFFu); /* 0x0937A0 move.w #$ffff, $2(a3) */
    r->a[7] += 4u; /* 0x0937A6 rts */
    return 0;
}
