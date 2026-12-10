#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t value)
{
    return (reg & 0xFFFFFF00u) | value;
}

static uint32_t rotate_right(uint32_t value, uint32_t count)
{
    count &= 31u;
    return (value >> count) | (value << ((32u - count) & 31u));
}

static uint32_t divide_signed(uint32_t reg, uint16_t divisor)
{
    int64_t dividend = (int32_t)reg;
    int32_t denominator = (int16_t)divisor;
    if (denominator == 0)
        return reg;
    int64_t quotient = dividend / denominator;
    if (quotient < INT16_MIN || quotient > INT16_MAX)
        return reg;
    return ((uint32_t)(uint16_t)(dividend % denominator) << 16) | (uint16_t)quotient;
}

/* ROM 0x091AFA: Test whether a proposed offset is near an occupied slot. */
static int local_091AFA(const f3mem_t *m, f3regs_t *r)
{
    /* 0x091AFA movem.l d6-d7/a0, -(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7], r->d[6]);
    wr32(m, r->a[7] + 4u, r->d[7]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    /* 0x091AFE lea.l $80(a4), a0 */
    r->a[0] = r->a[4] + 0x80u;
    /* 0x091B02 move.w #$1f, d7 */
    r->d[7] = set_word(r->d[7], 0x1Fu);
loc_091B06:
    /* 0x091B06 cmpa.l a3, a0 */
    /* 0x091B08 beq.b $91b20 */
    if ((int32_t)(r->a[0]) == (int32_t)(r->a[3]))
        goto loc_091B20;
    /* 0x091B0A tst.w (a0) */
    /* 0x091B0C beq.b $91b20 */
    if ((uint16_t)(rd16(m, r->a[0])) == 0)
        goto loc_091B20;
    /* 0x091B0E move.l d0, d6 */
    r->d[6] = r->d[0];
    /* 0x091B10 sub.l $4(a0), d6 */
    r->d[6] = r->d[6] - rd32(m, r->a[0] + 4u);
    /* 0x091B14 bpl.b $91b18 */
    if ((int32_t)(r->d[6]) >= 0)
        goto loc_091B18;
    /* 0x091B16 neg.l d6 */
    r->d[6] = 0u - r->d[6];
loc_091B18:
    /* 0x091B18 cmpi.l #$800, d6 */
    /* 0x091B1E blt.b $91b2e */
    if ((int32_t)(r->d[6]) < (int32_t)(0x800u))
        goto loc_091B2E;
loc_091B20:
    /* 0x091B20 addq.w #$8, a0 */
    r->a[0] = r->a[0] + 8u;
    /* 0x091B22 dbra d7, $91b06 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != UINT16_MAX)
        goto loc_091B06;
    /* 0x091B26 moveq #$0, d6 */
    r->d[6] = 0u;
    /* 0x091B28 movem.l (a7)+, d6-d7/a0 */
    r->d[6] = rd32(m, r->a[7]);
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0x091B2C rts */
    r->a[7] += 4u;
    return 0;
loc_091B2E:
    /* 0x091B2E moveq #$1, d6 */
    r->d[6] = 1u;
    /* 0x091B30 movem.l (a7)+, d6-d7/a0 */
    r->d[6] = rd32(m, r->a[7]);
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0x091B34 rts */
    r->a[7] += 4u;
    return 1;
}

/* ROM 0x091A7A: Choose and initialize a free offset slot. */
int Gl_091A7A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x091A7A movem.l d0-d2/a3, -(a7) */
    r->a[7] -= 16u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 0xCu, r->a[3]);
    /* 0x091A7E cmpi.w #$3c, $64(a4) */
    /* 0x091A84 ble.b $91af4 */
    if ((int16_t)(rd16(m, r->a[4] + 0x64u)) <= (int16_t)(0x3Cu))
        goto loc_091AF4;
    /* 0x091A86 move.b $66(a4), d0 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[4] + 0x66u));
    /* 0x091A8A cmp.b $41(a4), d0 */
    /* 0x091A8E bge.b $91af4 */
    if ((int8_t)(r->d[0]) >= (int8_t)(rd8(m, r->a[4] + 0x41u)))
        goto loc_091AF4;
    /* 0x091A90 lea.l $80(a4), a3 */
    r->a[3] = r->a[4] + 0x80u;
    /* 0x091A94 move.w #$1f, d2 */
    r->d[2] = set_word(r->d[2], 0x1Fu);
loc_091A98:
    /* 0x091A98 tst.w (a3) */
    /* 0x091A9A beq.b $91aa4 */
    if ((uint16_t)(rd16(m, r->a[3])) == 0)
        goto loc_091AA4;
    /* 0x091A9C addq.w #$8, a3 */
    r->a[3] = r->a[3] + 8u;
    /* 0x091A9E dbra d2, $91a98 */
    r->d[2] = set_word(r->d[2], r->d[2] - 1u);
    if ((uint16_t)r->d[2] != UINT16_MAX)
        goto loc_091A98;
    /* 0x091AA2 bra.b $91af4 */
    goto loc_091AF4;
loc_091AA4:
    /* 0x091AA4 move.w #$1, (a3) */
    wr16(m, r->a[3], 1u);
    /* 0x091AA8 move.l -$7f0a(a5), d0 */
    r->d[0] = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x091AAC ror.l d2, d0 */
    r->d[0] = rotate_right(r->d[0], r->d[2]);
    /* 0x091AAE move.l d0, d1 */
    r->d[1] = r->d[0];
    /* 0x091AB0 andi.l #$ff, d1 */
    r->d[1] = r->d[1] & 0xFFu;
    /* 0x091AB6 divs.w #$6, d1 */
    r->d[1] = divide_signed(r->d[1], 6u);
    /* 0x091ABA swap d1 */
    r->d[1] = rotate_right(r->d[1], 16u);
    /* 0x091ABC move.b d1, $2(a3) */
    wr8(m, r->a[3] + 2u, r->d[1]);
    /* 0x091AC0 moveq #$0, d3 */
    r->d[3] = 0u;
    /* 0x091AC2 move.l d0, d2 */
    r->d[2] = r->d[0];
loc_091AC4:
    /* 0x091AC4 ror.l #$3, d2 */
    r->d[2] = rotate_right(r->d[2], 3u);
    /* 0x091AC6 move.l d2, d0 */
    r->d[0] = r->d[2];
    /* 0x091AC8 andi.l #$ffff, d0 */
    r->d[0] = r->d[0] & 0xFFFFu;
    /* 0x091ACE divs.w #$30, d0 */
    r->d[0] = divide_signed(r->d[0], 0x30u);
    /* 0x091AD2 swap d0 */
    r->d[0] = rotate_right(r->d[0], 16u);
    /* 0x091AD4 ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    /* 0x091AD6 subi.l #$18, d0 */
    r->d[0] = r->d[0] - 0x18u;
    /* 0x091ADC lsl.l #$8, d0 */
    r->d[0] = r->d[0] << 8u;
    /* 0x091ADE jsr $91afa(pc) */
    push_long(m, r, 0x91AE2u);
    /* 0x091AE2 beq.b $91aec */
    if (local_091AFA(m, r) == 0)
        goto loc_091AEC;
    /* 0x091AE4 addq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] + 1u);
    /* 0x091AE6 cmpi.w #$4, d3 */
    /* 0x091AEA ble.b $91ac4 */
    if ((int16_t)(r->d[3]) <= (int16_t)(4u))
        goto loc_091AC4;
loc_091AEC:
    /* 0x091AEC move.l d0, $4(a3) */
    wr32(m, r->a[3] + 4u, r->d[0]);
    /* 0x091AF0 addq.b #$1, $66(a4) */
    wr8(m, r->a[4] + 0x66u, rd8(m, r->a[4] + 0x66u) + 1u);
loc_091AF4:
    /* 0x091AF4 movem.l (a7)+, d0-d2/a3 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 0xCu);
    r->a[7] += 16u;
    /* 0x091AF8 rts */
    r->a[7] += 4u;
    return 0;
}
