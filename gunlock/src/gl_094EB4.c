/* ROM 0x094EB4: Initialize and update the attached projectile and its display record. */
#include "gl_auto.h"

static void set_nz(f3regs_t *r, uint32_t value, uint32_t sign_bit)
{
    value &= sign_bit | (sign_bit - 1u);
    r->sr = (r->sr & ~15u) | (value == 0u ? 4u : 0u) |
            (value & sign_bit ? 8u : 0u);
}

static void set_arithmetic_flags(f3regs_t *r, uint32_t left, uint32_t right,
                                 uint32_t result, uint32_t sign_bit,
                                 int subtract, int update_extend)
{
    uint32_t mask = sign_bit | (sign_bit - 1u);
    left &= mask;
    right &= mask;
    result &= mask;
    int carry = subtract ? right > left : result < left;
    uint32_t overflow = (left ^ result) &
                        (subtract ? (left ^ right) : ~(left ^ right));
    set_nz(r, result, sign_bit);
    if (overflow & sign_bit)
        r->sr |= 2u;
    if (carry)
        r->sr |= 1u;
    if (update_extend)
        r->sr = (r->sr & ~16u) | (carry ? 16u : 0u);
}

static void set_shift_flags(f3regs_t *r, uint32_t value, uint32_t sign_bit,
                            uint32_t carry, int update_extend)
{
    set_nz(r, value, sign_bit);
    r->sr |= carry;
    if (update_extend)
        r->sr = (r->sr & ~16u) | (carry << 4);
}

static void divide_signed_word(f3regs_t *r, uint32_t *dest, uint32_t value)
{
    int64_t dividend = (int32_t)*dest;
    int32_t divisor = (int16_t)value;
    int64_t quotient = dividend / divisor;
    if (quotient < -32768 || quotient > 32767) {
        r->sr = (r->sr & ~3u) | 2u;
        return;
    }
    *dest = ((uint32_t)(uint16_t)(dividend % divisor) << 16) | (uint16_t)quotient;
    set_nz(r, (uint32_t)quotient, 0x8000u);
}

static int sub_009E4E(const f3mem_t *m, f3regs_t *r);
static int sub_009E5E(const f3mem_t *m, f3regs_t *r);
static int sub_029E7E(const f3mem_t *m, f3regs_t *r);
static int sub_095040(const f3mem_t *m, f3regs_t *r);
static int sub_0950AE(const f3mem_t *m, f3regs_t *r);
static int sub_0952DA(const f3mem_t *m, f3regs_t *r);

/* ROM 0x009E4E: Read a signed cosine-table sample from the low byte of D0. */
static int sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->a[0] = 0x9EF6u;
    /* 0x009E52 andi.w #$ff, d0 */
    {
        uint32_t source = 0xFFu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = set_word(r->d[0], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x009E56 move.w (a0, d0.w * 2), d0 */
    {
        uint32_t value = rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x009E5A ext.l d0 */
    {
        uint32_t result = (uint32_t)(int32_t)(int16_t)r->d[0];
        r->d[0] = result;
        set_nz(r, result, 0x80000000u);
    }
    /* 0x009E5C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x009E5E: Read a signed sine-table sample from the low byte of D0. */
static int sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E5E lea.l $9f76(pc), a0 */
    r->a[0] = 0x9F76u;
    /* 0x009E62 andi.w #$ff, d0 */
    {
        uint32_t source = 0xFFu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = set_word(r->d[0], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x009E66 move.w (a0, d0.w * 2), d0 */
    {
        uint32_t value = rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x009E6A ext.l d0 */
    {
        uint32_t result = (uint32_t)(int32_t)(int16_t)r->d[0];
        r->d[0] = result;
        set_nz(r, result, 0x80000000u);
    }
    /* 0x009E6C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x029E7E: Project and append a render packet with fixed scale. */
static int sub_029E7E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x029E7E move.w -$291a(a5), d6 */
    {
        uint32_t value = rd16(m, r->a[5] - 0x291Au);
        r->d[6] = set_word(r->d[6], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x029E82 cmpi.w #$7f, d6 */
    {
        uint32_t source = 0x7Fu;
        uint32_t destination = r->d[6];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x029E86 bge.w $29ece */
    if ((((r->sr >> 2) ^ r->sr) & 2u) == 0)
        goto loc_029ECE;
    /* 0x029E8A asr.l #$8, d2 */
    {
        uint32_t value = (uint32_t)r->d[2];
        uint32_t result = (uint32_t)((int32_t)value >> 8u);
        r->d[2] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 7u) & 1u, 1);
    }
    /* 0x029E8C addi.w #$100, d2 */
    {
        uint32_t source = 0x100u;
        uint32_t destination = r->d[2];
        uint32_t result = destination + source;
        r->d[2] = set_word(r->d[2], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x029E90 bmi.b $29ece */
    if ((r->sr & 8u))
        goto loc_029ECE;
    /* 0x029E92 beq.b $29ece */
    if ((r->sr & 4u))
        goto loc_029ECE;
    /* 0x029E94 sub.l -$2968(a5), d0 */
    {
        uint32_t source = rd32(m, r->a[5] - 0x2968u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x029E98 divs.w d2, d0 */
    {
        uint32_t divisor = (uint16_t)r->d[2];
        if ((uint16_t)divisor == 0u)
            return -1;
        divide_signed_word(r, &r->d[0], divisor);
    }
    /* 0x029E9A divs.w d2, d1 */
    {
        uint32_t divisor = (uint16_t)r->d[2];
        if ((uint16_t)divisor == 0u)
            return -1;
        divide_signed_word(r, &r->d[1], divisor);
    }
    /* 0x029E9C addq.w #$1, d6 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[6];
        uint32_t result = destination + source;
        r->d[6] = set_word(r->d[6], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x029E9E move.w d6, -$291a(a5) */
    {
        uint32_t value = (uint16_t)r->d[6];
        wr16(m, (r->a[5] - 0x291Au), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x029EA2 movea.l -$2918(a5), a1 */
    {
        uint32_t value = rd32(m, r->a[5] - 0x2918u);
        r->a[1] = value;
    }
    /* 0x029EA6 move.w d6, (a1)+ */
    {
        uint32_t value = (uint16_t)r->d[6];
        uint32_t address_1 = r->a[1];
        r->a[1] += 2u;
        wr16(m, (address_1), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x029EA8 move.w d2, (a1)+ */
    {
        uint32_t value = (uint16_t)r->d[2];
        uint32_t address_1 = r->a[1];
        r->a[1] += 2u;
        wr16(m, (address_1), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x029EAA move.l a1, -$2918(a5) */
    {
        uint32_t value = r->a[1];
        wr32(m, (r->a[5] - 0x2918u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x029EAE movea.l -$2914(a5), a1 */
    {
        uint32_t value = rd32(m, r->a[5] - 0x2914u);
        r->a[1] = value;
    }
    /* 0x029EB2 clr.w (a1)+ */
    {
        uint32_t address_0 = r->a[1];
        r->a[1] += 2u;
        wr16(m, (address_0), 0u);
        set_nz(r, 0u, 0x8000u);
    }
    /* 0x029EB4 moveq #$0, d4 */
    r->d[4] = 0u;
    set_nz(r, r->d[4], 0x80000000u);
    /* 0x029EB6 move.w d4, (a1)+ */
    {
        uint32_t value = (uint16_t)r->d[4];
        uint32_t address_1 = r->a[1];
        r->a[1] += 2u;
        wr16(m, (address_1), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x029EB8 move.w d3, (a1)+ */
    {
        uint32_t value = (uint16_t)r->d[3];
        uint32_t address_1 = r->a[1];
        r->a[1] += 2u;
        wr16(m, (address_1), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x029EBA move.w d0, (a1)+ */
    {
        uint32_t value = (uint16_t)r->d[0];
        uint32_t address_1 = r->a[1];
        r->a[1] += 2u;
        wr16(m, (address_1), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x029EBC move.w d1, (a1)+ */
    {
        uint32_t value = (uint16_t)r->d[1];
        uint32_t address_1 = r->a[1];
        r->a[1] += 2u;
        wr16(m, (address_1), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x029EBE move.w d5, (a1)+ */
    {
        uint32_t value = (uint16_t)r->d[5];
        uint32_t address_1 = r->a[1];
        r->a[1] += 2u;
        wr16(m, (address_1), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x029EC0 move.l a0, (a1)+ */
    {
        uint32_t value = r->a[0];
        uint32_t address_1 = r->a[1];
        r->a[1] += 4u;
        wr32(m, (address_1), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x029EC2 move.l #$3247c, (a1)+ */
    {
        uint32_t value = 0x3247Cu;
        uint32_t address_1 = r->a[1];
        r->a[1] += 4u;
        wr32(m, (address_1), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x029EC8 move.l a1, -$2914(a5) */
    {
        uint32_t value = r->a[1];
        wr32(m, (r->a[5] - 0x2914u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x029ECC rts */
    r->a[7] += 4u;
    return 0;
loc_029ECE:
    /* 0x029ECE move.w #$7ff, d0 */
    {
        uint32_t value = 0x7FFu;
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x029ED2 move.w #$7ff, d1 */
    {
        uint32_t value = 0x7FFu;
        r->d[1] = set_word(r->d[1], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x029ED6 move.w #$ffff, d2 */
    {
        uint32_t value = 0xFFFFu;
        r->d[2] = set_word(r->d[2], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x029EDA rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x095040: Refresh the attached object position and smooth the parent position deltas. */
static int sub_095040(const f3mem_t *m, f3regs_t *r)
{
    /* 0x095040 movea.l $60(a4), a1 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x60u);
        r->a[1] = value;
    }
    /* 0x095044 move.l $8(a1), d0 */
    {
        uint32_t value = rd32(m, r->a[1] + 0x8u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x095048 move.l $c(a1), d1 */
    {
        uint32_t value = rd32(m, r->a[1] + 0xCu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09504C move.l d0, d2 */
    {
        uint32_t value = r->d[0];
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09504E move.l d1, d3 */
    {
        uint32_t value = r->d[1];
        r->d[3] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x095050 add.l $64(a4), d0 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x64u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x095054 add.l $68(a4), d1 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x68u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x095058 move.l d0, $8(a4) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[4] + 0x8u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09505C move.l d1, $c(a4) */
    {
        uint32_t value = r->d[1];
        wr32(m, (r->a[4] + 0xCu), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x095060 sub.l $6c(a4), d2 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x6Cu);
        uint32_t destination = r->d[2];
        uint32_t result = destination - source;
        r->d[2] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x095064 sub.l $70(a4), d3 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x70u);
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        r->d[3] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x095068 asr.l #$4, d2 */
    {
        uint32_t value = (uint32_t)r->d[2];
        uint32_t result = (uint32_t)((int32_t)value >> 4u);
        r->d[2] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 3u) & 1u, 1);
    }
    /* 0x09506A asr.l #$4, d3 */
    {
        uint32_t value = (uint32_t)r->d[3];
        uint32_t result = (uint32_t)((int32_t)value >> 4u);
        r->d[3] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 3u) & 1u, 1);
    }
    /* 0x09506C add.l d2, $6c(a4) */
    {
        uint32_t source = r->d[2];
        uint32_t destination = rd32(m, (r->a[4] + 0x6Cu));
        uint32_t result = destination + source;
        wr32(m, (r->a[4] + 0x6Cu), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x095070 add.l d3, $70(a4) */
    {
        uint32_t source = r->d[3];
        uint32_t destination = rd32(m, (r->a[4] + 0x70u));
        uint32_t result = destination + source;
        wr32(m, (r->a[4] + 0x70u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x095074 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x0950AE: Tick the projectile flash timer and queue its sprite when active. */
static int sub_0950AE(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0950AE cmpi.b #$5, $3a(a4) */
    {
        uint32_t source = 0x5u;
        uint32_t destination = rd8(m, (r->a[4] + 0x3Au));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 0);
    }
    /* 0x0950B4 bge.b $950f6 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) == 0)
        goto loc_0950F6;
    /* 0x0950B6 lea.l $c467e.l, a0 */
    r->a[0] = 0xC467Eu;
    /* 0x0950BC movem.l $8(a4), d0-d2 */
    {
        uint32_t base = r->a[4] + 0x8u;
        r->d[0] = rd32(m, base);
        r->d[1] = rd32(m, base + 0x4u);
        r->d[2] = rd32(m, base + 0x8u);
    }
    /* 0x0950C2 subi.l #$200, d2 */
    {
        uint32_t source = 0x200u;
        uint32_t destination = r->d[2];
        uint32_t result = destination - source;
        r->d[2] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x0950C8 move.w #$24, d3 */
    {
        uint32_t value = 0x24u;
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0950CC tst.b $41(a4) */
    set_nz(r, rd8(m, (r->a[4] + 0x41u)), 0x80u);
    /* 0x0950D0 sne.b d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((!(r->sr & 4u)) ? 0xFFu : 0u);
    /* 0x0950D2 andi.w #$5, d5 */
    {
        uint32_t source = 0x5u;
        uint32_t destination = r->d[5];
        uint32_t result = destination & source;
        r->d[5] = set_word(r->d[5], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x0950D6 add.b $3a(a4), d5 */
    {
        uint32_t source = rd8(m, r->a[4] + 0x3Au);
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 0, 1);
    }
    /* 0x0950DA jsr $29e7e.l */
    push_long(m, r, 0x950E0u);
    if (sub_029E7E(m, r) < 0)
        return -1;
    /* 0x0950E0 tst.b $3b(a4) */
    set_nz(r, rd8(m, (r->a[4] + 0x3Bu)), 0x80u);
    /* 0x0950E4 bne.b $950f6 */
    if (!(r->sr & 4u))
        goto loc_0950F6;
    /* 0x0950E6 moveq #$0, d5 */
    r->d[5] = 0u;
    set_nz(r, r->d[5], 0x80000000u);
    /* 0x0950E8 move.b $3a(a4), d5 */
    {
        uint32_t value = rd8(m, r->a[4] + 0x3Au);
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x0950EC move.b $950fc(pc, d5.w), $3b(a4) */
    {
        uint32_t value = rd8(m, 0x950FCu + (uint32_t)(int32_t)(int16_t)r->d[5]);
        wr8(m, (r->a[4] + 0x3Bu), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x0950F2 addq.b #$1, $3a(a4) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd8(m, (r->a[4] + 0x3Au));
        uint32_t result = destination + source;
        wr8(m, (r->a[4] + 0x3Au), result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 0, 1);
    }
loc_0950F6:
    /* 0x0950F6 subq.b #$1, $3b(a4) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd8(m, (r->a[4] + 0x3Bu));
        uint32_t result = destination - source;
        wr8(m, (r->a[4] + 0x3Bu), result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 1);
    }
    /* 0x0950FA rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0952DA: Render the projectile and advance its animation phase. */
static int sub_0952DA(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0952DA lea.l $a0(a4), a3 */
    r->a[3] = r->a[4] + 0xA0u;
    /* 0x0952DE cmpi.w #$4, (a3) */
    {
        uint32_t source = 0x4u;
        uint32_t destination = rd16(m, (r->a[3]));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x0952E2 beq.w $95362 */
    if ((r->sr & 4u))
        goto loc_095362;
    /* 0x0952E6 move.w $18(a3), d5 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x18u);
        r->d[5] = set_word(r->d[5], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0952EA move.w $8c(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x8Cu);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0952EE andi.w #$1, d3 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[3];
        uint32_t result = destination & source;
        r->d[3] = set_word(r->d[3], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x0952F2 lsl.w #$1, d3 */
    {
        uint32_t value = (uint16_t)r->d[3];
        uint32_t result = value << 1u;
        r->d[3] = set_word(r->d[3], result);
        set_shift_flags(r, result, 0x8000u, (value >> 15u) & 1u, 1);
    }
    /* 0x0952F4 addi.w #$24, d3 */
    {
        uint32_t source = 0x24u;
        uint32_t destination = r->d[3];
        uint32_t result = destination + source;
        r->d[3] = set_word(r->d[3], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x0952F8 cmpi.w #$6b, d5 */
    {
        uint32_t source = 0x6Bu;
        uint32_t destination = r->d[5];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x0952FC bge.b $95310 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) == 0)
        goto loc_095310;
    /* 0x0952FE addq.w #$2, d3 */
    {
        uint32_t source = 0x2u;
        uint32_t destination = r->d[3];
        uint32_t result = destination + source;
        r->d[3] = set_word(r->d[3], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x095300 cmpi.w #$47, d5 */
    {
        uint32_t source = 0x47u;
        uint32_t destination = r->d[5];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x095304 bge.b $95310 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) == 0)
        goto loc_095310;
    /* 0x095306 addq.w #$2, d3 */
    {
        uint32_t source = 0x2u;
        uint32_t destination = r->d[3];
        uint32_t result = destination + source;
        r->d[3] = set_word(r->d[3], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x095308 cmpi.w #$23, d5 */
    {
        uint32_t source = 0x23u;
        uint32_t destination = r->d[5];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09530C bge.b $95310 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) == 0)
        goto loc_095310;
    /* 0x09530E addq.w #$2, d3 */
    {
        uint32_t source = 0x2u;
        uint32_t destination = r->d[3];
        uint32_t result = destination + source;
        r->d[3] = set_word(r->d[3], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
loc_095310:
    /* 0x095310 tst.w $1a(a3) */
    set_nz(r, rd16(m, (r->a[3] + 0x1Au)), 0x8000u);
    /* 0x095314 bmi.b $95320 */
    if ((r->sr & 8u))
        goto loc_095320;
    /* 0x095316 subq.w #$1, $1a(a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Au));
        uint32_t result = destination - source;
        wr16(m, (r->a[3] + 0x1Au), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09531A bmi.b $95320 */
    if ((r->sr & 8u))
        goto loc_095320;
    /* 0x09531C move.w #$2e, d3 */
    {
        uint32_t value = 0x2Eu;
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
loc_095320:
    /* 0x095320 lea.l $c46a8.l, a0 */
    r->a[0] = 0xC46A8u;
    /* 0x095326 movem.l $4(a3), d0-d2 */
    {
        uint32_t base = r->a[3] + 0x4u;
        r->d[0] = rd32(m, base);
        r->d[1] = rd32(m, base + 0x4u);
        r->d[2] = rd32(m, base + 0x8u);
    }
    /* 0x09532C moveq #$0, d5 */
    r->d[5] = 0u;
    set_nz(r, r->d[5], 0x80000000u);
    /* 0x09532E move.b $2(a3), d5 */
    {
        uint32_t value = rd8(m, r->a[3] + 0x2u);
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x095332 addq.b #$4, d5 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 0, 1);
    }
    /* 0x095334 lsr.b #$3, d5 */
    {
        uint32_t value = (uint8_t)r->d[5];
        uint32_t result = value >> 3u;
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(result);
        set_shift_flags(r, result, 0x80u, (value >> 2u) & 1u, 1);
    }
    /* 0x095336 tst.l d2 */
    set_nz(r, r->d[2], 0x80000000u);
    /* 0x095338 beq.b $95342 */
    if ((r->sr & 4u))
        goto loc_095342;
    /* 0x09533A jsr $29b76.l */
    push_long(m, r, 0x95340u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x095340 bra.b $95386 */
    goto loc_095386;
loc_095342:
    /* 0x095342 jsr $2d784.l */
    push_long(m, r, 0x95348u);
    if (Gl_02D784(m, r) < 0)
        return -1;
    /* 0x095348 addi.w #$80, d0 */
    {
        uint32_t source = 0x80u;
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09534C cmpi.w #$100, d0 */
    {
        uint32_t source = 0x100u;
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x095350 bhi.b $9535c */
    if (!(r->sr & 5u))
        goto loc_09535C;
    /* 0x095352 addi.w #$b0, d1 */
    {
        uint32_t source = 0xB0u;
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = set_word(r->d[1], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x095356 cmpi.w #$160, d1 */
    {
        uint32_t source = 0x160u;
        uint32_t destination = r->d[1];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09535A bls.b $95386 */
    if ((r->sr & 5u))
        goto loc_095386;
loc_09535C:
    /* 0x09535C move.w #$ffff, (a3) */
    {
        uint32_t value = 0xFFFFu;
        wr16(m, (r->a[3]), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x095360 bra.b $95386 */
    goto loc_095386;
loc_095362:
    /* 0x095362 lea.l $c46a8.l, a0 */
    r->a[0] = 0xC46A8u;
    /* 0x095368 movem.l $4(a3), d0-d2 */
    {
        uint32_t base = r->a[3] + 0x4u;
        r->d[0] = rd32(m, base);
        r->d[1] = rd32(m, base + 0x4u);
        r->d[2] = rd32(m, base + 0x8u);
    }
    /* 0x09536E move.w #$24, d3 */
    {
        uint32_t value = 0x24u;
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x095372 move.w $1c(a3), d4 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Cu);
        r->d[4] = set_word(r->d[4], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x095376 moveq #$0, d5 */
    r->d[5] = 0u;
    set_nz(r, r->d[5], 0x80000000u);
    /* 0x095378 move.b $2(a3), d5 */
    {
        uint32_t value = rd8(m, r->a[3] + 0x2u);
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x09537C addq.b #$4, d5 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 0, 1);
    }
    /* 0x09537E lsr.b #$3, d5 */
    {
        uint32_t value = (uint8_t)r->d[5];
        uint32_t result = value >> 3u;
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(result);
        set_shift_flags(r, result, 0x80u, (value >> 2u) & 1u, 1);
    }
    /* 0x095380 jsr $2d7c4.l */
    push_long(m, r, 0x95386u);
    if (Gl_02D7C4(m, r) < 0)
        return -1;
loc_095386:
    /* 0x095386 addq.w #$1, $8c(a4) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[4] + 0x8Cu));
        uint32_t result = destination + source;
        wr16(m, (r->a[4] + 0x8Cu), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09538A rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_094EB4(const f3mem_t *m, f3regs_t *r)
{
    /* 0x094EB4 tst.w -$5ce4(a5) */
    set_nz(r, rd16(m, (r->a[5] - 0x5CE4u)), 0x8000u);
    /* 0x094EB8 bne.w $94958 */
    if (!(r->sr & 4u))
        goto loc_094958;
    /* 0x094EBC move.b -$34ef(a5), d0 */
    {
        uint32_t value = rd8(m, r->a[5] - 0x34EFu);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x094EC0 andi.b #$3, d0 */
    {
        uint32_t source = 0x3u;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(result);
        set_nz(r, result, 0x80u);
    }
    /* 0x094EC4 beq.w $94958 */
    if ((r->sr & 4u))
        goto loc_094958;
    /* 0x094EC8 tst.b $40(a4) */
    set_nz(r, rd8(m, (r->a[4] + 0x40u)), 0x80u);
    /* 0x094ECC beq.b $94ed6 */
    if ((r->sr & 4u))
        goto loc_094ED6;
    /* 0x094ECE move.l #$9470c, $60(a4) */
    {
        uint32_t value = 0x9470Cu;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
loc_094ED6:
    /* 0x094ED6 movea.l $60(a4), a1 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x60u);
        r->a[1] = value;
    }
    /* 0x094EDA move.l $8(a4), d0 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x8u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x094EDE move.l $c(a4), d1 */
    {
        uint32_t value = rd32(m, r->a[4] + 0xCu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x094EE2 sub.l $8(a1), d0 */
    {
        uint32_t source = rd32(m, r->a[1] + 0x8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x094EE6 sub.l $c(a1), d1 */
    {
        uint32_t source = rd32(m, r->a[1] + 0xCu);
        uint32_t destination = r->d[1];
        uint32_t result = destination - source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x094EEA move.l d0, $64(a4) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[4] + 0x64u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x094EEE move.l d1, $68(a4) */
    {
        uint32_t value = r->d[1];
        wr32(m, (r->a[4] + 0x68u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x094EF2 lea.l $a0(a4), a3 */
    r->a[3] = r->a[4] + 0xA0u;
    /* 0x094EF6 move.w #$1, (a3) */
    {
        uint32_t value = 0x1u;
        wr16(m, (r->a[3]), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x094EFA movem.l $8(a4), d0-d2 */
    {
        uint32_t base = r->a[4] + 0x8u;
        r->d[0] = rd32(m, base);
        r->d[1] = rd32(m, base + 0x4u);
        r->d[2] = rd32(m, base + 0x8u);
    }
    /* 0x094F00 movem.l d0-d2, $4(a3) */
    {
        uint32_t base = r->a[3] + 0x4u;
        wr32(m, base, r->d[0]);
        wr32(m, base + 0x4u, r->d[1]);
        wr32(m, base + 0x8u, r->d[2]);
    }
    /* 0x094F06 move.b $42(a4), d0 */
    {
        uint32_t value = rd8(m, r->a[4] + 0x42u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x094F0A move.b d0, $2(a3) */
    {
        uint32_t value = (uint8_t)r->d[0];
        wr8(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x094F0E move.b d0, $3(a3) */
    {
        uint32_t value = (uint8_t)r->d[0];
        wr8(m, (r->a[3] + 0x3u), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x094F12 move.w #$8f, $18(a3) */
    {
        uint32_t value = 0x8Fu;
        wr16(m, (r->a[3] + 0x18u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x094F18 moveq #$0, d0 */
    r->d[0] = 0u;
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x094F1A move.w d0, $1a(a3) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[3] + 0x1Au), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x094F1E move.w d0, $1c(a3) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[3] + 0x1Cu), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x094F22 move.l d0, $10(a3) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[3] + 0x10u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x094F26 move.l d0, $14(a3) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[3] + 0x14u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x094F2A clr.w $8c(a4) */
    wr16(m, (r->a[4] + 0x8Cu), 0u);
    set_nz(r, 0u, 0x8000u);
    /* 0x094F2E move.w -$5cf0(a5), d0 */
    {
        uint32_t value = rd16(m, r->a[5] - 0x5CF0u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x094F32 move.w $6fa(a16, d0.w * 2), $82(a4) */
    {
        uint32_t value = rd16(m, 0x9562Eu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u);
        wr16(m, (r->a[4] + 0x82u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x094F3A move.l #$94f42, $4(a4) */
    {
        uint32_t value = 0x94F42u;
        wr32(m, (r->a[4] + 0x4u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x094F42 tst.w -$5ce4(a5) */
    set_nz(r, rd16(m, (r->a[5] - 0x5CE4u)), 0x8000u);
    /* 0x094F46 bne.w $94958 */
    if (!(r->sr & 4u))
        goto loc_094958;
    /* 0x094F4A tst.w $a0(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0xA0u)), 0x8000u);
    /* 0x094F4E bmi.w $94958 */
    if ((r->sr & 8u))
        goto loc_094958;
    /* 0x094F52 jsr $95040(pc) */
    push_long(m, r, 0x94F56u);
    if (sub_095040(m, r) < 0)
        return -1;
    /* 0x094F56 lea.l $a0(a4), a3 */
    r->a[3] = r->a[4] + 0xA0u;
    /* 0x094F5A move.b $2(a3), d0 */
    {
        uint32_t value = rd8(m, r->a[3] + 0x2u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x094F5E move.b d0, d1 */
    {
        uint32_t value = (uint8_t)r->d[0];
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x094F60 jsr $9e5e.l */
    push_long(m, r, 0x94F66u);
    if (sub_009E5E(m, r) < 0)
        return -1;
    /* 0x094F66 muls.w $82(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(rd16(m, r->a[4] + 0x82u)) * (int32_t)(int16_t)r->d[0]);
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x094F6A asr.l #$8, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 8u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 7u) & 1u, 1);
    }
    /* 0x094F6C asr.l #$6, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 6u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 5u) & 1u, 1);
    }
    /* 0x094F6E sub.l $10(a3), d0 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x10u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x094F72 asr.l #$3, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 3u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 2u) & 1u, 1);
    }
    /* 0x094F74 add.l d0, $10(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x10u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x10u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x094F78 move.b d1, d0 */
    {
        uint32_t value = (uint8_t)r->d[1];
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x094F7A jsr $9e4e.l */
    push_long(m, r, 0x94F80u);
    if (sub_009E4E(m, r) < 0)
        return -1;
    /* 0x094F80 muls.w $82(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(rd16(m, r->a[4] + 0x82u)) * (int32_t)(int16_t)r->d[0]);
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x094F84 asr.l #$8, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 8u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 7u) & 1u, 1);
    }
    /* 0x094F86 asr.l #$6, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 6u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 5u) & 1u, 1);
    }
    /* 0x094F88 sub.l $14(a3), d0 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x14u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x094F8C asr.l #$3, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 3u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 2u) & 1u, 1);
    }
    /* 0x094F8E add.l d0, $14(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x14u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x14u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x094F92 move.l $10(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x10u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x094F96 move.l $14(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x14u);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x094F9A add.l $4(a3), d0 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x4u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x094F9E add.l $8(a3), d1 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x8u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x094FA2 move.l d0, $4(a3) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[3] + 0x4u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x094FA6 move.l d1, $8(a3) */
    {
        uint32_t value = r->d[1];
        wr32(m, (r->a[3] + 0x8u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x094FAA cmpi.w #$3, (a3) */
    {
        uint32_t source = 0x3u;
        uint32_t destination = rd16(m, (r->a[3]));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x094FAE beq.b $94fc2 */
    if ((r->sr & 4u))
        goto loc_094FC2;
    /* 0x094FB0 subi.l #$280, $c(a3) */
    {
        uint32_t source = 0x280u;
        uint32_t destination = rd32(m, (r->a[3] + 0xCu));
        uint32_t result = destination - source;
        wr32(m, (r->a[3] + 0xCu), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x094FB8 bgt.b $94fc2 */
    if (!(r->sr & 4u) && (((r->sr >> 2) ^ r->sr) & 2u) == 0)
        goto loc_094FC2;
    /* 0x094FBA clr.l $c(a3) */
    wr32(m, (r->a[3] + 0xCu), 0u);
    set_nz(r, 0u, 0x80000000u);
    /* 0x094FBE move.w #$3, (a3) */
    {
        uint32_t value = 0x3u;
        wr16(m, (r->a[3]), value);
        set_nz(r, value, 0x8000u);
    }
loc_094FC2:
    /* 0x094FC2 tst.l $c(a3) */
    set_nz(r, rd32(m, (r->a[3] + 0xCu)), 0x80000000u);
    /* 0x094FC6 bne.b $95038 */
    if (!(r->sr & 4u))
        goto loc_095038;
    /* 0x094FC8 cmpi.w #$4, (a3) */
    {
        uint32_t source = 0x4u;
        uint32_t destination = rd16(m, (r->a[3]));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x094FCC beq.b $95024 */
    if ((r->sr & 4u))
        goto loc_095024;
    /* 0x094FCE move.l #$fffffc00, d2 */
    {
        uint32_t value = 0xFFFFFC00u;
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x094FD4 move.l #$400, d3 */
    {
        uint32_t value = 0x400u;
        r->d[3] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x094FDA move.l #$fffffc00, d4 */
    {
        uint32_t value = 0xFFFFFC00u;
        r->d[4] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x094FE0 move.l #$400, d5 */
    {
        uint32_t value = 0x400u;
        r->d[5] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x094FE6 add.l d0, d2 */
    {
        uint32_t source = r->d[0];
        uint32_t destination = r->d[2];
        uint32_t result = destination + source;
        r->d[2] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x094FE8 add.l d0, d3 */
    {
        uint32_t source = r->d[0];
        uint32_t destination = r->d[3];
        uint32_t result = destination + source;
        r->d[3] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x094FEA add.l d1, d4 */
    {
        uint32_t source = r->d[1];
        uint32_t destination = r->d[4];
        uint32_t result = destination + source;
        r->d[4] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x094FEC add.l d1, d5 */
    {
        uint32_t source = r->d[1];
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x094FEE jsr $25676.l */
    push_long(m, r, 0x94FF4u);
    return -1; /* 025676 pending translation. */
    /* 0x094FF4 move.w d1, d0 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x094FF6 beq.b $95038 */
    if ((r->sr & 4u))
        goto loc_095038;
    /* 0x094FF8 andi.w #$3fff, d0 */
    {
        uint32_t source = 0x3FFFu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = set_word(r->d[0], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x094FFC sub.w d0, $18(a3) */
    {
        uint32_t source = (uint16_t)r->d[0];
        uint32_t destination = rd16(m, (r->a[3] + 0x18u));
        uint32_t result = destination - source;
        wr16(m, (r->a[3] + 0x18u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x095000 bpl.b $95016 */
    if (!(r->sr & 8u))
        goto loc_095016;
    /* 0x095002 move.l #$500, d0 */
    {
        uint32_t value = 0x500u;
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x095008 jsr $1f24.l */
    push_long(m, r, 0x9500Eu);
    if (Gl_001F24(m, r) < 0)
        return -1;
    /* 0x09500E addq.w #$3, -$4732(a5) */
    {
        uint32_t source = 0x3u;
        uint32_t destination = rd16(m, (r->a[5] - 0x4732u));
        uint32_t result = destination + source;
        wr16(m, (r->a[5] - 0x4732u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x095012 move.w #$4, (a3) */
    {
        uint32_t value = 0x4u;
        wr16(m, (r->a[3]), value);
        set_nz(r, value, 0x8000u);
    }
loc_095016:
    /* 0x095016 tst.w $1a(a3) */
    set_nz(r, rd16(m, (r->a[3] + 0x1Au)), 0x8000u);
    /* 0x09501A bpl.b $95038 */
    if (!(r->sr & 8u))
        goto loc_095038;
    /* 0x09501C move.w #$1, $1a(a3) */
    {
        uint32_t value = 0x1u;
        wr16(m, (r->a[3] + 0x1Au), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x095022 bra.b $95038 */
    goto loc_095038;
loc_094958:
    /* 0x094958 clr.w (a4) */
    wr16(m, (r->a[4]), 0u);
    set_nz(r, 0u, 0x8000u);
    /* 0x09495A rts */
    r->a[7] += 4u;
    return 0;
loc_095024:
    /* 0x095024 cmpi.w #$f0, $1c(a3) */
    {
        uint32_t source = 0xF0u;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09502A bge.b $95034 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) == 0)
        goto loc_095034;
    /* 0x09502C addi.w #$10, $1c(a3) */
    {
        uint32_t source = 0x10u;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination + source;
        wr16(m, (r->a[3] + 0x1Cu), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x095032 bra.b $95038 */
    goto loc_095038;
loc_095034:
    /* 0x095034 move.w #$ffff, (a3) */
    {
        uint32_t value = 0xFFFFu;
        wr16(m, (r->a[3]), value);
        set_nz(r, value, 0x8000u);
    }
loc_095038:
    /* 0x095038 jsr $950ae(pc) */
    push_long(m, r, 0x9503Cu);
    if (sub_0950AE(m, r) < 0)
        return -1;
    /* 0x09503C bra.w $952da */
    return sub_0952DA(m, r);
}
