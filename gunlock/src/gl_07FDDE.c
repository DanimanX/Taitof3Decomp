/* ROM 0x07FDDE: Check the launcher states and trigger the boss transition. */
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




int Gl_07FDDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = 0;
    int n = 0, z = 0, v = 0, c = 0;
    (void)n; (void)z; (void)v; (void)c;
    r->d[7] = 0x0u; /* 0x07FDDE moveq #$0, d7 */
    LOGIC(rd8(m, r->a[4] + 0x7Cu), 1); /* 0x07FDE0 tst.b $7c(a4) */
    if (z) goto pc_07FDEA; /* 0x07FDE4 beq.b $7fdea */
    /* 0x07FDE6 (no capture reaches it yet, not counted) st.b d7 */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)(0xFFu);
    /* 0x07FDE8 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_07FDEA:
    LOGIC(((rd16(m, (r->a[4] + 0x6Cu))) - 0x5u), 2); /* 0x07FDEA cmpi.w #$5, $6c(a4) */
    if (!n) goto pc_07FDF4; /* 0x07FDF0 bpl.b $7fdf4 */
    /* 0x07FDF2 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_07FDF4:
    LOGIC(((rd16(m, (r->a[4] + 0x6Eu))) - 0x5u), 2); /* 0x07FDF4 cmpi.w #$5, $6e(a4) */
    if (!n) goto pc_07FDFE; /* 0x07FDFA bpl.b $7fdfe */
    /* 0x07FDFC rts */
    r->a[7] += 4u;
    return 0;
pc_07FDFE:
    /* 0x07FDFE (no capture reaches it yet, not counted) move.w #$c000, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0xC000u);
    /* 0x07FE02 (no capture reaches it yet, not counted) move.l #$10000, d0 */
    r->d[0] = 0x010000u;
    /* 0x07FE08 (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x07FE0Eu);
    if (Gl_001F24(m, r) < 0) return -1;
    /* 0x07FE0E (no capture reaches it yet, not counted) addq.w #$5, -$4732(a5) */
    wr16(m, (r->a[5] + (-0x4732u)), ((rd16(m, (r->a[5] + (-0x4732u)))) + 0x5u));
    /* 0x07FE12 (no capture reaches it yet, not counted) move.w #$bb8, $60(a4) */
    wr16(m, r->a[4] + 0x60u, 0xBB8u);
    /* 0x07FE18 (no capture reaches it yet, not counted) sf.b $10c(a4) */
    wr8(m, r->a[4] + 0x10Cu, 0u);
    /* 0x07FE1C (no capture reaches it yet, not counted) tst.w $66(a4) */
    LOGIC(rd16(m, r->a[4] + 0x66u), 2);
    /* 0x07FE20 (no capture reaches it yet, not counted) bmi.b $7fe4a */
    if (n) goto pc_07FE4A;
    /* 0x07FE22 (no capture reaches it yet, not counted) move.w #$ffff, $66(a4) */
    wr16(m, r->a[4] + 0x66u, 0xFFFFu);
    /* 0x07FE28 (no capture reaches it yet, not counted) move.w #$4f, -(a7) */
    src = (uint16_t)(0x4Fu);
    r->a[7] -= 2u;
    wr16(m, r->a[7], src);
    /* 0x07FE2C (no capture reaches it yet, not counted) jsr $b57d2.l */
    push_long(m, r, 0x07FE32u);
    if (Gl_0B57D2(m, r) < 0) return -1;
    /* 0x07FE32 (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = (r->a[7] + 0x2u);
    /* 0x07FE34 (no capture reaches it yet, not counted) lea.l $70(a4), a0 */
    r->a[0] = r->a[4] + 0x70u;
    /* 0x07FE38 (no capture reaches it yet, not counted) jsr $30884.l */
    push_long(m, r, 0x07FE3Eu);
    if (Gl_030884(m, r) < 0) return -1;
    /* 0x07FE3E (no capture reaches it yet, not counted) lea.l $81448(pc), a0 */
    r->a[0] = 0x081448u;
    /* 0x07FE42 (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = 0x0u;
    /* 0x07FE44 (no capture reaches it yet, not counted) jsr $3bbaa.l */
    return -1; /* 0x03BBAA (no capture reaches it yet, not counted) */
pc_07FE4A:
    /* 0x07FE4A (no capture reaches it yet, not counted) jsr $80ec6(pc) */
    return -1; /* 0x080EC6 (no capture reaches it yet, not counted) */
}

