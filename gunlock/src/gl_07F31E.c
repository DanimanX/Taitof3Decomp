/* ROM 0x07F31E: Advance the attack timer and select the paired emitter sequence. */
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

static int sub_0307F4(const f3mem_t *m, f3regs_t *r);
static int sub_07F38E(const f3mem_t *m, f3regs_t *r);
static int sub_07F470(const f3mem_t *m, f3regs_t *r);
static int sub_07F536(const f3mem_t *m, f3regs_t *r);
static int sub_08076E(const f3mem_t *m, f3regs_t *r);

int Gl_07F31E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = 0, dst = 0, res = 0, ea = 0;
    int n = 0, z = 0, v = 0, c = 0;
    (void)n; (void)z; (void)v; (void)c;
    /* 0x07F31E subq.w #$1, $100(a4) */
    src = (uint16_t)(0x1u);
    ea = r->a[4] + 0x100u;
    dst = rd16(m, ea);
    res = dst - src;
    wr16(m, ea, res);
    LOGIC(res, 2);
    if (!n) goto pc_07F344; /* 0x07F322 bpl.w $7f344 */
    /* 0x07F326 (no capture reaches it yet, not counted) move.l #$7f536, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x07F536u);
    /* 0x07F32E (no capture reaches it yet, not counted) move.w #$140, $100(a4) */
    wr16(m, r->a[4] + 0x100u, 0x140u);
    /* 0x07F334 (no capture reaches it yet, not counted) clr.l $b0(a4) */
    wr32(m, r->a[4] + 0xB0u, 0u);
    /* 0x07F338 (no capture reaches it yet, not counted) clr.l $b4(a4) */
    wr32(m, r->a[4] + 0xB4u, 0u);
    /* 0x07F33C (no capture reaches it yet, not counted) sf.b $96(a4) */
    wr8(m, r->a[4] + 0x96u, 0u);
    /* 0x07F340 (no capture reaches it yet, not counted) jmp $7f536(pc) */
    return sub_07F536(m, r);
pc_07F344:
    LOGIC(rd8(m, r->a[4] + 0x10Cu), 1); /* 0x07F344 tst.b $10c(a4) */
    if (!z) return sub_07F470(m, r); /* 0x07F348 bne.w $7f470 */
    LOGIC(((rd16(m, (r->a[4] + 0x100u))) - 0xC0u), 2); /* 0x07F34C cmpi.w #$c0, $100(a4) */
    if (!n) return sub_08076E(m, r); /* 0x07F352 bpl.w $8076e */
    /* 0x07F356 (no capture reaches it yet, not counted) move.w $100(a4), d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x100u));
    /* 0x07F35A (no capture reaches it yet, not counted) move.w d7, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(((uint16_t)(r->d[7])));
    /* 0x07F35C (no capture reaches it yet, not counted) asr.w #$6, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(((0x6u & 63u) < 16u ? (uint32_t)((int16_t)((uint16_t)(r->d[6])) >> (0x6u & 63u)) : (uint32_t)((int16_t)((uint16_t)(r->d[6])) >> 15)));
    /* 0x07F35E (no capture reaches it yet, not counted) andi.w #$3, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[6])) & 0x3u));
    /* 0x07F362 (no capture reaches it yet, not counted) andi.w #$3f, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[7])) & 0x3Fu));
    /* 0x07F366 (no capture reaches it yet, not counted) add.w d6, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[6])) + ((uint16_t)(r->d[6]))));
    /* 0x07F368 (no capture reaches it yet, not counted) movea.l $7f376(pc, d6.w), a3 */
    r->a[3] = (rd32(m, 0x07F376u + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u));
    /* 0x07F36E (no capture reaches it yet, not counted) move.l $7f37a(pc, d6.w), d6 */
    r->d[6] = (rd32(m, 0x07F37Au + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u));
    /* 0x07F374 (no capture reaches it yet, not counted) bra.b $7f38e */
    return sub_07F38E(m, r);
}

/* 0x07F536 (no capture reaches it yet, not counted) */
static int sub_07F536(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1; /* 0x07F536 (no capture reaches it yet, not counted) */
}

/* 0x07F38E (no capture reaches it yet, not counted) */
static int sub_07F38E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1; /* 0x07F38E (no capture reaches it yet, not counted) */
}

/* ROM 0x08076E: Project the boss coordinates and render its parts. */
static int sub_08076E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = 0, dst = 0, res = 0;
    int n = 0, z = 0, v = 0, c = 0;
    (void)n; (void)z; (void)v; (void)c;
    LOGIC(rd16(m, r->a[4] + 0x60u), 2); /* 0x08076E tst.w $60(a4) */
    if (n) goto pc_080778; /* 0x080772 bmi.b $80778 */
    wr16(m, (r->a[4] + 0x60u), ((rd16(m, (r->a[4] + 0x60u))) - 0x1u)); /* 0x080774 subq.w #$1, $60(a4) */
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
    /* 0x0807DC jsr $307f4.l */
    push_long(m, r, 0x0807E2u);
    if (sub_0307F4(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(((uint16_t)(r->d[1]))); /* 0x0807E2 move.w d1, d0 */
    /* 0x0807E4 andi.w #$3fff, d0 */
    src = (uint16_t)(0x3FFFu);
    dst = (uint16_t)(r->d[0]);
    res = dst & src;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(res);
    LOGIC(res, 2);
    if (z) goto pc_0808DA; /* 0x0807E8 beq.w $808da */
    return -1; /* 0x0807EC (no capture reaches it yet, not counted) */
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
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x24u)); /* 0x08091E move.w $24(a4), d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x26u)); /* 0x080922 move.w $26(a4), d1 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x36u)); /* 0x080926 move.w $36(a4), d2 */
    r->d[2] = ((r->d[2] << 16) | (r->d[2] >> 16)); /* 0x08092A swap d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(0x4u); /* 0x08092C move.w #$4, d2 */
    r->d[3] = 0x4u; /* 0x080930 moveq #$4, d3 */
    r->d[5] = rd32(m, r->a[4] + 0x8u); /* 0x080932 move.l $8(a4), d5 */
    r->d[6] = rd32(m, r->a[4] + 0xCu); /* 0x080936 move.l $c(a4), d6 */
    r->d[7] = rd32(m, r->a[4] + 0x10u); /* 0x08093A move.l $10(a4), d7 */
    r->d[7] = (r->d[7] - 0x100u); /* 0x08093E subi.l #$100, d7 */
    /* 0x080944 jsr $3058a.l */
    push_long(m, r, 0x08094Au);
    if (Gl_03058A(m, r) < 0) return -1;
pc_08094A:
    LOGIC(rd8(m, r->a[4] + 0x7Cu), 1); /* 0x08094A tst.b $7c(a4) */
    if (!z) goto pc_080984; /* 0x08094E bne.b $80984 */
    return -1; /* 0x080950 (no capture reaches it yet, not counted) */
pc_080984:
    LOGIC(rd16(m, r->a[4] + 0x66u), 2); /* 0x080984 tst.w $66(a4) */
    if (n) goto pc_080A6C; /* 0x080988 bmi.w $80a6c */
    return -1; /* 0x08098C (no capture reaches it yet, not counted) */
pc_080A6C:
    LOGIC(rd8(m, r->a[4] + 0x7Cu), 1); /* 0x080A6C tst.b $7c(a4) */
    if (!z) goto pc_080BF0; /* 0x080A70 bne.w $80bf0 */
    return -1; /* 0x080A74 (no capture reaches it yet, not counted) */
pc_080BF0:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x78u)); /* 0x080BF0 move.w $78(a4), d0 */
    wr16(m, (r->a[4] + 0x76u), ((rd16(m, (r->a[4] + 0x76u))) + ((uint16_t)(r->d[0])))); /* 0x080BF4 add.w d0, $76(a4) */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x76u)); /* 0x080BF8 move.b $76(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[5])) & 0x3u)); /* 0x080BFC andi.w #$3, d5 */
    LOGIC((((uint8_t)(r->d[5])) - 0x3u), 1); /* 0x080C00 cmpi.b #$3, d5 */
    if (n) goto pc_080C0C; /* 0x080C04 bmi.b $80c0c */
    r->d[5] = 0x0u; /* 0x080C06 moveq #$0, d5 */
    wr8(m, r->a[4] + 0x76u, 0u); /* 0x080C08 sf.b $76(a4) */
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

/* ROM 0x0307F4: Read collision hits for the boss body. */
static int sub_0307F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = 0;
    int n = 0, z = 0, v = 0, c = 0;
    (void)n; (void)z; (void)v; (void)c;
    r->a[0] = r->a[4] + 0x3Cu; /* 0x0307F4 lea.l $3c(a4), a0 */
    r->d[1] = 0x0u; /* 0x0307F8 moveq #$0, d1 */
    /* 0x0307FA move.b (a0), d3 */
    src = (uint8_t)(rd8(m, r->a[0]));
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(src);
    LOGIC(src, 1);
    if (z) goto pc_03083A; /* 0x0307FC beq.b $3083a */
    r->a[1] = r->a[5] + 0x4648u; /* 0x0307FE lea.l $4648(a5), a1 */
    r->d[0] = 0x0u; /* 0x030802 moveq #$0, d0 */
    r->d[2] = 0x8u; /* 0x030804 moveq #$8, d2 */
pc_030806:
    z = (r->d[3] & (1u << (r->d[0] & 31u))) == 0; /* 0x030806 btst.l d0, d3 */
    if (z) goto pc_030830; /* 0x030808 beq.b $30830 */
    LOGIC(rd16(m, r->a[1]), 2); /* 0x03080A tst.w (a1) */
    if (z) goto pc_030830; /* 0x03080C beq.b $30830 */
    return -1; /* 0x03080E (no capture reaches it yet, not counted) */
pc_030830:
    r->a[1] = r->a[1] + 0x1C0u; /* 0x030830 lea.l $1c0(a1), a1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[0])) + 0x1u)); /* 0x030834 addq.w #$1, d0 */
    /* 0x030836 cmp.w d2, d0 */
    ARITH(((uint16_t)(r->d[0])), ((uint16_t)(r->d[2])), (((uint16_t)(r->d[0])) - ((uint16_t)(r->d[2]))), 2, 1);
    if (c) goto pc_030806; /* 0x030838 bcs.b $30806 */
pc_03083A:
    /* 0x03083A move.b $2(a0), d3 */
    src = (uint8_t)(rd8(m, r->a[0] + 0x2u));
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(src);
    LOGIC(src, 1);
    if (z) goto pc_03087C; /* 0x03083E beq.b $3087c */
    return -1; /* 0x030840 (no capture reaches it yet, not counted) */
pc_03087C:
    (void)0; /* 0x03087C tst.w d1 */
    /* 0x03087E rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x07F470 (no capture reaches it yet, not counted) */
static int sub_07F470(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1; /* 0x07F470 (no capture reaches it yet, not counted) */
}

