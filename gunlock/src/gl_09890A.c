/* ROM 0x09890A: Advance the enemy hit response and update its movement and effects. */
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

static int sub_03A3B8(const f3mem_t *m, f3regs_t *r);
static int sub_042DFC(const f3mem_t *m, f3regs_t *r);
static int sub_049E74(const f3mem_t *m, f3regs_t *r);
static int sub_098BC2(const f3mem_t *m, f3regs_t *r);
static int sub_099FE0(const f3mem_t *m, f3regs_t *r);

/* ROM 0x03A3B8: Reserve and initialize an object slot for an effect. */
static int sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03A3B8 move.l d7, -(a7) */
    {
        uint32_t value = r->d[7];
        r->a[7] -= 4u;
        wr32(m, (r->a[7]), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x03A3BA not.b $6209(a5) */
    {
        uint32_t result = ~rd8(m, (r->a[5] + 0x6209u));
        wr8(m, (r->a[5] + 0x6209u), result);
        set_nz(r, result, 0x80u);
    }
    /* 0x03A3BE bmi.b $3a3de */
    if ((r->sr & 8u))
        goto loc_03A3DE;
    /* 0x03A3C0 lea.l $414208.l, a1 */
    r->a[1] = 0x414208u;
    /* 0x03A3C6 move.w #$2f, d7 */
    {
        uint32_t value = 0x2Fu;
        r->d[7] = set_word(r->d[7], value);
        set_nz(r, value, 0x8000u);
    }
loc_03A3CA:
    /* 0x03A3CA tst.w (a1) */
    set_nz(r, rd16(m, (r->a[1])), 0x8000u);
    /* 0x03A3CC beq.b $3a3fc */
    if ((r->sr & 4u))
        goto loc_03A3FC;
    /* 0x03A3CE lea.l $180(a1), a1 */
    r->a[1] = r->a[1] + 0x180u;
    /* 0x03A3D2 dbra d7, $3a3ca */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto loc_03A3CA;
    /* 0x03A3D6 move.l (a7)+, d7 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 4u;
        uint32_t value = rd32(m, address_0);
        r->d[7] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x03A3D8 suba.l a1, a1 */
    {
        uint32_t source = r->a[1];
        uint32_t destination = r->a[1];
        uint32_t result = destination - source;
        r->a[1] = result;
    }
    /* 0x03A3DA tst.l a1 */
    set_nz(r, r->a[1], 0x80000000u);
    /* 0x03A3DC rts */
    r->a[7] += 4u;
    return 0;
loc_03A3DE:
    /* 0x03A3DE lea.l $418a08.l, a1 */
    r->a[1] = 0x418A08u;
    /* 0x03A3E4 move.w #$2f, d7 */
    {
        uint32_t value = 0x2Fu;
        r->d[7] = set_word(r->d[7], value);
        set_nz(r, value, 0x8000u);
    }
loc_03A3E8:
    /* 0x03A3E8 lea.l -$180(a1), a1 */
    r->a[1] = r->a[1] - 0x180u;
    /* 0x03A3EC tst.w (a1) */
    set_nz(r, rd16(m, (r->a[1])), 0x8000u);
    /* 0x03A3EE beq.b $3a3fc */
    if ((r->sr & 4u))
        goto loc_03A3FC;
    /* 0x03A3F0 dbra d7, $3a3e8 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto loc_03A3E8;
    /* 0x03A3F4 move.l (a7)+, d7 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 4u;
        uint32_t value = rd32(m, address_0);
        r->d[7] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x03A3F6 suba.l a1, a1 */
    {
        uint32_t source = r->a[1];
        uint32_t destination = r->a[1];
        uint32_t result = destination - source;
        r->a[1] = result;
    }
    /* 0x03A3F8 tst.l a1 */
    set_nz(r, r->a[1], 0x80000000u);
    /* 0x03A3FA rts */
    r->a[7] += 4u;
    return 0;
loc_03A3FC:
    /* 0x03A3FC move.w d3, (a1) */
    {
        uint32_t value = (uint16_t)r->d[3];
        wr16(m, (r->a[1]), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x03A3FE move.l $ec4c(a16, d3.w * 4), $4(a1) */
    {
        uint32_t value = rd32(m, 0x3904Cu + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u);
        wr32(m, (r->a[1] + 0x4u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x03A406 movem.l d0-d2, $8(a1) */
    {
        uint32_t base = r->a[1] + 0x8u;
        wr32(m, base, r->d[0]);
        wr32(m, base + 0x4u, r->d[1]);
        wr32(m, base + 0x8u, r->d[2]);
    }
    /* 0x03A40C move.l d4, $40(a1) */
    {
        uint32_t value = r->d[4];
        wr32(m, (r->a[1] + 0x40u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x03A410 clr.l $3c(a1) */
    wr32(m, (r->a[1] + 0x3Cu), 0u);
    set_nz(r, 0u, 0x80000000u);
    /* 0x03A414 clr.w $34(a1) */
    wr16(m, (r->a[1] + 0x34u), 0u);
    set_nz(r, 0u, 0x8000u);
    /* 0x03A418 clr.w $3a(a1) */
    wr16(m, (r->a[1] + 0x3Au), 0u);
    set_nz(r, 0u, 0x8000u);
    /* 0x03A41C move.w #$7ff, $24(a1) */
    {
        uint32_t value = 0x7FFu;
        wr16(m, (r->a[1] + 0x24u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x03A422 move.w #$7ff, $26(a1) */
    {
        uint32_t value = 0x7FFu;
        wr16(m, (r->a[1] + 0x26u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x03A428 move.l (a7)+, d7 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 4u;
        uint32_t value = rd32(m, address_0);
        r->d[7] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x03A42A tst.l a1 */
    set_nz(r, r->a[1], 0x80000000u);
    /* 0x03A42C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x042DFC: Spawn an effect attached to the current object. */
static int sub_042DFC(const f3mem_t *m, f3regs_t *r)
{
    /* 0x042DFC movem.l d0-d4/a1, -(a7) */
    r->a[7] -= 24u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    wr32(m, r->a[7] + 0x8u, r->d[2]);
    wr32(m, r->a[7] + 0xCu, r->d[3]);
    wr32(m, r->a[7] + 0x10u, r->d[4]);
    wr32(m, r->a[7] + 0x14u, r->a[1]);
    /* 0x042E00 tst.w -$5ce4(a5) */
    set_nz(r, rd16(m, (r->a[5] - 0x5CE4u)), 0x8000u);
    /* 0x042E04 bne.b $42e44 */
    if (!(r->sr & 4u))
        goto loc_042E44;
    /* 0x042E06 move.b -$34ef(a5), d2 */
    {
        uint32_t value = rd8(m, r->a[5] - 0x34EFu);
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x042E0A andi.b #$3, d2 */
    {
        uint32_t source = 0x3u;
        uint32_t destination = r->d[2];
        uint32_t result = destination & source;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(result);
        set_nz(r, result, 0x80u);
    }
    /* 0x042E0E beq.b $42e44 */
    if ((r->sr & 4u))
        goto loc_042E44;
    /* 0x042E10 clr.l d2 */
    r->d[2] = 0u;
    set_nz(r, 0u, 0x80000000u);
    /* 0x042E12 move.w #$3c, d3 */
    {
        uint32_t value = 0x3Cu;
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x042E16 andi.l #$ffffff, d4 */
    {
        uint32_t source = 0xFFFFFFu;
        uint32_t destination = r->d[4];
        uint32_t result = destination & source;
        r->d[4] = result;
        set_nz(r, result, 0x80000000u);
    }
    /* 0x042E1C addi.l #$2000000, d4 */
    {
        uint32_t source = 0x2000000u;
        uint32_t destination = r->d[4];
        uint32_t result = destination + source;
        r->d[4] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x042E22 jsr $3a3b8.l */
    push_long(m, r, 0x42E28u);
    if (sub_03A3B8(m, r) < 0)
        return -1;
    /* 0x042E28 beq.b $42e44 */
    if ((r->sr & 4u))
        goto loc_042E44;
    /* 0x042E2A move.l a4, $60(a1) */
    {
        uint32_t value = r->a[4];
        wr32(m, (r->a[1] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x042E2E sub.l $8(a4), d0 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x042E32 sub.l $c(a4), d1 */
    {
        uint32_t source = rd32(m, r->a[4] + 0xCu);
        uint32_t destination = r->d[1];
        uint32_t result = destination - source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x042E36 asr.l #$8, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 8u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 7u) & 1u, 1);
    }
    /* 0x042E38 asr.l #$8, d1 */
    {
        uint32_t value = (uint32_t)r->d[1];
        uint32_t result = (uint32_t)((int32_t)value >> 8u);
        r->d[1] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 7u) & 1u, 1);
    }
    /* 0x042E3A move.w d0, $64(a1) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[1] + 0x64u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x042E3E move.w d1, $66(a1) */
    {
        uint32_t value = (uint16_t)r->d[1];
        wr16(m, (r->a[1] + 0x66u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x042E42 moveq #$1, d0 */
    r->d[0] = 0x1u;
    set_nz(r, r->d[0], 0x80000000u);
loc_042E44:
    /* 0x042E44 movem.l (a7)+, d0-d4/a1 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->a[1] = rd32(m, r->a[7] + 0x14u);
    r->a[7] = r->a[7] + 24u;
    /* 0x042E48 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x049E74: Update the local effect using mode 1. */
static int sub_049E74(const f3mem_t *m, f3regs_t *r)
{
    /* 0x049E74 moveq #$1, d7 */
    r->d[7] = 0x1u;
    set_nz(r, r->d[7], 0x80000000u);
    /* 0x049E76 bra.b $49e88 */
    return Gl_049E88(m, r);
}

/* ROM 0x098BC2: Initialize enemy motion from its current position and state. */
static int sub_098BC2(const f3mem_t *m, f3regs_t *r)
{
    /* 0x098BC2 move.l $74(a4), d0 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x74u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098BC6 move.l d0, d1 */
    {
        uint32_t value = r->d[0];
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098BC8 andi.w #$f, d1 */
    {
        uint32_t source = 0xFu;
        uint32_t destination = r->d[1];
        uint32_t result = destination & source;
        r->d[1] = set_word(r->d[1], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x098BCC move.w d1, $c(a3) */
    {
        uint32_t value = (uint16_t)r->d[1];
        wr16(m, (r->a[3] + 0xCu), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098BD0 moveq #$0, d2 */
    r->d[2] = 0u;
    set_nz(r, r->d[2], 0x80000000u);
loc_098BD2:
    /* 0x098BD2 ror.l #$3, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (value >> 3u) | (value << 29u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 2u) & 1u, 0);
    }
    /* 0x098BD4 move.l d0, d1 */
    {
        uint32_t value = r->d[0];
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098BD6 andi.w #$ff, d1 */
    {
        uint32_t source = 0xFFu;
        uint32_t destination = r->d[1];
        uint32_t result = destination & source;
        r->d[1] = set_word(r->d[1], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x098BDA add.w $98c2a(pc, d7.w), d1 */
    {
        uint32_t source = rd16(m, 0x98C2Au + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = set_word(r->d[1], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098BDE nop */
    (void)0;
    /* 0x098BE0 move.w d1, d3 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098BE2 sub.w $e(a3), d3 */
    {
        uint32_t source = rd16(m, r->a[3] + 0xEu);
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        r->d[3] = set_word(r->d[3], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x098BE6 cmp2.w $98c38(pc), d3 */
    {
        uint32_t bounds = 0x98C3Au;
        int32_t lower = (int16_t)rd16(m, bounds);
        int32_t upper = (int16_t)rd16(m, bounds + 2u);
        int32_t value = (int16_t)r->d[3];
        int outside = lower <= upper ? value < lower || value > upper
                                     : value < lower && value > upper;
        r->sr = (r->sr & ~5u) | (outside ? 1u : 0u) |
                (value == lower || value == upper ? 4u : 0u);
    }
    /* 0x098BEC bcs.b $98bf6 */
    if ((r->sr & 1u))
        goto loc_098BF6;
    /* 0x098BEE addq.w #$1, d2 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[2];
        uint32_t result = destination + source;
        r->d[2] = set_word(r->d[2], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098BF0 cmpi.w #$4, d2 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[2];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098BF4 blt.b $98bd2 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_098BD2;
loc_098BF6:
    /* 0x098BF6 move.w d1, $e(a3) */
    {
        uint32_t value = (uint16_t)r->d[1];
        wr16(m, (r->a[3] + 0xEu), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098BFA moveq #$0, d2 */
    r->d[2] = 0u;
    set_nz(r, r->d[2], 0x80000000u);
loc_098BFC:
    /* 0x098BFC ror.l #$3, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (value >> 3u) | (value << 29u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 2u) & 1u, 0);
    }
    /* 0x098BFE move.l d0, d1 */
    {
        uint32_t value = r->d[0];
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098C00 andi.w #$170, d1 */
    {
        uint32_t source = 0x170u;
        uint32_t destination = r->d[1];
        uint32_t result = destination & source;
        r->d[1] = set_word(r->d[1], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x098C04 add.w $98c32(pc, d7.w), d1 */
    {
        uint32_t source = rd16(m, 0x98C32u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = set_word(r->d[1], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098C08 nop */
    (void)0;
    /* 0x098C0A move.w d1, d3 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C0C sub.w $10(a3), d3 */
    {
        uint32_t source = rd16(m, r->a[3] + 0x10u);
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        r->d[3] = set_word(r->d[3], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x098C10 cmp2.w $98c38(pc), d3 */
    {
        uint32_t bounds = 0x98C3Au;
        int32_t lower = (int16_t)rd16(m, bounds);
        int32_t upper = (int16_t)rd16(m, bounds + 2u);
        int32_t value = (int16_t)r->d[3];
        int outside = lower <= upper ? value < lower || value > upper
                                     : value < lower && value > upper;
        r->sr = (r->sr & ~5u) | (outside ? 1u : 0u) |
                (value == lower || value == upper ? 4u : 0u);
    }
    /* 0x098C16 bcs.b $98c20 */
    if ((r->sr & 1u))
        goto loc_098C20;
    /* 0x098C18 addq.w #$1, d2 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[2];
        uint32_t result = destination + source;
        r->d[2] = set_word(r->d[2], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098C1A cmpi.w #$4, d2 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[2];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098C1E blt.b $98bfc */
    if ((((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_098BFC;
loc_098C20:
    /* 0x098C20 andi.w #$3e0, d1 */
    {
        uint32_t source = 0x3E0u;
        uint32_t destination = r->d[1];
        uint32_t result = destination & source;
        r->d[1] = set_word(r->d[1], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x098C24 move.w d1, $10(a3) */
    {
        uint32_t value = (uint16_t)r->d[1];
        wr16(m, (r->a[3] + 0x10u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C28 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x099FE0: Attempt to spawn an effect from the tip of the active record. */
static int sub_099FE0(const f3mem_t *m, f3regs_t *r)
{
    /* 0x099FE0 tst.b $45(a3) */
    set_nz(r, rd8(m, (r->a[3] + 0x45u)), 0x80u);
    /* 0x099FE4 bne.b $9a03c */
    if (!(r->sr & 4u))
        goto loc_09A03C;
    /* 0x099FE6 move.l $38(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x38u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099FEA move.l $3c(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x3Cu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099FEE add.l $6c(a4), d0 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x6Cu);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099FF2 add.l $70(a4), d1 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x70u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099FF6 move.w $1a(a3), d4 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Au);
        r->d[4] = set_word(r->d[4], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099FFA lsr.w #$4, d4 */
    {
        uint32_t value = (uint16_t)r->d[4];
        uint32_t result = value >> 4u;
        r->d[4] = set_word(r->d[4], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x099FFC addi.w #$10, d4 */
    {
        uint32_t source = 0x10u;
        uint32_t destination = r->d[4];
        uint32_t result = destination + source;
        r->d[4] = set_word(r->d[4], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09A000 lsr.w #$5, d4 */
    {
        uint32_t value = (uint16_t)r->d[4];
        uint32_t result = value >> 5u;
        r->d[4] = set_word(r->d[4], result);
        set_shift_flags(r, result, 0x8000u, (value >> 4u) & 1u, 1);
    }
    /* 0x09A002 andi.w #$1f, d4 */
    {
        uint32_t source = 0x1Fu;
        uint32_t destination = r->d[4];
        uint32_t result = destination & source;
        r->d[4] = set_word(r->d[4], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x09A006 add.l $9a03e(pc, d4.w), d0 */
    {
        uint32_t source = rd32(m, 0x9A03Eu + (uint32_t)(int32_t)(int16_t)r->d[4] * 8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09A00A nop */
    (void)0;
    /* 0x09A00C add.l $9a042(pc, d4.w), d1 */
    {
        uint32_t source = rd32(m, 0x9A042u + (uint32_t)(int32_t)(int16_t)r->d[4] * 8u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09A010 nop */
    (void)0;
    /* 0x09A012 move.w $1a(a3), d4 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Au);
        r->d[4] = set_word(r->d[4], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A016 lsr.w #$4, d4 */
    {
        uint32_t value = (uint16_t)r->d[4];
        uint32_t result = value >> 4u;
        r->d[4] = set_word(r->d[4], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x09A018 addi.w #$10, d4 */
    {
        uint32_t source = 0x10u;
        uint32_t destination = r->d[4];
        uint32_t result = destination + source;
        r->d[4] = set_word(r->d[4], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09A01C lsr.w #$5, d4 */
    {
        uint32_t value = (uint16_t)r->d[4];
        uint32_t result = value >> 5u;
        r->d[4] = set_word(r->d[4], result);
        set_shift_flags(r, result, 0x8000u, (value >> 4u) & 1u, 1);
    }
    /* 0x09A01E andi.w #$1f, d4 */
    {
        uint32_t source = 0x1Fu;
        uint32_t destination = r->d[4];
        uint32_t result = destination & source;
        r->d[4] = set_word(r->d[4], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x09A022 lsl.w #$3, d4 */
    {
        uint32_t value = (uint16_t)r->d[4];
        uint32_t result = value << 3u;
        r->d[4] = set_word(r->d[4], result);
        set_shift_flags(r, result, 0x8000u, (value >> 13u) & 1u, 1);
    }
    /* 0x09A024 addi.w #$100, d4 */
    {
        uint32_t source = 0x100u;
        uint32_t destination = r->d[4];
        uint32_t result = destination + source;
        r->d[4] = set_word(r->d[4], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09A028 swap d4 */
    {
        uint32_t result = (r->d[4] << 16) | (r->d[4] >> 16);
        r->d[4] = result;
        set_nz(r, result, 0x80000000u);
    }
    /* 0x09A02A move.w #$3000, d4 */
    {
        uint32_t value = 0x3000u;
        r->d[4] = set_word(r->d[4], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A02E jsr $42dfc.l */
    push_long(m, r, 0x9A034u);
    if (sub_042DFC(m, r) < 0)
        return -1;
    /* 0x09A034 beq.b $9a03c */
    if ((r->sr & 4u))
        goto loc_09A03C;
    /* 0x09A036 move.w #$7, $46(a3) */
    {
        uint32_t value = 0x7u;
        wr16(m, (r->a[3] + 0x46u), value);
        set_nz(r, value, 0x8000u);
    }
loc_09A03C:
    /* 0x09A03C rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_09890A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x09890A move.l -$7f0a(a5), $74(a4) */
    {
        uint32_t value = rd32(m, r->a[5] - 0x7F0Au);
        wr32(m, (r->a[4] + 0x74u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098910 lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x098914 moveq #$0, d7 */
    r->d[7] = 0u;
    set_nz(r, r->d[7], 0x80000000u);
loc_098916:
    /* 0x098916 move.l $8(a4), d0 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x8u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09891A move.l $c(a4), d1 */
    {
        uint32_t value = rd32(m, r->a[4] + 0xCu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09891E add.l $c00(a16, d7.w * 8), d0 */
    {
        uint32_t source = rd32(m, 0x99520u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098924 add.l $bfe(a16, d7.w * 8), d1 */
    {
        uint32_t source = rd32(m, 0x99524u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09892A move.l d0, $6c(a4) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[4] + 0x6Cu), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09892E move.l d1, $70(a4) */
    {
        uint32_t value = r->d[1];
        wr32(m, (r->a[4] + 0x70u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098932 tst.w (a3) */
    set_nz(r, rd16(m, (r->a[3])), 0x8000u);
    /* 0x098934 bne.w $989fa */
    if (!(r->sr & 4u))
        goto loc_0989FA;
    /* 0x098938 tst.b $4a(a3) */
    set_nz(r, rd8(m, (r->a[3] + 0x4Au)), 0x80u);
    /* 0x09893C bne.w $989fa */
    if (!(r->sr & 4u))
        goto loc_0989FA;
    /* 0x098940 tst.w $2(a3) */
    set_nz(r, rd16(m, (r->a[3] + 0x2u)), 0x8000u);
    /* 0x098944 bne.b $9898a */
    if (!(r->sr & 4u))
        goto loc_09898A;
    /* 0x098946 move.w d7, d0 */
    {
        uint32_t value = (uint16_t)r->d[7];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098948 jsr $98b46(pc) */
    push_long(m, r, 0x9894Cu);
    if (Gl_098B46(m, r) < 0)
        return -1;
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x09894C bne.w $989fa */
    if (!(r->sr & 4u))
        goto loc_0989FA;
    /* 0x098950 move.w $8c(a4), d0 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x8Cu);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098954 cmp.w $68(a4), d0 */
    {
        uint32_t source = rd16(m, r->a[4] + 0x68u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098958 bge.w $989fa */
    if ((((r->sr >> 2) ^ r->sr) & 2u) == 0)
        goto loc_0989FA;
    /* 0x09895C move.w d0, $2(a3) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098960 move.b #$1, $4b(a3) */
    {
        uint32_t value = 0x1u;
        wr8(m, (r->a[3] + 0x4Bu), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098966 tst.b $45(a3) */
    set_nz(r, rd8(m, (r->a[3] + 0x45u)), 0x80u);
    /* 0x09896A bne.w $989fa */
    if (!(r->sr & 4u))
        goto loc_0989FA;
    /* 0x09896E movem.l d7/a3, -(a7) */
    r->a[7] -= 8u;
    wr32(m, r->a[7], r->d[7]);
    wr32(m, r->a[7] + 0x4u, r->a[3]);
    /* 0x098972 move.w $2(a3), d0 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x2u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098976 asr.w #$1, d0 */
    {
        uint32_t value = (uint16_t)r->d[0];
        uint32_t result = (uint32_t)((int16_t)value >> 1u);
        r->d[0] = set_word(r->d[0], result);
        set_shift_flags(r, result, 0x8000u, (value >> 0u) & 1u, 1);
    }
    /* 0x098978 subq.w #$1, d0 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09897A lea.l $4c(a3), a3 */
    r->a[3] = r->a[3] + 0x4Cu;
    /* 0x09897E jsr $49e5c.l */
    push_long(m, r, 0x98984u);
    return -1; /* 049E5C pending translation. */
    /* 0x098984 movem.l (a7)+, d7/a3 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[3] = rd32(m, r->a[7] + 0x4u);
    r->a[7] = r->a[7] + 8u;
    /* 0x098988 bra.b $989fa */
    goto loc_0989FA;
loc_09898A:
    /* 0x09898A subq.w #$1, $2(a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[3] + 0x2u));
        uint32_t result = destination - source;
        wr16(m, (r->a[3] + 0x2u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09898E bne.b $989a4 */
    if (!(r->sr & 4u))
        goto loc_0989A4;
    /* 0x098990 move.l $74(a4), d0 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x74u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098994 ror.l #$3, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (value >> 3u) | (value << 29u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 2u) & 1u, 0);
    }
    /* 0x098996 move.l d0, $74(a4) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[4] + 0x74u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09899A jsr $98bc2(pc) */
    push_long(m, r, 0x9899Eu);
    if (sub_098BC2(m, r) < 0)
        return -1;
    /* 0x09899E clr.b $4b(a3) */
    wr8(m, (r->a[3] + 0x4Bu), 0u);
    set_nz(r, 0u, 0x80u);
    /* 0x0989A2 bra.b $989fa */
    goto loc_0989FA;
loc_0989A4:
    /* 0x0989A4 move.w $8c(a4), d0 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x8Cu);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0989A8 asr.w #$1, d0 */
    {
        uint32_t value = (uint16_t)r->d[0];
        uint32_t result = (uint32_t)((int16_t)value >> 1u);
        r->d[0] = set_word(r->d[0], result);
        set_shift_flags(r, result, 0x8000u, (value >> 0u) & 1u, 1);
    }
    /* 0x0989AA cmp.w $2(a3), d0 */
    {
        uint32_t source = rd16(m, r->a[3] + 0x2u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x0989AE beq.b $989f6 */
    if ((r->sr & 4u))
        goto loc_0989F6;
    /* 0x0989B0 tst.b $45(a3) */
    set_nz(r, rd8(m, (r->a[3] + 0x45u)), 0x80u);
    /* 0x0989B4 bne.b $989fa */
    if (!(r->sr & 4u))
        goto loc_0989FA;
    /* 0x0989B6 movem.l d7/a3, -(a7) */
    r->a[7] -= 8u;
    wr32(m, r->a[7], r->d[7]);
    wr32(m, r->a[7] + 0x4u, r->a[3]);
    /* 0x0989BA move.l $38(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x38u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0989BE move.l $3c(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x3Cu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0989C2 add.l $6c(a4), d0 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x6Cu);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0989C6 add.l $70(a4), d1 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x70u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0989CA move.w $1a(a3), d4 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Au);
        r->d[4] = set_word(r->d[4], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0989CE lsr.w #$4, d4 */
    {
        uint32_t value = (uint16_t)r->d[4];
        uint32_t result = value >> 4u;
        r->d[4] = set_word(r->d[4], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x0989D0 addi.w #$10, d4 */
    {
        uint32_t source = 0x10u;
        uint32_t destination = r->d[4];
        uint32_t result = destination + source;
        r->d[4] = set_word(r->d[4], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x0989D4 lsr.w #$5, d4 */
    {
        uint32_t value = (uint16_t)r->d[4];
        uint32_t result = value >> 5u;
        r->d[4] = set_word(r->d[4], result);
        set_shift_flags(r, result, 0x8000u, (value >> 4u) & 1u, 1);
    }
    /* 0x0989D6 andi.w #$1f, d4 */
    {
        uint32_t source = 0x1Fu;
        uint32_t destination = r->d[4];
        uint32_t result = destination & source;
        r->d[4] = set_word(r->d[4], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x0989DA add.l $1662(a16, d4.w * 8), d0 */
    {
        uint32_t source = rd32(m, 0x9A03Eu + (uint32_t)(int32_t)(int16_t)r->d[4] * 8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0989E0 add.l $1660(a16, d4.w * 8), d1 */
    {
        uint32_t source = rd32(m, 0x9A042u + (uint32_t)(int32_t)(int16_t)r->d[4] * 8u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0989E6 lea.l $4c(a3), a3 */
    r->a[3] = r->a[3] + 0x4Cu;
    /* 0x0989EA jsr $49e74.l */
    push_long(m, r, 0x989F0u);
    if (sub_049E74(m, r) < 0)
        return -1;
    /* 0x0989F0 movem.l (a7)+, d7/a3 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[3] = rd32(m, r->a[7] + 0x4u);
    r->a[7] = r->a[7] + 8u;
    /* 0x0989F4 bra.b $989fa */
    goto loc_0989FA;
loc_0989F6:
    /* 0x0989F6 jsr $99fe0(pc) */
    push_long(m, r, 0x989FAu);
    if (sub_099FE0(m, r) < 0)
        return -1;
loc_0989FA:
    /* 0x0989FA lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x0989FE addq.w #$1, d7 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[7];
        uint32_t result = destination + source;
        r->d[7] = set_word(r->d[7], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098A00 cmpi.w #$4, d7 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[7];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098A04 bne.w $98916 */
    if (!(r->sr & 4u))
        goto loc_098916;
    /* 0x098A08 rts */
    r->a[7] += 4u;
    return 0;
}
