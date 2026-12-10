/* ROM 0x08064E: Advance the central emitter animation and its sound effects. */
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


static int sub_083012(const f3mem_t *m, f3regs_t *r);
static int sub_083042(const f3mem_t *m, f3regs_t *r);
static int sub_08309A(const f3mem_t *m, f3regs_t *r);
static int sub_0B562A(const f3mem_t *m, f3regs_t *r);

int Gl_08064E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = 0;
    int n = 0, z = 0, v = 0, c = 0;
    (void)n; (void)z; (void)v; (void)c;
    LOGIC(rd16(m, r->a[4] + 0x66u), 2); /* 0x08064E tst.w $66(a4) */
    if (!n) goto pc_080662; /* 0x080652 bpl.b $80662 */
    /* 0x080654 (no capture reaches it yet, not counted) move.w #$4f, -(a7) */
    src = (uint16_t)(0x4Fu);
    r->a[7] -= 2u;
    wr16(m, r->a[7], src);
    /* 0x080658 (no capture reaches it yet, not counted) jsr $b57d2.l */
    push_long(m, r, 0x08065Eu);
    if (Gl_0B57D2(m, r) < 0) return -1;
    /* 0x08065E (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = (r->a[7] + 0x2u);
    /* 0x080660 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_080662:
    LOGIC(rd8(m, r->a[4] + 0x92u), 1); /* 0x080662 tst.b $92(a4) */
    if (!z) goto pc_080696; /* 0x080666 bne.w $80696 */
    wr8(m, (r->a[4] + 0x93u), ((rd8(m, (r->a[4] + 0x93u))) + 0x1u)); /* 0x08066A addq.b #$1, $93(a4) */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x92u)); /* 0x08066E move.w $92(a4), d7 */
    LOGIC((((uint16_t)(r->d[7])) - 0xFu), 2); /* 0x080672 cmpi.w #$f, d7 */
    if (z) goto pc_080684; /* 0x080676 beq.b $80684 */
    /* 0x080678 asr.w #$2, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(((0x2u & 63u) < 16u ? (uint32_t)((int16_t)((uint16_t)(r->d[7])) >> (0x2u & 63u)) : (uint32_t)((int16_t)((uint16_t)(r->d[7])) >> 15)));
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[7])) & 0x3u)); /* 0x08067A andi.w #$3, d7 */
    wr16(m, r->a[4] + 0x7Au, ((uint16_t)(r->d[7]))); /* 0x08067E move.w d7, $7a(a4) */
    /* 0x080682 rts */
    r->a[7] += 4u;
    return 0;
pc_080684:
    /* 0x080684 (no capture reaches it yet, not counted) st.b $92(a4) */
    wr8(m, r->a[4] + 0x92u, 0xFFu);
    /* 0x080688 (no capture reaches it yet, not counted) moveq #$3, d7 */
    r->d[7] = 0x3u;
    /* 0x08068A (no capture reaches it yet, not counted) moveq #$38, d0 */
    r->d[0] = 0x38u;
    /* 0x08068C (no capture reaches it yet, not counted) lea.l $260(a4), a3 */
    r->a[3] = r->a[4] + 0x260u;
    /* 0x080690 (no capture reaches it yet, not counted) jsr $83012(pc) */
    push_long(m, r, 0x080694u);
    if (sub_083012(m, r) < 0) return -1;
    /* 0x080694 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_080696:
    /* 0x080696 (no capture reaches it yet, not counted) addq.w #$1, $94(a4) */
    wr16(m, (r->a[4] + 0x94u), ((rd16(m, (r->a[4] + 0x94u))) + 0x1u));
    /* 0x08069A (no capture reaches it yet, not counted) cmpi.w #$38, $94(a4) */
    LOGIC(((rd16(m, (r->a[4] + 0x94u))) - 0x38u), 2);
    /* 0x0806A0 (no capture reaches it yet, not counted) bpl.b $80702 */
    if (!n) goto pc_080702;
    /* 0x0806A2 (no capture reaches it yet, not counted) tst.b $96(a4) */
    LOGIC(rd8(m, r->a[4] + 0x96u), 1);
    /* 0x0806A6 (no capture reaches it yet, not counted) beq.b $806bc */
    if (z) goto pc_0806BC;
    /* 0x0806A8 (no capture reaches it yet, not counted) move.w #$48, $94(a4) */
    wr16(m, r->a[4] + 0x94u, 0x48u);
    /* 0x0806AE (no capture reaches it yet, not counted) move.w #$4f, -(a7) */
    src = (uint16_t)(0x4Fu);
    r->a[7] -= 2u;
    wr16(m, r->a[7], src);
    /* 0x0806B2 (no capture reaches it yet, not counted) jsr $b57d2.l */
    push_long(m, r, 0x0806B8u);
    if (Gl_0B57D2(m, r) < 0) return -1;
    /* 0x0806B8 (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = (r->a[7] + 0x2u);
    /* 0x0806BA (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_0806BC:
    /* 0x0806BC (no capture reaches it yet, not counted) cmpi.w #$37, $94(a4) */
    LOGIC(((rd16(m, (r->a[4] + 0x94u))) - 0x37u), 2);
    /* 0x0806C2 (no capture reaches it yet, not counted) bne.b $806d0 */
    if (!z) goto pc_0806D0;
    /* 0x0806C4 (no capture reaches it yet, not counted) move.w #$4f, -(a7) */
    src = (uint16_t)(0x4Fu);
    r->a[7] -= 2u;
    wr16(m, r->a[7], src);
    /* 0x0806C8 (no capture reaches it yet, not counted) jsr $b57d2.l */
    push_long(m, r, 0x0806CEu);
    if (Gl_0B57D2(m, r) < 0) return -1;
    /* 0x0806CE (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = (r->a[7] + 0x2u);
pc_0806D0:
    /* 0x0806D0 (no capture reaches it yet, not counted) lea.l $260(a4), a3 */
    r->a[3] = r->a[4] + 0x260u;
    /* 0x0806D4 (no capture reaches it yet, not counted) move.w #$0, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(0x0u);
    /* 0x0806D8 (no capture reaches it yet, not counted) jsr $83042(pc) */
    push_long(m, r, 0x0806DCu);
    if (sub_083042(m, r) < 0) return -1;
    /* 0x0806DC (no capture reaches it yet, not counted) lea.l $264(a4), a3 */
    r->a[3] = r->a[4] + 0x264u;
    /* 0x0806E0 (no capture reaches it yet, not counted) move.w #$1, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(0x1u);
    /* 0x0806E4 (no capture reaches it yet, not counted) jsr $83042(pc) */
    push_long(m, r, 0x0806E8u);
    if (sub_083042(m, r) < 0) return -1;
    /* 0x0806E8 (no capture reaches it yet, not counted) lea.l $268(a4), a3 */
    r->a[3] = r->a[4] + 0x268u;
    /* 0x0806EC (no capture reaches it yet, not counted) move.w #$2, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(0x2u);
    /* 0x0806F0 (no capture reaches it yet, not counted) jsr $83042(pc) */
    push_long(m, r, 0x0806F4u);
    if (sub_083042(m, r) < 0) return -1;
    /* 0x0806F4 (no capture reaches it yet, not counted) lea.l $26c(a4), a3 */
    r->a[3] = r->a[4] + 0x26Cu;
    /* 0x0806F8 (no capture reaches it yet, not counted) move.w #$3, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(0x3u);
    /* 0x0806FC (no capture reaches it yet, not counted) jsr $83042(pc) */
    push_long(m, r, 0x080700u);
    if (sub_083042(m, r) < 0) return -1;
    /* 0x080700 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_080702:
    /* 0x080702 (no capture reaches it yet, not counted) cmpi.w #$38, $94(a4) */
    LOGIC(((rd16(m, (r->a[4] + 0x94u))) - 0x38u), 2);
    /* 0x080708 (no capture reaches it yet, not counted) bne.b $80748 */
    if (!z) goto pc_080748;
    /* 0x08070A (no capture reaches it yet, not counted) moveq #$0, d6 */
    r->d[6] = 0x0u;
    /* 0x08070C (no capture reaches it yet, not counted) lea.l $80740(pc), a2 */
    r->a[2] = 0x080740u;
    /* 0x080710 (no capture reaches it yet, not counted) jsr $8309a(pc) */
    push_long(m, r, 0x080714u);
    if (sub_08309A(m, r) < 0) return -1;
    /* 0x080714 (no capture reaches it yet, not counted) moveq #$1, d6 */
    r->d[6] = 0x1u;
    /* 0x080716 (no capture reaches it yet, not counted) lea.l $80740(pc), a2 */
    r->a[2] = 0x080740u;
    /* 0x08071A (no capture reaches it yet, not counted) jsr $8309a(pc) */
    push_long(m, r, 0x08071Eu);
    if (sub_08309A(m, r) < 0) return -1;
    /* 0x08071E (no capture reaches it yet, not counted) moveq #$2, d6 */
    r->d[6] = 0x2u;
    /* 0x080720 (no capture reaches it yet, not counted) lea.l $80740(pc), a2 */
    r->a[2] = 0x080740u;
    /* 0x080724 (no capture reaches it yet, not counted) jsr $8309a(pc) */
    push_long(m, r, 0x080728u);
    if (sub_08309A(m, r) < 0) return -1;
    /* 0x080728 (no capture reaches it yet, not counted) moveq #$3, d6 */
    r->d[6] = 0x3u;
    /* 0x08072A (no capture reaches it yet, not counted) lea.l $80740(pc), a2 */
    r->a[2] = 0x080740u;
    /* 0x08072E (no capture reaches it yet, not counted) jsr $8309a(pc) */
    push_long(m, r, 0x080732u);
    if (sub_08309A(m, r) < 0) return -1;
    /* 0x080732 (no capture reaches it yet, not counted) move.w #$20, -(a7) */
    src = (uint16_t)(0x20u);
    r->a[7] -= 2u;
    wr16(m, r->a[7], src);
    /* 0x080736 (no capture reaches it yet, not counted) jsr $b562a.l */
    push_long(m, r, 0x08073Cu);
    if (sub_0B562A(m, r) < 0) return -1;
    /* 0x08073C (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = (r->a[7] + 0x2u);
    /* 0x08073E (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_080748:
    /* 0x080748 (no capture reaches it yet, not counted) cmpi.w #$48, $94(a4) */
    LOGIC(((rd16(m, (r->a[4] + 0x94u))) - 0x48u), 2);
    /* 0x08074E (no capture reaches it yet, not counted) bpl.b $80752 */
    if (!n) goto pc_080752;
    /* 0x080750 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_080752:
    /* 0x080752 (no capture reaches it yet, not counted) tst.b $93(a4) */
    LOGIC(rd8(m, r->a[4] + 0x93u), 1);
    /* 0x080756 (no capture reaches it yet, not counted) bgt.b $8075a */
    if (!z && n == v) goto pc_08075A;
    /* 0x080758 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_08075A:
    /* 0x08075A (no capture reaches it yet, not counted) subq.b #$1, $93(a4) */
    wr8(m, (r->a[4] + 0x93u), ((rd8(m, (r->a[4] + 0x93u))) - 0x1u));
    /* 0x08075E (no capture reaches it yet, not counted) move.w $92(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x92u));
    /* 0x080762 (no capture reaches it yet, not counted) andi.w #$f, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[0])) & 0xFu));
    /* 0x080766 (no capture reaches it yet, not counted) asr.w #$2, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(((0x2u & 63u) < 16u ? (uint32_t)((int16_t)((uint16_t)(r->d[0])) >> (0x2u & 63u)) : (uint32_t)((int16_t)((uint16_t)(r->d[0])) >> 15)));
    /* 0x080768 (no capture reaches it yet, not counted) move.w d0, $7a(a4) */
    wr16(m, r->a[4] + 0x7Au, ((uint16_t)(r->d[0])));
    /* 0x08076C (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x08309A (no capture reaches it yet, not counted) */
static int sub_08309A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1; /* 0x08309A (no capture reaches it yet, not counted) */
}

/* 0x083042 (no capture reaches it yet, not counted) */
static int sub_083042(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1; /* 0x083042 (no capture reaches it yet, not counted) */
}

/* 0x0B562A (no capture reaches it yet, not counted) */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1; /* 0x0B562A (no capture reaches it yet, not counted) */
}

/* 0x083012 (no capture reaches it yet, not counted) */
static int sub_083012(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1; /* 0x083012 (no capture reaches it yet, not counted) */
}

