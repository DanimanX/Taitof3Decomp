/* ROM 0x09D6C6: Update four attached objects and their firing timers. */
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

/* 0x03A606 (no capture reaches it yet, not counted): Allocate and initialize a compact effect object. */
static int rom_03A606(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x03A606 move.l d7, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[7]);
    /* 0x03A608 not.b $620d(a5) */
    {
        uint8_t old_value = (uint8_t)rd8(m, r->a[5] + 0x620Du);
        uint8_t result = (uint8_t)(~old_value);
        wr8(m, r->a[5] + 0x620Du, result);
        flags = value_flags(result, 8u);
    }
    /* 0x03A60C bmi.b $3a62c */
    if (flags & FLAG_N) {
        goto L_03A62C;
    }
    /* 0x03A60E lea.l $41c608.l, a1 */
    r->a[1] = 0x41C608u;
    /* 0x03A614 move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], 0x2Fu);
L_03A618:
    /* 0x03A618 tst.w (a1) */
    flags = value_flags(rd16(m, r->a[1]), 16u);
    /* 0x03A61A beq.b $3a64a */
    if (flags & FLAG_Z) {
        goto L_03A64A;
    }
    /* 0x03A61C lea.l $80(a1), a1 */
    r->a[1] = r->a[1] + 0x80u;
    /* 0x03A620 dbra d7, $3a618 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) {
        goto L_03A618;
    }
    /* 0x03A624 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A626 suba.l a1, a1 */
    r->a[1] -= r->a[1];
    /* 0x03A628 tst.l a1 */
    (void)0;
    /* 0x03A62A rts */
    r->a[7] += 4u;
    return 0;
L_03A62C:
    /* 0x03A62C lea.l $41de08.l, a1 */
    r->a[1] = 0x41DE08u;
    /* 0x03A632 move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], 0x2Fu);
L_03A636:
    /* 0x03A636 lea.l -$80(a1), a1 */
    r->a[1] = r->a[1] - 0x80u;
    /* 0x03A63A tst.w (a1) */
    flags = value_flags(rd16(m, r->a[1]), 16u);
    /* 0x03A63C beq.b $3a64a */
    if (flags & FLAG_Z) {
        goto L_03A64A;
    }
    /* 0x03A63E dbra d7, $3a636 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) {
        goto L_03A636;
    }
    /* 0x03A642 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A644 suba.l a1, a1 */
    r->a[1] -= r->a[1];
    /* 0x03A646 tst.l a1 */
    (void)0;
    /* 0x03A648 rts */
    r->a[7] += 4u;
    return 0;
L_03A64A:
    /* 0x03A64A move.w d3, (a1) */
    wr16(m, r->a[1], r->d[3]);
    /* 0x03A64C move.l $ee66(a16, d3.w * 4), $4(a1) */
    wr32(m, r->a[1] + 0x4u, rd32(m, 0x394B4u + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
    /* 0x03A654 movem.l d0-d2, $8(a1) */
    wr32(m, r->a[1] + 0x8u, r->d[0]);
    wr32(m, r->a[1] + 0x8u + 4u, r->d[1]);
    wr32(m, r->a[1] + 0x8u + 8u, r->d[2]);
    /* 0x03A65A move.l d4, $40(a1) */
    wr32(m, r->a[1] + 0x40u, r->d[4]);
    /* 0x03A65E clr.l $3c(a1) */
    wr32(m, r->a[1] + 0x3Cu, 0u);
    /* 0x03A662 clr.w $34(a1) */
    wr16(m, r->a[1] + 0x34u, 0u);
    /* 0x03A666 clr.w $3a(a1) */
    wr16(m, r->a[1] + 0x3Au, 0u);
    /* 0x03A66A move.w #$7ff, $24(a1) */
    wr16(m, r->a[1] + 0x24u, 0x7FFu);
    /* 0x03A670 move.w #$7ff, $26(a1) */
    wr16(m, r->a[1] + 0x26u, 0x7FFu);
    /* 0x03A676 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A678 tst.l a1 */
    (void)0;
    /* 0x03A67A rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x0B562A (no capture reaches it yet, not counted): Check the sound-effect gates. */
static int rom_0B562A(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x0B562A tst.b -$5d1c(a5) */
    flags = value_flags(rd8(m, r->a[5] - 0x5D1Cu), 8u);
    /* 0x0B562E bmi.b $b563e */
    if (flags & FLAG_N) {
        goto L_0B563E;
    }
    /* 0x0B5630 tst.b -$5d50(a5) */
    flags = value_flags(rd8(m, r->a[5] - 0x5D50u), 8u);
    /* 0x0B5634 beq.b $b563c */
    if (flags & FLAG_Z) {
        goto L_0B563C;
    }
    /* 0x0B5636 tst.b -$5cf7(a5) */
    flags = value_flags(rd8(m, r->a[5] - 0x5CF7u), 8u);
    /* 0x0B563A bne.b $b563e */
    if (!(flags & FLAG_Z)) {
        goto L_0B563E;
    }
L_0B563C:
    /* 0x0B563C rts */
    r->a[7] += 4u;
    return 0;
L_0B563E:
    return -1; /* 0x0B563E (no capture reaches it yet, not counted) */
}

int Gl_09D6C6(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x09D6C6 move.w $6c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x6Cu));
    /* 0x09D6CA andi.w #$1f, d0 */
    {
        uint16_t old_value = (uint16_t)r->d[0];
        uint16_t operand = (uint16_t)0x1Fu;
        uint16_t result = (uint16_t)(old_value & operand);
        r->d[0] = set_word(r->d[0], result);
        flags = value_flags(result, 16u);
    }
    /* 0x09D6CE bne.b $9d6d6 */
    if (!(flags & FLAG_Z)) {
        goto L_09D6D6;
    }
    /* 0x09D6D0 move.l -$7f0a(a5), $68(a4) */
    wr32(m, r->a[4] + 0x68u, rd32(m, r->a[5] - 0x7F0Au));
L_09D6D6:
    /* 0x09D6D6 moveq #$3, d7 */
    r->d[7] = 0x3u;
    /* 0x09D6D8 lea.l $70(a4), a3 */
    r->a[3] = r->a[4] + 0x70u;
L_09D6DC:
    /* 0x09D6DC tst.w (a3) */
    flags = value_flags(rd16(m, r->a[3]), 16u);
    /* 0x09D6DE bmi.w $9d900 */
    if (flags & FLAG_N) {
        goto L_09D900;
    }
    /* 0x09D6E2 tst.b $64(a4) */
    flags = value_flags(rd8(m, r->a[4] + 0x64u), 8u);
    /* 0x09D6E6 bmi.b $9d718 */
    if (flags & FLAG_N) {
        goto L_09D718;
    }
    /* 0x09D6E8 lea.l $10(a3), a0 */
    r->a[0] = r->a[3] + 0x10u;
    /* 0x09D6EC jsr $3079c.l */
    push_long(m, r, 0x9D6F2u);
    if (Gl_03079C(m, r) < 0) {
        return -1;
    }
    /* 0x09D6F2 beq.w $9d776 */
    if ((uint16_t)r->d[1] == 0u) {
        goto L_09D776;
    }
    /* 0x09D6F6 sub.w d1, $e(a3) */
    {
        uint16_t old_value = (uint16_t)rd16(m, r->a[3] + 0xEu);
        uint16_t operand = (uint16_t)r->d[1];
        uint16_t result = (uint16_t)(old_value - operand);
        wr16(m, r->a[3] + 0xEu, result);
        flags = sub_flags(result, 16u, old_value, operand);
    }
    /* 0x09D6FA bpl.b $9d76a */
    if (!(flags & FLAG_N)) {
        goto L_09D76A;
    }
    /* 0x09D6FC move.l #$200, d0 */
    r->d[0] = 0x200u;
    /* 0x09D702 lea.l $10(a3), a0 */
    r->a[0] = r->a[3] + 0x10u;
    /* 0x09D706 move.l d7, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[7]);
    /* 0x09D708 jsr $308bc.l */
    push_long(m, r, 0x9D70Eu);
    if (Gl_0308BC(m, r) < 0) {
        return -1;
    }
    /* 0x09D70E move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x09D710 move.w #$ffff, (a3) */
    wr16(m, r->a[3], 0xFFFFu);
    /* 0x09D714 addq.w #$1, -$4732(a5) */
    wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + 0x1u);
L_09D718:
    /* 0x09D718 move.w #$58, -(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 0x58u);
    /* 0x09D71C jsr $b562a.l */
    push_long(m, r, 0x9D722u);
    if (rom_0B562A(m, r) < 0) {
        return -1;
    }
    /* 0x09D722 addq.l #$2, a7 */
    r->a[7] += 0x2u;
    /* 0x09D724 movem.w $4(a3), d0-d1 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 0x4u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 0x4u + 2u);
    /* 0x09D72A ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    /* 0x09D72C ext.l d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];
    /* 0x09D72E moveq #$9, d2 */
    r->d[2] = 0x9u;
    /* 0x09D730 asl.l d2, d0 */
    r->d[0] = shift_left(r->d[0], r->d[2]);
    /* 0x09D732 asl.l d2, d1 */
    r->d[1] = shift_left(r->d[1], r->d[2]);
    /* 0x09D734 add.l $8(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x8u);
    /* 0x09D738 add.l $c(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0xCu);
    /* 0x09D73C move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x09D740 subi.l #$800, d2 */
    r->d[2] = r->d[2] - 0x800u;
    /* 0x09D746 moveq #$20, d4 */
    r->d[4] = 0x20u;
    /* 0x09D748 moveq #$1d, d3 */
    r->d[3] = 0x1Du;
    /* 0x09D74A jsr $3a606.l */
    push_long(m, r, 0x9D750u);
    if (rom_03A606(m, r) < 0) {
        return -1;
    }
    /* 0x09D750 beq.w $9d900 */
    if (r->a[1] == 0u) {
        goto L_09D900;
    }
    /* 0x09D754 clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x09D758 move.l #$20, $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0x20u);
    /* 0x09D760 move.l -$294c(a5), $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, rd32(m, r->a[5] - 0x294Cu));
    /* 0x09D766 bra.w $9d900 */
    goto L_09D900;
L_09D76A:
    /* 0x09D76A tst.w -$7f62(a5) */
    flags = value_flags(rd16(m, r->a[5] - 0x7F62u), 16u);
    /* 0x09D76E beq.b $9d776 */
    if (flags & FLAG_Z) {
        goto L_09D776;
    }
    /* 0x09D770 move.w #$2, d3 */
    r->d[3] = set_word(r->d[3], 0x2u);
    /* 0x09D774 bra.b $9d77a */
    goto L_09D77A;
L_09D776:
    /* 0x09D776 move.w #$66, d3 */
    r->d[3] = set_word(r->d[3], 0x66u);
L_09D77A:
    /* 0x09D77A moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x09D77C move.b $c(a3), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[3] + 0xCu));
    /* 0x09D780 addq.b #$8, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 0x8u);
    /* 0x09D782 lsr.b #$4, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] >> 0x4u);
    /* 0x09D784 movem.w $48(a4), d0-d1 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x48u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x48u + 2u);
    /* 0x09D78A add.w $4(a3), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + rd16(m, r->a[3] + 0x4u));
    /* 0x09D78E add.w $6(a3), d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + rd16(m, r->a[3] + 0x6u));
    /* 0x09D792 lea.l $c1138.l, a0 */
    r->a[0] = 0xC1138u;
    /* 0x09D798 move.w #$40, d4 */
    r->d[4] = set_word(r->d[4], 0x40u);
    /* 0x09D79C jsr $2aa14.l */
    push_long(m, r, 0x9D7A2u);
    if (Gl_02AA14(m, r) < 0) {
        return -1;
    }
    /* 0x09D7A2 movem.w d0-d1, $14(a3) */
    wr16(m, r->a[3] + 0x14u, r->d[0]);
    wr16(m, r->a[3] + 0x14u + 2u, r->d[1]);
    /* 0x09D7A8 move.l $e(a3), d2 */
    r->d[2] = rd32(m, r->a[3] + 0xEu);
    /* 0x09D7AC move.w #$2, d2 */
    r->d[2] = set_word(r->d[2], 0x2u);
    /* 0x09D7B0 move.w d2, d3 */
    r->d[3] = set_word(r->d[3], r->d[2]);
    /* 0x09D7B2 moveq #$0, d4 */
    r->d[4] = 0x0u;
    /* 0x09D7B4 move.l d7, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[7]);
    /* 0x09D7B6 movem.w $4(a3), d5-d6 */
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 0x4u);
    r->d[6] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 0x4u + 2u);
    /* 0x09D7BC ext.l d5 */
    r->d[5] = (uint32_t)(int32_t)(int16_t)r->d[5];
    /* 0x09D7BE ext.l d6 */
    r->d[6] = (uint32_t)(int32_t)(int16_t)r->d[6];
    /* 0x09D7C0 moveq #$9, d7 */
    r->d[7] = 0x9u;
    /* 0x09D7C2 asl.l d7, d5 */
    r->d[5] = shift_left(r->d[5], r->d[7]);
    /* 0x09D7C4 asl.l d7, d6 */
    r->d[6] = shift_left(r->d[6], r->d[7]);
    /* 0x09D7C6 add.l $8(a4), d5 */
    r->d[5] = r->d[5] + rd32(m, r->a[4] + 0x8u);
    /* 0x09D7CA add.l $c(a4), d6 */
    r->d[6] = r->d[6] + rd32(m, r->a[4] + 0xCu);
    /* 0x09D7CE move.l $10(a4), d7 */
    r->d[7] = rd32(m, r->a[4] + 0x10u);
    /* 0x09D7D2 lea.l $10(a3), a0 */
    r->a[0] = r->a[3] + 0x10u;
    /* 0x09D7D6 jsr $30446.l */
    push_long(m, r, 0x9D7DCu);
    if (Gl_030446(m, r) < 0) {
        return -1;
    }
    /* 0x09D7DC move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x09D7DE addq.w #$1, (a3) */
    wr16(m, r->a[3], rd16(m, r->a[3]) + 0x1u);
    /* 0x09D7E0 andi.w #$7, (a3) */
    {
        uint16_t old_value = (uint16_t)rd16(m, r->a[3]);
        uint16_t operand = (uint16_t)0x7u;
        uint16_t result = (uint16_t)(old_value & operand);
        wr16(m, r->a[3], result);
        flags = value_flags(result, 16u);
    }
    /* 0x09D7E4 bne.b $9d810 */
    if (!(flags & FLAG_Z)) {
        goto L_09D810;
    }
    /* 0x09D7E6 movem.w $14(a3), d0-d1 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 0x14u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 0x14u + 2u);
    /* 0x09D7EC jsr $3a93c.l */
    push_long(m, r, 0x9D7F2u);
    if (Gl_03A93C(m, r) < 0) {
        return -1;
    }
    /* 0x09D7F2 movem.w $14(a3), d0-d1 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 0x14u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 0x14u + 2u);
    /* 0x09D7F8 movem.w $24(a1), d2-d3 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[1] + 0x24u);
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[1] + 0x24u + 2u);
    /* 0x09D7FE jsr $a6ea.l */
    push_long(m, r, 0x9D804u);
    if (Gl_00A6EA(m, r) < 0) {
        return -1;
    }
    /* 0x09D804 add.b $b(a3), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + rd8(m, r->a[3] + 0xBu));
    /* 0x09D808 move.b d0, $a(a3) */
    wr8(m, r->a[3] + 0xAu, r->d[0]);
    /* 0x09D80C move.w d1, $2(a3) */
    wr16(m, r->a[3] + 0x2u, r->d[1]);
L_09D810:
    /* 0x09D810 cmpi.w #$98, $16(a3) */
    flags = sub_flags(rd16(m, r->a[3] + 0x16u) - 0x98u, 16u, rd16(m, r->a[3] + 0x16u), 0x98u);
    /* 0x09D816 bge.b $9d82e */
    if (((flags & FLAG_N) != 0u) == ((flags & FLAG_V) != 0u)) {
        goto L_09D82E;
    }
    /* 0x09D818 move.w $c(a3), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0xCu));
    /* 0x09D81C move.b $a(a3), d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[3] + 0xAu));
    /* 0x09D820 move.w #$200, d1 */
    r->d[1] = set_word(r->d[1], 0x200u);
    /* 0x09D824 jsr $3a982.l */
    push_long(m, r, 0x9D82Au);
    if (Gl_03A982(m, r) < 0) {
        return -1;
    }
    /* 0x09D82A move.w d0, $c(a3) */
    wr16(m, r->a[3] + 0xCu, r->d[0]);
L_09D82E:
    /* 0x09D82E tst.b $64(a4) */
    flags = value_flags(rd8(m, r->a[4] + 0x64u), 8u);
    /* 0x09D832 bne.w $9d900 */
    if (!(flags & FLAG_Z)) {
        goto L_09D900;
    }
    /* 0x09D836 move.w -$5cf0(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5CF0u));
    /* 0x09D83A lsl.w #$4, d0 */
    r->d[0] = set_word(r->d[0], (uint32_t)r->d[0] << 0x4u);
    /* 0x09D83C addi.w #$100, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x100u);
    /* 0x09D840 move.l $68(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x68u);
    /* 0x09D844 ror.l #$8, d1 */
    r->d[1] = rotate_right(r->d[1], 0x8u);
    /* 0x09D846 move.l d1, $68(a4) */
    wr32(m, r->a[4] + 0x68u, r->d[1]);
    /* 0x09D84A andi.w #$ff, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] & 0xFFu);
    /* 0x09D84E add.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[1]);
    /* 0x09D850 move.w $8(a3), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[3] + 0x8u));
    /* 0x09D854 sub.w d0, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] - r->d[0]);
    /* 0x09D856 move.w d3, $8(a3) */
    {
        uint16_t value = (uint16_t)(r->d[3]);
        wr16(m, r->a[3] + 0x8u, value);
        flags = value_flags(value, 16u);
    }
    /* 0x09D85A bpl.w $9d900 */
    if (!(flags & FLAG_N)) {
        goto L_09D900;
    }
    /* 0x09D85E move.w #$3c00, $8(a3) */
    wr16(m, r->a[3] + 0x8u, 0x3C00u);
    /* 0x09D864 cmpi.w #$68, $2(a3) */
    flags = sub_flags(rd16(m, r->a[3] + 0x2u) - 0x68u, 16u, rd16(m, r->a[3] + 0x2u), 0x68u);
    /* 0x09D86A bcs.w $9d900 */
    if (flags & FLAG_C) {
        goto L_09D900;
    }
    /* 0x09D86E move.w -$5cf0(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5CF0u));
    /* 0x09D872 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[0]);
    /* 0x09D874 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[0]);
    /* 0x09D876 neg.w d0 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);
    /* 0x09D878 subi.w #$10, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - 0x10u);
    /* 0x09D87C cmp.w $16(a3), d0 */
    flags = sub_flags(r->d[0] - rd16(m, r->a[3] + 0x16u), 16u, r->d[0], rd16(m, r->a[3] + 0x16u));
    /* 0x09D880 bge.b $9d900 */
    if (((flags & FLAG_N) != 0u) == ((flags & FLAG_V) != 0u)) {
        goto L_09D900;
    }
    /* 0x09D882 move.w $14(a3), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));
    /* 0x09D886 addi.w #$70, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x70u);
    /* 0x09D88A cmpi.w #$e0, d0 */
    flags = sub_flags(r->d[0] - 0xE0u, 16u, r->d[0], 0xE0u);
    /* 0x09D88E bhi.b $9d900 */
    if (!(flags & (FLAG_C | FLAG_Z))) {
        goto L_09D900;
    }
    /* 0x09D890 move.b $a(a3), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[3] + 0xAu));
    /* 0x09D894 move.b $c(a3), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[3] + 0xCu));
    /* 0x09D898 sub.b d5, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] - r->d[5]);
    /* 0x09D89A addi.b #$c, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 0xCu);
    /* 0x09D89E cmpi.b #$18, d0 */
    flags = sub_flags(r->d[0] - 0x18u, 8u, r->d[0], 0x18u);
    /* 0x09D8A2 bhi.b $9d900 */
    if (!(flags & (FLAG_C | FLAG_Z))) {
        goto L_09D900;
    }
    /* 0x09D8A4 addq.b #$8, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 0x8u);
    /* 0x09D8A6 andi.b #$f0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] & 0xF0u);
    /* 0x09D8AA move.l d7, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[7]);
    /* 0x09D8AC movem.w $14(a3), d0-d1 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 0x14u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 0x14u + 2u);
    /* 0x09D8B2 move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x09D8B6 move.l #$10000, d4 */
    r->d[4] = 0x10000u;
    /* 0x09D8BC move.w #$c, d6 */
    r->d[6] = set_word(r->d[6], 0xCu);
    /* 0x09D8C0 move.w #$fffc, d7 */
    r->d[7] = set_word(r->d[7], 0xFFFCu);
    /* 0x09D8C4 lea.l $14(a3), a0 */
    r->a[0] = r->a[3] + 0x14u;
    /* 0x09D8C8 jsr $48b8a.l */
    return -1; /* 0x048B8A (no capture reaches it yet, not counted) */
    /* 0x09D8CE movem.w $14(a3), d0-d1 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 0x14u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 0x14u + 2u);
    /* 0x09D8D4 move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x09D8D8 move.l #$10000, d4 */
    r->d[4] = 0x10000u;
    /* 0x09D8DE move.w #$c, d6 */
    r->d[6] = set_word(r->d[6], 0xCu);
    /* 0x09D8E2 move.w #$4, d7 */
    r->d[7] = set_word(r->d[7], 0x4u);
    /* 0x09D8E6 lea.l $14(a3), a0 */
    r->a[0] = r->a[3] + 0x14u;
    /* 0x09D8EA jsr $48b8a.l */
    return -1; /* 0x048B8A (no capture reaches it yet, not counted) */
    /* 0x09D8F0 move.l -$7f0a(a5), d0 */
    r->d[0] = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x09D8F4 andi.b #$f, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 0xFu);
    /* 0x09D8F8 subq.b #$7, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] - 0x7u);
    /* 0x09D8FA move.b d0, $b(a3) */
    wr8(m, r->a[3] + 0xBu, r->d[0]);
    /* 0x09D8FE move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
L_09D900:
    /* 0x09D900 lea.l $18(a3), a3 */
    r->a[3] = r->a[3] + 0x18u;
    /* 0x09D904 dbra d7, $9d6dc */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) {
        goto L_09D6DC;
    }
    /* 0x09D908 rts */
    r->a[7] += 4u;
    return 0;
}
