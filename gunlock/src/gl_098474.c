/* ROM 0x098474: Initialize and advance the enemy state machine. */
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


int Gl_098474(const f3mem_t *m, f3regs_t *r)
{
    /* 0x098474 tst.w $68(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x68u)), 0x8000u);
    /* 0x098478 beq.b $984a8 */
    if ((r->sr & 4u))
        goto loc_0984A8;
    /* 0x09847A cmpi.w #$3c, $68(a4) */
    {
        uint32_t source = 0x3Cu;
        uint32_t destination = rd16(m, (r->a[4] + 0x68u));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098480 bne.b $984a2 */
    if (!(r->sr & 4u))
        goto loc_0984A2;
    /* 0x098482 lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x098486 lea.l $a0(a3), a3 */
    r->a[3] = r->a[3] + 0xA0u;
    /* 0x09848A move.w #$1, (a3) */
    {
        uint32_t value = 0x1u;
        wr16(m, (r->a[3]), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09848E move.w #$3c, $1c(a3) */
    {
        uint32_t value = 0x3Cu;
        wr16(m, (r->a[3] + 0x1Cu), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098494 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x098498 move.w #$1, (a3) */
    {
        uint32_t value = 0x1u;
        wr16(m, (r->a[3]), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09849C move.w #$3c, $1c(a3) */
    {
        uint32_t value = 0x3Cu;
        wr16(m, (r->a[3] + 0x1Cu), value);
        set_nz(r, value, 0x8000u);
    }
loc_0984A2:
    /* 0x0984A2 subq.w #$1, $68(a4) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[4] + 0x68u));
        uint32_t result = destination - source;
        wr16(m, (r->a[4] + 0x68u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x0984A6 rts */
    r->a[7] += 4u;
    return 0;
loc_0984A8:
    /* 0x0984A8 clr.w $88(a4) */
    wr16(m, (r->a[4] + 0x88u), 0u);
    set_nz(r, 0u, 0x8000u);
    /* 0x0984AC lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x0984B0 clr.b $4a(a3) */
    wr8(m, (r->a[3] + 0x4Au), 0u);
    set_nz(r, 0u, 0x80u);
    /* 0x0984B4 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x0984B8 clr.b $4a(a3) */
    wr8(m, (r->a[3] + 0x4Au), 0u);
    set_nz(r, 0u, 0x80u);
    /* 0x0984BC lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x0984C0 clr.b $4a(a3) */
    wr8(m, (r->a[3] + 0x4Au), 0u);
    set_nz(r, 0u, 0x80u);
    /* 0x0984C4 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x0984C8 clr.b $4a(a3) */
    wr8(m, (r->a[3] + 0x4Au), 0u);
    set_nz(r, 0u, 0x80u);
    /* 0x0984CC jsr $98b20(pc) */
    push_long(m, r, 0x984D0u);
    if (Gl_098B20(m, r) < 0)
        return -1;
    /* 0x0984D0 moveq #$0, d0 */
    r->d[0] = 0u;
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x0984D2 jsr $99102(pc) */
    push_long(m, r, 0x984D6u);
    if (Gl_099102(m, r) < 0)
        return -1;
    /* 0x0984D6 move.w #$0, $78(a4) */
    {
        uint32_t value = 0u;
        wr16(m, (r->a[4] + 0x78u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0984DC move.l #$984ea, $60(a4) */
    {
        uint32_t value = 0x984EAu;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0984E4 jsr $9a368(pc) */
    push_long(m, r, 0x984E8u);
    return -1; /* 09A368 pending translation. */
    /* 0x0984E8 beq.b $984f2 */
    if ((r->sr & 4u))
        goto loc_0984F2;
    /* 0x0984EA jsr $9a304(pc) */
    push_long(m, r, 0x984EEu);
    if (Gl_09A304(m, r) < 0)
        return -1;
    /* 0x0984EE bne.w $98562 */
    if (!(r->sr & 4u))
        goto loc_098562;
loc_0984F2:
    /* 0x0984F2 move.l #$98500, $60(a4) */
    {
        uint32_t value = 0x98500u;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0984FA jsr $9a45c(pc) */
    push_long(m, r, 0x984FEu);
    return -1; /* 09A45C pending translation. */
    /* 0x0984FE beq.b $98508 */
    if ((r->sr & 4u))
        goto loc_098508;
    /* 0x098500 jsr $9a2e6(pc) */
    push_long(m, r, 0x98504u);
    if (Gl_09A2E6(m, r) < 0)
        return -1;
    /* 0x098504 bne.w $98562 */
    if (!(r->sr & 4u))
        goto loc_098562;
loc_098508:
    /* 0x098508 lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x09850C move.w #$5, $2(a3) */
    {
        uint32_t value = 0x5u;
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098512 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x098516 move.w #$a, $2(a3) */
    {
        uint32_t value = 0xAu;
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09851C lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x098520 move.w #$f, $2(a3) */
    {
        uint32_t value = 0xFu;
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098526 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x09852A move.w #$14, $2(a3) */
    {
        uint32_t value = 0x14u;
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098530 move.w $7a(a4), $68(a4) */
    {
        uint32_t value = rd16(m, r->a[4] + 0x7Au);
        wr16(m, (r->a[4] + 0x68u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098536 addi.w #$f0, $68(a4) */
    {
        uint32_t source = 0xF0u;
        uint32_t destination = rd16(m, (r->a[4] + 0x68u));
        uint32_t result = destination + source;
        wr16(m, (r->a[4] + 0x68u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09853C move.w -$5cf0(a5), d0 */
    {
        uint32_t value = rd16(m, r->a[5] - 0x5CF0u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098540 move.w $4c8(a16, d0.w * 2), $8c(a4) */
    {
        uint32_t value = rd16(m, 0x98A0Au + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u);
        wr16(m, (r->a[4] + 0x8Cu), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098548 move.l #$98550, $60(a4) */
    {
        uint32_t value = 0x98550u;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098550 tst.w $68(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x68u)), 0x8000u);
    /* 0x098554 beq.b $9856c */
    if ((r->sr & 4u))
        goto loc_09856C;
    /* 0x098556 cmpi.w #$5, $8e(a4) */
    {
        uint32_t source = 0x5u;
        uint32_t destination = rd16(m, (r->a[4] + 0x8Eu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09855C bge.b $98562 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) == 0)
        goto loc_098562;
    /* 0x09855E subq.w #$1, $68(a4) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[4] + 0x68u));
        uint32_t result = destination - source;
        wr16(m, (r->a[4] + 0x68u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
loc_098562:
    /* 0x098562 jsr $9890a(pc) */
    push_long(m, r, 0x98566u);
    return -1; /* 09890A pending translation. */
    /* 0x098566 jsr $98890(pc) */
    push_long(m, r, 0x9856Au);
    return -1; /* 098890 pending translation. */
    /* 0x09856A rts */
    r->a[7] += 4u;
    return 0;
loc_09856C:
    /* 0x09856C move.w #$0, $78(a4) */
    {
        uint32_t value = 0u;
        wr16(m, (r->a[4] + 0x78u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098572 move.w #$2, $88(a4) */
    {
        uint32_t value = 0x2u;
        wr16(m, (r->a[4] + 0x88u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098578 lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x09857C move.b #$1, $4a(a3) */
    {
        uint32_t value = 0x1u;
        wr8(m, (r->a[3] + 0x4Au), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098582 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x098586 move.b #$1, $4a(a3) */
    {
        uint32_t value = 0x1u;
        wr8(m, (r->a[3] + 0x4Au), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x09858C lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x098590 move.b #$2, $4a(a3) */
    {
        uint32_t value = 0x2u;
        wr8(m, (r->a[3] + 0x4Au), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098596 move.w #$0, $2(a3) */
    {
        uint32_t value = 0u;
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09859C lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x0985A0 move.b #$2, $4a(a3) */
    {
        uint32_t value = 0x2u;
        wr8(m, (r->a[3] + 0x4Au), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x0985A6 move.w #$0, $2(a3) */
    {
        uint32_t value = 0u;
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0985AC jsr $98b20(pc) */
    push_long(m, r, 0x985B0u);
    if (Gl_098B20(m, r) < 0)
        return -1;
    /* 0x0985B0 clr.w $7a(a4) */
    wr16(m, (r->a[4] + 0x7Au), 0u);
    set_nz(r, 0u, 0x8000u);
    /* 0x0985B4 move.l #$985c2, $60(a4) */
    {
        uint32_t value = 0x985C2u;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0985BC jsr $9a368(pc) */
    push_long(m, r, 0x985C0u);
    return -1; /* 09A368 pending translation. */
    /* 0x0985C0 beq.b $985ca */
    if ((r->sr & 4u))
        goto loc_0985CA;
    /* 0x0985C2 jsr $9a304(pc) */
    push_long(m, r, 0x985C6u);
    if (Gl_09A304(m, r) < 0)
        return -1;
    /* 0x0985C6 bne.w $986e6 */
    if (!(r->sr & 4u))
        goto loc_0986E6;
loc_0985CA:
    /* 0x0985CA move.l #$985d8, $60(a4) */
    {
        uint32_t value = 0x985D8u;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0985D2 jsr $9a45c(pc) */
    push_long(m, r, 0x985D6u);
    return -1; /* 09A45C pending translation. */
    /* 0x0985D6 beq.b $985e0 */
    if ((r->sr & 4u))
        goto loc_0985E0;
    /* 0x0985D8 jsr $9a2e6(pc) */
    push_long(m, r, 0x985DCu);
    if (Gl_09A2E6(m, r) < 0)
        return -1;
    /* 0x0985DC bne.w $986f8 */
    if (!(r->sr & 4u))
        goto loc_0986F8;
loc_0985E0:
    /* 0x0985E0 move.l #$985f4, $60(a4) */
    {
        uint32_t value = 0x985F4u;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0985E8 moveq #$1, d0 */
    r->d[0] = 0x1u;
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x0985EA jsr $9901c(pc) */
    push_long(m, r, 0x985EEu);
    return -1; /* 09901C pending translation. */
    /* 0x0985EE moveq #$1, d0 */
    r->d[0] = 0x1u;
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x0985F0 jsr $99102(pc) */
    push_long(m, r, 0x985F4u);
    if (Gl_099102(m, r) < 0)
        return -1;
    /* 0x0985F4 jsr $98b72(pc) */
    push_long(m, r, 0x985F8u);
    if (Gl_098B72(m, r) < 0)
        return -1;
    /* 0x0985F8 bne.w $986f8 */
    if (!(r->sr & 4u))
        goto loc_0986F8;
    /* 0x0985FC move.l #$9860a, $60(a4) */
    {
        uint32_t value = 0x9860Au;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098604 move.w #$14, $68(a4) */
    {
        uint32_t value = 0x14u;
        wr16(m, (r->a[4] + 0x68u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09860A subq.w #$1, $68(a4) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[4] + 0x68u));
        uint32_t result = destination - source;
        wr16(m, (r->a[4] + 0x68u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09860E bne.w $986f8 */
    if (!(r->sr & 4u))
        goto loc_0986F8;
    /* 0x098612 move.l #$9862c, $60(a4) */
    {
        uint32_t value = 0x9862Cu;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09861A move.w #$1, $78(a4) */
    {
        uint32_t value = 0x1u;
        wr16(m, (r->a[4] + 0x78u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098620 moveq #$2, d0 */
    r->d[0] = 0x2u;
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x098622 jsr $9901c(pc) */
    push_long(m, r, 0x98626u);
    return -1; /* 09901C pending translation. */
    /* 0x098626 moveq #$2, d0 */
    r->d[0] = 0x2u;
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x098628 jsr $99102(pc) */
    push_long(m, r, 0x9862Cu);
    if (Gl_099102(m, r) < 0)
        return -1;
    /* 0x09862C jsr $98b72(pc) */
    push_long(m, r, 0x98630u);
    if (Gl_098B72(m, r) < 0)
        return -1;
    /* 0x098630 bne.w $986f8 */
    if (!(r->sr & 4u))
        goto loc_0986F8;
    /* 0x098634 moveq #$0, d0 */
    r->d[0] = 0u;
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x098636 jsr $99102(pc) */
    push_long(m, r, 0x9863Au);
    if (Gl_099102(m, r) < 0)
        return -1;
    /* 0x09863A move.l #$98648, $60(a4) */
    {
        uint32_t value = 0x98648u;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098642 move.w #$a, $68(a4) */
    {
        uint32_t value = 0xAu;
        wr16(m, (r->a[4] + 0x68u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098648 subq.w #$1, $68(a4) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[4] + 0x68u));
        uint32_t result = destination - source;
        wr16(m, (r->a[4] + 0x68u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09864C bne.w $986f8 */
    if (!(r->sr & 4u))
        goto loc_0986F8;
    /* 0x098650 move.l #$9866a, $60(a4) */
    {
        uint32_t value = 0x9866Au;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098658 move.w #$b4, $68(a4) */
    {
        uint32_t value = 0xB4u;
        wr16(m, (r->a[4] + 0x68u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09865E jsr $9a13e(pc) */
    push_long(m, r, 0x98662u);
    return -1; /* 09A13E pending translation. */
    /* 0x098662 jsr $9a21a(pc) */
    push_long(m, r, 0x98666u);
    return -1; /* 09A21A pending translation. */
    /* 0x098666 bra.w $986f0 */
    goto loc_0986F0;
loc_0986E6:
    /* 0x0986E6 jsr $9890a(pc) */
    push_long(m, r, 0x986EAu);
    return -1; /* 09890A pending translation. */
    /* 0x0986EA jsr $98890(pc) */
    push_long(m, r, 0x986EEu);
    return -1; /* 098890 pending translation. */
    /* 0x0986EE rts */
    r->a[7] += 4u;
    return 0;
loc_0986F0:
    /* 0x0986F0 jsr $98a2a(pc) */
    push_long(m, r, 0x986F4u);
    return -1; /* 098A2A pending translation. */
    /* 0x0986F4 jsr $98890(pc) */
    push_long(m, r, 0x986F8u);
    return -1; /* 098890 pending translation. */
loc_0986F8:
    /* 0x0986F8 rts */
    r->a[7] += 4u;
    return 0;
}
