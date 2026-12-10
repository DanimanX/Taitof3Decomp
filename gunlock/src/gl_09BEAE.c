/* ROM 0x09BEAE: Initialize an incoming object and process its first frame. */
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

static unsigned add_flags(uint32_t result, unsigned bits, uint32_t left, uint32_t right)
{
    const uint32_t mask = UINT32_MAX >> (32u - bits);
    const uint32_t sign = 1u << (bits - 1u);
    return value_flags(result, bits) |
           ((result & mask) < (left & mask) ? FLAG_C : 0u) |
           ((~(left ^ right) & (left ^ result) & sign) != 0u ? FLAG_V : 0u);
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

/* ROM 0x0307F4: Set up the lock-on mask pointer and tally damage. */
static int rom_0307F4(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0307F4 lea.l $3c(a4), a0 */
    r->a[0] = r->a[4] + 0x3Cu;
    return Gl_0307F8(m, r);
}

/* 0x0308A4 (no capture reaches it yet, not counted): Release the marked slots in one lock-on bank. */
static int rom_0308A4(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x0308A4 moveq #$0, d1 */
    r->d[1] = 0x0u;
L_0308A6:
    /* 0x0308A6 btst.l d1, d0 */
    flags = (r->d[0] & (1u << (r->d[1] & 31u))) ? 0u : FLAG_Z;
    /* 0x0308A8 beq.b $308ac */
    if (flags & FLAG_Z) {
        goto L_0308AC;
    }
    /* 0x0308AA st.b (a1) */
    wr8(m, r->a[1], 0xFFu);
L_0308AC:
    /* 0x0308AC lea.l $1c0(a1), a1 */
    r->a[1] = r->a[1] + 0x1C0u;
    /* 0x0308B0 addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x1u);
    /* 0x0308B2 cmp.w d2, d1 */
    flags = sub_flags(r->d[1] - r->d[2], 16u, r->d[1], r->d[2]);
    /* 0x0308B4 bcs.b $308a6 */
    if (flags & FLAG_C) {
        goto L_0308A6;
    }
    /* 0x0308B6 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03A51A: Allocate a compact moving object and initialize its state. */
static int rom_03A51A(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x03A51A move.l d7, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[7]);
    /* 0x03A51C not.b $620a(a5) */
    {
        uint8_t old_value = (uint8_t)rd8(m, r->a[5] + 0x620Au);
        uint8_t result = (uint8_t)(~old_value);
        wr8(m, r->a[5] + 0x620Au, result);
        flags = value_flags(result, 8u);
    }
    /* 0x03A520 bmi.b $3a540 */
    if (flags & FLAG_N) {
        goto L_03A540;
    }
    /* 0x03A522 lea.l $418a08.l, a1 */
    r->a[1] = 0x418A08u;
    /* 0x03A528 move.w #$1f, d7 */
    r->d[7] = set_word(r->d[7], 0x1Fu);
L_03A52C:
    /* 0x03A52C tst.w (a1) */
    flags = value_flags(rd16(m, r->a[1]), 16u);
    /* 0x03A52E beq.b $3a55e */
    if (flags & FLAG_Z) {
        goto L_03A55E;
    }
    /* 0x03A530 lea.l $80(a1), a1 */
    r->a[1] = r->a[1] + 0x80u;
    /* 0x03A534 dbra d7, $3a52c */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) {
        goto L_03A52C;
    }
    /* 0x03A538 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A53A suba.l a1, a1 */
    r->a[1] -= r->a[1];
    /* 0x03A53C tst.l a1 */
    (void)0;
    /* 0x03A53E rts */
    r->a[7] += 4u;
    return 0;
L_03A540:
    /* 0x03A540 lea.l $419a08.l, a1 */
    r->a[1] = 0x419A08u;
    /* 0x03A546 move.w #$1f, d7 */
    r->d[7] = set_word(r->d[7], 0x1Fu);
L_03A54A:
    /* 0x03A54A lea.l -$80(a1), a1 */
    r->a[1] = r->a[1] - 0x80u;
    /* 0x03A54E tst.w (a1) */
    flags = value_flags(rd16(m, r->a[1]), 16u);
    /* 0x03A550 beq.b $3a55e */
    if (flags & FLAG_Z) {
        goto L_03A55E;
    }
    /* 0x03A552 dbra d7, $3a54a */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) {
        goto L_03A54A;
    }
    /* 0x03A556 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A558 suba.l a1, a1 */
    r->a[1] -= r->a[1];
    /* 0x03A55A tst.l a1 */
    (void)0;
    /* 0x03A55C rts */
    r->a[7] += 4u;
    return 0;
L_03A55E:
    /* 0x03A55E move.w d3, (a1) */
    wr16(m, r->a[1], r->d[3]);
    /* 0x03A560 move.l $eed2(a16, d3.w * 4), $4(a1) */
    wr32(m, r->a[1] + 0x4u, rd32(m, 0x39434u + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
    /* 0x03A568 movem.l d0-d2, $8(a1) */
    wr32(m, r->a[1] + 0x8u, r->d[0]);
    wr32(m, r->a[1] + 0x8u + 4u, r->d[1]);
    wr32(m, r->a[1] + 0x8u + 8u, r->d[2]);
    /* 0x03A56E move.l d4, $40(a1) */
    wr32(m, r->a[1] + 0x40u, r->d[4]);
    /* 0x03A572 clr.l $3c(a1) */
    wr32(m, r->a[1] + 0x3Cu, 0u);
    /* 0x03A576 clr.w $34(a1) */
    wr16(m, r->a[1] + 0x34u, 0u);
    /* 0x03A57A clr.w $3a(a1) */
    wr16(m, r->a[1] + 0x3Au, 0u);
    /* 0x03A57E move.w #$7ff, $24(a1) */
    wr16(m, r->a[1] + 0x24u, 0x7FFu);
    /* 0x03A584 move.w #$7ff, $26(a1) */
    wr16(m, r->a[1] + 0x26u, 0x7FFu);
    /* 0x03A58A move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A58C tst.l a1 */
    (void)0;
    /* 0x03A58E rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x09C278: Reset the sixteen particle states. */
static int rom_09C278(const f3mem_t *m, f3regs_t *r)
{
    /* 0x09C278 lea.l $80(a4), a0 */
    r->a[0] = r->a[4] + 0x80u;
    /* 0x09C27C moveq #$f, d1 */
    r->d[1] = 0xFu;
    /* 0x09C27E moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
L_09C280:
    /* 0x09C280 move.w d0, (a0) */
    wr16(m, r->a[0], r->d[0]);
    /* 0x09C282 lea.l $10(a0), a0 */
    r->a[0] = r->a[0] + 0x10u;
    /* 0x09C286 dbra d1, $9c280 */
    r->d[1] = set_word(r->d[1], r->d[1] - 1u);
    if ((uint16_t)r->d[1] != 0xFFFFu) {
        goto L_09C280;
    }
    /* 0x09C28A rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x09C2A6: Spawn one particle with randomized offsets and project it. */
static int rom_09C2A6(const f3mem_t *m, f3regs_t *r)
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
        flags = add_flags(result, 16u, old_value, operand);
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

/* 0x09C37E (no capture reaches it yet, not counted): Queue the particle renderer at the object depth. */
static int rom_09C37E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x09C37E asr.l #$8, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x8u;
    /* 0x09C380 addi.w #$100, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x100u);
    /* 0x09C384 lea.l $9c38e(pc), a0 */
    r->a[0] = 0x9C38Eu;
    /* 0x09C388 jmp $2941e.l */
    return Gl_02941E(m, r);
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

/* 0x030880 (no capture reaches it yet, not counted): Release the object lock-on slots. */
static int rom_030880(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x030880 lea.l $3c(a4), a0 */
    r->a[0] = r->a[4] + 0x3Cu;
    /* 0x030884 moveq #$8, d2 */
    r->d[2] = 0x8u;
    /* 0x030886 move.b (a0), d0 */
    {
        uint8_t value = (uint8_t)(rd8(m, r->a[0]));
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
        flags = value_flags(value, 8u);
    }
    /* 0x030888 beq.b $30892 */
    if (flags & FLAG_Z) {
        goto L_030892;
    }
    /* 0x03088A lea.l $464a(a5), a1 */
    r->a[1] = r->a[5] + 0x464Au;
    /* 0x03088E jsr $308a4(pc) */
    push_long(m, r, 0x30892u);
    if (rom_0308A4(m, r) < 0) {
        return -1;
    }
L_030892:
    /* 0x030892 move.b $2(a0), d0 */
    {
        uint8_t value = (uint8_t)(rd8(m, r->a[0] + 0x2u));
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
        flags = value_flags(value, 8u);
    }
    /* 0x030896 beq.b $308a0 */
    if (flags & FLAG_Z) {
        goto L_0308A0;
    }
    /* 0x030898 lea.l $544a(a5), a1 */
    r->a[1] = r->a[5] + 0x544Au;
    /* 0x03089C jsr $308a4(pc) */
    push_long(m, r, 0x308A0u);
    if (rom_0308A4(m, r) < 0) {
        return -1;
    }
L_0308A0:
    /* 0x0308A0 clr.l (a0) */
    wr32(m, r->a[0], 0u);
    /* 0x0308A2 rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_09BEAE(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x09BEAE move.b $43(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x43u));
    /* 0x09BEB2 cmpi.b #$2, d0 */
    flags = sub_flags(r->d[0] - 0x2u, 8u, r->d[0], 0x2u);
    /* 0x09BEB6 bcs.b $9bed4 */
    if (flags & FLAG_C) {
        goto L_09BED4;
    }
    /* 0x09BEB8 beq.w $9c58e */
    if (flags & FLAG_Z) {
        goto L_09C58E;
    }
    /* 0x09BEBC cmpi.b #$3, d0 */
    flags = sub_flags(r->d[0] - 0x3u, 8u, r->d[0], 0x3u);
    /* 0x09BEC0 beq.w $9c1bc */
    if (flags & FLAG_Z) {
        goto L_09C1BC;
    }
    /* 0x09BEC4 cmpi.b #$4, d0 */
    flags = sub_flags(r->d[0] - 0x4u, 8u, r->d[0], 0x4u);
    /* 0x09BEC8 beq.w $9c4fc */
    if (flags & FLAG_Z) {
        goto L_09C4FC;
    }
    /* 0x09BECC cmpi.b #$5, d0 */
    flags = sub_flags(r->d[0] - 0x5u, 8u, r->d[0], 0x5u);
    /* 0x09BED0 beq.w $9c46a */
    if (flags & FLAG_Z) {
        goto L_09C46A;
    }
L_09BED4:
    /* 0x09BED4 move.w #$29f, $36(a4) */
    wr16(m, r->a[4] + 0x36u, 0x29Fu);
    /* 0x09BEDA move.w #$d8, $46(a4) */
    wr16(m, r->a[4] + 0x46u, 0xD8u);
    /* 0x09BEE0 move.l #$c48e6, $60(a4) */
    wr32(m, r->a[4] + 0x60u, 0xC48E6u);
    /* 0x09BEE8 tst.b $43(a4) */
    flags = value_flags(rd8(m, r->a[4] + 0x43u), 8u);
    /* 0x09BEEC beq.b $9bef6 */
    if (flags & FLAG_Z) {
        goto L_09BEF6;
    }
    /* 0x09BEEE move.l #$c48ec, $60(a4) */
    wr32(m, r->a[4] + 0x60u, 0xC48ECu);
L_09BEF6:
    /* 0x09BEF6 move.l #$80000, d0 */
    r->d[0] = 0x80000u;
    /* 0x09BEFC move.w $11(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x11u));
    /* 0x09BF00 addi.w #$100, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x100u);
    /* 0x09BF04 divs.w d1, d0 */
    r->d[0] = divs_word(r->d[0], (int16_t)r->d[1]);
    /* 0x09BF06 neg.w d0 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);
    /* 0x09BF08 addi.w #$100, d0 */
    {
        uint16_t old_value = (uint16_t)r->d[0];
        uint16_t operand = (uint16_t)0x100u;
        uint16_t result = (uint16_t)(old_value + operand);
        r->d[0] = set_word(r->d[0], result);
        flags = add_flags(result, 16u, old_value, operand);
    }
    /* 0x09BF0C bpl.b $9bf10 */
    if (!(flags & FLAG_N)) {
        goto L_09BF10;
    }
    /* 0x09BF0E moveq #$0, d0 */
    r->d[0] = 0x0u;
L_09BF10:
    /* 0x09BF10 move.w d0, $44(a4) */
    wr16(m, r->a[4] + 0x44u, r->d[0]);
    /* 0x09BF14 move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x2u));
    /* 0x09BF18 andi.w #$1f, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Fu);
    /* 0x09BF1C add.w d0, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[0]);
    /* 0x09BF1E move.w d0, $64(a4) */
    wr16(m, r->a[4] + 0x64u, r->d[0]);
    /* 0x09BF22 sf.b $68(a4) */
    wr8(m, r->a[4] + 0x68u, 0u);
    /* 0x09BF26 clr.w $6a(a4) */
    wr16(m, r->a[4] + 0x6Au, 0u);
    /* 0x09BF2A move.l #$9bf32, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9BF32u);
    /* 0x09BF32 jsr $307f4.l */
    push_long(m, r, 0x9BF38u);
    if (rom_0307F4(m, r) < 0) {
        return -1;
    }
    /* 0x09BF38 beq.b $9bf54 */
    if ((uint16_t)r->d[1] == 0u) {
        goto L_09BF54;
    }
    /* 0x09BF3A move.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x09BF3C andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x09BF40 sub.w d0, $36(a4) */
    {
        uint16_t old_value = (uint16_t)rd16(m, r->a[4] + 0x36u);
        uint16_t operand = (uint16_t)r->d[0];
        uint16_t result = (uint16_t)(old_value - operand);
        wr16(m, r->a[4] + 0x36u, result);
        flags = sub_flags(result, 16u, old_value, operand);
    }
    /* 0x09BF44 bmi.w $9c06a */
    if (flags & FLAG_N) {
        goto L_09C06A;
    }
    /* 0x09BF48 tst.w -$7f62(a5) */
    flags = value_flags(rd16(m, r->a[5] - 0x7F62u), 16u);
    /* 0x09BF4C beq.b $9bf54 */
    if (flags & FLAG_Z) {
        goto L_09BF54;
    }
    /* 0x09BF4E move.w #$c2, d3 */
    r->d[3] = set_word(r->d[3], 0xC2u);
    /* 0x09BF52 bra.b $9bf58 */
    goto L_09BF58;
L_09BF54:
    /* 0x09BF54 move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
L_09BF58:
    /* 0x09BF58 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    /* 0x09BF5E cmpi.l #$3a000, -$3d04(a5) */
    flags = sub_flags(rd32(m, r->a[5] - 0x3D04u) - 0x3A000u, 32u, rd32(m, r->a[5] - 0x3D04u), 0x3A000u);
    /* 0x09BF66 ble.b $9bf76 */
    if ((flags & FLAG_Z) || (((flags & FLAG_N) != 0u) != ((flags & FLAG_V) != 0u))) {
        goto L_09BF76;
    }
    /* 0x09BF68 addi.l #$1900, d0 */
    r->d[0] = r->d[0] + 0x1900u;
    /* 0x09BF6E addi.l #$fffff000, d1 */
    {
        uint32_t old_value = (uint32_t)r->d[1];
        uint32_t operand = (uint32_t)0xFFFFF000u;
        uint32_t result = (uint32_t)(old_value + operand);
        r->d[1] = result;
        flags = add_flags(result, 32u, old_value, operand);
    }
    /* 0x09BF74 ble.b $9bf82 */
    if ((flags & FLAG_Z) || (((flags & FLAG_N) != 0u) != ((flags & FLAG_V) != 0u))) {
        goto L_09BF82;
    }
L_09BF76:
    /* 0x09BF76 addi.l #$320, d0 */
    r->d[0] = r->d[0] + 0x320u;
    /* 0x09BF7C addi.l #$fffffe00, d1 */
    r->d[1] = r->d[1] + 0xFFFFFE00u;
L_09BF82:
    /* 0x09BF82 add.l $6908(a5), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[5] + 0x6908u);
    /* 0x09BF86 add.l $690c(a5), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[5] + 0x690Cu);
    /* 0x09BF8A movem.l d0-d1, $8(a4) */
    wr32(m, r->a[4] + 0x8u, r->d[0]);
    wr32(m, r->a[4] + 0x8u + 4u, r->d[1]);
    /* 0x09BF90 movea.l $60(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x60u);
    /* 0x09BF94 move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x09BF98 jsr $29f3a.l */
    push_long(m, r, 0x9BF9Eu);
    if (Gl_029F3A(m, r) < 0) {
        return -1;
    }
    /* 0x09BF9E movem.w d0-d1, $24(a4) */
    wr16(m, r->a[4] + 0x24u, r->d[0]);
    wr16(m, r->a[4] + 0x24u + 2u, r->d[1]);
    /* 0x09BFA4 cmpi.w #$80, d0 */
    flags = sub_flags(r->d[0] - 0x80u, 16u, r->d[0], 0x80u);
    /* 0x09BFA8 bge.w $9c028 */
    if (((flags & FLAG_N) != 0u) == ((flags & FLAG_V) != 0u)) {
        goto L_09C028;
    }
    /* 0x09BFAC cmpi.w #$ff38, d1 */
    flags = sub_flags(r->d[1] - 0xFF38u, 16u, r->d[1], 0xFF38u);
    /* 0x09BFB0 ble.w $9c028 */
    if ((flags & FLAG_Z) || (((flags & FLAG_N) != 0u) != ((flags & FLAG_V) != 0u))) {
        goto L_09C028;
    }
    /* 0x09BFB4 tst.b $68(a4) */
    flags = value_flags(rd8(m, r->a[4] + 0x68u), 8u);
    /* 0x09BFB8 beq.b $9bfe2 */
    if (flags & FLAG_Z) {
        goto L_09BFE2;
    }
    /* 0x09BFBA subq.w #$1, $64(a4) */
    {
        uint16_t old_value = (uint16_t)rd16(m, r->a[4] + 0x64u);
        uint16_t operand = (uint16_t)0x1u;
        uint16_t result = (uint16_t)(old_value - operand);
        wr16(m, r->a[4] + 0x64u, result);
        flags = sub_flags(result, 16u, old_value, operand);
    }
    /* 0x09BFBE bpl.b $9bfe2 */
    if (!(flags & FLAG_N)) {
        goto L_09BFE2;
    }
    /* 0x09BFC0 move.w #$40, $64(a4) */
    wr16(m, r->a[4] + 0x64u, 0x40u);
    /* 0x09BFC6 tst.b $6914(a5) */
    flags = value_flags(rd8(m, r->a[5] + 0x6914u), 8u);
    /* 0x09BFCA bpl.b $9bfe2 */
    if (!(flags & FLAG_N)) {
        goto L_09BFE2;
    }
    /* 0x09BFCC moveq #$6, d3 */
    r->d[3] = 0x6u;
    /* 0x09BFCE movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    /* 0x09BFD4 addi.l #$100, d2 */
    r->d[2] = r->d[2] + 0x100u;
    /* 0x09BFDA moveq #$0, d4 */
    r->d[4] = 0x0u;
    /* 0x09BFDC jsr $3a51a.l */
    push_long(m, r, 0x9BFE2u);
    if (rom_03A51A(m, r) < 0) {
        return -1;
    }
L_09BFE2:
    /* 0x09BFE2 tst.b $68(a4) */
    flags = value_flags(rd8(m, r->a[4] + 0x68u), 8u);
    /* 0x09BFE6 bmi.b $9c018 */
    if (flags & FLAG_N) {
        goto L_09C018;
    }
    /* 0x09BFE8 tst.w $24(a4) */
    flags = value_flags(rd16(m, r->a[4] + 0x24u), 16u);
    /* 0x09BFEC bpl.b $9bffe */
    if (!(flags & FLAG_N)) {
        goto L_09BFFE;
    }
    /* 0x09BFEE move.w $6910(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x6910u));
    /* 0x09BFF2 cmp.w $24(a4), d0 */
    flags = sub_flags(r->d[0] - rd16(m, r->a[4] + 0x24u), 16u, r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x09BFF6 blt.b $9c026 */
    if (((flags & FLAG_N) != 0u) != ((flags & FLAG_V) != 0u)) {
        goto L_09C026;
    }
    /* 0x09BFF8 st.b $68(a4) */
    wr8(m, r->a[4] + 0x68u, 0xFFu);
    /* 0x09BFFC bra.b $9c018 */
    goto L_09C018;
L_09BFFE:
    /* 0x09BFFE move.w $6912(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x6912u));
    /* 0x09C002 move.w $24(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x24u));
    /* 0x09C006 asr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], (int16_t)r->d[1] >> 0x1u);
    /* 0x09C008 sub.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[1]);
    /* 0x09C00A asr.w #$2, d1 */
    r->d[1] = set_word(r->d[1], (int16_t)r->d[1] >> 0x2u);
    /* 0x09C00C add.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[1]);
    /* 0x09C00E cmp.w $24(a4), d0 */
    flags = sub_flags(r->d[0] - rd16(m, r->a[4] + 0x24u), 16u, r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x09C012 blt.b $9c026 */
    if (((flags & FLAG_N) != 0u) != ((flags & FLAG_V) != 0u)) {
        goto L_09C026;
    }
    /* 0x09C014 st.b $68(a4) */
    wr8(m, r->a[4] + 0x68u, 0xFFu);
L_09C018:
    /* 0x09C018 move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x09C01C move.w #$4, d2 */
    r->d[2] = set_word(r->d[2], 0x4u);
    /* 0x09C020 jmp $3058a.l */
    return Gl_03058A(m, r);
L_09C026:
    /* 0x09C026 rts */
    r->a[7] += 4u;
    return 0;
L_09C028:
    /* 0x09C028 jsr $30880.l */
    push_long(m, r, 0x9C02Eu);
    if (rom_030880(m, r) < 0) {
        return -1;
    }
L_09C02E:
    /* 0x09C02E clr.w (a4) */
    wr16(m, r->a[4], 0u);
    /* 0x09C030 rts */
    r->a[7] += 4u;
    return 0;
L_09C06A:
    /* 0x09C06A move.l #$2000, d0 */
    r->d[0] = 0x2000u;
    /* 0x09C070 jsr $1f24.l */
    push_long(m, r, 0x9C076u);
    if (Gl_001F24(m, r) < 0) {
        return -1;
    }
    /* 0x09C076 jsr $30880.l */
    push_long(m, r, 0x9C07Cu);
    if (rom_030880(m, r) < 0) {
        return -1;
    }
    /* 0x09C07C addq.w #$2, -$4732(a5) */
    wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + 0x2u);
    /* 0x09C080 move.w #$55, -(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 0x55u);
    /* 0x09C084 jsr $b562a.l */
    push_long(m, r, 0x9C08Au);
    if (rom_0B562A(m, r) < 0) {
        return -1;
    }
    /* 0x09C08A addq.l #$2, a7 */
    r->a[7] += 0x2u;
    /* 0x09C08C jsr $9c278(pc) */
    push_long(m, r, 0x9C090u);
    if (rom_09C278(m, r) < 0) {
        return -1;
    }
    /* 0x09C090 move.l #$9c098, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9C098u);
    /* 0x09C098 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    /* 0x09C09E addi.l #$320, d0 */
    r->d[0] = r->d[0] + 0x320u;
    /* 0x09C0A4 addi.l #$fffffe00, d1 */
    r->d[1] = r->d[1] + 0xFFFFFE00u;
    /* 0x09C0AA add.l $6908(a5), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[5] + 0x6908u);
    /* 0x09C0AE add.l $690c(a5), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[5] + 0x690Cu);
    /* 0x09C0B2 movem.l d0-d1, $8(a4) */
    wr32(m, r->a[4] + 0x8u, r->d[0]);
    wr32(m, r->a[4] + 0x8u + 4u, r->d[1]);
    /* 0x09C0B8 cmpi.w #$5c, $6a(a4) */
    flags = sub_flags(rd16(m, r->a[4] + 0x6Au) - 0x5Cu, 16u, rd16(m, r->a[4] + 0x6Au), 0x5Cu);
    /* 0x09C0BE bcc.b $9c10c */
    if (!(flags & FLAG_C)) {
        goto L_09C10C;
    }
    /* 0x09C0C0 movea.l $60(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x60u);
    /* 0x09C0C4 move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x09C0C8 move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x09C0CC move.w $6a(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x6Au));
    /* 0x09C0D0 subi.w #$c, d6 */
    {
        uint16_t old_value = (uint16_t)r->d[6];
        uint16_t operand = (uint16_t)0xCu;
        uint16_t result = (uint16_t)(old_value - operand);
        r->d[6] = set_word(r->d[6], result);
        flags = sub_flags(result, 16u, old_value, operand);
    }
    /* 0x09C0D4 bmi.b $9c100 */
    if (flags & FLAG_N) {
        goto L_09C100;
    }
    /* 0x09C0D6 lsr.w #$2, d6 */
    {
        uint16_t old_value = (uint16_t)r->d[6];
        uint16_t operand = (uint16_t)0x2u;
        uint16_t result = (uint16_t)((uint16_t)old_value >> operand);
        r->d[6] = set_word(r->d[6], result);
        flags = value_flags(result, 16u);
    }
    /* 0x09C0D8 beq.b $9c0ea */
    if (flags & FLAG_Z) {
        goto L_09C0EA;
    }
    /* 0x09C0DA cmpi.w #$9, d6 */
    flags = sub_flags(r->d[6] - 0x9u, 16u, r->d[6], 0x9u);
    /* 0x09C0DE bcc.b $9c0f4 */
    if (!(flags & FLAG_C)) {
        goto L_09C0F4;
    }
    /* 0x09C0E0 move.w d6, d3 */
    r->d[3] = set_word(r->d[3], r->d[6]);
    /* 0x09C0E2 add.w d3, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] + r->d[3]);
    /* 0x09C0E4 addi.w #$9e, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] + 0x9Eu);
    /* 0x09C0E8 bra.b $9c0ee */
    goto L_09C0EE;
L_09C0EA:
    /* 0x09C0EA andi.w #$c0, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] & 0xC0u);
L_09C0EE:
    /* 0x09C0EE subi.l #$300, d2 */
    r->d[2] = r->d[2] - 0x300u;
L_09C0F4:
    /* 0x09C0F4 add.w d6, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + r->d[6]);
    /* 0x09C0F6 cmpi.w #$ff, d4 */
    flags = sub_flags(r->d[4] - 0xFFu, 16u, r->d[4], 0xFFu);
    /* 0x09C0FA bcs.b $9c100 */
    if (flags & FLAG_C) {
        goto L_09C100;
    }
    /* 0x09C0FC move.w #$ff, d4 */
    r->d[4] = set_word(r->d[4], 0xFFu);
L_09C100:
    /* 0x09C100 jsr $29f3a.l */
    push_long(m, r, 0x9C106u);
    if (Gl_029F3A(m, r) < 0) {
        return -1;
    }
    /* 0x09C106 movem.w d0-d1, $24(a4) */
    wr16(m, r->a[4] + 0x24u, r->d[0]);
    wr16(m, r->a[4] + 0x24u + 2u, r->d[1]);
L_09C10C:
    /* 0x09C10C move.w $6a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x6Au));
    /* 0x09C110 btst.b #$0, d0 */
    flags = (r->d[0] & (1u << (0x0u & 31u))) ? 0u : FLAG_Z;
    /* 0x09C114 bne.b $9c160 */
    if (!(flags & FLAG_Z)) {
        goto L_09C160;
    }
    /* 0x09C116 lsr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 0x1u);
    /* 0x09C118 cmpi.w #$37, d0 */
    flags = sub_flags(r->d[0] - 0x37u, 16u, r->d[0], 0x37u);
    /* 0x09C11C bhi.w $9c18e */
    if (!(flags & (FLAG_C | FLAG_Z))) {
        goto L_09C18E;
    }
    /* 0x09C120 moveq #$0, d4 */
    r->d[4] = 0x0u;
    /* 0x09C122 move.b $ff0e(a16, d0.w), d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0x9C032u + (uint32_t)(int32_t)(int16_t)r->d[0]));
    /* 0x09C128 neg.w d4 */
    r->d[4] = set_word(r->d[4], 0u - r->d[4]);
    /* 0x09C12A addi.w #$100, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + 0x100u);
    /* 0x09C12E move.w $44(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x44u));
    /* 0x09C132 neg.w d0 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);
    /* 0x09C134 addi.w #$100, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x100u);
    /* 0x09C138 mulu.w d0, d4 */
    r->d[4] = (uint32_t)((uint32_t)(uint16_t)r->d[4] * (uint32_t)(uint16_t)r->d[0]);
    /* 0x09C13A lsr.l #$8, d4 */
    r->d[4] = (uint32_t)r->d[4] >> 0x8u;
    /* 0x09C13C neg.w d4 */
    r->d[4] = set_word(r->d[4], 0u - r->d[4]);
    /* 0x09C13E addi.w #$100, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + 0x100u);
    /* 0x09C142 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    /* 0x09C148 subi.l #$200, d2 */
    r->d[2] = r->d[2] - 0x200u;
    /* 0x09C14E lea.l $c4e94.l, a0 */
    r->a[0] = 0xC4E94u;
    /* 0x09C154 move.w #$ca, d3 */
    r->d[3] = set_word(r->d[3], 0xCAu);
    /* 0x09C158 moveq #$2, d5 */
    r->d[5] = 0x2u;
    /* 0x09C15A jsr $2a04e.l */
    push_long(m, r, 0x9C160u);
    if (Gl_02A04E(m, r) < 0) {
        return -1;
    }
L_09C160:
    /* 0x09C160 cmpi.w #$4e, $6a(a4) */
    flags = sub_flags(rd16(m, r->a[4] + 0x6Au) - 0x4Eu, 16u, rd16(m, r->a[4] + 0x6Au), 0x4Eu);
    /* 0x09C166 bcs.b $9c188 */
    if (flags & FLAG_C) {
        goto L_09C188;
    }
    /* 0x09C168 moveq #$1, d2 */
    r->d[2] = 0x1u;
    /* 0x09C16A moveq #$1, d3 */
    r->d[3] = 0x1u;
    /* 0x09C16C moveq #$1, d4 */
    r->d[4] = 0x1u;
    /* 0x09C16E jsr $9c2a6(pc) */
    push_long(m, r, 0x9C172u);
    if (rom_09C2A6(m, r) < 0) {
        return -1;
    }
    /* 0x09C172 btst.b #$0, $6b(a4) */
    flags = (rd8(m, r->a[4] + 0x6Bu) & (1u << (0x0u & 31u))) ? 0u : FLAG_Z;
    /* 0x09C178 beq.b $9c188 */
    if (flags & FLAG_Z) {
        goto L_09C188;
    }
    /* 0x09C17A move.l $10(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x10u);
    /* 0x09C17E subi.l #$100, d0 */
    r->d[0] = r->d[0] - 0x100u;
    /* 0x09C184 jsr $9c37e(pc) */
    push_long(m, r, 0x9C188u);
    if (rom_09C37E(m, r) < 0) {
        return -1;
    }
L_09C188:
    /* 0x09C188 addq.w #$1, $6a(a4) */
    wr16(m, r->a[4] + 0x6Au, rd16(m, r->a[4] + 0x6Au) + 0x1u);
    /* 0x09C18C rts */
    r->a[7] += 4u;
    return 0;
L_09C18E:
    /* 0x09C18E move.l #$9c196, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9C196u);
    /* 0x09C196 btst.b #$0, $6b(a4) */
    flags = (rd8(m, r->a[4] + 0x6Bu) & (1u << (0x0u & 31u))) ? 0u : FLAG_Z;
    /* 0x09C19C bne.b $9c1a8 */
    if (!(flags & FLAG_Z)) {
        goto L_09C1A8;
    }
    /* 0x09C19E jsr $9c28c(pc) */
    push_long(m, r, 0x9C1A2u);
    if (Gl_09C28C(m, r) < 0) {
        return -1;
    }
    /* 0x09C1A2 bne.b $9c1b6 */
    if (r->d[0] != 0u) {
        goto L_09C1B6;
    }
    /* 0x09C1A4 bra.w $9c02e */
    goto L_09C02E;
L_09C1A8:
    /* 0x09C1A8 move.l $10(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x10u);
    /* 0x09C1AC subi.l #$100, d0 */
    r->d[0] = r->d[0] - 0x100u;
    /* 0x09C1B2 jsr $9c37e(pc) */
    push_long(m, r, 0x9C1B6u);
    if (rom_09C37E(m, r) < 0) {
        return -1;
    }
L_09C1B6:
    /* 0x09C1B6 addq.w #$1, $6a(a4) */
    wr16(m, r->a[4] + 0x6Au, rd16(m, r->a[4] + 0x6Au) + 0x1u);
    /* 0x09C1BA rts */
    r->a[7] += 4u;
    return 0;
L_09C1BC:
    /* 0x09C1BC jsr $9c278(pc) */
    push_long(m, r, 0x9C1C0u);
    if (rom_09C278(m, r) < 0) {
        return -1;
    }
    /* 0x09C1C0 clr.w $6a(a4) */
    wr16(m, r->a[4] + 0x6Au, 0u);
    /* 0x09C1C4 move.l #$9c1cc, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9C1CCu);
    /* 0x09C1CC tst.b $6915(a5) */
    flags = value_flags(rd8(m, r->a[5] + 0x6915u), 8u);
    /* 0x09C1D0 bmi.w $9c24c */
    if (flags & FLAG_N) {
        goto L_09C24C;
    }
    /* 0x09C1D4 movem.l $8(a4), d0-d1 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    /* 0x09C1DA addi.l #$100, d0 */
    r->d[0] = r->d[0] + 0x100u;
    /* 0x09C1E0 addi.l #$fffffd00, d1 */
    r->d[1] = r->d[1] + 0xFFFFFD00u;
    /* 0x09C1E6 add.l $6908(a5), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[5] + 0x6908u);
    /* 0x09C1EA add.l $690c(a5), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[5] + 0x690Cu);
    /* 0x09C1EE movem.l d0-d1, $8(a4) */
    wr32(m, r->a[4] + 0x8u, r->d[0]);
    wr32(m, r->a[4] + 0x8u + 4u, r->d[1]);
    /* 0x09C1F4 move.w $11(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x11u));
    /* 0x09C1F8 addi.w #$100, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x100u);
    /* 0x09C1FC move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x09C200 sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x09C204 divs.w d1, d0 */
    r->d[0] = divs_word(r->d[0], (int16_t)r->d[1]);
    /* 0x09C206 addi.w #$f0, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0xF0u);
    /* 0x09C20A cmpi.w #$1e0, d0 */
    flags = sub_flags(r->d[0] - 0x1E0u, 16u, r->d[0], 0x1E0u);
    /* 0x09C20E bhi.b $9c24c */
    if (!(flags & (FLAG_C | FLAG_Z))) {
        goto L_09C24C;
    }
    /* 0x09C210 move.l $c(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xCu);
    /* 0x09C214 divs.w d1, d0 */
    r->d[0] = divs_word(r->d[0], (int16_t)r->d[1]);
    /* 0x09C216 addi.w #$120, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x120u);
    /* 0x09C21A cmpi.w #$240, d0 */
    flags = sub_flags(r->d[0] - 0x240u, 16u, r->d[0], 0x240u);
    /* 0x09C21E bhi.b $9c24c */
    if (!(flags & (FLAG_C | FLAG_Z))) {
        goto L_09C24C;
    }
    /* 0x09C220 move.b $40(a4), d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x40u));
    /* 0x09C224 ext.w d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(int16_t)(int8_t)r->d[2]);
    /* 0x09C226 move.b $41(a4), d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x41u));
    /* 0x09C22A ext.w d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)(int16_t)(int8_t)r->d[3]);
    /* 0x09C22C move.b $42(a4), d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x42u));
    /* 0x09C230 ext.w d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(int16_t)(int8_t)r->d[4]);
    /* 0x09C232 jsr $9c2a6(pc) */
    push_long(m, r, 0x9C236u);
    if (rom_09C2A6(m, r) < 0) {
        return -1;
    }
    /* 0x09C236 btst.b #$0, $6b(a4) */
    flags = (rd8(m, r->a[4] + 0x6Bu) & (1u << (0x0u & 31u))) ? 0u : FLAG_Z;
    /* 0x09C23C beq.b $9c246 */
    if (flags & FLAG_Z) {
        goto L_09C246;
    }
    /* 0x09C23E move.l $10(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x10u);
    /* 0x09C242 jsr $9c37e(pc) */
    push_long(m, r, 0x9C246u);
    if (rom_09C37E(m, r) < 0) {
        return -1;
    }
L_09C246:
    /* 0x09C246 addq.w #$1, $6a(a4) */
    wr16(m, r->a[4] + 0x6Au, rd16(m, r->a[4] + 0x6Au) + 0x1u);
    /* 0x09C24A rts */
    r->a[7] += 4u;
    return 0;
L_09C24C:
    /* 0x09C24C move.l #$9c254, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9C254u);
    /* 0x09C254 btst.b #$0, $6b(a4) */
    flags = (rd8(m, r->a[4] + 0x6Bu) & (1u << (0x0u & 31u))) ? 0u : FLAG_Z;
    /* 0x09C25A bne.b $9c266 */
    if (!(flags & FLAG_Z)) {
        goto L_09C266;
    }
    /* 0x09C25C jsr $9c28c(pc) */
    push_long(m, r, 0x9C260u);
    if (Gl_09C28C(m, r) < 0) {
        return -1;
    }
    /* 0x09C260 bne.b $9c26e */
    if (r->d[0] != 0u) {
        goto L_09C26E;
    }
    /* 0x09C262 bra.w $9c274 */
    goto L_09C274;
L_09C266:
    /* 0x09C266 move.l $10(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x10u);
    /* 0x09C26A jsr $9c37e(pc) */
    push_long(m, r, 0x9C26Eu);
    if (rom_09C37E(m, r) < 0) {
        return -1;
    }
L_09C26E:
    /* 0x09C26E addq.w #$1, $6a(a4) */
    wr16(m, r->a[4] + 0x6Au, rd16(m, r->a[4] + 0x6Au) + 0x1u);
    /* 0x09C272 rts */
    r->a[7] += 4u;
    return 0;
L_09C274:
    /* 0x09C274 clr.w (a4) */
    wr16(m, r->a[4], 0u);
    /* 0x09C276 rts */
    r->a[7] += 4u;
    return 0;
L_09C46A:
    /* 0x09C46A move.l #$0, $8(a4) */
    wr32(m, r->a[4] + 0x8u, 0x0u);
    /* 0x09C472 move.l #$120000, $10(a4) */
    wr32(m, r->a[4] + 0x10u, 0x120000u);
    /* 0x09C47A clr.w $64(a4) */
    wr16(m, r->a[4] + 0x64u, 0u);
    /* 0x09C47E move.l #$9c486, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9C486u);
    /* 0x09C486 tst.b $6915(a5) */
    flags = value_flags(rd8(m, r->a[5] + 0x6915u), 8u);
    /* 0x09C48A bmi.b $9c4f8 */
    if (flags & FLAG_N) {
        goto L_09C4F8;
    }
    /* 0x09C48C move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x09C490 addi.l #$320, d0 */
    r->d[0] = r->d[0] + 0x320u;
    /* 0x09C496 add.l $6908(a5), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[5] + 0x6908u);
    /* 0x09C49A move.l d0, $8(a4) */
    wr32(m, r->a[4] + 0x8u, r->d[0]);
    /* 0x09C49E subq.w #$1, $64(a4) */
    {
        uint16_t old_value = (uint16_t)rd16(m, r->a[4] + 0x64u);
        uint16_t operand = (uint16_t)0x1u;
        uint16_t result = (uint16_t)(old_value - operand);
        wr16(m, r->a[4] + 0x64u, result);
        flags = sub_flags(result, 16u, old_value, operand);
    }
    /* 0x09C4A2 bpl.b $9c4f6 */
    if (!(flags & FLAG_N)) {
        goto L_09C4F6;
    }
    /* 0x09C4A4 move.w -$7f0a(a5), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[5] - 0x7F0Au));
    /* 0x09C4A8 andi.l #$fff, d2 */
    r->d[2] = r->d[2] & 0xFFFu;
    /* 0x09C4AE subi.l #$7ff, d2 */
    r->d[2] = r->d[2] - 0x7FFu;
    /* 0x09C4B4 asl.l #$8, d2 */
    r->d[2] = (uint32_t)r->d[2] << 0x8u;
    /* 0x09C4B6 add.l $10(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x10u);
    /* 0x09C4BA move.l d2, d1 */
    r->d[1] = r->d[2];
    /* 0x09C4BC asr.l #$8, d1 */
    r->d[1] = (int32_t)r->d[1] >> 0x8u;
    /* 0x09C4BE addi.w #$100, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x100u);
    /* 0x09C4C2 muls.w #$fef0, d1 */
    r->d[1] = (uint32_t)((int32_t)(int16_t)r->d[1] * (int32_t)(int16_t)0xFEF0u);
    /* 0x09C4C6 move.w -$7f08(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7F08u));
    /* 0x09C4CA andi.l #$fff, d0 */
    r->d[0] = r->d[0] & 0xFFFu;
    /* 0x09C4D0 subi.l #$7ff, d0 */
    r->d[0] = r->d[0] - 0x7FFu;
    /* 0x09C4D6 asl.l #$8, d0 */
    r->d[0] = (uint32_t)r->d[0] << 0x8u;
    /* 0x09C4D8 add.l $8(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x8u);
    /* 0x09C4DC moveq #$6, d3 */
    r->d[3] = 0x6u;
    /* 0x09C4DE moveq #$0, d4 */
    r->d[4] = 0x0u;
    /* 0x09C4E0 jsr $3a51a.l */
    push_long(m, r, 0x9C4E6u);
    if (rom_03A51A(m, r) < 0) {
        return -1;
    }
    /* 0x09C4E6 move.w -$7f0a(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7F0Au));
    /* 0x09C4EA rol.w #$3, d0 */
    r->d[0] = set_word(r->d[0], ((uint32_t)(uint16_t)r->d[0] << 0x3u) | ((uint16_t)r->d[0] >> (16u - 0x3u)));
    /* 0x09C4EC andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x3u);
    /* 0x09C4F0 addq.w #$4, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x4u);
    /* 0x09C4F2 move.w d0, $64(a4) */
    wr16(m, r->a[4] + 0x64u, r->d[0]);
L_09C4F6:
    /* 0x09C4F6 rts */
    r->a[7] += 4u;
    return 0;
L_09C4F8:
    /* 0x09C4F8 clr.w (a4) */
    wr16(m, r->a[4], 0u);
    /* 0x09C4FA rts */
    r->a[7] += 4u;
    return 0;
L_09C4FC:
    /* 0x09C4FC move.l #$fff60000, $8(a4) */
    wr32(m, r->a[4] + 0x8u, 0xFFF60000u);
    /* 0x09C504 move.l #$120000, $10(a4) */
    wr32(m, r->a[4] + 0x10u, 0x120000u);
    /* 0x09C50C clr.w $64(a4) */
    wr16(m, r->a[4] + 0x64u, 0u);
    /* 0x09C510 move.l #$9c518, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9C518u);
    /* 0x09C518 tst.b $6915(a5) */
    flags = value_flags(rd8(m, r->a[5] + 0x6915u), 8u);
    /* 0x09C51C bne.b $9c58a */
    if (!(flags & FLAG_Z)) {
        goto L_09C58A;
    }
    /* 0x09C51E move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x09C522 addi.l #$100, d0 */
    r->d[0] = r->d[0] + 0x100u;
    /* 0x09C528 add.l $6908(a5), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[5] + 0x6908u);
    /* 0x09C52C move.l d0, $8(a4) */
    wr32(m, r->a[4] + 0x8u, r->d[0]);
    /* 0x09C530 subq.w #$1, $64(a4) */
    {
        uint16_t old_value = (uint16_t)rd16(m, r->a[4] + 0x64u);
        uint16_t operand = (uint16_t)0x1u;
        uint16_t result = (uint16_t)(old_value - operand);
        wr16(m, r->a[4] + 0x64u, result);
        flags = sub_flags(result, 16u, old_value, operand);
    }
    /* 0x09C534 bpl.b $9c588 */
    if (!(flags & FLAG_N)) {
        goto L_09C588;
    }
    /* 0x09C536 move.w -$7f0a(a5), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[5] - 0x7F0Au));
    /* 0x09C53A andi.l #$7ff, d2 */
    r->d[2] = r->d[2] & 0x7FFu;
    /* 0x09C540 subi.l #$3ff, d2 */
    r->d[2] = r->d[2] - 0x3FFu;
    /* 0x09C546 asl.l #$8, d2 */
    r->d[2] = (uint32_t)r->d[2] << 0x8u;
    /* 0x09C548 add.l $10(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x10u);
    /* 0x09C54C move.l d2, d1 */
    r->d[1] = r->d[2];
    /* 0x09C54E asr.l #$8, d1 */
    r->d[1] = (int32_t)r->d[1] >> 0x8u;
    /* 0x09C550 addi.w #$100, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x100u);
    /* 0x09C554 muls.w #$110, d1 */
    r->d[1] = (uint32_t)((int32_t)(int16_t)r->d[1] * (int32_t)(int16_t)0x110u);
    /* 0x09C558 move.w -$7f08(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7F08u));
    /* 0x09C55C andi.l #$fff, d0 */
    r->d[0] = r->d[0] & 0xFFFu;
    /* 0x09C562 subi.l #$7ff, d0 */
    r->d[0] = r->d[0] - 0x7FFu;
    /* 0x09C568 asl.l #$8, d0 */
    r->d[0] = (uint32_t)r->d[0] << 0x8u;
    /* 0x09C56A add.l $8(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x8u);
    /* 0x09C56E moveq #$6, d3 */
    r->d[3] = 0x6u;
    /* 0x09C570 moveq #$1, d4 */
    r->d[4] = 0x1u;
    /* 0x09C572 jsr $3a51a.l */
    push_long(m, r, 0x9C578u);
    if (rom_03A51A(m, r) < 0) {
        return -1;
    }
    /* 0x09C578 move.w -$7f0a(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7F0Au));
    /* 0x09C57C rol.w #$3, d0 */
    r->d[0] = set_word(r->d[0], ((uint32_t)(uint16_t)r->d[0] << 0x3u) | ((uint16_t)r->d[0] >> (16u - 0x3u)));
    /* 0x09C57E andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x3u);
    /* 0x09C582 addq.w #$8, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x8u);
    /* 0x09C584 move.w d0, $64(a4) */
    wr16(m, r->a[4] + 0x64u, r->d[0]);
L_09C588:
    /* 0x09C588 rts */
    r->a[7] += 4u;
    return 0;
L_09C58A:
    /* 0x09C58A clr.w (a4) */
    wr16(m, r->a[4], 0u);
    /* 0x09C58C rts */
    r->a[7] += 4u;
    return 0;
L_09C58E:
    /* 0x09C58E move.l #$130000, d0 */
    r->d[0] = 0x130000u;
    /* 0x09C594 move.w $11(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x11u));
    /* 0x09C598 addi.w #$100, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x100u);
    /* 0x09C59C divs.w d1, d0 */
    r->d[0] = divs_word(r->d[0], (int16_t)r->d[1]);
    /* 0x09C59E neg.w d0 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);
    /* 0x09C5A0 addi.w #$100, d0 */
    {
        uint16_t old_value = (uint16_t)r->d[0];
        uint16_t operand = (uint16_t)0x100u;
        uint16_t result = (uint16_t)(old_value + operand);
        r->d[0] = set_word(r->d[0], result);
        flags = add_flags(result, 16u, old_value, operand);
    }
    /* 0x09C5A4 bpl.b $9c5a8 */
    if (!(flags & FLAG_N)) {
        goto L_09C5A8;
    }
    /* 0x09C5A6 moveq #$0, d0 */
    r->d[0] = 0x0u;
L_09C5A8:
    /* 0x09C5A8 move.w d0, $44(a4) */
    wr16(m, r->a[4] + 0x44u, r->d[0]);
    /* 0x09C5AC clr.w $64(a4) */
    wr16(m, r->a[4] + 0x64u, 0u);
    /* 0x09C5B0 move.l #$9c5b8, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9C5B8u);
    /* 0x09C5B8 subq.w #$1, $40(a4) */
    {
        uint16_t old_value = (uint16_t)rd16(m, r->a[4] + 0x40u);
        uint16_t operand = (uint16_t)0x1u;
        uint16_t result = (uint16_t)(old_value - operand);
        wr16(m, r->a[4] + 0x40u, result);
        flags = sub_flags(result, 16u, old_value, operand);
    }
    /* 0x09C5BC bmi.w $9c63a */
    if (flags & FLAG_N) {
        goto L_09C63A;
    }
    /* 0x09C5C0 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    /* 0x09C5C6 addi.l #$100, d0 */
    r->d[0] = r->d[0] + 0x100u;
    /* 0x09C5CC addi.l #$fffffd00, d1 */
    r->d[1] = r->d[1] + 0xFFFFFD00u;
    /* 0x09C5D2 add.l $6908(a5), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[5] + 0x6908u);
    /* 0x09C5D6 add.l $690c(a5), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[5] + 0x690Cu);
    /* 0x09C5DA movem.l d0-d1, $8(a4) */
    wr32(m, r->a[4] + 0x8u, r->d[0]);
    wr32(m, r->a[4] + 0x8u + 4u, r->d[1]);
    /* 0x09C5E0 move.w #$da, d3 */
    r->d[3] = set_word(r->d[3], 0xDAu);
    /* 0x09C5E4 lea.l $c48f2.l, a0 */
    r->a[0] = 0xC48F2u;
    /* 0x09C5EA move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x09C5EE jsr $29f3a.l */
    push_long(m, r, 0x9C5F4u);
    if (Gl_029F3A(m, r) < 0) {
        return -1;
    }
    /* 0x09C5F4 movem.w d0-d1, $24(a4) */
    wr16(m, r->a[4] + 0x24u, r->d[0]);
    wr16(m, r->a[4] + 0x24u + 2u, r->d[1]);
    /* 0x09C5FA subq.w #$1, $64(a4) */
    {
        uint16_t old_value = (uint16_t)rd16(m, r->a[4] + 0x64u);
        uint16_t operand = (uint16_t)0x1u;
        uint16_t result = (uint16_t)(old_value - operand);
        wr16(m, r->a[4] + 0x64u, result);
        flags = sub_flags(result, 16u, old_value, operand);
    }
    /* 0x09C5FE bpl.b $9c638 */
    if (!(flags & FLAG_N)) {
        goto L_09C638;
    }
    /* 0x09C600 moveq #$6, d3 */
    r->d[3] = 0x6u;
    /* 0x09C602 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    /* 0x09C608 addi.l #$100, d2 */
    r->d[2] = r->d[2] + 0x100u;
    /* 0x09C60E moveq #$1, d4 */
    r->d[4] = 0x1u;
    /* 0x09C610 move.l -$7f0a(a5), d5 */
    r->d[5] = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x09C614 andi.l #$3f000, d5 */
    r->d[5] = r->d[5] & 0x3F000u;
    /* 0x09C61A subi.l #$1f800, d5 */
    r->d[5] = r->d[5] - 0x1F800u;
    /* 0x09C620 add.l d5, d1 */
    r->d[1] = r->d[1] + r->d[5];
    /* 0x09C622 jsr $3a51a.l */
    push_long(m, r, 0x9C628u);
    if (rom_03A51A(m, r) < 0) {
        return -1;
    }
    /* 0x09C628 move.w -$7f0a(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7F0Au));
    /* 0x09C62C andi.w #$1f, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Fu);
    /* 0x09C630 addi.w #$10, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x10u);
    /* 0x09C634 move.w d0, $64(a4) */
    wr16(m, r->a[4] + 0x64u, r->d[0]);
L_09C638:
    /* 0x09C638 rts */
    r->a[7] += 4u;
    return 0;
L_09C63A:
    /* 0x09C63A move.w #$c1, $64(a4) */
    wr16(m, r->a[4] + 0x64u, 0xC1u);
    /* 0x09C640 move.l #$9c648, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9C648u);
    /* 0x09C648 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    /* 0x09C64E addi.l #$100, d0 */
    r->d[0] = r->d[0] + 0x100u;
    /* 0x09C654 addi.l #$fffffd00, d1 */
    r->d[1] = r->d[1] + 0xFFFFFD00u;
    /* 0x09C65A add.l $6908(a5), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[5] + 0x6908u);
    /* 0x09C65E add.l $690c(a5), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[5] + 0x690Cu);
    /* 0x09C662 movem.l d0-d1, $8(a4) */
    wr32(m, r->a[4] + 0x8u, r->d[0]);
    wr32(m, r->a[4] + 0x8u + 4u, r->d[1]);
    /* 0x09C668 move.w #$da, d3 */
    r->d[3] = set_word(r->d[3], 0xDAu);
    /* 0x09C66C lea.l $c48f2.l, a0 */
    r->a[0] = 0xC48F2u;
    /* 0x09C672 move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x09C676 jsr $29f3a.l */
    push_long(m, r, 0x9C67Cu);
    if (Gl_029F3A(m, r) < 0) {
        return -1;
    }
    /* 0x09C67C movem.w d0-d1, $24(a4) */
    wr16(m, r->a[4] + 0x24u, r->d[0]);
    wr16(m, r->a[4] + 0x24u + 2u, r->d[1]);
    /* 0x09C682 subq.w #$1, $64(a4) */
    {
        uint16_t old_value = (uint16_t)rd16(m, r->a[4] + 0x64u);
        uint16_t operand = (uint16_t)0x1u;
        uint16_t result = (uint16_t)(old_value - operand);
        wr16(m, r->a[4] + 0x64u, result);
        flags = sub_flags(result, 16u, old_value, operand);
    }
    /* 0x09C686 bmi.w $9c6d6 */
    if (flags & FLAG_N) {
        goto L_09C6D6;
    }
    /* 0x09C68A move.w $64(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x64u));
    /* 0x09C68E cmpi.w #$18, d0 */
    flags = sub_flags(r->d[0] - 0x18u, 16u, r->d[0], 0x18u);
    /* 0x09C692 bcs.b $9c6d4 */
    if (flags & FLAG_C) {
        goto L_09C6D4;
    }
    /* 0x09C694 cmpi.w #$60, d0 */
    flags = sub_flags(r->d[0] - 0x60u, 16u, r->d[0], 0x60u);
    /* 0x09C698 bls.b $9c6a2 */
    if (flags & (FLAG_C | FLAG_Z)) {
        goto L_09C6A2;
    }
    /* 0x09C69A andi.w #$1f, d0 */
    {
        uint16_t old_value = (uint16_t)r->d[0];
        uint16_t operand = (uint16_t)0x1Fu;
        uint16_t result = (uint16_t)(old_value & operand);
        r->d[0] = set_word(r->d[0], result);
        flags = value_flags(result, 16u);
    }
    /* 0x09C69E bne.b $9c6d4 */
    if (!(flags & FLAG_Z)) {
        goto L_09C6D4;
    }
    /* 0x09C6A0 bra.b $9c6a8 */
    goto L_09C6A8;
L_09C6A2:
    /* 0x09C6A2 andi.w #$7, d0 */
    {
        uint16_t old_value = (uint16_t)r->d[0];
        uint16_t operand = (uint16_t)0x7u;
        uint16_t result = (uint16_t)(old_value & operand);
        r->d[0] = set_word(r->d[0], result);
        flags = value_flags(result, 16u);
    }
    /* 0x09C6A6 bne.b $9c6d4 */
    if (!(flags & FLAG_Z)) {
        goto L_09C6D4;
    }
L_09C6A8:
    /* 0x09C6A8 moveq #$6, d3 */
    r->d[3] = 0x6u;
    /* 0x09C6AA movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    /* 0x09C6B0 addi.l #$100, d2 */
    r->d[2] = r->d[2] + 0x100u;
    /* 0x09C6B6 move.l #$ff, d4 */
    r->d[4] = 0xFFu;
    /* 0x09C6BC move.l -$7f0a(a5), d5 */
    r->d[5] = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x09C6C0 andi.l #$3f000, d5 */
    r->d[5] = r->d[5] & 0x3F000u;
    /* 0x09C6C6 subi.l #$1f800, d5 */
    r->d[5] = r->d[5] - 0x1F800u;
    /* 0x09C6CC add.l d5, d1 */
    r->d[1] = r->d[1] + r->d[5];
    /* 0x09C6CE jsr $3a51a.l */
    push_long(m, r, 0x9C6D4u);
    if (rom_03A51A(m, r) < 0) {
        return -1;
    }
L_09C6D4:
    /* 0x09C6D4 rts */
    r->a[7] += 4u;
    return 0;
L_09C6D6:
    /* 0x09C6D6 move.w #$55, -(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 0x55u);
    /* 0x09C6DA jsr $b562a.l */
    push_long(m, r, 0x9C6E0u);
    if (rom_0B562A(m, r) < 0) {
        return -1;
    }
    /* 0x09C6E0 addq.l #$2, a7 */
    r->a[7] += 0x2u;
    /* 0x09C6E2 jsr $9c278(pc) */
    push_long(m, r, 0x9C6E6u);
    if (rom_09C278(m, r) < 0) {
        return -1;
    }
    /* 0x09C6E6 clr.w $6a(a4) */
    wr16(m, r->a[4] + 0x6Au, 0u);
    /* 0x09C6EA move.w #$da, $46(a4) */
    wr16(m, r->a[4] + 0x46u, 0xDAu);
    /* 0x09C6F0 move.l #$9c6f8, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9C6F8u);
    /* 0x09C6F8 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    /* 0x09C6FE addi.l #$100, d0 */
    r->d[0] = r->d[0] + 0x100u;
    /* 0x09C704 addi.l #$fffffd00, d1 */
    r->d[1] = r->d[1] + 0xFFFFFD00u;
    /* 0x09C70A add.l $6908(a5), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[5] + 0x6908u);
    /* 0x09C70E add.l $690c(a5), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[5] + 0x690Cu);
    /* 0x09C712 movem.l d0-d1, $8(a4) */
    wr32(m, r->a[4] + 0x8u, r->d[0]);
    wr32(m, r->a[4] + 0x8u + 4u, r->d[1]);
    /* 0x09C718 cmpi.w #$5c, $6a(a4) */
    flags = sub_flags(rd16(m, r->a[4] + 0x6Au) - 0x5Cu, 16u, rd16(m, r->a[4] + 0x6Au), 0x5Cu);
    /* 0x09C71E bcc.b $9c76c */
    if (!(flags & FLAG_C)) {
        goto L_09C76C;
    }
    /* 0x09C720 lea.l $c48f2.l, a0 */
    r->a[0] = 0xC48F2u;
    /* 0x09C726 move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x09C72A move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x09C72E move.w $6a(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x6Au));
    /* 0x09C732 subq.w #$8, d6 */
    {
        uint16_t old_value = (uint16_t)r->d[6];
        uint16_t operand = (uint16_t)0x8u;
        uint16_t result = (uint16_t)(old_value - operand);
        r->d[6] = set_word(r->d[6], result);
        flags = sub_flags(result, 16u, old_value, operand);
    }
    /* 0x09C734 bmi.b $9c760 */
    if (flags & FLAG_N) {
        goto L_09C760;
    }
    /* 0x09C736 lsr.w #$2, d6 */
    {
        uint16_t old_value = (uint16_t)r->d[6];
        uint16_t operand = (uint16_t)0x2u;
        uint16_t result = (uint16_t)((uint16_t)old_value >> operand);
        r->d[6] = set_word(r->d[6], result);
        flags = value_flags(result, 16u);
    }
    /* 0x09C738 beq.b $9c74a */
    if (flags & FLAG_Z) {
        goto L_09C74A;
    }
    /* 0x09C73A cmpi.w #$9, d6 */
    flags = sub_flags(r->d[6] - 0x9u, 16u, r->d[6], 0x9u);
    /* 0x09C73E bcc.b $9c754 */
    if (!(flags & FLAG_C)) {
        goto L_09C754;
    }
    /* 0x09C740 move.w d6, d3 */
    r->d[3] = set_word(r->d[3], r->d[6]);
    /* 0x09C742 add.w d3, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] + r->d[3]);
    /* 0x09C744 addi.w #$ae, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] + 0xAEu);
    /* 0x09C748 bra.b $9c74e */
    goto L_09C74E;
L_09C74A:
    /* 0x09C74A andi.w #$c0, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] & 0xC0u);
L_09C74E:
    /* 0x09C74E subi.l #$500, d2 */
    r->d[2] = r->d[2] - 0x500u;
L_09C754:
    /* 0x09C754 add.w d6, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + r->d[6]);
    /* 0x09C756 cmpi.w #$ff, d4 */
    flags = sub_flags(r->d[4] - 0xFFu, 16u, r->d[4], 0xFFu);
    /* 0x09C75A bcs.b $9c760 */
    if (flags & FLAG_C) {
        goto L_09C760;
    }
    /* 0x09C75C move.w #$ff, d4 */
    r->d[4] = set_word(r->d[4], 0xFFu);
L_09C760:
    /* 0x09C760 jsr $29f3a.l */
    push_long(m, r, 0x9C766u);
    if (Gl_029F3A(m, r) < 0) {
        return -1;
    }
    /* 0x09C766 movem.w d0-d1, $24(a4) */
    wr16(m, r->a[4] + 0x24u, r->d[0]);
    wr16(m, r->a[4] + 0x24u + 2u, r->d[1]);
L_09C76C:
    /* 0x09C76C move.w $6a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x6Au));
    /* 0x09C770 btst.b #$0, d0 */
    flags = (r->d[0] & (1u << (0x0u & 31u))) ? 0u : FLAG_Z;
    /* 0x09C774 bne.b $9c7c0 */
    if (!(flags & FLAG_Z)) {
        goto L_09C7C0;
    }
    /* 0x09C776 lsr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 0x1u);
    /* 0x09C778 cmpi.w #$37, d0 */
    flags = sub_flags(r->d[0] - 0x37u, 16u, r->d[0], 0x37u);
    /* 0x09C77C bhi.w $9c812 */
    if (!(flags & (FLAG_C | FLAG_Z))) {
        goto L_09C812;
    }
    /* 0x09C780 moveq #$0, d4 */
    r->d[4] = 0x0u;
    /* 0x09C782 move.b $f8ae(a16, d0.w), d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0x9C032u + (uint32_t)(int32_t)(int16_t)r->d[0]));
    /* 0x09C788 neg.w d4 */
    r->d[4] = set_word(r->d[4], 0u - r->d[4]);
    /* 0x09C78A addi.w #$100, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + 0x100u);
    /* 0x09C78E move.w $44(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x44u));
    /* 0x09C792 neg.w d0 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);
    /* 0x09C794 addi.w #$100, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x100u);
    /* 0x09C798 mulu.w d0, d4 */
    r->d[4] = (uint32_t)((uint32_t)(uint16_t)r->d[4] * (uint32_t)(uint16_t)r->d[0]);
    /* 0x09C79A lsr.l #$8, d4 */
    r->d[4] = (uint32_t)r->d[4] >> 0x8u;
    /* 0x09C79C neg.w d4 */
    r->d[4] = set_word(r->d[4], 0u - r->d[4]);
    /* 0x09C79E addi.w #$100, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + 0x100u);
    /* 0x09C7A2 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    /* 0x09C7A8 subi.l #$400, d2 */
    r->d[2] = r->d[2] - 0x400u;
    /* 0x09C7AE lea.l $c4e94.l, a0 */
    r->a[0] = 0xC4E94u;
    /* 0x09C7B4 move.w #$ca, d3 */
    r->d[3] = set_word(r->d[3], 0xCAu);
    /* 0x09C7B8 moveq #$2, d5 */
    r->d[5] = 0x2u;
    /* 0x09C7BA jsr $2a04e.l */
    push_long(m, r, 0x9C7C0u);
    if (Gl_02A04E(m, r) < 0) {
        return -1;
    }
L_09C7C0:
    /* 0x09C7C0 cmpi.w #$4e, $6a(a4) */
    flags = sub_flags(rd16(m, r->a[4] + 0x6Au) - 0x4Eu, 16u, rd16(m, r->a[4] + 0x6Au), 0x4Eu);
    /* 0x09C7C6 bne.b $9c7e4 */
    if (!(flags & FLAG_Z)) {
        goto L_09C7E4;
    }
    /* 0x09C7C8 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    /* 0x09C7CE addi.l #$400, d2 */
    r->d[2] = r->d[2] + 0x400u;
    /* 0x09C7D4 move.l #$3030303, d4 */
    r->d[4] = 0x3030303u;
    /* 0x09C7DA move.w #$2f, d3 */
    r->d[3] = set_word(r->d[3], 0x2Fu);
    /* 0x09C7DE jsr $3a3b8.l */
    return -1; /* 0x03A3B8 (no capture reaches it yet, not counted) */
L_09C7E4:
    /* 0x09C7E4 cmpi.w #$4e, $6a(a4) */
    flags = sub_flags(rd16(m, r->a[4] + 0x6Au) - 0x4Eu, 16u, rd16(m, r->a[4] + 0x6Au), 0x4Eu);
    /* 0x09C7EA bcs.b $9c80c */
    if (flags & FLAG_C) {
        goto L_09C80C;
    }
    /* 0x09C7EC moveq #$2, d2 */
    r->d[2] = 0x2u;
    /* 0x09C7EE moveq #$2, d3 */
    r->d[3] = 0x2u;
    /* 0x09C7F0 moveq #$2, d4 */
    r->d[4] = 0x2u;
    /* 0x09C7F2 jsr $9c2a6(pc) */
    push_long(m, r, 0x9C7F6u);
    if (rom_09C2A6(m, r) < 0) {
        return -1;
    }
    /* 0x09C7F6 btst.b #$0, $6b(a4) */
    flags = (rd8(m, r->a[4] + 0x6Bu) & (1u << (0x0u & 31u))) ? 0u : FLAG_Z;
    /* 0x09C7FC beq.b $9c80c */
    if (flags & FLAG_Z) {
        goto L_09C80C;
    }
    /* 0x09C7FE move.l $10(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x10u);
    /* 0x09C802 subi.l #$100, d0 */
    r->d[0] = r->d[0] - 0x100u;
    /* 0x09C808 jsr $9c37e(pc) */
    push_long(m, r, 0x9C80Cu);
    if (rom_09C37E(m, r) < 0) {
        return -1;
    }
L_09C80C:
    /* 0x09C80C addq.w #$1, $6a(a4) */
    wr16(m, r->a[4] + 0x6Au, rd16(m, r->a[4] + 0x6Au) + 0x1u);
    /* 0x09C810 rts */
    r->a[7] += 4u;
    return 0;
L_09C812:
    /* 0x09C812 move.l #$9c81a, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9C81Au);
    /* 0x09C81A btst.b #$0, $6b(a4) */
    flags = (rd8(m, r->a[4] + 0x6Bu) & (1u << (0x0u & 31u))) ? 0u : FLAG_Z;
    /* 0x09C820 bne.b $9c82c */
    if (!(flags & FLAG_Z)) {
        goto L_09C82C;
    }
    /* 0x09C822 jsr $9c28c(pc) */
    push_long(m, r, 0x9C826u);
    if (Gl_09C28C(m, r) < 0) {
        return -1;
    }
    flags = value_flags(r->d[0], 32u); /* Callee condition adapts at its caller. */
    /* 0x09C826 bne.b $9c83a */
    if (!(flags & FLAG_Z)) {
        goto L_09C83A;
    }
    /* 0x09C828 bra.w $9c840 */
    goto L_09C840;
L_09C82C:
    /* 0x09C82C move.l $10(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x10u);
    /* 0x09C830 subi.l #$100, d0 */
    r->d[0] = r->d[0] - 0x100u;
    /* 0x09C836 jsr $9c37e(pc) */
    push_long(m, r, 0x9C83Au);
    if (rom_09C37E(m, r) < 0) {
        return -1;
    }
L_09C83A:
    /* 0x09C83A addq.w #$1, $6a(a4) */
    wr16(m, r->a[4] + 0x6Au, rd16(m, r->a[4] + 0x6Au) + 0x1u);
    /* 0x09C83E rts */
    r->a[7] += 4u;
    return 0;
L_09C840:
    /* 0x09C840 subq.b #$1, $6916(a5) */
    wr8(m, r->a[5] + 0x6916u, rd8(m, r->a[5] + 0x6916u) - 0x1u);
    /* 0x09C844 clr.w (a4) */
    wr16(m, r->a[4], 0u);
    /* 0x09C846 rts */
    r->a[7] += 4u;
    return 0;
}
