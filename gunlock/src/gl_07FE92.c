/* ROM 0x07FE92: Advance or retract the left launcher animation. */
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


static int sub_03A3B8(const f3mem_t *m, f3regs_t *r);
static int sub_03A51A(const f3mem_t *m, f3regs_t *r);

int Gl_07FE92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = 0, dst = 0, res = 0;
    int n = 0, z = 0, v = 0, c = 0;
    (void)n; (void)z; (void)v; (void)c;
    LOGIC(((rd16(m, (r->a[4] + 0x6Cu))) - 0x4u), 2); /* 0x07FE92 cmpi.w #$4, $6c(a4) */
    if (n) goto pc_07FEA8; /* 0x07FE98 bmi.b $7fea8 */
    LOGIC(((rd16(m, (r->a[4] + 0x6Cu))) - 0x4u), 2); /* 0x07FE9A cmpi.w #$4, $6c(a4) */
    if (!z) goto pc_07FEA6; /* 0x07FEA0 bne.b $7fea6 */
    goto pc_080208; /* 0x07FEA2 jmp $80208(pc) */
pc_07FEA6:
    /* 0x07FEA6 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_07FEA8:
    LOGIC(rd16(m, r->a[4] + 0x8Au), 2); /* 0x07FEA8 tst.w $8a(a4) */
    if (z || n != v) goto pc_07FECA; /* 0x07FEAC ble.w $7feca */
    LOGIC(((rd16(m, (r->a[4] + 0x86u))) - 0x17u), 2); /* 0x07FEB0 cmpi.w #$17, $86(a4) */
    if (z) goto pc_07FEE8; /* 0x07FEB6 beq.b $7fee8 */
    wr16(m, (r->a[4] + 0x86u), ((rd16(m, (r->a[4] + 0x86u))) + 0x1u)); /* 0x07FEB8 addq.w #$1, $86(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x86u)); /* 0x07FEBC move.w $86(a4), d0 */
    /* 0x07FEC0 move.w $7fe62(pc, d0.w), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((rd16(m, 0x07FE62u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)));
    wr16(m, r->a[4] + 0x6Cu, ((uint16_t)(r->d[0]))); /* 0x07FEC4 move.w d0, $6c(a4) */
    /* 0x07FEC8 rts */
    r->a[7] += 4u;
    return 0;
pc_07FECA:
    LOGIC(rd16(m, r->a[4] + 0x86u), 2); /* 0x07FECA tst.w $86(a4) */
    if (z) goto pc_07FF76; /* 0x07FECE beq.w $7ff76 */
    wr16(m, (r->a[4] + 0x86u), ((rd16(m, (r->a[4] + 0x86u))) - 0x1u)); /* 0x07FED2 subq.w #$1, $86(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x86u)); /* 0x07FED6 move.w $86(a4), d0 */
    r->a[0] = 0x07FE62u; /* 0x07FEDA lea.l $7fe62(pc), a0 */
    /* 0x07FEDE move.w (a0, d0.w * 2), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((rd16(m, r->a[0] + 0x0u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)));
    wr16(m, r->a[4] + 0x6Cu, ((uint16_t)(r->d[0]))); /* 0x07FEE2 move.w d0, $6c(a4) */
    /* 0x07FEE6 rts */
    r->a[7] += 4u;
    return 0;
pc_07FEE8:
    wr16(m, (r->a[4] + 0x8Au), ((rd16(m, (r->a[4] + 0x8Au))) - 0x1u)); /* 0x07FEE8 subq.w #$1, $8a(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x8Eu)); /* 0x07FEEC move.w $8e(a4), d0 */
    /* 0x07FEF0 move.w $7fefa(pc, d0.w), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((rd16(m, 0x07FEFAu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)));
    /* 0x07FEF6 jmp $7fefa(pc, d0.w) */
    switch ((uint16_t)r->d[0]) {
    case 0xAu: goto pc_07FF04;
    case 0x13Eu: goto pc_080038;
    case 0x204u: goto pc_0800FE;
    case 0x262u: goto pc_08015C;
    case 0x32Eu: goto pc_080228;
    default: return -1; /* 0x07FEF6 (no capture reaches it yet, not counted) */
    }
pc_07FF04:
    wr16(m, (r->a[4] + 0xB2u), ((rd16(m, (r->a[4] + 0xB2u))) + 0x1u)); /* 0x07FF04 addq.w #$1, $b2(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((rd16(m, r->a[5] + (-0x5CF0u)))); /* 0x07FF08 move.w -$5cf0(a5), d0 */
    /* 0x07FF0C asr.w #$1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(((0x1u & 63u) < 16u ? (uint32_t)((int16_t)((uint16_t)(r->d[0])) >> (0x1u & 63u)) : (uint32_t)((int16_t)((uint16_t)(r->d[0])) >> 15)));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[0])) & 0x7u)); /* 0x07FF0E andi.w #$7, d0 */
    r->d[1] = 0xDu; /* 0x07FF12 moveq #$d, d1 */
    /* 0x07FF14 sub.w d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[1])) - ((uint16_t)(r->d[0]))));
    LOGIC((((uint16_t)(r->d[1])) - rd16(m, r->a[4] + 0xB2u)), 2); /* 0x07FF16 cmp.w $b2(a4), d1 */
    if (!n) goto pc_07FF76; /* 0x07FF1A bpl.b $7ff76 */
    /* 0x07FF1C (no capture reaches it yet, not counted) clr.w $b2(a4) */
    wr16(m, r->a[4] + 0xB2u, 0u);
    /* 0x07FF20 (no capture reaches it yet, not counted) addq.w #$1, $b0(a4) */
    wr16(m, (r->a[4] + 0xB0u), ((rd16(m, (r->a[4] + 0xB0u))) + 0x1u));
    /* 0x07FF24 (no capture reaches it yet, not counted) move.w $b0(a4), d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0xB0u));
    /* 0x07FF28 (no capture reaches it yet, not counted) andi.w #$3f, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[7])) & 0x3Fu));
    /* 0x07FF2C (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x07FF30 (no capture reaches it yet, not counted) addi.l #$ffffb800, d0 */
    r->d[0] = (r->d[0] + 0xFFFFB800u);
    /* 0x07FF36 (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x07FF3A (no capture reaches it yet, not counted) addi.l #$ffffe200, d1 */
    r->d[1] = (r->d[1] + 0xFFFFE200u);
    /* 0x07FF40 (no capture reaches it yet, not counted) moveq #$0, d2 */
    r->d[2] = 0x0u;
    /* 0x07FF42 (no capture reaches it yet, not counted) moveq #$d, d3 */
    r->d[3] = 0xDu;
    /* 0x07FF44 (no capture reaches it yet, not counted) moveq #$0, d4 */
    r->d[4] = 0x0u;
    /* 0x07FF46 (no capture reaches it yet, not counted) move.w $7ff78(pc, d7.w), d4 */
    src = (uint16_t)(rd16(m, 0x07FF78u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u));
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(src);
    LOGIC(src, 2);
    /* 0x07FF4C (no capture reaches it yet, not counted) bmi.b $7ff76 */
    if (n) goto pc_07FF76;
    /* 0x07FF4E (no capture reaches it yet, not counted) move.w $a8(a16, d7.w * 2), d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((rd16(m, 0x07FFF8u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)));
    /* 0x07FF54 (no capture reaches it yet, not counted) asl.w #$8, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(((0x8u & 63u) < 16u ? (uint32_t)((uint16_t)(r->d[4])) << (0x8u & 63u) : 0u));
    /* 0x07FF56 (no capture reaches it yet, not counted) move.b d5, d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(((uint8_t)(r->d[5])));
    /* 0x07FF58 (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = ((r->d[4] << 16) | (r->d[4] >> 16));
    /* 0x07FF5A (no capture reaches it yet, not counted) move.w $7ffb8(pc, d7.w), d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((rd16(m, 0x07FFB8u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)));
    /* 0x07FF60 (no capture reaches it yet, not counted) addi.w #$100, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[4])) + 0x100u));
    /* 0x07FF64 (no capture reaches it yet, not counted) move.b -$7f07(a5), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((rd8(m, r->a[5] + (-0x7F07u))));
    /* 0x07FF68 (no capture reaches it yet, not counted) andi.b #$f, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((((uint8_t)(r->d[5])) & 0xFu));
    /* 0x07FF6C (no capture reaches it yet, not counted) subq.b #$8, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((((uint8_t)(r->d[5])) - 0x8u));
    /* 0x07FF6E (no capture reaches it yet, not counted) add.b d5, d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)((((uint8_t)(r->d[4])) + ((uint8_t)(r->d[5]))));
    /* 0x07FF70 (no capture reaches it yet, not counted) jsr $3a51a.l */
    push_long(m, r, 0x07FF76u);
    if (sub_03A51A(m, r) < 0) return -1;
pc_07FF76:
    /* 0x07FF76 rts */
    r->a[7] += 4u;
    return 0;
pc_080038:
    /* 0x080038 (no capture reaches it yet, not counted) addq.w #$1, $b2(a4) */
    wr16(m, (r->a[4] + 0xB2u), ((rd16(m, (r->a[4] + 0xB2u))) + 0x1u));
    /* 0x08003C (no capture reaches it yet, not counted) move.w -$5cf0(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((rd16(m, r->a[5] + (-0x5CF0u))));
    /* 0x080040 (no capture reaches it yet, not counted) addq.w #$3, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[0])) + 0x3u));
    /* 0x080042 (no capture reaches it yet, not counted) asr.w #$2, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(((0x2u & 63u) < 16u ? (uint32_t)((int16_t)((uint16_t)(r->d[0])) >> (0x2u & 63u)) : (uint32_t)((int16_t)((uint16_t)(r->d[0])) >> 15)));
    /* 0x080044 (no capture reaches it yet, not counted) moveq #$b, d1 */
    r->d[1] = 0xBu;
    /* 0x080046 (no capture reaches it yet, not counted) sub.w d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[1])) - ((uint16_t)(r->d[0]))));
    /* 0x080048 (no capture reaches it yet, not counted) cmp.w $b2(a4), d1 */
    LOGIC((((uint16_t)(r->d[1])) - rd16(m, r->a[4] + 0xB2u)), 2);
    /* 0x08004C (no capture reaches it yet, not counted) bpl.w $8009c */
    if (!n) goto pc_08009C;
    /* 0x080050 (no capture reaches it yet, not counted) clr.w $b2(a4) */
    wr16(m, r->a[4] + 0xB2u, 0u);
    /* 0x080054 (no capture reaches it yet, not counted) addq.w #$1, $b0(a4) */
    wr16(m, (r->a[4] + 0xB0u), ((rd16(m, (r->a[4] + 0xB0u))) + 0x1u));
    /* 0x080058 (no capture reaches it yet, not counted) move.w $b0(a4), d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0xB0u));
    /* 0x08005C (no capture reaches it yet, not counted) andi.w #$f, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[7])) & 0xFu));
    /* 0x080060 (no capture reaches it yet, not counted) move.w $800be(pc, d7.w), d5 */
    src = (uint16_t)(rd16(m, 0x0800BEu + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u));
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(src);
    LOGIC(src, 2);
    /* 0x080066 (no capture reaches it yet, not counted) bmi.b $8009c */
    if (n) goto pc_08009C;
    /* 0x080068 (no capture reaches it yet, not counted) add.b $a8(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((((uint8_t)(r->d[5])) + rd8(m, r->a[4] + 0xA8u)));
    /* 0x08006C (no capture reaches it yet, not counted) moveq #$7, d4 */
    r->d[4] = 0x7u;
    /* 0x08006E (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = ((r->d[4] << 16) | (r->d[4] >> 16));
    /* 0x080070 (no capture reaches it yet, not counted) cmpi.w #$18, $8a(a4) */
    LOGIC(((rd16(m, (r->a[4] + 0x8Au))) - 0x18u), 2);
    /* 0x080076 (no capture reaches it yet, not counted) bpl.b $8007e */
    if (!n) goto pc_08007E;
    /* 0x080078 (no capture reaches it yet, not counted) move.w $800de(pc, d7.w), d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((rd16(m, 0x0800DEu + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)));
pc_08007E:
    /* 0x08007E (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x080082 (no capture reaches it yet, not counted) addi.l #$ffffb800, d0 */
    r->d[0] = (r->d[0] + 0xFFFFB800u);
    /* 0x080088 (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x08008C (no capture reaches it yet, not counted) addi.l #$ffffe200, d1 */
    r->d[1] = (r->d[1] + 0xFFFFE200u);
    /* 0x080092 (no capture reaches it yet, not counted) lea.l $8(a4), a0 */
    r->a[0] = r->a[4] + 0x8u;
    /* 0x080096 (no capture reaches it yet, not counted) jsr $3c830.l */
    return -1; /* 0x03C830 (no capture reaches it yet, not counted) */
pc_08009C:
    /* 0x08009C (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_0800FE:
    /* 0x0800FE (no capture reaches it yet, not counted) move.w $8a(a4), d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x8Au));
    /* 0x080102 (no capture reaches it yet, not counted) move.w d7, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(((uint16_t)(r->d[7])));
    /* 0x080104 (no capture reaches it yet, not counted) andi.w #$3, d6 */
    src = (uint16_t)(0x3u);
    dst = (uint16_t)(r->d[6]);
    res = dst & src;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(res);
    LOGIC(res, 2);
    /* 0x080108 (no capture reaches it yet, not counted) bne.b $8014a */
    if (!z) goto pc_08014A;
    /* 0x08010A (no capture reaches it yet, not counted) asr.w #$2, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(((0x2u & 63u) < 16u ? (uint32_t)((int16_t)((uint16_t)(r->d[7])) >> (0x2u & 63u)) : (uint32_t)((int16_t)((uint16_t)(r->d[7])) >> 15)));
    /* 0x08010C (no capture reaches it yet, not counted) andi.w #$7, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[7])) & 0x7u));
    /* 0x080110 (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x080114 (no capture reaches it yet, not counted) addi.l #$ffffb800, d0 */
    r->d[0] = (r->d[0] + 0xFFFFB800u);
    /* 0x08011A (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x08011E (no capture reaches it yet, not counted) addi.l #$ffffe200, d1 */
    r->d[1] = (r->d[1] + 0xFFFFE200u);
    /* 0x080124 (no capture reaches it yet, not counted) move.w $8014c(pc, d7.w), d5 */
    src = (uint16_t)(rd16(m, 0x08014Cu + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u));
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(src);
    LOGIC(src, 2);
    /* 0x08012A (no capture reaches it yet, not counted) bmi.b $80142 */
    if (n) goto pc_080142;
    /* 0x08012C (no capture reaches it yet, not counted) add.b $a2(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((((uint8_t)(r->d[5])) + rd8(m, r->a[4] + 0xA2u)));
    /* 0x080130 (no capture reaches it yet, not counted) moveq #$7, d4 */
    r->d[4] = 0x7u;
    /* 0x080132 (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = ((r->d[4] << 16) | (r->d[4] >> 16));
    /* 0x080134 (no capture reaches it yet, not counted) move.w #$1, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(0x1u);
    /* 0x080138 (no capture reaches it yet, not counted) lea.l $8(a4), a0 */
    r->a[0] = r->a[4] + 0x8u;
    /* 0x08013C (no capture reaches it yet, not counted) jsr $3c830.l */
    return -1; /* 0x03C830 (no capture reaches it yet, not counted) */
pc_080142:
    /* 0x080142 (no capture reaches it yet, not counted) tst.w d7 */
    LOGIC(((uint16_t)(r->d[7])), 2);
    /* 0x080144 (no capture reaches it yet, not counted) bne.b $8014a */
    if (!z) goto pc_08014A;
    /* 0x080146 (no capture reaches it yet, not counted) addq.b #$8, $a2(a4) */
    wr8(m, (r->a[4] + 0xA2u), ((rd8(m, (r->a[4] + 0xA2u))) + 0x8u));
pc_08014A:
    /* 0x08014A (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_08015C:
    /* 0x08015C (no capture reaches it yet, not counted) addq.w #$1, $b2(a4) */
    wr16(m, (r->a[4] + 0xB2u), ((rd16(m, (r->a[4] + 0xB2u))) + 0x1u));
    /* 0x080160 (no capture reaches it yet, not counted) move.w -$5cf0(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((rd16(m, r->a[5] + (-0x5CF0u))));
    /* 0x080164 (no capture reaches it yet, not counted) asr.w #$1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(((0x1u & 63u) < 16u ? (uint32_t)((int16_t)((uint16_t)(r->d[0])) >> (0x1u & 63u)) : (uint32_t)((int16_t)((uint16_t)(r->d[0])) >> 15)));
    /* 0x080166 (no capture reaches it yet, not counted) moveq #$12, d1 */
    r->d[1] = 0x12u;
    /* 0x080168 (no capture reaches it yet, not counted) andi.w #$7, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[0])) & 0x7u));
    /* 0x08016C (no capture reaches it yet, not counted) sub.w d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[1])) - ((uint16_t)(r->d[0]))));
    /* 0x08016E (no capture reaches it yet, not counted) cmp.w $b2(a4), d1 */
    LOGIC((((uint16_t)(r->d[1])) - rd16(m, r->a[4] + 0xB2u)), 2);
    /* 0x080172 (no capture reaches it yet, not counted) bpl.w $801c6 */
    if (!n) goto pc_0801C6;
    /* 0x080176 (no capture reaches it yet, not counted) clr.w $b2(a4) */
    wr16(m, r->a[4] + 0xB2u, 0u);
    /* 0x08017A (no capture reaches it yet, not counted) addq.w #$1, $b0(a4) */
    wr16(m, (r->a[4] + 0xB0u), ((rd16(m, (r->a[4] + 0xB0u))) + 0x1u));
    /* 0x08017E (no capture reaches it yet, not counted) move.w $b0(a4), d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0xB0u));
    /* 0x080182 (no capture reaches it yet, not counted) andi.w #$7, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[7])) & 0x7u));
    /* 0x080186 (no capture reaches it yet, not counted) moveq #$46, d3 */
    r->d[3] = 0x46u;
    /* 0x080188 (no capture reaches it yet, not counted) moveq #$0, d4 */
    r->d[4] = 0x0u;
    /* 0x08018A (no capture reaches it yet, not counted) move.w $801c8(pc, d7.w), d4 */
    src = (uint16_t)(rd16(m, 0x0801C8u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u));
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(src);
    LOGIC(src, 2);
    /* 0x080190 (no capture reaches it yet, not counted) bmi.b $801c6 */
    if (n) goto pc_0801C6;
    /* 0x080192 (no capture reaches it yet, not counted) asl.w #$8, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(((0x8u & 63u) < 16u ? (uint32_t)((uint16_t)(r->d[4])) << (0x8u & 63u) : 0u));
    /* 0x080194 (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = ((r->d[4] << 16) | (r->d[4] >> 16));
    /* 0x080196 (no capture reaches it yet, not counted) move.w $801e8(pc, d7.w), d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((rd16(m, 0x0801E8u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)));
    /* 0x08019C (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x0801A0 (no capture reaches it yet, not counted) addi.l #$ffffb800, d0 */
    r->d[0] = (r->d[0] + 0xFFFFB800u);
    /* 0x0801A6 (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x0801AA (no capture reaches it yet, not counted) addi.l #$ffffe200, d1 */
    r->d[1] = (r->d[1] + 0xFFFFE200u);
    /* 0x0801B0 (no capture reaches it yet, not counted) cmpi.w #$4, $6c(a4) */
    LOGIC(((rd16(m, (r->a[4] + 0x6Cu))) - 0x4u), 2);
    /* 0x0801B6 (no capture reaches it yet, not counted) bne.b $801be */
    if (!z) goto pc_0801BE;
    /* 0x0801B8 (no capture reaches it yet, not counted) addi.l #$600, d1 */
    r->d[1] = (r->d[1] + 0x600u);
pc_0801BE:
    /* 0x0801BE (no capture reaches it yet, not counted) moveq #$0, d2 */
    r->d[2] = 0x0u;
    /* 0x0801C0 (no capture reaches it yet, not counted) jsr $3a3b8.l */
    push_long(m, r, 0x0801C6u);
    if (sub_03A3B8(m, r) < 0) return -1;
pc_0801C6:
    /* 0x0801C6 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_080208:
    LOGIC(rd16(m, r->a[4] + 0x8Au), 2); /* 0x080208 tst.w $8a(a4) */
    if (!n) goto pc_080210; /* 0x08020C bpl.b $80210 */
    /* 0x08020E (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_080210:
    wr16(m, (r->a[4] + 0x8Au), ((rd16(m, (r->a[4] + 0x8Au))) - 0x1u)); /* 0x080210 subq.w #$1, $8a(a4) */
    LOGIC(((rd16(m, (r->a[4] + 0x8Eu))) - 0x4u), 2); /* 0x080214 cmpi.w #$4, $8e(a4) */
    if (z) goto pc_080228; /* 0x08021A beq.b $80228 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x8Au)); /* 0x08021C move.w $8a(a4), d7 */
    /* 0x080220 andi.w #$7f, d7 */
    src = (uint16_t)(0x7Fu);
    dst = (uint16_t)(r->d[7]);
    res = dst & src;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(res);
    LOGIC(res, 2);
    if (z) goto pc_080238; /* 0x080224 beq.b $80238 */
    /* 0x080226 rts */
    r->a[7] += 4u;
    return 0;
pc_080228:
    /* 0x080228 (no capture reaches it yet, not counted) move.w $8a(a4), d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x8Au));
    /* 0x08022C (no capture reaches it yet, not counted) addi.w #$1e, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[7])) + 0x1Eu));
    /* 0x080230 (no capture reaches it yet, not counted) move.w d7, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(((uint16_t)(r->d[7])));
    /* 0x080232 (no capture reaches it yet, not counted) andi.w #$3f, d6 */
    src = (uint16_t)(0x3Fu);
    dst = (uint16_t)(r->d[6]);
    res = dst & src;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(res);
    LOGIC(res, 2);
    /* 0x080236 (no capture reaches it yet, not counted) bne.b $801c6 */
    if (!z) goto pc_0801C6;
pc_080238:
    /* 0x080238 (no capture reaches it yet, not counted) moveq #$46, d3 */
    r->d[3] = 0x46u;
    /* 0x08023A (no capture reaches it yet, not counted) moveq #$0, d4 */
    r->d[4] = 0x0u;
    /* 0x08023C (no capture reaches it yet, not counted) asl.w #$8, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(((0x8u & 63u) < 16u ? (uint32_t)((uint16_t)(r->d[4])) << (0x8u & 63u) : 0u));
    /* 0x08023E (no capture reaches it yet, not counted) move.b #$3, d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(0x3u);
    /* 0x080242 (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = ((r->d[4] << 16) | (r->d[4] >> 16));
    /* 0x080244 (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x080248 (no capture reaches it yet, not counted) addi.l #$ffffb800, d0 */
    r->d[0] = (r->d[0] + 0xFFFFB800u);
    /* 0x08024E (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x080252 (no capture reaches it yet, not counted) addi.l #$ffffe200, d1 */
    r->d[1] = (r->d[1] + 0xFFFFE200u);
    /* 0x080258 (no capture reaches it yet, not counted) cmpi.w #$4, $6c(a4) */
    LOGIC(((rd16(m, (r->a[4] + 0x6Cu))) - 0x4u), 2);
    /* 0x08025E (no capture reaches it yet, not counted) bne.b $80266 */
    if (!z) goto pc_080266;
    /* 0x080260 (no capture reaches it yet, not counted) addi.l #$600, d1 */
    r->d[1] = (r->d[1] + 0x600u);
pc_080266:
    /* 0x080266 (no capture reaches it yet, not counted) moveq #$0, d2 */
    r->d[2] = 0x0u;
    /* 0x080268 (no capture reaches it yet, not counted) jsr $3a3b8.l */
    push_long(m, r, 0x08026Eu);
    if (sub_03A3B8(m, r) < 0) return -1;
    /* 0x08026E (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x03A51A (no capture reaches it yet, not counted) */
static int sub_03A51A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1; /* 0x03A51A (no capture reaches it yet, not counted) */
}

/* 0x03A3B8 (no capture reaches it yet, not counted) */
static int sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1; /* 0x03A3B8 (no capture reaches it yet, not counted) */
}

