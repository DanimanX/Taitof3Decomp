/* ROM 0x09B8BE: Initialize a curved-path object and process its first frame. */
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

int Gl_09B8BE(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x09B8BE move.w #$98, $46(a4) */
    wr16(m, r->a[4] + 0x46u, 0x98u);
    /* 0x09B8C4 moveq #$0, d0 */
    r->d[0] = 0x0u;
    /* 0x09B8C6 move.b $43(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x43u));
    /* 0x09B8CA jsr $a454.l */
    push_long(m, r, 0x9B8D0u);
    if (Gl_00A454(m, r) < 0) {
        return -1;
    }
    /* 0x09B8D0 muls.w #$700, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)0x700u);
    /* 0x09B8D4 asr.l #$6, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x6u;
    /* 0x09B8D6 neg.l d0 */
    r->d[0] = 0u - r->d[0];
    /* 0x09B8D8 addi.l #$aa000, d0 */
    r->d[0] = r->d[0] + 0xAA000u;
    /* 0x09B8DE move.l d0, $8(a4) */
    wr32(m, r->a[4] + 0x8u, r->d[0]);
    /* 0x09B8E2 moveq #$0, d0 */
    r->d[0] = 0x0u;
    /* 0x09B8E4 move.b $43(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x43u));
    /* 0x09B8E8 jsr $a3f6.l */
    push_long(m, r, 0x9B8EEu);
    if (Gl_00A3F6(m, r) < 0) {
        return -1;
    }
    /* 0x09B8EE muls.w #$760, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)0x760u);
    /* 0x09B8F2 asr.l #$6, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x6u;
    /* 0x09B8F4 move.l d0, $10(a4) */
    wr32(m, r->a[4] + 0x10u, r->d[0]);
    /* 0x09B8F8 move.w #$c8, d0 */
    r->d[0] = set_word(r->d[0], 0xC8u);
    /* 0x09B8FC move.w $11(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x11u));
    /* 0x09B900 addi.w #$100, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x100u);
    /* 0x09B904 muls.w d1, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[1]);
    /* 0x09B906 move.l d0, $c(a4) */
    wr32(m, r->a[4] + 0xCu, r->d[0]);
    /* 0x09B90A move.l #$21500, d0 */
    r->d[0] = 0x21500u;
    /* 0x09B910 move.l #$c48ca, $60(a4) */
    wr32(m, r->a[4] + 0x60u, 0xC48CAu);
    /* 0x09B918 cmpi.l #$32a00, $10(a4) */
    flags = sub_flags(rd32(m, r->a[4] + 0x10u) - 0x32A00u, 32u, rd32(m, r->a[4] + 0x10u), 0x32A00u);
    /* 0x09B920 blt.b $9b930 */
    if (((flags & FLAG_N) != 0u) != ((flags & FLAG_V) != 0u)) {
        goto L_09B930;
    }
    /* 0x09B922 move.l #$42a00, d0 */
    r->d[0] = 0x42A00u;
    /* 0x09B928 move.l #$c48d8, $60(a4) */
    wr32(m, r->a[4] + 0x60u, 0xC48D8u);
L_09B930:
    /* 0x09B930 move.w $11(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x11u));
    /* 0x09B934 addi.w #$100, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x100u);
    /* 0x09B938 divs.w d1, d0 */
    r->d[0] = divs_word(r->d[0], (int16_t)r->d[1]);
    /* 0x09B93A neg.w d0 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);
    /* 0x09B93C addi.w #$100, d0 */
    {
        uint16_t old_value = (uint16_t)r->d[0];
        uint16_t operand = (uint16_t)0x100u;
        uint16_t result = (uint16_t)(old_value + operand);
        r->d[0] = set_word(r->d[0], result);
        flags = value_flags(result, 16u);
    }
    /* 0x09B940 bpl.b $9b944 */
    if (!(flags & FLAG_N)) {
        goto L_09B944;
    }
    /* 0x09B942 moveq #$0, d0 */
    r->d[0] = 0x0u;
L_09B944:
    /* 0x09B944 move.w d0, $44(a4) */
    wr16(m, r->a[4] + 0x44u, r->d[0]);
    /* 0x09B948 move.l #$9b950, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9B950u);
    /* 0x09B950 cmpi.l #$32000, -$3d04(a5) */
    flags = sub_flags(rd32(m, r->a[5] - 0x3D04u) - 0x32000u, 32u, rd32(m, r->a[5] - 0x3D04u), 0x32000u);
    /* 0x09B958 ble.b $9b98a */
    if ((flags & FLAG_Z) || (((flags & FLAG_N) != 0u) != ((flags & FLAG_V) != 0u))) {
        goto L_09B98A;
    }
    /* 0x09B95A move.l -$294c(a5), d0 */
    r->d[0] = rd32(m, r->a[5] - 0x294Cu);
    /* 0x09B95E add.l d0, $c(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[0]);
    /* 0x09B962 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    /* 0x09B968 sub.l -$3d04(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x3D04u);
    /* 0x09B96C movea.l $60(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x60u);
    /* 0x09B970 move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x09B974 move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x09B978 jsr $29f96.l */
    push_long(m, r, 0x9B97Eu);
    if (Gl_029F96(m, r) < 0) {
        return -1;
    }
    /* 0x09B97E addi.w #$c8, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0xC8u);
    /* 0x09B982 cmpi.w #$190, d1 */
    flags = sub_flags(r->d[1] - 0x190u, 16u, r->d[1], 0x190u);
    /* 0x09B986 bhi.b $9b98a */
    if (!(flags & (FLAG_C | FLAG_Z))) {
        goto L_09B98A;
    }
    /* 0x09B988 rts */
    r->a[7] += 4u;
    return 0;
L_09B98A:
    /* 0x09B98A clr.w (a4) */
    wr16(m, r->a[4], 0u);
    /* 0x09B98C rts */
    r->a[7] += 4u;
    return 0;
}
