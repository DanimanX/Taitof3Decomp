/* ROM 0x09C848: Initialize a moving sprite and draw its first frame. */
#include "gl_auto.h"

enum { FLAG_C = 1u, FLAG_V = 2u, FLAG_Z = 4u, FLAG_N = 8u };

static unsigned value_flags(uint32_t value, unsigned bits)
{
    const uint32_t mask = UINT32_MAX >> (32u - bits);
    const uint32_t sign = 1u << (bits - 1u);
    return ((value & mask) == 0u ? FLAG_Z : 0u) |
           ((value & sign) != 0u ? FLAG_N : 0u);
}

static unsigned sub_flags(uint32_t result, unsigned bits, uint32_t left, uint32_t right)
{
    const uint32_t mask = UINT32_MAX >> (32u - bits);
    const uint32_t sign = 1u << (bits - 1u);
    return value_flags(result, bits) |
           ((left & mask) < (right & mask) ? FLAG_C : 0u) |
           (((left ^ right) & (left ^ result) & sign) != 0u ? FLAG_V : 0u);
}

static uint32_t divs_word(uint32_t value, int16_t divisor)
{
    const int32_t dividend = (int32_t)value;
    if (divisor == 0 || (dividend == INT32_MIN && divisor == -1)) {
        return value;
    }
    const int32_t quotient = dividend / divisor;
    if (quotient < INT16_MIN || quotient > INT16_MAX) {
        return value;
    }
    return (uint32_t)(uint16_t)(dividend % divisor) << 16 | (uint16_t)quotient;
}

int Gl_09C848(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x09C848 move.w #$3c, $70(a4) */
    wr16(m, r->a[4] + 0x70u, 0x3Cu);
    /* 0x09C84E tst.b $43(a4) */
    flags = value_flags(rd8(m, r->a[4] + 0x43u), 8u);
    /* 0x09C852 bpl.b $9c85a */
    if (!(flags & FLAG_N)) {
        goto L_09C85A;
    }
    /* 0x09C854 move.w #$e, $70(a4) */
    wr16(m, r->a[4] + 0x70u, 0xEu);
L_09C85A:
    /* 0x09C85A move.l #$80000, d0 */
    r->d[0] = 0x80000u;
    /* 0x09C860 move.w $11(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x11u));
    /* 0x09C864 addi.w #$100, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x100u);
    /* 0x09C868 move.w d1, $60(a4) */
    wr16(m, r->a[4] + 0x60u, r->d[1]);
    /* 0x09C86C divs.w d1, d0 */
    r->d[0] = divs_word(r->d[0], (int16_t)r->d[1]);
    /* 0x09C86E neg.w d0 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);
    /* 0x09C870 addi.w #$100, d0 */
    {
        uint16_t old_value = (uint16_t)r->d[0];
        uint16_t operand = (uint16_t)0x100u;
        uint16_t result = (uint16_t)(old_value + operand);
        r->d[0] = set_word(r->d[0], result);
        flags = value_flags(result, 16u);
    }
    /* 0x09C874 bpl.b $9c878 */
    if (!(flags & FLAG_N)) {
        goto L_09C878;
    }
    /* 0x09C876 moveq #$0, d0 */
    r->d[0] = 0x0u;
L_09C878:
    /* 0x09C878 move.w d0, $44(a4) */
    wr16(m, r->a[4] + 0x44u, r->d[0]);
    /* 0x09C87C lea.l $35050.l, a2 */
    r->a[2] = 0x35050u;
    /* 0x09C882 moveq #$0, d0 */
    r->d[0] = 0x0u;
    /* 0x09C884 move.b $45(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x45u));
    /* 0x09C888 lsl.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint32_t)r->d[0] << 0x6u);
    /* 0x09C88A move.w $2(a2, d0.w), $6c(a4) */
    wr16(m, r->a[4] + 0x6Cu, rd16(m, r->a[2] + 0x2u + (uint32_t)(int32_t)(int16_t)r->d[0]));
    /* 0x09C890 move.w $4(a2, d0.w), $6e(a4) */
    wr16(m, r->a[4] + 0x6Eu, rd16(m, r->a[2] + 0x4u + (uint32_t)(int32_t)(int16_t)r->d[0]));
    /* 0x09C896 move.l #$ffffd000, $64(a4) */
    wr32(m, r->a[4] + 0x64u, 0xFFFFD000u);
    /* 0x09C89E move.l #$f000, $68(a4) */
    wr32(m, r->a[4] + 0x68u, 0xF000u);
    /* 0x09C8A6 tst.b $43(a4) */
    flags = value_flags(rd8(m, r->a[4] + 0x43u), 8u);
    /* 0x09C8AA bmi.b $9c8c6 */
    if (flags & FLAG_N) {
        goto L_09C8C6;
    }
    /* 0x09C8AC bne.b $9c8ee */
    if (!(flags & FLAG_Z)) {
        goto L_09C8EE;
    }
    /* 0x09C8AE move.w #$e0, $46(a4) */
    wr16(m, r->a[4] + 0x46u, 0xE0u);
    /* 0x09C8B4 move.l #$ffff8320, $18(a4) */
    wr32(m, r->a[4] + 0x18u, 0xFFFF8320u);
    /* 0x09C8BC move.l #$27e00, $1c(a4) */
    wr32(m, r->a[4] + 0x1Cu, 0x27E00u);
    /* 0x09C8C4 bra.b $9c90c */
    goto L_09C90C;
L_09C8C6:
    /* 0x09C8C6 move.w #$e0, $46(a4) */
    wr16(m, r->a[4] + 0x46u, 0xE0u);
    /* 0x09C8CC move.l #$ffff8320, $18(a4) */
    wr32(m, r->a[4] + 0x18u, 0xFFFF8320u);
    /* 0x09C8D4 move.l #$27e00, $1c(a4) */
    wr32(m, r->a[4] + 0x1Cu, 0x27E00u);
    /* 0x09C8DC addi.l #$7ce00, $8(a4) */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + 0x7CE00u);
    /* 0x09C8E4 addi.l #$ffd82000, $c(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + 0xFFD82000u);
    /* 0x09C8EC bra.b $9c90c */
    goto L_09C90C;
L_09C8EE:
    /* 0x09C8EE move.w #$f0, $46(a4) */
    wr16(m, r->a[4] + 0x46u, 0xF0u);
    /* 0x09C8F4 move.l #$8100, $18(a4) */
    wr32(m, r->a[4] + 0x18u, 0x8100u);
    /* 0x09C8FC move.l #$fffd7d00, $1c(a4) */
    wr32(m, r->a[4] + 0x1Cu, 0xFFFD7D00u);
    /* 0x09C904 neg.l $64(a4) */
    wr32(m, r->a[4] + 0x64u, 0u - rd32(m, r->a[4] + 0x64u));
    /* 0x09C908 neg.l $68(a4) */
    wr32(m, r->a[4] + 0x68u, 0u - rd32(m, r->a[4] + 0x68u));
L_09C90C:
    /* 0x09C90C move.l #$9c914, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9C914u);
    /* 0x09C914 subq.w #$1, $70(a4) */
    {
        uint16_t old_value = (uint16_t)rd16(m, r->a[4] + 0x70u);
        uint16_t operand = (uint16_t)0x1u;
        uint16_t result = (uint16_t)(old_value - operand);
        wr16(m, r->a[4] + 0x70u, result);
        flags = sub_flags(result, 16u, old_value, operand);
    }
    /* 0x09C918 bmi.b $9c928 */
    if (flags & FLAG_N) {
        goto L_09C928;
    }
    /* 0x09C91A move.w $60(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x60u));
    /* 0x09C91E lea.l $9c9e4(pc), a0 */
    r->a[0] = 0x9C9E4u;
    /* 0x09C922 jmp $2941e.l */
    return Gl_02941E(m, r);
L_09C928:
    /* 0x09C928 tst.b $43(a4) */
    flags = value_flags(rd8(m, r->a[4] + 0x43u), 8u);
    /* 0x09C92C bmi.b $9c952 */
    if (flags & FLAG_N) {
        goto L_09C952;
    }
L_09C92E:
    /* 0x09C92E clr.w (a4) */
    wr16(m, r->a[4], 0u);
    /* 0x09C930 rts */
    r->a[7] += 4u;
    return 0;
L_09C952:
    /* 0x09C952 addi.l #$ffff0640, $8(a4) */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + 0xFFFF0640u);
    /* 0x09C95A addi.l #$4fc00, $c(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + 0x4FC00u);
    /* 0x09C962 subi.l #$200, $10(a4) */
    wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) - 0x200u);
    /* 0x09C96A move.l -$7f0a(a5), d0 */
    r->d[0] = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x09C96E andi.l #$1ffff, d0 */
    r->d[0] = r->d[0] & 0x1FFFFu;
    /* 0x09C974 subi.l #$ffff, d0 */
    r->d[0] = r->d[0] - 0xFFFFu;
    /* 0x09C97A add.l d0, $8(a4) */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[0]);
    /* 0x09C97E clr.w $70(a4) */
    wr16(m, r->a[4] + 0x70u, 0u);
    /* 0x09C982 move.l #$9c98a, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9C98Au);
    /* 0x09C98A movem.l $8(a4), d0-d1 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    /* 0x09C990 addi.l #$100, d0 */
    r->d[0] = r->d[0] + 0x100u;
    /* 0x09C996 addi.l #$fffffd00, d1 */
    r->d[1] = r->d[1] + 0xFFFFFD00u;
    /* 0x09C99C add.l $6908(a5), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[5] + 0x6908u);
    /* 0x09C9A0 add.l $690c(a5), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[5] + 0x690Cu);
    /* 0x09C9A4 movem.l d0-d1, $8(a4) */
    wr32(m, r->a[4] + 0x8u, r->d[0]);
    wr32(m, r->a[4] + 0x8u + 4u, r->d[1]);
    /* 0x09C9AA move.w $70(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x70u));
    /* 0x09C9AE btst.b #$0, d0 */
    flags = (r->d[0] & (1u << (0x0u & 31u))) ? 0u : FLAG_Z;
    /* 0x09C9B2 bne.b $9c9de */
    if (!(flags & FLAG_Z)) {
        goto L_09C9DE;
    }
    /* 0x09C9B4 lsr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 0x1u);
    /* 0x09C9B6 cmpi.w #$1f, d0 */
    flags = sub_flags(r->d[0] - 0x1Fu, 16u, r->d[0], 0x1Fu);
    /* 0x09C9BA bhi.w $9c92e */
    if (!(flags & (FLAG_C | FLAG_Z))) {
        goto L_09C92E;
    }
    /* 0x09C9BE moveq #$0, d4 */
    r->d[4] = 0x0u;
    /* 0x09C9C0 move.b $ff70(a16, d0.w), d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0x9C932u + (uint32_t)(int32_t)(int16_t)r->d[0]));
    /* 0x09C9C6 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    /* 0x09C9CC moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x09C9CE lea.l $c4c84.l, a0 */
    r->a[0] = 0xC4C84u;
    /* 0x09C9D4 move.w #$ca, d3 */
    r->d[3] = set_word(r->d[3], 0xCAu);
    /* 0x09C9D8 jsr $2a04e.l */
    push_long(m, r, 0x9C9DEu);
    if (Gl_02A04E(m, r) < 0) {
        return -1;
    }
L_09C9DE:
    /* 0x09C9DE addq.w #$1, $70(a4) */
    wr16(m, r->a[4] + 0x70u, rd16(m, r->a[4] + 0x70u) + 0x1u);
    /* 0x09C9E2 rts */
    r->a[7] += 4u;
    return 0;
}
