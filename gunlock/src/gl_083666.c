/* ROM 0x083666: Initialize the projectile and run its active movement and rendering state. */
#include "gl_auto.h"
#include <stdbool.h>
/* Recover the Z condition left by Gl_0258D8 for callers that branch on it. */
static bool point_hits_player(const f3mem_t *m, const f3regs_t *r)
{
    const uint8_t active = rd8(m, r->a[5] - 0x34EEu);
    const int32_t x = (int32_t)r->d[0];
    const int32_t y = (int32_t)r->d[1];

    for (unsigned player = 0; player < 2; player++) {
        const uint32_t bounds = r->a[5] - 0x3490u + player * 0x100u;
        if ((active & (1u << player)) != 0u &&
            y < (int32_t)rd32(m, bounds) &&
            y >= (int32_t)rd32(m, bounds - 4u) &&
            x < (int32_t)rd32(m, bounds - 8u) &&
            x >= (int32_t)rd32(m, bounds - 12u))
            return true;
    }
    return false;
}
static int local_009E4E(const f3mem_t *m, f3regs_t *r);
static int local_009E5E(const f3mem_t *m, f3regs_t *r);
static int local_03A8EA(const f3mem_t *m, f3regs_t *r);
static int local_083A8C(const f3mem_t *m, f3regs_t *r);
static int local_083ABE(const f3mem_t *m, f3regs_t *r);

/* 0x083ABE (no capture reaches it yet, not counted). */
static int local_083ABE(const f3mem_t *m, f3regs_t *r)
{

    r->d[2] = rd32(m, r->a[4] + 0x30u);  /* 0x083ABE (no capture reaches it yet, not counted) move.l $30(a4), d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));  /* 0x083AC2 (no capture reaches it yet, not counted) move.b $38(a4), d0 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]));  /* 0x083AC6 (no capture reaches it yet, not counted) move.b d0, d6 */
    /* 0x083AC8 (no capture reaches it yet, not counted) jsr $9e5e.l */
    push_long(m, r, 0x83ACEu);
    if (local_009E5E(m, r) != 0) return -1;
    r->d[0] = r->d[0] << 6;  /* 0x083ACE (no capture reaches it yet, not counted) asl.l #$6, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);  /* 0x083AD0 (no capture reaches it yet, not counted) swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)(r->d[2])) * (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x083AD2 (no capture reaches it yet, not counted) muls.w d2, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 4;  /* 0x083AD4 (no capture reaches it yet, not counted) asr.l #$4, d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x18u);  /* 0x083AD6 (no capture reaches it yet, not counted) sub.l $18(a4), d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 6;  /* 0x083ADA (no capture reaches it yet, not counted) asr.l #$6, d0 */
    wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) + r->d[0]);  /* 0x083ADC (no capture reaches it yet, not counted) add.l d0, $18(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[6]));  /* 0x083AE0 (no capture reaches it yet, not counted) move.b d6, d0 */
    /* 0x083AE2 (no capture reaches it yet, not counted) jsr $9e4e.l */
    push_long(m, r, 0x83AE8u);
    if (local_009E4E(m, r) != 0) return -1;
    r->d[0] = r->d[0] << 6;  /* 0x083AE8 (no capture reaches it yet, not counted) asl.l #$6, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);  /* 0x083AEA (no capture reaches it yet, not counted) swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)(r->d[2])) * (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x083AEC (no capture reaches it yet, not counted) muls.w d2, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 4;  /* 0x083AEE (no capture reaches it yet, not counted) asr.l #$4, d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x1Cu);  /* 0x083AF0 (no capture reaches it yet, not counted) sub.l $1c(a4), d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 6;  /* 0x083AF4 (no capture reaches it yet, not counted) asr.l #$6, d0 */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) + r->d[0]);  /* 0x083AF6 (no capture reaches it yet, not counted) add.l d0, $1c(a4) */
    r->d[0] = rd32(m, r->a[4] + 0x18u);  /* 0x083AFA (no capture reaches it yet, not counted) move.l $18(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0x1Cu);  /* 0x083AFE (no capture reaches it yet, not counted) move.l $1c(a4), d1 */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[0]);  /* 0x083B02 (no capture reaches it yet, not counted) add.l d0, $8(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);  /* 0x083B06 (no capture reaches it yet, not counted) add.l d1, $c(a4) */
    /* 0x083B0A (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x009E5E: Read the perpendicular signed component from the angle table. */
static int local_009E5E(const f3mem_t *m, f3regs_t *r)
{

    r->a[0] = 0x9F76u;  /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) & (uint16_t)(0xFFu));  /* 0x009E62 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));  /* 0x009E66 move.w (a0, d0.w * 2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x009E6A ext.l d0 */
    /* 0x009E6C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x009E4E: Read a signed component from the angle table. */
static int local_009E4E(const f3mem_t *m, f3regs_t *r)
{

    r->a[0] = 0x9EF6u;  /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) & (uint16_t)(0xFFu));  /* 0x009E52 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));  /* 0x009E56 move.w (a0, d0.w * 2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x009E5A ext.l d0 */
    /* 0x009E5C rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x083A8C (no capture reaches it yet, not counted). */
static int local_083A8C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    /* 0x083A8C (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x03A8EA (no capture reaches it yet, not counted). */
static int local_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t address;
    uint32_t left;
    uint32_t right;
    uint32_t bit;
    bool carry = false;
    bool zero = false;

    /* 0x03A8EA (no capture reaches it yet, not counted) movem.l $8(a4), d0-d1 */
    address = r->a[4] + 0x8u;
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    /* 0x03A8F0 (no capture reaches it yet, not counted) move.b -$34ee(a5), d4 */
    value = rd8(m, r->a[5] - 0x34EEu);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(value);
    zero = (uint8_t)(value) == 0u;
    if (zero) goto pc_03A92A;  /* 0x03A8F4 (no capture reaches it yet, not counted) beq.b $3a92a */
    /* 0x03A8F6 (no capture reaches it yet, not counted) btst.b #$1, d4 */
    bit = 1u << (0x1u & 31u);
    value = r->d[4];
    zero = (value & bit) == 0u;
    if (zero) goto pc_03A92A;  /* 0x03A8FA (no capture reaches it yet, not counted) beq.b $3a92a */
    /* 0x03A8FC (no capture reaches it yet, not counted) btst.b #$0, d4 */
    bit = 1u << (0u & 31u);
    value = r->d[4];
    zero = (value & bit) == 0u;
    if (zero) goto pc_03A930;  /* 0x03A900 (no capture reaches it yet, not counted) beq.b $3a930 */
    /* 0x03A902 (no capture reaches it yet, not counted) movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x03A906 (no capture reaches it yet, not counted) movem.l -$34e4(a5), d2-d3 */
    address = r->a[5] - 0x34E4u;
    r->d[2] = rd32(m, address);
    r->d[3] = rd32(m, address + 0x4u);
    /* 0x03A90C (no capture reaches it yet, not counted) jsr $b7b6.l */
    push_long(m, r, 0x3A912u);
    if (Gl_00B7B6(m, r) != 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[1]));  /* 0x03A912 (no capture reaches it yet, not counted) move.w d1, d4 */
    /* 0x03A914 (no capture reaches it yet, not counted) movem.l (a7)+, d0-d1 */
    address = r->a[7];
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    r->a[7] = address + 8u;
    /* 0x03A918 (no capture reaches it yet, not counted) movem.l -$33e4(a5), d2-d3 */
    address = r->a[5] - 0x33E4u;
    r->d[2] = rd32(m, address);
    r->d[3] = rd32(m, address + 0x4u);
    /* 0x03A91E (no capture reaches it yet, not counted) jsr $b7b6.l */
    push_long(m, r, 0x3A924u);
    if (Gl_00B7B6(m, r) != 0) return -1;
    /* 0x03A924 (no capture reaches it yet, not counted) cmp.w d4, d1 */
    right = (uint16_t)(r->d[4]);
    left = (uint16_t)(r->d[1]);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    carry = left < right;
    if (carry || zero) goto pc_03A930;  /* 0x03A926 (no capture reaches it yet, not counted) bls.b $3a930 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[4]));  /* 0x03A928 (no capture reaches it yet, not counted) move.w d4, d1 */
pc_03A92A:
    r->a[1] = r->a[5] - 0x34ECu;  /* 0x03A92A (no capture reaches it yet, not counted) lea.l -$34ec(a5), a1 */
    /* 0x03A92E (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_03A930:
    r->a[1] = r->a[5] - 0x33ECu;  /* 0x03A930 (no capture reaches it yet, not counted) lea.l -$33ec(a5), a1 */
    /* 0x03A934 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_083666(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t address;
    uint32_t left;
    uint32_t right;
    uint32_t bit;
    bool negative = false;
    bool carry = false;
    bool zero = false;

    /* 0x083666 tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_083672;  /* 0x08366A bne.b $83672 */
    /* 0x08366C tst.b -$34ef(a5) */
    value = rd8(m, r->a[5] - 0x34EFu);
    zero = (uint8_t)(value) == 0u;
    if (!zero) goto pc_083676;  /* 0x083670 bne.b $83676 */
pc_083672:
    wr16(m, r->a[4], 0u);  /* 0x083672 (no capture reaches it yet, not counted) clr.w (a4) */
    /* 0x083674 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_083676:
    wr16(m, r->a[4] + 0x78u, 0u);  /* 0x083676 clr.w $78(a4) */
    wr16(m, r->a[4] + 0x76u, (uint16_t)(0x1u));  /* 0x08367A move.w #$1, $76(a4) */
    wr32(m, r->a[4] + 0x64u, rd32(m, r->a[4] + 0x8u));  /* 0x083680 move.l $8(a4), $64(a4) */
    wr32(m, r->a[4] + 0x68u, rd32(m, r->a[4] + 0xCu));  /* 0x083686 move.l $c(a4), $68(a4) */
    wr16(m, r->a[4] + 0x3Au, 0u);  /* 0x08368C clr.w $3a(a4) */
    wr16(m, r->a[4] + 0x60u, 0u);  /* 0x083690 clr.w $60(a4) */
    wr8(m, r->a[4] + 0x74u, 0u);  /* 0x083694 sf.b $74(a4) */
    wr32(m, r->a[4] + 0x4u, 0x8389Eu);  /* 0x083698 move.l #$8389e, $4(a4) */
    wr16(m, r->a[4] + 0x46u, (uint16_t)(0xCu));  /* 0x0836A0 move.w #$c, $46(a4) */
    wr8(m, r->a[4] + 0x38u, rd8(m, r->a[4] + 0x40u));  /* 0x0836A6 move.b $40(a4), $38(a4) */
    r->d[0] = 0u;  /* 0x0836AC moveq #$0, d0 */
    /* 0x0836AE move.w $42(a4), d0 */
    value = rd16(m, r->a[4] + 0x42u);
    r->d[0] = set_word(r->d[0], value);
    negative = (int16_t)(value) < 0;
    if (!negative) goto pc_083702;  /* 0x0836B2 bpl.b $83702 */
    wr32(m, r->a[4] + 0x4u, 0x83744u);  /* 0x0836B4 move.l #$83744, $4(a4) */
    wr32(m, r->a[4] + 0x6Cu, rd32(m, r->a[4] + 0x10u));  /* 0x0836BC move.l $10(a4), $6c(a4) */
    wr16(m, r->a[4] + 0x62u, (uint16_t)(0x30u));  /* 0x0836C2 move.w #$30, $62(a4) */
    wr8(m, r->a[4] + 0x74u, 0xFFu);  /* 0x0836C8 st.b $74(a4) */
    /* 0x0836CC bclr.b #$7, $42(a4) */
    bit = 1u << (0x7u & 7u);
    value = rd8(m, r->a[4] + 0x42u);
    wr8(m, r->a[4] + 0x42u, value & ~ bit);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));  /* 0x0836D2 move.b $38(a4), d0 */
    /* 0x0836D6 jsr $9e5e.l */
    push_long(m, r, 0x836DCu);
    if (local_009E5E(m, r) != 0) return -1;
    r->d[0] = (int32_t)(r->d[0]) >> 6;  /* 0x0836DC asr.l #$6, d0 */
    wr32(m, r->a[4] + 0x18u, r->d[0]);  /* 0x0836DE move.l d0, $18(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));  /* 0x0836E2 move.b $38(a4), d0 */
    /* 0x0836E6 jsr $9e4e.l */
    push_long(m, r, 0x836ECu);
    if (local_009E4E(m, r) != 0) return -1;
    r->d[0] = (int32_t)(r->d[0]) >> 6;  /* 0x0836EC asr.l #$6, d0 */
    wr32(m, r->a[4] + 0x1Cu, r->d[0]);  /* 0x0836EE move.l d0, $1c(a4) */
    wr32(m, r->a[4] + 0x30u, 0xC0u);  /* 0x0836F2 move.l #$c0, $30(a4) */
    wr16(m, r->a[4] + 0x50u, 0u);  /* 0x0836FA clr.w $50(a4) */
    goto pc_083744;  /* 0x0836FE jmp $83744(pc) */
pc_083702:
    wr32(m, r->a[4] + 0x10u, 0u);  /* 0x083702 (no capture reaches it yet, not counted) clr.l $10(a4) */
    r->d[0] = 0x180u;  /* 0x083706 (no capture reaches it yet, not counted) move.l #$180, d0 */
    wr32(m, r->a[4] + 0x30u, r->d[0]);  /* 0x08370C (no capture reaches it yet, not counted) move.l d0, $30(a4) */
    r->d[0] = 0u;  /* 0x083710 (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5CF0u));  /* 0x083712 (no capture reaches it yet, not counted) move.w -$5cf0(a5), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] << 4);  /* 0x083716 (no capture reaches it yet, not counted) asl.w #$4, d0 */
    wr32(m, r->a[4] + 0x30u, rd32(m, r->a[4] + 0x30u) + r->d[0]);  /* 0x083718 (no capture reaches it yet, not counted) add.l d0, $30(a4) */
    wr8(m, r->a[4] + 0x39u, 0u);  /* 0x08371C (no capture reaches it yet, not counted) sf.b $39(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));  /* 0x083720 (no capture reaches it yet, not counted) move.b $38(a4), d0 */
    /* 0x083724 (no capture reaches it yet, not counted) jsr $9e5e.l */
    push_long(m, r, 0x8372Au);
    if (local_009E5E(m, r) != 0) return -1;
    r->d[0] = (int32_t)(r->d[0]) >> 8;  /* 0x08372A (no capture reaches it yet, not counted) asr.l #$8, d0 */
    wr32(m, r->a[4] + 0x18u, r->d[0]);  /* 0x08372C (no capture reaches it yet, not counted) move.l d0, $18(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));  /* 0x083730 (no capture reaches it yet, not counted) move.b $38(a4), d0 */
    /* 0x083734 (no capture reaches it yet, not counted) jsr $9e4e.l */
    push_long(m, r, 0x8373Au);
    if (local_009E4E(m, r) != 0) return -1;
    r->d[0] = (int32_t)(r->d[0]) >> 8;  /* 0x08373A (no capture reaches it yet, not counted) asr.l #$8, d0 */
    wr32(m, r->a[4] + 0x1Cu, r->d[0]);  /* 0x08373C (no capture reaches it yet, not counted) move.l d0, $1c(a4) */
    goto pc_08389E;  /* 0x083740 (no capture reaches it yet, not counted) jmp $8389e(pc) */
pc_083744:
    /* 0x083744 tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    if (zero) goto pc_08374E;  /* 0x083748 beq.b $8374e */
    wr16(m, r->a[4], 0u);  /* 0x08374A (no capture reaches it yet, not counted) clr.w (a4) */
    /* 0x08374C (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_08374E:
    /* 0x08374E subq.w #$1, $62(a4) */
    right = (uint16_t)(0x1u);
    left = rd16(m, r->a[4] + 0x62u);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x62u, value);
    negative = (int16_t)(value) < 0;
    if (!negative) goto pc_083764;  /* 0x083752 bpl.b $83764 */
    wr32(m, r->a[4] + 0x4u, 0x83776u);  /* 0x083754 (no capture reaches it yet, not counted) move.l #$83776, $4(a4) */
    wr8(m, r->a[4] + 0x50u, 0u);  /* 0x08375C (no capture reaches it yet, not counted) sf.b $50(a4) */
    goto pc_083776;  /* 0x083760 (no capture reaches it yet, not counted) bra.w $83776 */
pc_083764:
    /* 0x083764 movem.l $18(a4), d0-d1 */
    address = r->a[4] + 0x18u;
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[0]);  /* 0x08376A add.l d0, $8(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);  /* 0x08376E add.l d1, $c(a4) */
    goto pc_0839EC;  /* 0x083772 jmp $839ec(pc) */
pc_083776:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x50u));  /* 0x083776 (no capture reaches it yet, not counted) move.b $50(a4), d0 */
    /* 0x08377A (no capture reaches it yet, not counted) jsr $9e5e.l */
    push_long(m, r, 0x83780u);
    if (local_009E5E(m, r) != 0) return -1;
    r->d[0] = r->d[0] << 6;  /* 0x083780 (no capture reaches it yet, not counted) asl.l #$6, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);  /* 0x083782 (no capture reaches it yet, not counted) swap d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[0]));  /* 0x083784 (no capture reaches it yet, not counted) move.w d0, d2 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)r->d[2];  /* 0x083786 (no capture reaches it yet, not counted) ext.l d2 */
    r->d[5] = rd32(m, r->a[4] + 0x1Cu);  /* 0x083788 (no capture reaches it yet, not counted) move.l $1c(a4), d5 */
    r->d[5] = (int32_t)(r->d[5]) >> 6;  /* 0x08378C (no capture reaches it yet, not counted) asr.l #$6, d5 */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) - r->d[5]);  /* 0x08378E (no capture reaches it yet, not counted) sub.l d5, $1c(a4) */
    /* 0x083792 (no capture reaches it yet, not counted) movem.l $18(a4), d4-d5 */
    address = r->a[4] + 0x18u;
    r->d[4] = rd32(m, address);
    r->d[5] = rd32(m, address + 0x4u);
    r->d[5] = (uint32_t)(int32_t)(int16_t)((uint16_t)(r->d[2])) * (uint32_t)(int32_t)(int16_t)r->d[5];  /* 0x083798 (no capture reaches it yet, not counted) muls.w d2, d5 */
    r->d[5] = (int32_t)(r->d[5]) >> 4;  /* 0x08379A (no capture reaches it yet, not counted) asr.l #$4, d5 */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[4]);  /* 0x08379C (no capture reaches it yet, not counted) add.l d4, $8(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[5]);  /* 0x0837A0 (no capture reaches it yet, not counted) add.l d5, $c(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x50u));  /* 0x0837A4 (no capture reaches it yet, not counted) move.b $50(a4), d0 */
    /* 0x0837A8 (no capture reaches it yet, not counted) jsr $9e5e.l */
    push_long(m, r, 0x837AEu);
    if (local_009E5E(m, r) != 0) return -1;
    r->d[0] = (int32_t)(r->d[0]) >> 2;  /* 0x0837AE (no capture reaches it yet, not counted) asr.l #$2, d0 */
    r->d[0] = r->d[0] + 0x1000u;  /* 0x0837B0 (no capture reaches it yet, not counted) addi.l #$1000, d0 */
    r->d[0] = r->d[0] - 0x100u;  /* 0x0837B6 (no capture reaches it yet, not counted) subi.l #$100, d0 */
    /* 0x0837BC (no capture reaches it yet, not counted) move.l d0, $10(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0x10u, value);
    negative = (int32_t)(value) < 0;
    if (!negative) goto pc_0837F2;  /* 0x0837C0 (no capture reaches it yet, not counted) bpl.b $837f2 */
    wr32(m, r->a[4] + 0x10u, 0u);  /* 0x0837C2 (no capture reaches it yet, not counted) clr.l $10(a4) */
    wr32(m, r->a[4] + 0x1Cu, r->d[5]);  /* 0x0837C6 (no capture reaches it yet, not counted) move.l d5, $1c(a4) */
    /* 0x0837CA (no capture reaches it yet, not counted) neg.l d5 */
    left = r->d[5];
    value = 0u - left;
    r->d[5] = value;
    wr32(m, r->a[4] + 0x30u, r->d[5]);  /* 0x0837CC (no capture reaches it yet, not counted) move.l d5, $30(a4) */
    wr16(m, r->a[4] + 0x62u, (uint16_t)(0x30u));  /* 0x0837D0 (no capture reaches it yet, not counted) move.w #$30, $62(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7F08u));  /* 0x0837D6 (no capture reaches it yet, not counted) move.w -$7f08(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) & (uint16_t)(0x1Fu));  /* 0x0837DA (no capture reaches it yet, not counted) andi.w #$1f, d0 */
    wr16(m, r->a[4] + 0x62u, rd16(m, r->a[4] + 0x62u) + (uint16_t)(r->d[0]));  /* 0x0837DE (no capture reaches it yet, not counted) add.w d0, $62(a4) */
    wr32(m, r->a[4] + 0x4u, 0x837FAu);  /* 0x0837E2 (no capture reaches it yet, not counted) move.l #$837fa, $4(a4) */
    wr16(m, r->a[4] + 0x76u, (uint16_t)(0x2u));  /* 0x0837EA (no capture reaches it yet, not counted) move.w #$2, $76(a4) */
    goto pc_0837FA;  /* 0x0837F0 (no capture reaches it yet, not counted) bra.b $837fa */
pc_0837F2:
    wr8(m, r->a[4] + 0x50u, rd8(m, r->a[4] + 0x50u) + (uint8_t)(0x2u));  /* 0x0837F2 (no capture reaches it yet, not counted) addq.b #$2, $50(a4) */
    goto pc_0839EC;  /* 0x0837F6 (no capture reaches it yet, not counted) jmp $839ec(pc) */
pc_0837FA:
    /* 0x0837FA (no capture reaches it yet, not counted) subq.w #$1, $62(a4) */
    right = (uint16_t)(0x1u);
    left = rd16(m, r->a[4] + 0x62u);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x62u, value);
    negative = (int16_t)(value) < 0;
    if (!negative) goto pc_083856;  /* 0x0837FE (no capture reaches it yet, not counted) bpl.w $83856 */
    wr16(m, r->a[4] + 0x78u, 0u);  /* 0x083802 (no capture reaches it yet, not counted) clr.w $78(a4) */
    wr32(m, r->a[4] + 0x4u, 0x8395Eu);  /* 0x083806 (no capture reaches it yet, not counted) move.l #$8395e, $4(a4) */
    r->d[0] = rd32(m, r->a[5] - 0x7F0Au);  /* 0x08380E (no capture reaches it yet, not counted) move.l -$7f0a(a5), d0 */
    r->d[0] = r->d[0] & 0x7u;  /* 0x083812 (no capture reaches it yet, not counted) andi.l #$7, d0 */
    r->d[0] = r->d[0] << 5;  /* 0x083818 (no capture reaches it yet, not counted) asl.l #$5, d0 */
    r->d[0] = r->d[0] + 0x300u;  /* 0x08381A (no capture reaches it yet, not counted) addi.l #$300, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] - 0x5CF0u));  /* 0x083820 (no capture reaches it yet, not counted) move.w -$5cf0(a5), d1 */
    r->d[1] = set_word(r->d[1], r->d[1] << 2);  /* 0x083824 (no capture reaches it yet, not counted) asl.w #$2, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) + (uint16_t)(r->d[1]));  /* 0x083826 (no capture reaches it yet, not counted) add.w d1, d0 */
    wr32(m, r->a[4] + 0x30u, rd32(m, r->a[4] + 0x30u) + r->d[0]);  /* 0x083828 (no capture reaches it yet, not counted) add.l d0, $30(a4) */
    /* 0x08382C (no capture reaches it yet, not counted) jsr $3a8ea.l */
    push_long(m, r, 0x83832u);
    if (local_03A8EA(m, r) != 0) return -1;
    r->d[0] = rd32(m, r->a[4] + 0x8u);  /* 0x083832 (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);  /* 0x083836 (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[2] = rd32(m, r->a[1] + 0x8u);  /* 0x08383A (no capture reaches it yet, not counted) move.l $8(a1), d2 */
    r->d[3] = rd32(m, r->a[1] + 0xCu);  /* 0x08383E (no capture reaches it yet, not counted) move.l $c(a1), d3 */
    r->d[3] = r->d[3] + 0xC00u;  /* 0x083842 (no capture reaches it yet, not counted) addi.l #$c00, d3 */
    /* 0x083848 (no capture reaches it yet, not counted) jsr $afa4.l */
    push_long(m, r, 0x8384Eu);
    if (Gl_00AFA4(m, r) != 0) return -1;
    wr8(m, r->a[4] + 0x38u, (uint8_t)(r->d[0]));  /* 0x08384E (no capture reaches it yet, not counted) move.b d0, $38(a4) */
    goto pc_08395E;  /* 0x083852 (no capture reaches it yet, not counted) jmp $8395e(pc) */
pc_083856:
    /* 0x083856 (no capture reaches it yet, not counted) jsr $3a8ea.l */
    push_long(m, r, 0x8385Cu);
    if (local_03A8EA(m, r) != 0) return -1;
    r->d[0] = rd32(m, r->a[4] + 0x8u);  /* 0x08385C (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);  /* 0x083860 (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[2] = rd32(m, r->a[1] + 0x8u);  /* 0x083864 (no capture reaches it yet, not counted) move.l $8(a1), d2 */
    r->d[3] = rd32(m, r->a[1] + 0xCu);  /* 0x083868 (no capture reaches it yet, not counted) move.l $c(a1), d3 */
    r->d[3] = r->d[3] + 0xC00u;  /* 0x08386C (no capture reaches it yet, not counted) addi.l #$c00, d3 */
    /* 0x083872 (no capture reaches it yet, not counted) jsr $afa4.l */
    push_long(m, r, 0x83878u);
    if (Gl_00AFA4(m, r) != 0) return -1;
    wr8(m, r->a[4] + 0x38u, (uint8_t)(r->d[0]));  /* 0x083878 (no capture reaches it yet, not counted) move.b d0, $38(a4) */
    /* 0x08387C (no capture reaches it yet, not counted) cmpi.w #$14, $62(a4) */
    right = (uint16_t)(0x14u);
    left = rd16(m, r->a[4] + 0x62u);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_08388C;  /* 0x083882 (no capture reaches it yet, not counted) bne.b $8388c */
    wr8(m, r->a[4] + 0x78u, 0u);  /* 0x083884 (no capture reaches it yet, not counted) sf.b $78(a4) */
    goto pc_08395E;  /* 0x083888 (no capture reaches it yet, not counted) jmp $8395e(pc) */
pc_08388C:
    /* 0x08388C (no capture reaches it yet, not counted) cmpi.w #$1c, $62(a4) */
    right = (uint16_t)(0x1Cu);
    left = rd16(m, r->a[4] + 0x62u);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_08395E;  /* 0x083892 (no capture reaches it yet, not counted) bne.w $8395e */
    wr8(m, r->a[4] + 0x78u, 0xFFu);  /* 0x083896 (no capture reaches it yet, not counted) st.b $78(a4) */
    goto pc_08395E;  /* 0x08389A (no capture reaches it yet, not counted) jmp $8395e(pc) */
pc_08389E:
    wr16(m, r->a[4] + 0x3Au, rd16(m, r->a[4] + 0x3Au) + (uint16_t)(0x1u));  /* 0x08389E (no capture reaches it yet, not counted) addq.w #$1, $3a(a4) */
    /* 0x0838A2 (no capture reaches it yet, not counted) cmpi.w #$a, $3a(a4) */
    right = (uint16_t)(0xAu);
    left = rd16(m, r->a[4] + 0x3Au);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    if (negative) return Gl_083A64(m, r);  /* 0x0838A8 (no capture reaches it yet, not counted) bmi.w $83a64 */
    wr32(m, r->a[4] + 0x4u, 0x838B6u);  /* 0x0838AC (no capture reaches it yet, not counted) move.l #$838b6, $4(a4) */
    goto pc_0838BA;  /* 0x0838B4 (no capture reaches it yet, not counted) bra.b $838ba */
pc_0838BA:
    /* 0x0838BA (no capture reaches it yet, not counted) cmpi.w #$14, $3a(a4) */
    right = (uint16_t)(0x14u);
    left = rd16(m, r->a[4] + 0x3Au);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    if (negative) goto pc_08395E;  /* 0x0838C0 (no capture reaches it yet, not counted) bmi.w $8395e */
    wr32(m, r->a[4] + 0x4u, 0x838E0u);  /* 0x0838C4 (no capture reaches it yet, not counted) move.l #$838e0, $4(a4) */
    wr16(m, r->a[4] + 0x76u, (uint16_t)(0x2u));  /* 0x0838CC (no capture reaches it yet, not counted) move.w #$2, $76(a4) */
    wr16(m, r->a[4] + 0x62u, (uint16_t)(0x40u));  /* 0x0838D2 (no capture reaches it yet, not counted) move.w #$40, $62(a4) */
    wr32(m, r->a[4] + 0x30u, rd32(m, r->a[4] + 0x30u) - 0x60u);  /* 0x0838D8 (no capture reaches it yet, not counted) subi.l #$60, $30(a4) */
    /* 0x0838E0 (no capture reaches it yet, not counted) subq.w #$1, $62(a4) */
    right = (uint16_t)(0x1u);
    left = rd16(m, r->a[4] + 0x62u);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x62u, value);
    negative = (int16_t)(value) < 0;
    if (!negative) goto pc_08395E;  /* 0x0838E4 (no capture reaches it yet, not counted) bpl.w $8395e */
    /* 0x0838E8 (no capture reaches it yet, not counted) jsr $3a8ea.l */
    push_long(m, r, 0x838EEu);
    if (local_03A8EA(m, r) != 0) return -1;
    /* 0x0838EE (no capture reaches it yet, not counted) movem.l $8(a4), d0-d1 */
    address = r->a[4] + 0x8u;
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    /* 0x0838F4 (no capture reaches it yet, not counted) movem.l $8(a1), d2-d3 */
    address = r->a[1] + 0x8u;
    r->d[2] = rd32(m, address);
    r->d[3] = rd32(m, address + 0x4u);
    /* 0x0838FA (no capture reaches it yet, not counted) jsr $afa4.l */
    push_long(m, r, 0x83900u);
    if (Gl_00AFA4(m, r) != 0) return -1;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]));  /* 0x083900 (no capture reaches it yet, not counted) move.b d0, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x800u));  /* 0x083902 (no capture reaches it yet, not counted) move.w #$800, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x41u));  /* 0x083906 (no capture reaches it yet, not counted) move.b $41(a4), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] << 8);  /* 0x08390A (no capture reaches it yet, not counted) asl.w #$8, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) & (uint16_t)(0xFF00u));  /* 0x08390C (no capture reaches it yet, not counted) andi.w #$ff00, d0 */
    /* 0x083910 (no capture reaches it yet, not counted) jsr $3a982.l */
    push_long(m, r, 0x83916u);
    if (Gl_03A982(m, r) != 0) return -1;
    r->d[0] = set_word(r->d[0], (int16_t)(r->d[0]) >> 8);  /* 0x083916 (no capture reaches it yet, not counted) asr.w #$8, d0 */
    wr8(m, r->a[4] + 0x41u, (uint8_t)(r->d[0]));  /* 0x083918 (no capture reaches it yet, not counted) move.b d0, $41(a4) */
    wr32(m, r->a[4] + 0x4u, 0x83940u);  /* 0x08391C (no capture reaches it yet, not counted) move.l #$83940, $4(a4) */
    wr16(m, r->a[4] + 0x76u, (uint16_t)(0x4u));  /* 0x083924 (no capture reaches it yet, not counted) move.w #$4, $76(a4) */
    wr16(m, r->a[4] + 0x62u, (uint16_t)(0x10u));  /* 0x08392A (no capture reaches it yet, not counted) move.w #$10, $62(a4) */
    r->d[0] = 0u;  /* 0x083930 (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5CF0u));  /* 0x083932 (no capture reaches it yet, not counted) move.w -$5cf0(a5), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] << 3);  /* 0x083936 (no capture reaches it yet, not counted) asl.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) + (uint16_t)(0x480u));  /* 0x083938 (no capture reaches it yet, not counted) addi.w #$480, d0 */
    wr32(m, r->a[4] + 0x30u, r->d[0]);  /* 0x08393C (no capture reaches it yet, not counted) move.l d0, $30(a4) */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x41u));  /* 0x083940 (no capture reaches it yet, not counted) move.b $41(a4), d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x480u));  /* 0x083944 (no capture reaches it yet, not counted) move.w #$480, d1 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[5] - 0x5CF0u));  /* 0x083948 (no capture reaches it yet, not counted) move.w -$5cf0(a5), d3 */
    r->d[3] = set_word(r->d[3], r->d[3] << 4);  /* 0x08394C (no capture reaches it yet, not counted) asl.w #$4, d3 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(r->d[3]));  /* 0x08394E (no capture reaches it yet, not counted) add.w d3, d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x38u));  /* 0x083950 (no capture reaches it yet, not counted) move.w $38(a4), d0 */
    /* 0x083954 (no capture reaches it yet, not counted) jsr $3a982.l */
    push_long(m, r, 0x8395Au);
    if (Gl_03A982(m, r) != 0) return -1;
    wr16(m, r->a[4] + 0x38u, (uint16_t)(r->d[0]));  /* 0x08395A (no capture reaches it yet, not counted) move.w d0, $38(a4) */
pc_08395E:
    /* 0x08395E (no capture reaches it yet, not counted) tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    if (zero) goto pc_083968;  /* 0x083962 (no capture reaches it yet, not counted) beq.b $83968 */
    wr16(m, r->a[4], 0u);  /* 0x083964 (no capture reaches it yet, not counted) clr.w (a4) */
    /* 0x083966 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_083968:
    /* 0x083968 (no capture reaches it yet, not counted) jsr $83abe(pc) */
    push_long(m, r, 0x8396Cu);
    if (local_083ABE(m, r) != 0) return -1;
    r->d[0] = rd32(m, r->a[4] + 0x8u);  /* 0x08396C (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);  /* 0x083970 (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    /* 0x083974 (no capture reaches it yet, not counted) jsr $258d8.l */
    push_long(m, r, 0x8397Au);
    if (Gl_0258D8(m, r) != 0) return -1;
    zero = !point_hits_player(m, r);
    if (zero) goto pc_083980;  /* 0x08397A (no capture reaches it yet, not counted) beq.b $83980 */
    wr16(m, r->a[4], 0u);  /* 0x08397C (no capture reaches it yet, not counted) clr.w (a4) */
    /* 0x08397E (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_083980:
    r->a[0] = r->a[4] + 0x8u;  /* 0x083980 (no capture reaches it yet, not counted) lea.l $8(a4), a0 */
    /* 0x083984 (no capture reaches it yet, not counted) movem.l (a0)+, d0-d1 */
    address = r->a[0];
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    r->a[0] = address + 8u;
    r->d[2] = 0u;  /* 0x083988 (no capture reaches it yet, not counted) moveq #$0, d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));  /* 0x08398A (no capture reaches it yet, not counted) move.w $46(a4), d3 */
    /* 0x08398E (no capture reaches it yet, not counted) tst.b $78(a4) */
    value = rd8(m, r->a[4] + 0x78u);
    zero = (uint8_t)(value) == 0u;
    if (zero) goto pc_083998;  /* 0x083992 (no capture reaches it yet, not counted) beq.b $83998 */
    r->d[3] = set_word(r->d[3], (uint16_t)(0x2u));  /* 0x083994 (no capture reaches it yet, not counted) move.w #$2, d3 */
pc_083998:
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x60u));  /* 0x083998 (no capture reaches it yet, not counted) move.w $60(a4), d5 */
    r->d[5] = set_word(r->d[5], (int16_t)(r->d[5]) >> 2);  /* 0x08399C (no capture reaches it yet, not counted) asr.w #$2, d5 */
    r->a[0] = 0xC0612u;  /* 0x08399E (no capture reaches it yet, not counted) lea.l $c0612.l, a0 */
    /* 0x0839A4 (no capture reaches it yet, not counted) jsr $2d784.l */
    push_long(m, r, 0x839AAu);
    if (Gl_02D784(m, r) != 0) return -1;
    wr16(m, r->a[4] + 0x24u, (uint16_t)(r->d[0]));  /* 0x0839AA (no capture reaches it yet, not counted) move.w d0, $24(a4) */
    wr16(m, r->a[4] + 0x26u, (uint16_t)(r->d[1]));  /* 0x0839AE (no capture reaches it yet, not counted) move.w d1, $26(a4) */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0x76u));  /* 0x0839B2 (no capture reaches it yet, not counted) move.w $76(a4), d7 */
    wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) + (uint16_t)(r->d[7]));  /* 0x0839B6 (no capture reaches it yet, not counted) add.w d7, $60(a4) */
    /* 0x0839BA (no capture reaches it yet, not counted) cmpi.w #$18, $60(a4) */
    right = (uint16_t)(0x18u);
    left = rd16(m, r->a[4] + 0x60u);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    if (negative) goto pc_0839C6;  /* 0x0839C0 (no capture reaches it yet, not counted) bmi.b $839c6 */
    wr16(m, r->a[4] + 0x60u, 0u);  /* 0x0839C2 (no capture reaches it yet, not counted) clr.w $60(a4) */
pc_0839C6:
    /* 0x0839C6 (no capture reaches it yet, not counted) jsr $83a64(pc) */
    push_long(m, r, 0x839CAu);
    if (Gl_083A64(m, r) != 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));  /* 0x0839CA (no capture reaches it yet, not counted) move.w $24(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));  /* 0x0839CE (no capture reaches it yet, not counted) move.w $26(a4), d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) + (uint16_t)(0x78u));  /* 0x0839D2 (no capture reaches it yet, not counted) addi.w #$78, d0 */
    /* 0x0839D6 (no capture reaches it yet, not counted) cmpi.w #$f0, d0 */
    right = (uint16_t)(0xF0u);
    left = (uint16_t)(r->d[0]);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    carry = left < right;
    if (!carry && !zero) goto pc_0839E8;  /* 0x0839DA (no capture reaches it yet, not counted) bhi.b $839e8 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(0xA8u));  /* 0x0839DC (no capture reaches it yet, not counted) addi.w #$a8, d1 */
    /* 0x0839E0 (no capture reaches it yet, not counted) cmpi.w #$150, d1 */
    right = (uint16_t)(0x150u);
    left = (uint16_t)(r->d[1]);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    carry = left < right;
    if (!carry && !zero) goto pc_0839E8;  /* 0x0839E4 (no capture reaches it yet, not counted) bhi.b $839e8 */
    /* 0x0839E6 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_0839E8:
    wr16(m, r->a[4], 0u);  /* 0x0839E8 (no capture reaches it yet, not counted) clr.w (a4) */
    /* 0x0839EA (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_0839EC:
    /* 0x0839EC tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    if (zero) goto pc_0839F6;  /* 0x0839F0 beq.b $839f6 */
    wr16(m, r->a[4], 0u);  /* 0x0839F2 (no capture reaches it yet, not counted) clr.w (a4) */
    /* 0x0839F4 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_0839F6:
    r->a[0] = r->a[4] + 0x8u;  /* 0x0839F6 lea.l $8(a4), a0 */
    /* 0x0839FA movem.l (a0)+, d0-d2 */
    address = r->a[0];
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    r->d[2] = rd32(m, address + 0x8u);
    r->a[0] = address + 12u;
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));  /* 0x0839FE move.w $46(a4), d3 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x60u));  /* 0x083A02 move.w $60(a4), d5 */
    r->d[5] = set_word(r->d[5], (int16_t)(r->d[5]) >> 2);  /* 0x083A06 asr.w #$2, d5 */
    r->a[0] = 0xC0612u;  /* 0x083A08 lea.l $c0612.l, a0 */
    /* 0x083A0E jsr $29b76.l */
    push_long(m, r, 0x83A14u);
    if (Gl_029B76(m, r) != 0) return -1;
    wr16(m, r->a[4] + 0x24u, (uint16_t)(r->d[0]));  /* 0x083A14 move.w d0, $24(a4) */
    wr16(m, r->a[4] + 0x26u, (uint16_t)(r->d[1]));  /* 0x083A18 move.w d1, $26(a4) */
    wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) + (uint16_t)(0x1u));  /* 0x083A1C addq.w #$1, $60(a4) */
    /* 0x083A20 cmpi.w #$18, $60(a4) */
    right = (uint16_t)(0x18u);
    left = rd16(m, r->a[4] + 0x60u);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    if (negative) goto pc_083A2C;  /* 0x083A26 bmi.b $83a2c */
    wr16(m, r->a[4] + 0x60u, 0u);  /* 0x083A28 (no capture reaches it yet, not counted) clr.w $60(a4) */
pc_083A2C:
    /* 0x083A2C cmpi.w #$14, $3a(a4) */
    right = (uint16_t)(0x14u);
    left = rd16(m, r->a[4] + 0x3Au);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    if (negative) goto pc_083A36;  /* 0x083A32 bmi.b $83a36 */
    /* 0x083A34 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_083A36:
    wr16(m, r->a[4] + 0x3Au, rd16(m, r->a[4] + 0x3Au) + (uint16_t)(0x1u));  /* 0x083A36 addq.w #$1, $3a(a4) */
    /* 0x083A3A cmpi.w #$14, $3a(a4) */
    right = (uint16_t)(0x14u);
    left = rd16(m, r->a[4] + 0x3Au);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    if (!negative) return local_083A8C(m, r);  /* 0x083A40 bpl.b $83a8c */
    r->d[0] = rd32(m, r->a[4] + 0x64u);  /* 0x083A42 move.l $64(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0x68u);  /* 0x083A46 move.l $68(a4), d1 */
    r->d[2] = rd32(m, r->a[4] + 0x6Cu);  /* 0x083A4A move.l $6c(a4), d2 */
    r->d[3] = 0xCu;  /* 0x083A4E moveq #$c, d3 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x3Au));  /* 0x083A50 move.w $3a(a4), d5 */
    r->d[5] = set_word(r->d[5], (int16_t)(r->d[5]) >> 2);  /* 0x083A54 asr.w #$2, d5 */
    r->a[0] = 0xC056Cu;  /* 0x083A56 lea.l $c056c.l, a0 */
    /* 0x083A5C jsr $29b76.l */
    push_long(m, r, 0x83A62u);
    if (Gl_029B76(m, r) != 0) return -1;
    /* 0x083A62 rts */
    r->a[7] += 4u;
    return 0;
}
