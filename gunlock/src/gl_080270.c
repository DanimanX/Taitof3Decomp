/* ROM 0x080270: Advance or retract the right launcher animation. */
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

int Gl_080270(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = 0, dst = 0, res = 0;
    int n = 0, z = 0, v = 0, c = 0;
    (void)n; (void)z; (void)v; (void)c;
    LOGIC(((rd16(m, (r->a[4] + 0x6Eu))) - 0x4u), 2); /* 0x080270 cmpi.w #$4, $6e(a4) */
    if (n) goto pc_080286; /* 0x080276 bmi.b $80286 */
    /* 0x080278 (no capture reaches it yet, not counted) cmpi.w #$4, $6e(a4) */
    LOGIC(((rd16(m, (r->a[4] + 0x6Eu))) - 0x4u), 2);
    /* 0x08027E (no capture reaches it yet, not counted) bne.b $80284 */
    if (!z) goto pc_080284;
    /* 0x080280 (no capture reaches it yet, not counted) jmp $805e8(pc) */
    goto pc_0805E8;
pc_080284:
    /* 0x080284 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_080286:
    LOGIC(rd16(m, r->a[4] + 0x8Cu), 2); /* 0x080286 tst.w $8c(a4) */
    if (n) goto pc_0803F8; /* 0x08028A bmi.w $803f8 */
    LOGIC(((rd16(m, (r->a[4] + 0x88u))) - 0x17u), 2); /* 0x08028E cmpi.w #$17, $88(a4) */
    if (z) goto pc_0802AC; /* 0x080294 beq.b $802ac */
    wr16(m, (r->a[4] + 0x88u), ((rd16(m, (r->a[4] + 0x88u))) + 0x1u)); /* 0x080296 addq.w #$1, $88(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x88u)); /* 0x08029A move.w $88(a4), d0 */
    r->a[0] = 0x07FE62u; /* 0x08029E lea.l $7fe62(pc), a0 */
    /* 0x0802A2 move.w (a0, d0.w * 2), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((rd16(m, r->a[0] + 0x0u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)));
    wr16(m, r->a[4] + 0x6Eu, ((uint16_t)(r->d[0]))); /* 0x0802A6 move.w d0, $6e(a4) */
    /* 0x0802AA rts */
    r->a[7] += 4u;
    return 0;
pc_0802AC:
    /* 0x0802AC (no capture reaches it yet, not counted) subq.w #$1, $8c(a4) */
    wr16(m, (r->a[4] + 0x8Cu), ((rd16(m, (r->a[4] + 0x8Cu))) - 0x1u));
    /* 0x0802B0 (no capture reaches it yet, not counted) move.w $8e(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x8Eu));
    /* 0x0802B4 (no capture reaches it yet, not counted) move.w $802be(pc, d0.w), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((rd16(m, 0x0802BEu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)));
    /* 0x0802BA (no capture reaches it yet, not counted) jmp $802be(pc, d0.w) */
    switch ((uint16_t)r->d[0]) {
    case 0xAu: goto pc_0802C8;
    case 0x158u: goto pc_080416;
    case 0x220u: goto pc_0804DE;
    case 0x27Eu: goto pc_08053C;
    case 0x34Cu: goto pc_08060A;
    default: return -1; /* 0x0802BA (no capture reaches it yet, not counted) */
    }
pc_0802C8:
    /* 0x0802C8 (no capture reaches it yet, not counted) addq.w #$1, $b6(a4) */
    wr16(m, (r->a[4] + 0xB6u), ((rd16(m, (r->a[4] + 0xB6u))) + 0x1u));
    /* 0x0802CC (no capture reaches it yet, not counted) move.w -$5cf0(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((rd16(m, r->a[5] + (-0x5CF0u))));
    /* 0x0802D0 (no capture reaches it yet, not counted) asr.w #$1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(((0x1u & 63u) < 16u ? (uint32_t)((int16_t)((uint16_t)(r->d[0])) >> (0x1u & 63u)) : (uint32_t)((int16_t)((uint16_t)(r->d[0])) >> 15)));
    /* 0x0802D2 (no capture reaches it yet, not counted) andi.w #$7, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[0])) & 0x7u));
    /* 0x0802D6 (no capture reaches it yet, not counted) moveq #$b, d1 */
    r->d[1] = 0xBu;
    /* 0x0802D8 (no capture reaches it yet, not counted) sub.w d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[1])) - ((uint16_t)(r->d[0]))));
    /* 0x0802DA (no capture reaches it yet, not counted) cmp.w $b6(a4), d1 */
    LOGIC((((uint16_t)(r->d[1])) - rd16(m, r->a[4] + 0xB6u)), 2);
    /* 0x0802DE (no capture reaches it yet, not counted) bpl.b $80336 */
    if (!n) goto pc_080336;
    /* 0x0802E0 (no capture reaches it yet, not counted) clr.w $b6(a4) */
    wr16(m, r->a[4] + 0xB6u, 0u);
    /* 0x0802E4 (no capture reaches it yet, not counted) addq.w #$1, $b4(a4) */
    wr16(m, (r->a[4] + 0xB4u), ((rd16(m, (r->a[4] + 0xB4u))) + 0x1u));
    /* 0x0802E8 (no capture reaches it yet, not counted) move.w $b0(a4), d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0xB0u));
    /* 0x0802EC (no capture reaches it yet, not counted) andi.w #$3f, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[7])) & 0x3Fu));
    /* 0x0802F0 (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x0802F4 (no capture reaches it yet, not counted) addi.l #$4800, d0 */
    r->d[0] = (r->d[0] + 0x4800u);
    /* 0x0802FA (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x0802FE (no capture reaches it yet, not counted) addi.l #$ffffe200, d1 */
    r->d[1] = (r->d[1] + 0xFFFFE200u);
    /* 0x080304 (no capture reaches it yet, not counted) moveq #$0, d2 */
    r->d[2] = 0x0u;
    /* 0x080306 (no capture reaches it yet, not counted) moveq #$d, d3 */
    r->d[3] = 0xDu;
    /* 0x080308 (no capture reaches it yet, not counted) moveq #$0, d4 */
    r->d[4] = 0x0u;
    /* 0x08030A (no capture reaches it yet, not counted) move.w $80338(pc, d7.w), d4 */
    src = (uint16_t)(rd16(m, 0x080338u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u));
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(src);
    LOGIC(src, 2);
    /* 0x080310 (no capture reaches it yet, not counted) bmi.b $80336 */
    if (n) goto pc_080336;
    /* 0x080312 (no capture reaches it yet, not counted) move.w $a4(a16, d7.w * 2), d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((rd16(m, 0x0803B8u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)));
    /* 0x080318 (no capture reaches it yet, not counted) asl.w #$8, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(((0x8u & 63u) < 16u ? (uint32_t)((uint16_t)(r->d[4])) << (0x8u & 63u) : 0u));
    /* 0x08031A (no capture reaches it yet, not counted) move.b d5, d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(((uint8_t)(r->d[5])));
    /* 0x08031C (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = ((r->d[4] << 16) | (r->d[4] >> 16));
    /* 0x08031E (no capture reaches it yet, not counted) move.w $80378(pc, d7.w), d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((rd16(m, 0x080378u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)));
    /* 0x080324 (no capture reaches it yet, not counted) move.b -$7f07(a5), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((rd8(m, r->a[5] + (-0x7F07u))));
    /* 0x080328 (no capture reaches it yet, not counted) andi.w #$f, d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[5])) & 0xFu));
    /* 0x08032C (no capture reaches it yet, not counted) subq.b #$7, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((((uint8_t)(r->d[5])) - 0x7u));
    /* 0x08032E (no capture reaches it yet, not counted) add.b d5, d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)((((uint8_t)(r->d[4])) + ((uint8_t)(r->d[5]))));
    /* 0x080330 (no capture reaches it yet, not counted) jsr $3a51a.l */
    push_long(m, r, 0x080336u);
    if (sub_03A51A(m, r) < 0) return -1;
pc_080336:
    /* 0x080336 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_0803F8:
    /* 0x0803F8 (no capture reaches it yet, not counted) tst.w $88(a4) */
    LOGIC(rd16(m, r->a[4] + 0x88u), 2);
    /* 0x0803FC (no capture reaches it yet, not counted) beq.w $80336 */
    if (z) goto pc_080336;
    /* 0x080400 (no capture reaches it yet, not counted) subq.w #$1, $88(a4) */
    wr16(m, (r->a[4] + 0x88u), ((rd16(m, (r->a[4] + 0x88u))) - 0x1u));
    /* 0x080404 (no capture reaches it yet, not counted) move.w $88(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x88u));
    /* 0x080408 (no capture reaches it yet, not counted) lea.l $7fe62(pc), a0 */
    r->a[0] = 0x07FE62u;
    /* 0x08040C (no capture reaches it yet, not counted) move.w (a0, d0.w * 2), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((rd16(m, r->a[0] + 0x0u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)));
    /* 0x080410 (no capture reaches it yet, not counted) move.w d0, $6e(a4) */
    wr16(m, r->a[4] + 0x6Eu, ((uint16_t)(r->d[0])));
    /* 0x080414 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_080416:
    /* 0x080416 (no capture reaches it yet, not counted) move.w $8c(a4), d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x8Cu));
    /* 0x08041A (no capture reaches it yet, not counted) addq.w #$1, $b6(a4) */
    wr16(m, (r->a[4] + 0xB6u), ((rd16(m, (r->a[4] + 0xB6u))) + 0x1u));
    /* 0x08041E (no capture reaches it yet, not counted) move.w -$5cf0(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((rd16(m, r->a[5] + (-0x5CF0u))));
    /* 0x080422 (no capture reaches it yet, not counted) addq.w #$3, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[0])) + 0x3u));
    /* 0x080424 (no capture reaches it yet, not counted) asr.w #$2, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(((0x2u & 63u) < 16u ? (uint32_t)((int16_t)((uint16_t)(r->d[0])) >> (0x2u & 63u)) : (uint32_t)((int16_t)((uint16_t)(r->d[0])) >> 15)));
    /* 0x080426 (no capture reaches it yet, not counted) moveq #$b, d1 */
    r->d[1] = 0xBu;
    /* 0x080428 (no capture reaches it yet, not counted) sub.w d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[1])) - ((uint16_t)(r->d[0]))));
    /* 0x08042A (no capture reaches it yet, not counted) cmp.w $b6(a4), d1 */
    LOGIC((((uint16_t)(r->d[1])) - rd16(m, r->a[4] + 0xB6u)), 2);
    /* 0x08042E (no capture reaches it yet, not counted) bpl.w $8047c */
    if (!n) goto pc_08047C;
    /* 0x080432 (no capture reaches it yet, not counted) clr.w $b6(a4) */
    wr16(m, r->a[4] + 0xB6u, 0u);
    /* 0x080436 (no capture reaches it yet, not counted) addq.w #$1, $b4(a4) */
    wr16(m, (r->a[4] + 0xB4u), ((rd16(m, (r->a[4] + 0xB4u))) + 0x1u));
    /* 0x08043A (no capture reaches it yet, not counted) move.w $b4(a4), d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0xB4u));
    /* 0x08043E (no capture reaches it yet, not counted) andi.w #$f, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[7])) & 0xFu));
    /* 0x080442 (no capture reaches it yet, not counted) moveq #$7, d4 */
    r->d[4] = 0x7u;
    /* 0x080444 (no capture reaches it yet, not counted) move.w $8049e(pc, d7.w), d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((rd16(m, 0x08049Eu + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)));
    /* 0x08044A (no capture reaches it yet, not counted) add.b $ac(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((((uint8_t)(r->d[5])) + rd8(m, r->a[4] + 0xACu)));
    /* 0x08044E (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = ((r->d[4] << 16) | (r->d[4] >> 16));
    /* 0x080450 (no capture reaches it yet, not counted) cmpi.w #$18, $8c(a4) */
    LOGIC(((rd16(m, (r->a[4] + 0x8Cu))) - 0x18u), 2);
    /* 0x080456 (no capture reaches it yet, not counted) bpl.b $8045e */
    if (!n) goto pc_08045E;
    /* 0x080458 (no capture reaches it yet, not counted) move.w $804be(pc, d7.w), d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((rd16(m, 0x0804BEu + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)));
pc_08045E:
    /* 0x08045E (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x080462 (no capture reaches it yet, not counted) addi.l #$4800, d0 */
    r->d[0] = (r->d[0] + 0x4800u);
    /* 0x080468 (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x08046C (no capture reaches it yet, not counted) addi.l #$ffffe200, d1 */
    r->d[1] = (r->d[1] + 0xFFFFE200u);
    /* 0x080472 (no capture reaches it yet, not counted) lea.l $8(a4), a0 */
    r->a[0] = r->a[4] + 0x8u;
    /* 0x080476 (no capture reaches it yet, not counted) jsr $3c830.l */
    return -1; /* 0x03C830 (no capture reaches it yet, not counted) */
pc_08047C:
    /* 0x08047C (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_0804DE:
    /* 0x0804DE (no capture reaches it yet, not counted) move.w $8c(a4), d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x8Cu));
    /* 0x0804E2 (no capture reaches it yet, not counted) move.w d7, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(((uint16_t)(r->d[7])));
    /* 0x0804E4 (no capture reaches it yet, not counted) andi.w #$3, d6 */
    src = (uint16_t)(0x3u);
    dst = (uint16_t)(r->d[6]);
    res = dst & src;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(res);
    LOGIC(res, 2);
    /* 0x0804E8 (no capture reaches it yet, not counted) bne.b $8052a */
    if (!z) goto pc_08052A;
    /* 0x0804EA (no capture reaches it yet, not counted) asr.w #$2, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(((0x2u & 63u) < 16u ? (uint32_t)((int16_t)((uint16_t)(r->d[7])) >> (0x2u & 63u)) : (uint32_t)((int16_t)((uint16_t)(r->d[7])) >> 15)));
    /* 0x0804EC (no capture reaches it yet, not counted) andi.w #$7, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[7])) & 0x7u));
    /* 0x0804F0 (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x0804F4 (no capture reaches it yet, not counted) addi.l #$4800, d0 */
    r->d[0] = (r->d[0] + 0x4800u);
    /* 0x0804FA (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x0804FE (no capture reaches it yet, not counted) addi.l #$ffffe200, d1 */
    r->d[1] = (r->d[1] + 0xFFFFE200u);
    /* 0x080504 (no capture reaches it yet, not counted) move.w $8052c(pc, d7.w), d5 */
    src = (uint16_t)(rd16(m, 0x08052Cu + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u));
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(src);
    LOGIC(src, 2);
    /* 0x08050A (no capture reaches it yet, not counted) bmi.b $80522 */
    if (n) goto pc_080522;
    /* 0x08050C (no capture reaches it yet, not counted) sub.b $a3(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((((uint8_t)(r->d[5])) - rd8(m, r->a[4] + 0xA3u)));
    /* 0x080510 (no capture reaches it yet, not counted) moveq #$7, d4 */
    r->d[4] = 0x7u;
    /* 0x080512 (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = ((r->d[4] << 16) | (r->d[4] >> 16));
    /* 0x080514 (no capture reaches it yet, not counted) move.w #$1, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(0x1u);
    /* 0x080518 (no capture reaches it yet, not counted) lea.l $8(a4), a0 */
    r->a[0] = r->a[4] + 0x8u;
    /* 0x08051C (no capture reaches it yet, not counted) jsr $3c830.l */
    return -1; /* 0x03C830 (no capture reaches it yet, not counted) */
pc_080522:
    /* 0x080522 (no capture reaches it yet, not counted) tst.w d7 */
    LOGIC(((uint16_t)(r->d[7])), 2);
    /* 0x080524 (no capture reaches it yet, not counted) bne.b $8052a */
    if (!z) goto pc_08052A;
    /* 0x080526 (no capture reaches it yet, not counted) addq.b #$8, $a3(a4) */
    wr8(m, (r->a[4] + 0xA3u), ((rd8(m, (r->a[4] + 0xA3u))) + 0x8u));
pc_08052A:
    /* 0x08052A (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_08053C:
    /* 0x08053C (no capture reaches it yet, not counted) addq.w #$1, $b6(a4) */
    wr16(m, (r->a[4] + 0xB6u), ((rd16(m, (r->a[4] + 0xB6u))) + 0x1u));
    /* 0x080540 (no capture reaches it yet, not counted) move.w -$5cf0(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((rd16(m, r->a[5] + (-0x5CF0u))));
    /* 0x080544 (no capture reaches it yet, not counted) asr.w #$1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(((0x1u & 63u) < 16u ? (uint32_t)((int16_t)((uint16_t)(r->d[0])) >> (0x1u & 63u)) : (uint32_t)((int16_t)((uint16_t)(r->d[0])) >> 15)));
    /* 0x080546 (no capture reaches it yet, not counted) moveq #$12, d1 */
    r->d[1] = 0x12u;
    /* 0x080548 (no capture reaches it yet, not counted) andi.w #$7, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[0])) & 0x7u));
    /* 0x08054C (no capture reaches it yet, not counted) sub.w d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[1])) - ((uint16_t)(r->d[0]))));
    /* 0x08054E (no capture reaches it yet, not counted) cmp.w $b6(a4), d1 */
    LOGIC((((uint16_t)(r->d[1])) - rd16(m, r->a[4] + 0xB6u)), 2);
    /* 0x080552 (no capture reaches it yet, not counted) bpl.w $805a6 */
    if (!n) goto pc_0805A6;
    /* 0x080556 (no capture reaches it yet, not counted) clr.w $b6(a4) */
    wr16(m, r->a[4] + 0xB6u, 0u);
    /* 0x08055A (no capture reaches it yet, not counted) addq.w #$1, $b4(a4) */
    wr16(m, (r->a[4] + 0xB4u), ((rd16(m, (r->a[4] + 0xB4u))) + 0x1u));
    /* 0x08055E (no capture reaches it yet, not counted) move.w $b4(a4), d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0xB4u));
    /* 0x080562 (no capture reaches it yet, not counted) andi.w #$7, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((((uint16_t)(r->d[7])) & 0x7u));
    /* 0x080566 (no capture reaches it yet, not counted) moveq #$46, d3 */
    r->d[3] = 0x46u;
    /* 0x080568 (no capture reaches it yet, not counted) moveq #$0, d4 */
    r->d[4] = 0x0u;
    /* 0x08056A (no capture reaches it yet, not counted) move.w $805a8(pc, d7.w), d4 */
    src = (uint16_t)(rd16(m, 0x0805A8u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u));
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(src);
    LOGIC(src, 2);
    /* 0x080570 (no capture reaches it yet, not counted) bmi.b $805a6 */
    if (n) goto pc_0805A6;
    /* 0x080572 (no capture reaches it yet, not counted) asl.w #$8, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(((0x8u & 63u) < 16u ? (uint32_t)((uint16_t)(r->d[4])) << (0x8u & 63u) : 0u));
    /* 0x080574 (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x080578 (no capture reaches it yet, not counted) addi.l #$4800, d0 */
    r->d[0] = (r->d[0] + 0x4800u);
    /* 0x08057E (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x080582 (no capture reaches it yet, not counted) addi.l #$ffffe200, d1 */
    r->d[1] = (r->d[1] + 0xFFFFE200u);
    /* 0x080588 (no capture reaches it yet, not counted) cmpi.w #$4, $6e(a4) */
    LOGIC(((rd16(m, (r->a[4] + 0x6Eu))) - 0x4u), 2);
    /* 0x08058E (no capture reaches it yet, not counted) bne.b $80596 */
    if (!z) goto pc_080596;
    /* 0x080590 (no capture reaches it yet, not counted) addi.l #$600, d1 */
    r->d[1] = (r->d[1] + 0x600u);
pc_080596:
    /* 0x080596 (no capture reaches it yet, not counted) moveq #$0, d2 */
    r->d[2] = 0x0u;
    /* 0x080598 (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = ((r->d[4] << 16) | (r->d[4] >> 16));
    /* 0x08059A (no capture reaches it yet, not counted) move.w $805c8(pc, d7.w), d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((rd16(m, 0x0805C8u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)));
    /* 0x0805A0 (no capture reaches it yet, not counted) jsr $3a3b8.l */
    push_long(m, r, 0x0805A6u);
    if (sub_03A3B8(m, r) < 0) return -1;
pc_0805A6:
    /* 0x0805A6 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_0805E8:
    /* 0x0805E8 (no capture reaches it yet, not counted) tst.w $8c(a4) */
    LOGIC(rd16(m, r->a[4] + 0x8Cu), 2);
    /* 0x0805EC (no capture reaches it yet, not counted) bpl.b $805f0 */
    if (!n) goto pc_0805F0;
    /* 0x0805EE (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_0805F0:
    /* 0x0805F0 (no capture reaches it yet, not counted) subq.w #$1, $8c(a4) */
    wr16(m, (r->a[4] + 0x8Cu), ((rd16(m, (r->a[4] + 0x8Cu))) - 0x1u));
    /* 0x0805F4 (no capture reaches it yet, not counted) cmpi.w #$4, $8e(a4) */
    LOGIC(((rd16(m, (r->a[4] + 0x8Eu))) - 0x4u), 2);
    /* 0x0805FA (no capture reaches it yet, not counted) beq.w $8060a */
    if (z) goto pc_08060A;
    /* 0x0805FE (no capture reaches it yet, not counted) move.w $8c(a4), d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x8Cu));
    /* 0x080602 (no capture reaches it yet, not counted) andi.w #$7f, d7 */
    src = (uint16_t)(0x7Fu);
    dst = (uint16_t)(r->d[7]);
    res = dst & src;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(res);
    LOGIC(res, 2);
    /* 0x080606 (no capture reaches it yet, not counted) beq.b $80616 */
    if (z) goto pc_080616;
    /* 0x080608 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_08060A:
    /* 0x08060A (no capture reaches it yet, not counted) move.w $8c(a4), d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x8Cu));
    /* 0x08060E (no capture reaches it yet, not counted) move.w d7, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(((uint16_t)(r->d[7])));
    /* 0x080610 (no capture reaches it yet, not counted) andi.w #$3f, d6 */
    src = (uint16_t)(0x3Fu);
    dst = (uint16_t)(r->d[6]);
    res = dst & src;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(res);
    LOGIC(res, 2);
    /* 0x080614 (no capture reaches it yet, not counted) bne.b $805a6 */
    if (!z) goto pc_0805A6;
pc_080616:
    /* 0x080616 (no capture reaches it yet, not counted) moveq #$46, d3 */
    r->d[3] = 0x46u;
    /* 0x080618 (no capture reaches it yet, not counted) moveq #$0, d4 */
    r->d[4] = 0x0u;
    /* 0x08061A (no capture reaches it yet, not counted) asl.w #$8, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(((0x8u & 63u) < 16u ? (uint32_t)((uint16_t)(r->d[4])) << (0x8u & 63u) : 0u));
    /* 0x08061C (no capture reaches it yet, not counted) move.b #$3, d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(0x3u);
    /* 0x080620 (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = ((r->d[4] << 16) | (r->d[4] >> 16));
    /* 0x080622 (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x080626 (no capture reaches it yet, not counted) addi.l #$4800, d0 */
    r->d[0] = (r->d[0] + 0x4800u);
    /* 0x08062C (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x080630 (no capture reaches it yet, not counted) addi.l #$ffffe200, d1 */
    r->d[1] = (r->d[1] + 0xFFFFE200u);
    /* 0x080636 (no capture reaches it yet, not counted) cmpi.w #$4, $6e(a4) */
    LOGIC(((rd16(m, (r->a[4] + 0x6Eu))) - 0x4u), 2);
    /* 0x08063C (no capture reaches it yet, not counted) bne.b $80644 */
    if (!z) goto pc_080644;
    /* 0x08063E (no capture reaches it yet, not counted) addi.l #$600, d1 */
    r->d[1] = (r->d[1] + 0x600u);
pc_080644:
    /* 0x080644 (no capture reaches it yet, not counted) moveq #$0, d2 */
    r->d[2] = 0x0u;
    /* 0x080646 (no capture reaches it yet, not counted) jsr $3a3b8.l */
    push_long(m, r, 0x08064Cu);
    if (sub_03A3B8(m, r) < 0) return -1;
    /* 0x08064C (no capture reaches it yet, not counted) rts */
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

