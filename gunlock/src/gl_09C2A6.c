/* ROM 0x09C2A6: Spawn one particle with randomized offsets and project it. */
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

static uint32_t rotate_right(uint32_t value, unsigned count)
{
    count &= 31u;
    return (value >> count) | (value << ((32u - count) & 31u));
}

static uint32_t shift_left(uint32_t value, unsigned count)
{
    count &= 63u;
    return count >= 32u ? 0u : value << count;
}

static uint32_t arithmetic_right(uint32_t value, unsigned count)
{
    count &= 63u;
    return (uint32_t)((int32_t)value >> (count >= 32u ? 31u : count));
}

int Gl_09C2A6(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x09C2A6 lea.l $80(a4), a0 */
    r->a[0] = r->a[4] + 0x80u;
    /* 0x09C2AA moveq #$f, d0 */
    r->d[0] = 0xFu;
L_09C2AC:
    /* 0x09C2AC tst.l (a0) */
    flags = value_flags(rd32(m, r->a[0]), 32u);
    /* 0x09C2AE bmi.b $9c2ba */
    if (flags & FLAG_N) {
        goto L_09C2BA;
    }
    /* 0x09C2B0 lea.l $10(a0), a0 */
    r->a[0] = r->a[0] + 0x10u;
    /* 0x09C2B4 dbra d0, $9c2ac */
    r->d[0] = set_word(r->d[0], r->d[0] - 1u);
    if ((uint16_t)r->d[0] != 0xFFFFu) {
        goto L_09C2AC;
    }
    /* 0x09C2B8 rts */
    r->a[7] += 4u;
    return 0;
L_09C2BA:
    /* 0x09C2BA move.l -$7f0a(a5), d1 */
    r->d[1] = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x09C2BE move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x2u));
    /* 0x09C2C2 andi.w #$1f, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Fu);
    /* 0x09C2C6 ror.l d0, d1 */
    r->d[1] = rotate_right(r->d[1], r->d[0]);
    /* 0x09C2C8 move.l d1, d0 */
    r->d[0] = r->d[1];
    /* 0x09C2CA andi.l #$ff00, d0 */
    r->d[0] = r->d[0] & 0xFF00u;
    /* 0x09C2D0 subi.l #$7f80, d0 */
    r->d[0] = r->d[0] - 0x7F80u;
    /* 0x09C2D6 tst.w d2 */
    flags = value_flags(r->d[2], 16u);
    /* 0x09C2D8 bmi.b $9c2e0 */
    if (flags & FLAG_N) {
        goto L_09C2E0;
    }
    /* 0x09C2DA beq.b $9c2e4 */
    if (flags & FLAG_Z) {
        goto L_09C2E4;
    }
    /* 0x09C2DC asl.l d2, d0 */
    r->d[0] = shift_left(r->d[0], r->d[2]);
    /* 0x09C2DE bra.b $9c2e4 */
    goto L_09C2E4;
L_09C2E0:
    /* 0x09C2E0 neg.w d2 */
    r->d[2] = set_word(r->d[2], 0u - r->d[2]);
    /* 0x09C2E2 asr.l d2, d0 */
    r->d[0] = arithmetic_right(r->d[0], r->d[2]);
L_09C2E4:
    /* 0x09C2E4 add.l $8(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x8u);
    /* 0x09C2E8 move.l d0, $4(a0) */
    wr32(m, r->a[0] + 0x4u, r->d[0]);
    /* 0x09C2EC ror.l #$8, d1 */
    r->d[1] = rotate_right(r->d[1], 0x8u);
    /* 0x09C2EE move.l d1, d0 */
    r->d[0] = r->d[1];
    /* 0x09C2F0 andi.l #$ff00, d0 */
    r->d[0] = r->d[0] & 0xFF00u;
    /* 0x09C2F6 subi.l #$7f80, d0 */
    r->d[0] = r->d[0] - 0x7F80u;
    /* 0x09C2FC tst.w d3 */
    flags = value_flags(r->d[3], 16u);
    /* 0x09C2FE bmi.b $9c306 */
    if (flags & FLAG_N) {
        goto L_09C306;
    }
    /* 0x09C300 beq.b $9c30a */
    if (flags & FLAG_Z) {
        goto L_09C30A;
    }
    /* 0x09C302 asl.l d3, d0 */
    r->d[0] = shift_left(r->d[0], r->d[3]);
    /* 0x09C304 bra.b $9c30a */
    goto L_09C30A;
L_09C306:
    /* 0x09C306 neg.w d3 */
    r->d[3] = set_word(r->d[3], 0u - r->d[3]);
    /* 0x09C308 asr.l d3, d0 */
    r->d[0] = arithmetic_right(r->d[0], r->d[3]);
L_09C30A:
    /* 0x09C30A add.l $c(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0xCu);
    /* 0x09C30E move.l d0, $8(a0) */
    wr32(m, r->a[0] + 0x8u, r->d[0]);
    /* 0x09C312 ror.l #$8, d1 */
    r->d[1] = rotate_right(r->d[1], 0x8u);
    /* 0x09C314 andi.l #$ff00, d1 */
    r->d[1] = r->d[1] & 0xFF00u;
    /* 0x09C31A subi.l #$7f80, d1 */
    r->d[1] = r->d[1] - 0x7F80u;
    /* 0x09C320 tst.w d4 */
    flags = value_flags(r->d[4], 16u);
    /* 0x09C322 bmi.b $9c32a */
    if (flags & FLAG_N) {
        goto L_09C32A;
    }
    /* 0x09C324 beq.b $9c32e */
    if (flags & FLAG_Z) {
        goto L_09C32E;
    }
    /* 0x09C326 asl.l d4, d1 */
    r->d[1] = shift_left(r->d[1], r->d[4]);
    /* 0x09C328 bra.b $9c32e */
    goto L_09C32E;
L_09C32A:
    /* 0x09C32A neg.w d4 */
    r->d[4] = set_word(r->d[4], 0u - r->d[4]);
    /* 0x09C32C asr.l d4, d1 */
    r->d[1] = arithmetic_right(r->d[1], r->d[4]);
L_09C32E:
    /* 0x09C32E add.l $10(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x10u);
    /* 0x09C332 asr.l #$8, d1 */
    r->d[1] = (int32_t)r->d[1] >> 0x8u;
    /* 0x09C334 addi.w #$100, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x100u);
    /* 0x09C338 move.w d1, $c(a0) */
    {
        uint16_t value = (uint16_t)(r->d[1]);
        wr16(m, r->a[0] + 0xCu, value);
        flags = value_flags(value, 16u);
    }
    /* 0x09C33C beq.b $9c37c */
    if (flags & FLAG_Z) {
        goto L_09C37C;
    }
    /* 0x09C33E bmi.b $9c37c */
    if (flags & FLAG_N) {
        goto L_09C37C;
    }
    /* 0x09C340 move.l $4(a0), d0 */
    r->d[0] = rd32(m, r->a[0] + 0x4u);
    /* 0x09C344 sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x09C348 divs.w d1, d0 */
    r->d[0] = divs_word(r->d[0], (int16_t)r->d[1]);
    /* 0x09C34A addi.w #$78, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x78u);
    /* 0x09C34E cmpi.w #$f0, d0 */
    flags = sub_flags(r->d[0] - 0xF0u, 16u, r->d[0], 0xF0u);
    /* 0x09C352 bhi.b $9c37c */
    if (!(flags & (FLAG_C | FLAG_Z))) {
        goto L_09C37C;
    }
    /* 0x09C354 move.l $8(a0), d0 */
    r->d[0] = rd32(m, r->a[0] + 0x8u);
    /* 0x09C358 divs.w d1, d0 */
    r->d[0] = divs_word(r->d[0], (int16_t)r->d[1]);
    /* 0x09C35A addi.w #$a8, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0xA8u);
    /* 0x09C35E cmpi.w #$150, d0 */
    flags = sub_flags(r->d[0] - 0x150u, 16u, r->d[0], 0x150u);
    /* 0x09C362 bhi.b $9c37c */
    if (!(flags & (FLAG_C | FLAG_Z))) {
        goto L_09C37C;
    }
    /* 0x09C364 clr.w (a0) */
    wr16(m, r->a[0], 0u);
    /* 0x09C366 move.l #$80000, d0 */
    r->d[0] = 0x80000u;
    /* 0x09C36C divs.w d1, d0 */
    r->d[0] = divs_word(r->d[0], (int16_t)r->d[1]);
    /* 0x09C36E neg.w d0 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);
    /* 0x09C370 addi.w #$100, d0 */
    {
        uint16_t old_value = (uint16_t)r->d[0];
        uint16_t operand = (uint16_t)0x100u;
        uint16_t result = (uint16_t)(old_value + operand);
        r->d[0] = set_word(r->d[0], result);
        flags = value_flags(result, 16u);
    }
    /* 0x09C374 bpl.b $9c378 */
    if (!(flags & FLAG_N)) {
        goto L_09C378;
    }
    /* 0x09C376 moveq #$0, d0 */
    r->d[0] = 0x0u;
L_09C378:
    /* 0x09C378 move.w d0, $2(a0) */
    wr16(m, r->a[0] + 0x2u, r->d[0]);
L_09C37C:
    /* 0x09C37C rts */
    r->a[7] += 4u;
    return 0;
}
