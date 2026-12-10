/* ROM 0x07EB22: Advance the boss attack timer and update both launchers. */
#include "gl_auto.h"

/* Condition codes are kept locally for the 68020 conditional branches. */
#define SIGN_BIT(width) (1u << (8 * (width) - 1))
#define WIDTH_MASK(width) (UINT32_MAX >> (32 - 8 * (width)))
#define LOGIC(result, width) do { \
    n = ((result) & SIGN_BIT(width)) != 0u; \
    z = ((result) & WIDTH_MASK(width)) == 0u; \
    v = c = 0; \
} while (0)
#define ARITH(left, right, result, width, subtract) do { \
    LOGIC(result, width); \
    uint32_t lhs = (left) & WIDTH_MASK(width); \
    uint32_t rhs = (right) & WIDTH_MASK(width); \
    v = ((lhs ^ (result)) & ((subtract) ? (lhs ^ rhs) : ~(lhs ^ rhs)) & SIGN_BIT(width)) != 0u; \
    c = (subtract) ? lhs < rhs : lhs > WIDTH_MASK(width) - rhs; \
} while (0)

static uint32_t divide_signed_word(uint32_t value, uint32_t word)
{
    int32_t divisor = (int16_t)word;
    int64_t dividend = (int32_t)value;
    if (divisor == 0)
        return value;
    int64_t quotient = dividend / divisor;
    if (quotient < INT16_MIN || quotient > INT16_MAX)
        return value;
    return ((uint32_t)(uint16_t)(dividend % divisor) << 16) | (uint16_t)quotient;
}

static int sub_025676(const f3mem_t *m, f3regs_t *r);
static int sub_029E7E(const f3mem_t *m, f3regs_t *r);
static int sub_07ED8A(const f3mem_t *m, f3regs_t *r);
static int sub_07FDDE(const f3mem_t *m, f3regs_t *r);
static int sub_07FE92(const f3mem_t *m, f3regs_t *r);
static int sub_080270(const f3mem_t *m, f3regs_t *r);
static int sub_08064E(const f3mem_t *m, f3regs_t *r);
static int sub_08076E(const f3mem_t *m, f3regs_t *r);
static int sub_0810F8(const f3mem_t *m, f3regs_t *r);
static int sub_081210(const f3mem_t *m, f3regs_t *r);
static int sub_083396(const f3mem_t *m, f3regs_t *r);
static int sub_0833E6(const f3mem_t *m, f3regs_t *r);

int Gl_07EB22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = 0, dst = 0, res = 0, ea = 0;
    int n = 0, z = 0, v = 0, c = 0;
    (void)n; (void)z; (void)v; (void)c;
    /* 0x07EB22 jsr $7fdde(pc) */
    push_long(m, r, 0x07EB26u);
    if (sub_07FDDE(m, r) < 0) return -1;
    LOGIC(((uint16_t)(r->d[7])), 2); /* 0x07EB26 tst.w d7 */
    if (!z) return sub_07ED8A(m, r); /* 0x07EB28 bne.w $7ed8a */
    /* 0x07EB2C subq.w #$1, $100(a4) */
    src = (uint16_t)(0x1u);
    ea = r->a[4] + 0x100u;
    dst = rd16(m, ea);
    res = dst - src;
    wr16(m, ea, res);
    LOGIC(res, 2);
    if (!n) goto pc_07EB82; /* 0x07EB30 bpl.b $7eb82 */
    wr32(m, r->a[4] + 0x4u, 0x07EBD0u); /* 0x07EB32 move.l #$7ebd0, $4(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x7Eu); /* 0x07EB3A move.w #$7e, d0 */
    wr16(m, r->a[4] + 0x8Au, ((uint16_t)(r->d[0]))); /* 0x07EB3E move.w d0, $8a(a4) */
    wr16(m, r->a[4] + 0x8Cu, ((uint16_t)(r->d[0]))); /* 0x07EB42 move.w d0, $8c(a4) */
    wr16(m, r->a[4] + 0x100u, ((uint16_t)(r->d[0]))); /* 0x07EB46 move.w d0, $100(a4) */
    wr16(m, r->a[4] + 0xBCu, ((uint16_t)(r->d[0]))); /* 0x07EB4A move.w d0, $bc(a4) */
    wr16(m, (r->a[4] + 0x100u), ((rd16(m, (r->a[4] + 0x100u))) + 0x58u)); /* 0x07EB4E addi.w #$58, $100(a4) */
    wr16(m, (r->a[4] + 0xBCu), ((rd16(m, (r->a[4] + 0xBCu))) + 0x48u)); /* 0x07EB54 addi.w #$48, $bc(a4) */
    wr32(m, r->a[4] + 0xB0u, 0u); /* 0x07EB5A clr.l $b0(a4) */
    wr32(m, r->a[4] + 0xB4u, 0u); /* 0x07EB5E clr.l $b4(a4) */
    wr16(m, r->a[4] + 0x86u, 0u); /* 0x07EB62 clr.w $86(a4) */
    wr16(m, r->a[4] + 0x88u, 0u); /* 0x07EB66 clr.w $88(a4) */
    wr16(m, r->a[4] + 0x8Eu, 0x3u); /* 0x07EB6A move.w #$3, $8e(a4) */
    LOGIC(rd16(m, r->a[4] + 0xBEu), 2); /* 0x07EB70 tst.w $be(a4) */
    if (!z) return sub_08076E(m, r); /* 0x07EB74 bne.w $8076e */
    wr16(m, r->a[4] + 0x8Eu, 0x4u); /* 0x07EB78 move.w #$4, $8e(a4) */
    return sub_08076E(m, r); /* 0x07EB7E jmp $8076e(pc) */
pc_07EB82:
    /* 0x07EB82 (no capture reaches it yet, not counted) tst.w $be(a4) */
    LOGIC(rd16(m, r->a[4] + 0xBEu), 2);
    /* 0x07EB86 (no capture reaches it yet, not counted) bne.b $7ebae */
    if (!z) goto pc_07EBAE;
    /* 0x07EB88 (no capture reaches it yet, not counted) jsr $8064e(pc) */
    push_long(m, r, 0x07EB8Cu);
    if (sub_08064E(m, r) < 0) return -1;
    /* 0x07EB8C (no capture reaches it yet, not counted) move.w $bc(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0xBCu));
    /* 0x07EB90 (no capture reaches it yet, not counted) cmp.w $100(a4), d0 */
    LOGIC((((uint16_t)(r->d[0])) - rd16(m, r->a[4] + 0x100u)), 2);
    /* 0x07EB94 (no capture reaches it yet, not counted) bmi.b $7eb9e */
    if (n) goto pc_07EB9E;
    /* 0x07EB96 (no capture reaches it yet, not counted) jsr $83396(pc) */
    push_long(m, r, 0x07EB9Au);
    if (sub_083396(m, r) < 0) return -1;
    /* 0x07EB9A (no capture reaches it yet, not counted) jsr $80270(pc) */
    push_long(m, r, 0x07EB9Eu);
    if (sub_080270(m, r) < 0) return -1;
pc_07EB9E:
    /* 0x07EB9E (no capture reaches it yet, not counted) jsr $83346(pc) */
    push_long(m, r, 0x07EBA2u);
    if (Gl_083346(m, r) < 0) return -1;
    /* 0x07EBA2 (no capture reaches it yet, not counted) jsr $7fe92(pc) */
    push_long(m, r, 0x07EBA6u);
    if (sub_07FE92(m, r) < 0) return -1;
    /* 0x07EBA6 (no capture reaches it yet, not counted) jsr $833e6(pc) */
    push_long(m, r, 0x07EBAAu);
    if (sub_0833E6(m, r) < 0) return -1;
    /* 0x07EBAA (no capture reaches it yet, not counted) jmp $8076e(pc) */
    return sub_08076E(m, r);
pc_07EBAE:
    /* 0x07EBAE (no capture reaches it yet, not counted) move.w $bc(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0xBCu));
    /* 0x07EBB2 (no capture reaches it yet, not counted) cmp.w $100(a4), d0 */
    LOGIC((((uint16_t)(r->d[0])) - rd16(m, r->a[4] + 0x100u)), 2);
    /* 0x07EBB6 (no capture reaches it yet, not counted) bmi.b $7ebc0 */
    if (n) goto pc_07EBC0;
    /* 0x07EBB8 (no capture reaches it yet, not counted) jsr $83396(pc) */
    push_long(m, r, 0x07EBBCu);
    if (sub_083396(m, r) < 0) return -1;
    /* 0x07EBBC (no capture reaches it yet, not counted) jsr $80270(pc) */
    push_long(m, r, 0x07EBC0u);
    if (sub_080270(m, r) < 0) return -1;
pc_07EBC0:
    /* 0x07EBC0 (no capture reaches it yet, not counted) jsr $83346(pc) */
    push_long(m, r, 0x07EBC4u);
    if (Gl_083346(m, r) < 0) return -1;
    /* 0x07EBC4 (no capture reaches it yet, not counted) jsr $7fe92(pc) */
    push_long(m, r, 0x07EBC8u);
    if (sub_07FE92(m, r) < 0) return -1;
    /* 0x07EBC8 (no capture reaches it yet, not counted) jsr $833e6(pc) */
    push_long(m, r, 0x07EBCCu);
    if (sub_0833E6(m, r) < 0) return -1;
    /* 0x07EBCC (no capture reaches it yet, not counted) jmp $8076e(pc) */
    return sub_08076E(m, r);
}

/* ROM 0x07FDDE: Check the launcher states and trigger the boss transition. */
static int sub_07FDDE(const f3mem_t *m, f3regs_t *r)
{
    int n = 0, z = 0, v = 0, c = 0;
    (void)n; (void)z; (void)v; (void)c;
    r->d[7] = 0x0u; /* 0x07FDDE moveq #$0, d7 */
    LOGIC(rd8(m, r->a[4] + 0x7Cu), 1); /* 0x07FDE0 tst.b $7c(a4) */
    if (z) goto pc_07FDEA; /* 0x07FDE4 beq.b $7fdea */
    return -1; /* 0x07FDE6 (no capture reaches it yet, not counted) */
pc_07FDEA:
    LOGIC(((rd16(m, (r->a[4] + 0x6Cu))) - 0x5u), 2); /* 0x07FDEA cmpi.w #$5, $6c(a4) */
    if (!n) goto pc_07FDF4; /* 0x07FDF0 bpl.b $7fdf4 */
    /* 0x07FDF2 rts */
    r->a[7] += 4u;
    return 0;
pc_07FDF4:
    return -1; /* 0x07FDF4 (no capture reaches it yet, not counted) */
}

/* 0x083396 (no capture reaches it yet, not counted) */
static int sub_083396(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1; /* 0x083396 (no capture reaches it yet, not counted) */
}

/* 0x07FE92 (no capture reaches it yet, not counted) */
static int sub_07FE92(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1; /* 0x07FE92 (no capture reaches it yet, not counted) */
}

/* 0x080270 (no capture reaches it yet, not counted) */
static int sub_080270(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1; /* 0x080270 (no capture reaches it yet, not counted) */
}

/* ROM 0x08076E: Project the boss coordinates and render its parts. */
static int sub_08076E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = 0, dst = 0, res = 0, ea = 0;
    int n = 0, z = 0, v = 0, c = 0;
    (void)n; (void)z; (void)v; (void)c;
    LOGIC(rd16(m, r->a[4] + 0x60u), 2); /* 0x08076E tst.w $60(a4) */
    if (n) goto pc_080778; /* 0x080772 bmi.b $80778 */
    return -1; /* 0x080774 (no capture reaches it yet, not counted) */
pc_080778:
    r->d[0] = rd32(m, r->a[4] + 0x14u); /* 0x080778 move.l $14(a4), d0 */
    r->d[0] = (r->d[0] - (rd32(m, r->a[5] + (-0x2964u)))); /* 0x08077C sub.l -$2964(a5), d0 */
    wr32(m, r->a[4] + 0xCu, r->d[0]); /* 0x080780 move.l d0, $c(a4) */
    r->d[1] = 0x012000u; /* 0x080784 move.l #$12000, d1 */
    r->d[0] = rd32(m, r->a[4] + 0x10u); /* 0x08078A move.l $10(a4), d0 */
    /* 0x08078E asr.l #$8, d0 */
    r->d[0] = ((0x8u & 63u) < 32u ? (uint32_t)((int32_t)r->d[0] >> (0x8u & 63u)) : (uint32_t)((int32_t)r->d[0] >> 31));
    r->d[0] = (r->d[0] & 0xFFFFu); /* 0x080790 andi.l #$ffff, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[0])) + 0x100u)); /* 0x080796 addi.w #$100, d0 */
    r->d[1] = divide_signed_word(r->d[1], ((uint16_t)(r->d[0]))); /* 0x08079A divs.w d0, d1 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(0x100u); /* 0x08079C move.w #$100, d4 */
    /* 0x0807A0 sub.w d1, d4 */
    src = (uint16_t)(r->d[1]);
    dst = (uint16_t)(r->d[4]);
    res = dst - src;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(res);
    LOGIC(res, 2);
    if (!n) goto pc_0807A6; /* 0x0807A2 bpl.b $807a6 */
    return -1; /* 0x0807A4 (no capture reaches it yet, not counted) */
pc_0807A6:
    wr16(m, r->a[4] + 0x44u, ((uint16_t)(r->d[4]))); /* 0x0807A6 move.w d4, $44(a4) */
    r->d[0] = rd32(m, r->a[4] + 0x8u); /* 0x0807AA move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu); /* 0x0807AE move.l $c(a4), d1 */
    r->d[2] = rd32(m, r->a[4] + 0x10u); /* 0x0807B2 move.l $10(a4), d2 */
    /* 0x0807B6 asr.l #$8, d2 */
    r->d[2] = ((0x8u & 63u) < 32u ? (uint32_t)((int32_t)r->d[2] >> (0x8u & 63u)) : (uint32_t)((int32_t)r->d[2] >> 31));
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[2])) + 0x100u)); /* 0x0807B8 addi.w #$100, d2 */
    r->d[0] = (r->d[0] - (rd32(m, r->a[5] + (-0x2968u)))); /* 0x0807BC sub.l -$2968(a5), d0 */
    r->d[0] = divide_signed_word(r->d[0], ((uint16_t)(r->d[2]))); /* 0x0807C0 divs.w d2, d0 */
    r->d[1] = divide_signed_word(r->d[1], ((uint16_t)(r->d[2]))); /* 0x0807C2 divs.w d2, d1 */
    wr16(m, r->a[4] + 0x24u, ((uint16_t)(r->d[0]))); /* 0x0807C4 move.w d0, $24(a4) */
    wr16(m, r->a[4] + 0x26u, ((uint16_t)(r->d[1]))); /* 0x0807C8 move.w d1, $26(a4) */
    LOGIC((rd16(m, r->a[5] + (-0x5CE4u))), 2); /* 0x0807CC tst.w -$5ce4(a5) */
    if (!z) goto pc_0808DA; /* 0x0807D0 bne.w $808da */
    LOGIC(rd8(m, r->a[4] + 0x110u), 1); /* 0x0807D4 tst.b $110(a4) */
    if (z) goto pc_0808DA; /* 0x0807D8 beq.w $808da */
    return -1; /* 0x0807DC (no capture reaches it yet, not counted) */
pc_0808DA:
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x46u)); /* 0x0808DA move.w $46(a4), d3 */
    LOGIC(rd16(m, r->a[4] + 0x3Au), 2); /* 0x0808DE tst.w $3a(a4) */
    if (n) goto pc_0808EC; /* 0x0808E2 bmi.b $808ec */
    return -1; /* 0x0808E4 (no capture reaches it yet, not counted) */
pc_0808EC:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x24u)); /* 0x0808EC move.w $24(a4), d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x26u)); /* 0x0808F0 move.w $26(a4), d1 */
    r->d[2] = rd32(m, r->a[4] + 0x10u); /* 0x0808F4 move.l $10(a4), d2 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x44u)); /* 0x0808F8 move.w $44(a4), d4 */
    r->d[5] = 0x0u; /* 0x0808FC moveq #$0, d5 */
    LOGIC((rd16(m, r->a[5] + (-0x5CE4u))), 2); /* 0x0808FE tst.w -$5ce4(a5) */
    if (z) goto pc_080906; /* 0x080902 beq.b $80906 */
    return -1; /* 0x080904 (no capture reaches it yet, not counted) */
pc_080906:
    r->a[0] = 0x0C3E5Eu; /* 0x080906 lea.l $c3e5e.l, a0 */
    /* 0x08090C jsr $29a0e.l */
    push_long(m, r, 0x080912u);
    if (Gl_029A0E(m, r) < 0) return -1;
    LOGIC((rd16(m, r->a[5] + (-0x5CE4u))), 2); /* 0x080912 tst.w -$5ce4(a5) */
    if (!z) goto pc_08094A; /* 0x080916 bne.b $8094a */
    LOGIC(rd8(m, r->a[4] + 0x110u), 1); /* 0x080918 tst.b $110(a4) */
    if (z) goto pc_08094A; /* 0x08091C beq.b $8094a */
    return -1; /* 0x08091E (no capture reaches it yet, not counted) */
pc_08094A:
    LOGIC(rd8(m, r->a[4] + 0x7Cu), 1); /* 0x08094A tst.b $7c(a4) */
    if (!z) goto pc_080984; /* 0x08094E bne.b $80984 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x46u)); /* 0x080950 move.w $46(a4), d3 */
    LOGIC(rd16(m, r->a[4] + 0x3Au), 2); /* 0x080954 tst.w $3a(a4) */
    if (n) goto pc_08095C; /* 0x080958 bmi.b $8095c */
    return -1; /* 0x08095A (no capture reaches it yet, not counted) */
pc_08095C:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x24u)); /* 0x08095C move.w $24(a4), d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x26u)); /* 0x080960 move.w $26(a4), d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[1])) + 0x40u)); /* 0x080964 addi.w #$40, d1 */
    r->d[2] = rd32(m, r->a[4] + 0x10u); /* 0x080968 move.l $10(a4), d2 */
    r->d[2] = (r->d[2] - 0x100u); /* 0x08096C subi.l #$100, d2 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x44u)); /* 0x080972 move.w $44(a4), d4 */
    r->d[5] = 0x0u; /* 0x080976 moveq #$0, d5 */
    r->a[0] = 0x0C3E3Au; /* 0x080978 lea.l $c3e3a.l, a0 */
    /* 0x08097E jsr $29a0e.l */
    push_long(m, r, 0x080984u);
    if (Gl_029A0E(m, r) < 0) return -1;
pc_080984:
    LOGIC(rd16(m, r->a[4] + 0x66u), 2); /* 0x080984 tst.w $66(a4) */
    if (n) goto pc_080A6C; /* 0x080988 bmi.w $80a6c */
    return -1; /* 0x08098C (no capture reaches it yet, not counted) */
pc_080A6C:
    LOGIC(rd8(m, r->a[4] + 0x7Cu), 1); /* 0x080A6C tst.b $7c(a4) */
    if (!z) goto pc_080BF0; /* 0x080A70 bne.w $80bf0 */
    LOGIC(((rd16(m, (r->a[4] + 0x6Cu))) - 0x6u), 2); /* 0x080A74 cmpi.w #$6, $6c(a4) */
    if (!n) goto pc_080B00; /* 0x080A7A bpl.w $80b00 */
    /* 0x080A7E jsr $810f8(pc) */
    push_long(m, r, 0x080A82u);
    if (sub_0810F8(m, r) < 0) return -1;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x6Cu)); /* 0x080A82 move.w $6c(a4), d5 */
    LOGIC((((uint16_t)(r->d[5])) - 0x6u), 2); /* 0x080A86 cmpi.w #$6, d5 */
    if (z) goto pc_080B00; /* 0x080A8A beq.w $80b00 */
    wr16(m, r->a[4] + 0xECu, ((uint16_t)(r->d[5]))); /* 0x080A8E move.w d5, $ec(a4) */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x46u)); /* 0x080A92 move.w $46(a4), d3 */
    LOGIC(rd16(m, r->a[4] + 0x68u), 2); /* 0x080A96 tst.w $68(a4) */
    if (n) goto pc_080AA4; /* 0x080A9A bmi.b $80aa4 */
    /* 0x080A9C subq.w #$1, $68(a4) */
    src = (uint16_t)(0x1u);
    ea = r->a[4] + 0x68u;
    dst = rd16(m, ea);
    res = dst - src;
    wr16(m, ea, res);
    LOGIC(res, 2);
    if (n) goto pc_080AA4; /* 0x080AA0 bmi.b $80aa4 */
    r->d[3] = 0x2u; /* 0x080AA2 moveq #$2, d3 */
pc_080AA4:
    r->d[0] = rd32(m, r->a[4] + 0x8u); /* 0x080AA4 move.l $8(a4), d0 */
    r->d[0] = (r->d[0] + 0xFFFFD000u); /* 0x080AA8 addi.l #$ffffd000, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u); /* 0x080AAE clr.b d0 */
    wr32(m, r->a[4] + 0xE0u, r->d[0]); /* 0x080AB0 move.l d0, $e0(a4) */
    r->d[1] = rd32(m, r->a[4] + 0xCu); /* 0x080AB4 move.l $c(a4), d1 */
    r->d[1] = (r->d[1] + 0xFFFFF800u); /* 0x080AB8 addi.l #$fffff800, d1 */
    wr32(m, r->a[4] + 0xE4u, r->d[1]); /* 0x080ABE move.l d1, $e4(a4) */
    r->a[0] = (rd32(m, 0x080AE8u + (uint32_t)(int32_t)(int16_t)r->d[5] * 4u)); /* 0x080AC2 movea.l $80ae8(pc, d5.w), a0 */
    wr32(m, r->a[4] + 0xE8u, r->a[0]); /* 0x080AC8 move.l a0, $e8(a4) */
    LOGIC((((uint16_t)(r->d[5])) - 0x5u), 2); /* 0x080ACC cmpi.w #$5, d5 */
    if (!z) goto pc_080ADE; /* 0x080AD0 bne.b $80ade */
    return -1; /* 0x080AD2 (no capture reaches it yet, not counted) */
pc_080ADE:
    r->d[5] = 0x0u; /* 0x080ADE moveq #$0, d5 */
    /* 0x080AE0 jsr $2d9c4.l */
    push_long(m, r, 0x080AE6u);
    if (Gl_02D9C4(m, r) < 0) return -1;
    goto pc_080B00; /* 0x080AE6 bra.b $80b00 */
pc_080B00:
    LOGIC(((rd16(m, (r->a[4] + 0x6Eu))) - 0x6u), 2); /* 0x080B00 cmpi.w #$6, $6e(a4) */
    if (!n) goto pc_080B86; /* 0x080B06 bpl.w $80b86 */
    /* 0x080B0A jsr $81210(pc) */
    push_long(m, r, 0x080B0Eu);
    if (sub_081210(m, r) < 0) return -1;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x6Eu)); /* 0x080B0E move.w $6e(a4), d5 */
    LOGIC((((uint16_t)(r->d[5])) - 0x6u), 2); /* 0x080B12 cmpi.w #$6, d5 */
    if (z) goto pc_080B86; /* 0x080B16 beq.w $80b86 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x46u)); /* 0x080B1A move.w $46(a4), d3 */
    LOGIC(rd16(m, r->a[4] + 0x6Au), 2); /* 0x080B1E tst.w $6a(a4) */
    if (n) goto pc_080B2C; /* 0x080B22 bmi.b $80b2c */
    /* 0x080B24 subq.w #$1, $6a(a4) */
    src = (uint16_t)(0x1u);
    ea = r->a[4] + 0x6Au;
    dst = rd16(m, ea);
    res = dst - src;
    wr16(m, ea, res);
    LOGIC(res, 2);
    if (n) goto pc_080B2C; /* 0x080B28 bmi.b $80b2c */
    r->d[3] = 0x2u; /* 0x080B2A moveq #$2, d3 */
pc_080B2C:
    r->d[0] = rd32(m, r->a[4] + 0x8u); /* 0x080B2C move.l $8(a4), d0 */
    r->d[0] = (r->d[0] + 0x3000u); /* 0x080B30 addi.l #$3000, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u); /* 0x080B36 clr.b d0 */
    wr32(m, r->a[4] + 0xE0u, r->d[0]); /* 0x080B38 move.l d0, $e0(a4) */
    r->d[1] = rd32(m, r->a[4] + 0xCu); /* 0x080B3C move.l $c(a4), d1 */
    r->d[1] = (r->d[1] + 0xFFFFF800u); /* 0x080B40 addi.l #$fffff800, d1 */
    wr32(m, r->a[4] + 0xE4u, r->d[1]); /* 0x080B46 move.l d1, $e4(a4) */
    r->a[0] = (rd32(m, 0x080B6Eu + (uint32_t)(int32_t)(int16_t)r->d[5] * 4u)); /* 0x080B4A movea.l $80b6e(pc, d5.w), a0 */
    wr32(m, r->a[4] + 0xE8u, r->a[0]); /* 0x080B50 move.l a0, $e8(a4) */
    LOGIC((((uint16_t)(r->d[5])) - 0x5u), 2); /* 0x080B54 cmpi.w #$5, d5 */
    if (!z) goto pc_080B64; /* 0x080B58 bne.b $80b64 */
    return -1; /* 0x080B5A (no capture reaches it yet, not counted) */
pc_080B64:
    r->d[5] = 0x0u; /* 0x080B64 moveq #$0, d5 */
    /* 0x080B66 jsr $2d9c4.l */
    push_long(m, r, 0x080B6Cu);
    if (Gl_02D9C4(m, r) < 0) return -1;
    goto pc_080B86; /* 0x080B6C bra.b $80b86 */
pc_080B86:
    z = ((rd8(m, (r->a[4] + 0x7Fu))) & (1u << (0x0u & 7u))) == 0; /* 0x080B86 btst.b #$0, $7f(a4) */
    if (!z) goto pc_080BAC; /* 0x080B8C bne.b $80bac */
    return -1; /* 0x080B8E (no capture reaches it yet, not counted) */
pc_080BAC:
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x46u)); /* 0x080BAC move.w $46(a4), d3 */
    LOGIC(rd16(m, r->a[4] + 0x3Au), 2); /* 0x080BB0 tst.w $3a(a4) */
    if (n) goto pc_080BB8; /* 0x080BB4 bmi.b $80bb8 */
    return -1; /* 0x080BB6 (no capture reaches it yet, not counted) */
pc_080BB8:
    r->d[0] = rd32(m, r->a[4] + 0x8u); /* 0x080BB8 move.l $8(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u); /* 0x080BBC clr.b d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu); /* 0x080BBE move.l $c(a4), d1 */
    r->d[1] = (r->d[1] + 0xFFFFF800u); /* 0x080BC2 addi.l #$fffff800, d1 */
    r->d[2] = 0x400u; /* 0x080BC8 move.l #$400, d2 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x7Eu)); /* 0x080BCE move.w $7e(a4), d5 */
    r->a[0] = 0x0C3E30u; /* 0x080BD2 lea.l $c3e30.l, a0 */
    /* 0x080BD8 jsr $29e7e.l */
    push_long(m, r, 0x080BDEu);
    if (sub_029E7E(m, r) < 0) return -1;
    goto pc_080BF0; /* 0x080BDE bra.b $80bf0 */
pc_080BF0:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x78u)); /* 0x080BF0 move.w $78(a4), d0 */
    wr16(m, (r->a[4] + 0x76u), ((rd16(m, (r->a[4] + 0x76u))) + ((uint16_t)(r->d[0])))); /* 0x080BF4 add.w d0, $76(a4) */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x76u)); /* 0x080BF8 move.b $76(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[5])) & 0x3u)); /* 0x080BFC andi.w #$3, d5 */
    LOGIC((((uint8_t)(r->d[5])) - 0x3u), 1); /* 0x080C00 cmpi.b #$3, d5 */
    if (n) goto pc_080C0C; /* 0x080C04 bmi.b $80c0c */
    return -1; /* 0x080C06 (no capture reaches it yet, not counted) */
pc_080C0C:
    r->d[0] = rd32(m, r->a[4] + 0x8u); /* 0x080C0C move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu); /* 0x080C10 move.l $c(a4), d1 */
    r->d[1] = (r->d[1] + 0xFFFFE800u); /* 0x080C14 addi.l #$ffffe800, d1 */
    LOGIC(rd8(m, r->a[4] + 0x112u), 1); /* 0x080C1A tst.b $112(a4) */
    if (z) goto pc_080C32; /* 0x080C1E beq.b $80c32 */
    return -1; /* 0x080C20 (no capture reaches it yet, not counted) */
pc_080C32:
    r->d[2] = rd32(m, r->a[4] + 0x118u); /* 0x080C32 move.l $118(a4), d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x46u)); /* 0x080C36 move.w $46(a4), d3 */
    r->a[0] = (rd32(m, 0x080BE0u + (uint32_t)(int32_t)(int16_t)r->d[5] * 4u)); /* 0x080C3A movea.l $80be0(pc, d5.w), a0 */
    r->d[5] = 0x0u; /* 0x080C3E moveq #$0, d5 */
    /* 0x080C40 jsr $29e20.l */
    push_long(m, r, 0x080C46u);
    if (Gl_029E20(m, r) < 0) return -1;
    LOGIC(rd8(m, r->a[4] + 0x112u), 1); /* 0x080C46 tst.b $112(a4) */
    if (!z) goto pc_080D22; /* 0x080C4A bne.w $80d22 */
    r->d[7] = 0x5u; /* 0x080C4E moveq #$5, d7 */
    r->d[6] = 0x0u; /* 0x080C50 moveq #$0, d6 */
    r->a[3] = r->a[4] + 0x160u; /* 0x080C52 lea.l $160(a4), a3 */
pc_080C56:
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[6])) + 0x1u)); /* 0x080C56 addq.w #$1, d6 */
    r->d[2] = rd32(m, r->a[3]); /* 0x080C58 move.l (a3), d2 */
    wr32(m, r->a[4] + 0xE8u, r->d[2]); /* 0x080C5A move.l d2, $e8(a4) */
    /* 0x080C5E asr.l #$8, d2 */
    r->d[2] = ((0x8u & 63u) < 32u ? (uint32_t)((int32_t)r->d[2] >> (0x8u & 63u)) : (uint32_t)((int32_t)r->d[2] >> 31));
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[2])) + 0x100u)); /* 0x080C60 addi.w #$100, d2 */
    r->d[0] = 0xFFFFF6ABu; /* 0x080C64 move.l #$fffff6ab, d0 */
    r->d[0] = r->d[0] * r->d[6]; /* 0x080C6A muls.l d6, d0 */
    r->d[0] = (r->d[0] + rd32(m, r->a[4] + 0x8u)); /* 0x080C6E add.l $8(a4), d0 */
    r->d[0] = (r->d[0] + 0xFFFFD800u); /* 0x080C72 addi.l #$ffffd800, d0 */
    wr32(m, r->a[4] + 0xE0u, r->d[0]); /* 0x080C78 move.l d0, $e0(a4) */
    r->d[0] = (r->d[0] - (rd32(m, r->a[5] + (-0x2968u)))); /* 0x080C7C sub.l -$2968(a5), d0 */
    r->d[0] = divide_signed_word(r->d[0], ((uint16_t)(r->d[2]))); /* 0x080C80 divs.w d2, d0 */
    r->d[1] = 0xFFFFF800u; /* 0x080C82 move.l #$fffff800, d1 */
    r->d[1] = r->d[1] * r->d[6]; /* 0x080C88 muls.l d6, d1 */
    r->d[1] = (r->d[1] + rd32(m, r->a[4] + 0xCu)); /* 0x080C8C add.l $c(a4), d1 */
    r->d[1] = (r->d[1] + 0xFFFFC800u); /* 0x080C90 addi.l #$ffffc800, d1 */
    wr32(m, r->a[4] + 0xE4u, r->d[1]); /* 0x080C96 move.l d1, $e4(a4) */
    r->d[1] = divide_signed_word(r->d[1], ((uint16_t)(r->d[2]))); /* 0x080C9A divs.w d2, d1 */
    wr16(m, r->a[4] + 0xEEu, ((uint16_t)(r->d[1]))); /* 0x080C9C move.w d1, $ee(a4) */
    r->a[0] = 0x080D12u; /* 0x080CA0 lea.l $80d12(pc), a0 */
    /* 0x080CA4 move.w (a0, d6.w * 2), d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((rd16(m, r->a[0] + 0x0u + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u)));
    wr16(m, r->a[4] + 0xECu, ((uint16_t)(r->d[4]))); /* 0x080CA8 move.w d4, $ec(a4) */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x46u)); /* 0x080CAC move.w $46(a4), d3 */
    r->d[5] = 0x0u; /* 0x080CB0 moveq #$0, d5 */
    r->a[0] = 0x0C3E52u; /* 0x080CB2 lea.l $c3e52.l, a0 */
    /* 0x080CB8 move.l d6, -(a7) */
    src = (uint32_t)(r->d[6]);
    r->a[7] -= 4u;
    wr32(m, r->a[7], src);
    /* 0x080CBA jsr $2ead2.l */
    push_long(m, r, 0x080CC0u);
    if (Gl_02EAD2(m, r) < 0) return -1;
    /* 0x080CC0 move.l (a7)+, d6 */
    src = (uint32_t)(rd32(m, r->a[7]));
    r->a[7] += 4u;
    r->d[6] = src;
    r->d[2] = rd32(m, r->a[4] + 0xE8u); /* 0x080CC2 move.l $e8(a4), d2 */
    /* 0x080CC6 asr.l #$8, d2 */
    r->d[2] = ((0x8u & 63u) < 32u ? (uint32_t)((int32_t)r->d[2] >> (0x8u & 63u)) : (uint32_t)((int32_t)r->d[2] >> 31));
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[2])) + 0x100u)); /* 0x080CC8 addi.w #$100, d2 */
    r->d[0] = 0x955u; /* 0x080CCC move.l #$955, d0 */
    r->d[0] = r->d[0] * r->d[6]; /* 0x080CD2 muls.l d6, d0 */
    r->d[0] = (r->d[0] + rd32(m, r->a[4] + 0x8u)); /* 0x080CD6 add.l $8(a4), d0 */
    r->d[0] = (r->d[0] + 0x2800u); /* 0x080CDA addi.l #$2800, d0 */
    wr32(m, r->a[4] + 0xE0u, r->d[0]); /* 0x080CE0 move.l d0, $e0(a4) */
    r->d[0] = (r->d[0] - (rd32(m, r->a[5] + (-0x2968u)))); /* 0x080CE4 sub.l -$2968(a5), d0 */
    r->d[0] = divide_signed_word(r->d[0], ((uint16_t)(r->d[2]))); /* 0x080CE8 divs.w d2, d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0xEEu)); /* 0x080CEA move.w $ee(a4), d1 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0xECu)); /* 0x080CEE move.w $ec(a4), d4 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x46u)); /* 0x080CF2 move.w $46(a4), d3 */
    r->d[5] = 0x0u; /* 0x080CF6 moveq #$0, d5 */
    r->a[0] = 0x0C3E58u; /* 0x080CF8 lea.l $c3e58.l, a0 */
    /* 0x080CFE move.l d6, -(a7) */
    src = (uint32_t)(r->d[6]);
    r->a[7] -= 4u;
    wr32(m, r->a[7], src);
    /* 0x080D00 jsr $2ead2.l */
    push_long(m, r, 0x080D06u);
    if (Gl_02EAD2(m, r) < 0) return -1;
    /* 0x080D06 move.l (a7)+, d6 */
    src = (uint32_t)(rd32(m, r->a[7]));
    r->a[7] += 4u;
    r->d[6] = src;
    r->a[3] = r->a[3] + 0x4u; /* 0x080D08 lea.l $4(a3), a3 */
    /* 0x080D0C dbra d7, $80c56 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_080C56;
    /* 0x080D10 rts */
    r->a[7] += 4u;
    return 0;
pc_080D22:
    return -1; /* 0x080D22 (no capture reaches it yet, not counted) */
}

/* ROM 0x029E7E: Append a projected sprite to the draw queue. */
static int sub_029E7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = 0, dst = 0, res = 0;
    int n = 0, z = 0, v = 0, c = 0;
    (void)n; (void)z; (void)v; (void)c;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((rd16(m, r->a[5] + (-0x291Au)))); /* 0x029E7E move.w -$291a(a5), d6 */
    ARITH(((uint16_t)(r->d[6])), 0x7Fu, (((uint16_t)(r->d[6])) - 0x7Fu), 2, 1); /* 0x029E82 cmpi.w #$7f, d6 */
    if (n == v) goto pc_029ECE; /* 0x029E86 bge.w $29ece */
    /* 0x029E8A asr.l #$8, d2 */
    r->d[2] = ((0x8u & 63u) < 32u ? (uint32_t)((int32_t)r->d[2] >> (0x8u & 63u)) : (uint32_t)((int32_t)r->d[2] >> 31));
    /* 0x029E8C addi.w #$100, d2 */
    src = (uint16_t)(0x100u);
    dst = (uint16_t)(r->d[2]);
    res = dst + src;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(res);
    LOGIC(res, 2);
    if (n) goto pc_029ECE; /* 0x029E90 bmi.b $29ece */
    if (z) goto pc_029ECE; /* 0x029E92 beq.b $29ece */
    r->d[0] = (r->d[0] - (rd32(m, r->a[5] + (-0x2968u)))); /* 0x029E94 sub.l -$2968(a5), d0 */
    r->d[0] = divide_signed_word(r->d[0], ((uint16_t)(r->d[2]))); /* 0x029E98 divs.w d2, d0 */
    r->d[1] = divide_signed_word(r->d[1], ((uint16_t)(r->d[2]))); /* 0x029E9A divs.w d2, d1 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[6])) + 0x1u)); /* 0x029E9C addq.w #$1, d6 */
    wr16(m, r->a[5] + (-0x291Au), ((uint16_t)(r->d[6]))); /* 0x029E9E move.w d6, -$291a(a5) */
    r->a[1] = (rd32(m, r->a[5] + (-0x2918u))); /* 0x029EA2 movea.l -$2918(a5), a1 */
    /* 0x029EA6 move.w d6, (a1)+ */
    src = (uint16_t)(r->d[6]);
    wr16(m, r->a[1], src);
    r->a[1] += 2u;
    /* 0x029EA8 move.w d2, (a1)+ */
    src = (uint16_t)(r->d[2]);
    wr16(m, r->a[1], src);
    r->a[1] += 2u;
    wr32(m, r->a[5] + (-0x2918u), r->a[1]); /* 0x029EAA move.l a1, -$2918(a5) */
    r->a[1] = (rd32(m, r->a[5] + (-0x2914u))); /* 0x029EAE movea.l -$2914(a5), a1 */
    /* 0x029EB2 clr.w (a1)+ */
    wr16(m, r->a[1], 0u);
    r->a[1] += 2u;
    r->d[4] = 0x0u; /* 0x029EB4 moveq #$0, d4 */
    /* 0x029EB6 move.w d4, (a1)+ */
    src = (uint16_t)(r->d[4]);
    wr16(m, r->a[1], src);
    r->a[1] += 2u;
    /* 0x029EB8 move.w d3, (a1)+ */
    src = (uint16_t)(r->d[3]);
    wr16(m, r->a[1], src);
    r->a[1] += 2u;
    /* 0x029EBA move.w d0, (a1)+ */
    src = (uint16_t)(r->d[0]);
    wr16(m, r->a[1], src);
    r->a[1] += 2u;
    /* 0x029EBC move.w d1, (a1)+ */
    src = (uint16_t)(r->d[1]);
    wr16(m, r->a[1], src);
    r->a[1] += 2u;
    /* 0x029EBE move.w d5, (a1)+ */
    src = (uint16_t)(r->d[5]);
    wr16(m, r->a[1], src);
    r->a[1] += 2u;
    /* 0x029EC0 move.l a0, (a1)+ */
    src = (uint32_t)(r->a[0]);
    wr32(m, r->a[1], src);
    r->a[1] += 4u;
    /* 0x029EC2 move.l #$3247c, (a1)+ */
    src = (uint32_t)(0x03247Cu);
    wr32(m, r->a[1], src);
    r->a[1] += 4u;
    wr32(m, r->a[5] + (-0x2914u), r->a[1]); /* 0x029EC8 move.l a1, -$2914(a5) */
    /* 0x029ECC rts */
    r->a[7] += 4u;
    return 0;
pc_029ECE:
    return -1; /* 0x029ECE (no capture reaches it yet, not counted) */
}

/* ROM 0x081210: Check hit boxes on the right launcher. */
static int sub_081210(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = 0;
    int n = 0, z = 0, v = 0, c = 0;
    (void)n; (void)z; (void)v; (void)c;
    r->a[2] = 0x081388u; /* 0x081210 lea.l $81388(pc), a2 */
    r->a[3] = 0x0813E8u; /* 0x081214 lea.l $813e8(pc), a3 */
    r->d[0] = 0x0u; /* 0x081218 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x6Eu)); /* 0x08121A move.w $6e(a4), d0 */
    wr32(m, r->a[4] + 0xE0u, 0u); /* 0x08121E clr.l $e0(a4) */
    /* 0x081222 asl.w #$4, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(((0x4u & 63u) < 16u ? (uint32_t)((uint16_t)(r->d[0])) << (0x4u & 63u) : 0u));
    r->a[2] = (r->a[2] + r->d[0]); /* 0x081224 adda.l d0, a2 */
    r->a[3] = (r->a[3] + r->d[0]); /* 0x081226 adda.l d0, a3 */
    r->d[7] = 0x3u; /* 0x081228 moveq #$3, d7 */
    r->d[6] = 0x0u; /* 0x08122A moveq #$0, d6 */
pc_08122C:
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2])); /* 0x08122C move.w (a2), d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2] + 0x8u)); /* 0x08122E move.w $8(a2), d3 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[3])); /* 0x081232 move.w (a3), d4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[3] + 0x8u)); /* 0x081234 move.w $8(a3), d5 */
    r->d[2] = ((uint32_t)(int32_t)(int16_t)r->d[2]); /* 0x081238 ext.l d2 */
    r->d[3] = ((uint32_t)(int32_t)(int16_t)r->d[3]); /* 0x08123A ext.l d3 */
    r->d[4] = ((uint32_t)(int32_t)(int16_t)r->d[4]); /* 0x08123C ext.l d4 */
    r->d[5] = ((uint32_t)(int32_t)(int16_t)r->d[5]); /* 0x08123E ext.l d5 */
    r->d[2] = (r->d[2] + rd32(m, r->a[4] + 0x8u)); /* 0x081240 add.l $8(a4), d2 */
    r->d[3] = (r->d[3] + rd32(m, r->a[4] + 0x8u)); /* 0x081244 add.l $8(a4), d3 */
    r->d[4] = (r->d[4] + rd32(m, r->a[4] + 0xCu)); /* 0x081248 add.l $c(a4), d4 */
    r->d[5] = (r->d[5] + rd32(m, r->a[4] + 0xCu)); /* 0x08124C add.l $c(a4), d5 */
    /* 0x081250 jsr $25676.l */
    push_long(m, r, 0x081256u);
    if (sub_025676(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(((uint16_t)(r->d[1]))); /* 0x081256 move.w d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[0])) & 0x3FFFu)); /* 0x081258 andi.w #$3fff, d0 */
    wr16(m, (r->a[4] + 0xE2u), ((rd16(m, (r->a[4] + 0xE2u))) | ((uint16_t)(r->d[1])))); /* 0x08125C or.w d1, $e2(a4) */
    wr16(m, (r->a[4] + 0xE0u), ((rd16(m, (r->a[4] + 0xE0u))) + ((uint16_t)(r->d[0])))); /* 0x081260 add.w d0, $e0(a4) */
    r->a[2] = r->a[2] + 0x2u; /* 0x081264 lea.l $2(a2), a2 */
    r->a[3] = r->a[3] + 0x2u; /* 0x081268 lea.l $2(a3), a3 */
    /* 0x08126C dbra d7, $8122c */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_08122C;
    /* 0x081270 move.w $e0(a4), d0 */
    src = (uint16_t)(rd16(m, r->a[4] + 0xE0u));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(src);
    LOGIC(src, 2);
    if (!z) goto pc_081278; /* 0x081274 bne.b $81278 */
    /* 0x081276 rts */
    r->a[7] += 4u;
    return 0;
pc_081278:
    return -1; /* 0x081278 (no capture reaches it yet, not counted) */
}

/* ROM 0x025676: Probe a collision box and query the resulting hit mask. */
static int sub_025676(const f3mem_t *m, f3regs_t *r)
{
    /* 0x025676 jsr $256aa(pc) */
    push_long(m, r, 0x02567Au);
    if (Gl_0256AA(m, r) < 0) return -1;
    return Gl_025930(m, r); /* 0x02567A bra.w $25930 */
}

/* ROM 0x0810F8: Check hit boxes on the left launcher. */
static int sub_0810F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = 0;
    int n = 0, z = 0, v = 0, c = 0;
    (void)n; (void)z; (void)v; (void)c;
    r->a[2] = 0x081328u; /* 0x0810F8 lea.l $81328(pc), a2 */
    r->a[3] = 0x0813E8u; /* 0x0810FC lea.l $813e8(pc), a3 */
    r->d[0] = 0x0u; /* 0x081100 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x6Cu)); /* 0x081102 move.w $6c(a4), d0 */
    wr32(m, r->a[4] + 0xE0u, 0u); /* 0x081106 clr.l $e0(a4) */
    r->d[0] = ((0x4u & 63u) < 32u ? (uint32_t)r->d[0] << (0x4u & 63u) : 0u); /* 0x08110A asl.l #$4, d0 */
    r->a[2] = (r->a[2] + r->d[0]); /* 0x08110C adda.l d0, a2 */
    r->a[3] = (r->a[3] + r->d[0]); /* 0x08110E adda.l d0, a3 */
    r->d[7] = 0x3u; /* 0x081110 moveq #$3, d7 */
    r->d[6] = 0x0u; /* 0x081112 moveq #$0, d6 */
pc_081114:
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2])); /* 0x081114 move.w (a2), d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2] + 0x8u)); /* 0x081116 move.w $8(a2), d3 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[3])); /* 0x08111A move.w (a3), d4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[3] + 0x8u)); /* 0x08111C move.w $8(a3), d5 */
    r->d[2] = ((uint32_t)(int32_t)(int16_t)r->d[2]); /* 0x081120 ext.l d2 */
    r->d[3] = ((uint32_t)(int32_t)(int16_t)r->d[3]); /* 0x081122 ext.l d3 */
    r->d[4] = ((uint32_t)(int32_t)(int16_t)r->d[4]); /* 0x081124 ext.l d4 */
    r->d[5] = ((uint32_t)(int32_t)(int16_t)r->d[5]); /* 0x081126 ext.l d5 */
    r->d[2] = (r->d[2] + rd32(m, r->a[4] + 0x8u)); /* 0x081128 add.l $8(a4), d2 */
    r->d[3] = (r->d[3] + rd32(m, r->a[4] + 0x8u)); /* 0x08112C add.l $8(a4), d3 */
    r->d[4] = (r->d[4] + rd32(m, r->a[4] + 0xCu)); /* 0x081130 add.l $c(a4), d4 */
    r->d[5] = (r->d[5] + rd32(m, r->a[4] + 0xCu)); /* 0x081134 add.l $c(a4), d5 */
    /* 0x081138 jsr $25676.l */
    push_long(m, r, 0x08113Eu);
    if (sub_025676(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(((uint16_t)(r->d[1]))); /* 0x08113E move.w d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[0])) & 0x3FFFu)); /* 0x081140 andi.w #$3fff, d0 */
    wr16(m, (r->a[4] + 0xE2u), ((rd16(m, (r->a[4] + 0xE2u))) | ((uint16_t)(r->d[1])))); /* 0x081144 or.w d1, $e2(a4) */
    wr16(m, (r->a[4] + 0xE0u), ((rd16(m, (r->a[4] + 0xE0u))) + ((uint16_t)(r->d[0])))); /* 0x081148 add.w d0, $e0(a4) */
    r->a[2] = r->a[2] + 0x2u; /* 0x08114C lea.l $2(a2), a2 */
    r->a[3] = r->a[3] + 0x2u; /* 0x081150 lea.l $2(a3), a3 */
    /* 0x081154 dbra d7, $81114 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_081114;
    /* 0x081158 move.w $e0(a4), d0 */
    src = (uint16_t)(rd16(m, r->a[4] + 0xE0u));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(src);
    LOGIC(src, 2);
    if (!z) goto pc_081160; /* 0x08115C bne.b $81160 */
    /* 0x08115E rts */
    r->a[7] += 4u;
    return 0;
pc_081160:
    return -1; /* 0x081160 (no capture reaches it yet, not counted) */
}

/* 0x08064E (no capture reaches it yet, not counted) */
static int sub_08064E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1; /* 0x08064E (no capture reaches it yet, not counted) */
}

/* 0x07ED8A (no capture reaches it yet, not counted) */
static int sub_07ED8A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1; /* 0x07ED8A (no capture reaches it yet, not counted) */
}

/* 0x0833E6 (no capture reaches it yet, not counted) */
static int sub_0833E6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1; /* 0x0833E6 (no capture reaches it yet, not counted) */
}

