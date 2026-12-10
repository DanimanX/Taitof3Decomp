/* ROM 0x083B0C: Initialize the projectile and render its first animation frame. */
#include "gl_auto.h"
#include <stdbool.h>
static uint32_t divide_signed(uint32_t dividend_bits, uint16_t divisor_bits)
{
    int64_t dividend = (int32_t)dividend_bits;
    int32_t divisor = (int16_t)divisor_bits;
    if (divisor == 0)
        return dividend_bits;
    int64_t quotient = dividend / divisor;
    if (quotient < INT16_MIN || quotient > INT16_MAX)
        return dividend_bits;
    return ((uint32_t)(uint16_t)(dividend % divisor) << 16) | (uint16_t)quotient;
}
static int local_009E4E(const f3mem_t *m, f3regs_t *r);
static int local_009E5E(const f3mem_t *m, f3regs_t *r);
static int local_03A8EA(const f3mem_t *m, f3regs_t *r);
static int local_083EAC(const f3mem_t *m, f3regs_t *r);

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

/* 0x083EAC (no capture reaches it yet, not counted). */
static int local_083EAC(const f3mem_t *m, f3regs_t *r)
{

    r->d[2] = rd32(m, r->a[4] + 0x30u);  /* 0x083EAC (no capture reaches it yet, not counted) move.l $30(a4), d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));  /* 0x083EB0 (no capture reaches it yet, not counted) move.b $38(a4), d0 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]));  /* 0x083EB4 (no capture reaches it yet, not counted) move.b d0, d6 */
    /* 0x083EB6 (no capture reaches it yet, not counted) jsr $9e5e.l */
    push_long(m, r, 0x83EBCu);
    if (local_009E5E(m, r) != 0) return -1;
    r->d[0] = r->d[0] << 6;  /* 0x083EBC (no capture reaches it yet, not counted) asl.l #$6, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);  /* 0x083EBE (no capture reaches it yet, not counted) swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)(r->d[2])) * (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x083EC0 (no capture reaches it yet, not counted) muls.w d2, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 4;  /* 0x083EC2 (no capture reaches it yet, not counted) asr.l #$4, d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x18u);  /* 0x083EC4 (no capture reaches it yet, not counted) sub.l $18(a4), d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 6;  /* 0x083EC8 (no capture reaches it yet, not counted) asr.l #$6, d0 */
    wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) + r->d[0]);  /* 0x083ECA (no capture reaches it yet, not counted) add.l d0, $18(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[6]));  /* 0x083ECE (no capture reaches it yet, not counted) move.b d6, d0 */
    /* 0x083ED0 (no capture reaches it yet, not counted) jsr $9e4e.l */
    push_long(m, r, 0x83ED6u);
    if (local_009E4E(m, r) != 0) return -1;
    r->d[0] = r->d[0] << 6;  /* 0x083ED6 (no capture reaches it yet, not counted) asl.l #$6, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);  /* 0x083ED8 (no capture reaches it yet, not counted) swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)(r->d[2])) * (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x083EDA (no capture reaches it yet, not counted) muls.w d2, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 4;  /* 0x083EDC (no capture reaches it yet, not counted) asr.l #$4, d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x1Cu);  /* 0x083EDE (no capture reaches it yet, not counted) sub.l $1c(a4), d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 6;  /* 0x083EE2 (no capture reaches it yet, not counted) asr.l #$6, d0 */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) + r->d[0]);  /* 0x083EE4 (no capture reaches it yet, not counted) add.l d0, $1c(a4) */
    r->d[0] = rd32(m, r->a[4] + 0x18u);  /* 0x083EE8 (no capture reaches it yet, not counted) move.l $18(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0x1Cu);  /* 0x083EEC (no capture reaches it yet, not counted) move.l $1c(a4), d1 */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[0]);  /* 0x083EF0 (no capture reaches it yet, not counted) add.l d0, $8(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);  /* 0x083EF4 (no capture reaches it yet, not counted) add.l d1, $c(a4) */
    /* 0x083EF8 (no capture reaches it yet, not counted) rts */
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

int Gl_083B0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t address;
    uint32_t left;
    uint32_t right;
    bool negative = false;
    bool carry = false;
    bool zero = false;

    /* 0x083B0C tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_083B18;  /* 0x083B10 bne.b $83b18 */
    /* 0x083B12 tst.b -$34ef(a5) */
    value = rd8(m, r->a[5] - 0x34EFu);
    zero = (uint8_t)(value) == 0u;
    if (!zero) goto pc_083B1C;  /* 0x083B16 bne.b $83b1c */
pc_083B18:
    wr16(m, r->a[4], 0u);  /* 0x083B18 clr.w (a4) */
    /* 0x083B1A rts */
    r->a[7] += 4u;
    return 0;
pc_083B1C:
    wr16(m, r->a[4] + 0x60u, 0u);  /* 0x083B1C clr.w $60(a4) */
    wr8(m, r->a[4] + 0x78u, 0u);  /* 0x083B20 sf.b $78(a4) */
    wr16(m, r->a[4] + 0x46u, (uint16_t)(0x1Eu));  /* 0x083B24 move.w #$1e, $46(a4) */
    wr16(m, r->a[4] + 0x7Cu, 0u);  /* 0x083B2A clr.w $7c(a4) */
    wr8(m, r->a[4] + 0x64u, (uint8_t)(0xF0u));  /* 0x083B2E move.b #$f0, $64(a4) */
    wr8(m, r->a[4] + 0x39u, 0u);  /* 0x083B34 sf.b $39(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x43u));  /* 0x083B38 move.b $43(a4), d0 */
    wr8(m, r->a[4] + 0x38u, (uint8_t)(r->d[0]));  /* 0x083B3C move.b d0, $38(a4) */
    wr32(m, r->a[4] + 0x30u, 0x200u);  /* 0x083B40 move.l #$200, $30(a4) */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]));  /* 0x083B48 move.b d0, d2 */
    /* 0x083B4A jsr $9e5e.l */
    push_long(m, r, 0x83B50u);
    if (local_009E5E(m, r) != 0) return -1;
    r->d[0] = (int32_t)(r->d[0]) >> 5;  /* 0x083B50 asr.l #$5, d0 */
    wr32(m, r->a[4] + 0x18u, r->d[0]);  /* 0x083B52 move.l d0, $18(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[2]));  /* 0x083B56 move.b d2, d0 */
    /* 0x083B58 jsr $9e4e.l */
    push_long(m, r, 0x83B5Eu);
    if (local_009E4E(m, r) != 0) return -1;
    r->d[0] = (int32_t)(r->d[0]) >> 5;  /* 0x083B5E asr.l #$5, d0 */
    wr32(m, r->a[4] + 0x1Cu, r->d[0]);  /* 0x083B60 move.l d0, $1c(a4) */
    wr32(m, r->a[4] + 0x70u, r->d[0]);  /* 0x083B64 move.l d0, $70(a4) */
    wr8(m, r->a[4] + 0x64u, (uint8_t)(0xDCu));  /* 0x083B68 move.b #$dc, $64(a4) */
    r->d[0] = rd32(m, r->a[4] + 0x8u);  /* 0x083B6E move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);  /* 0x083B72 move.l $c(a4), d1 */
    r->d[0] = (int32_t)(r->d[0]) >> 8;  /* 0x083B76 asr.l #$8, d0 */
    r->d[1] = (int32_t)(r->d[1]) >> 8;  /* 0x083B78 asr.l #$8, d1 */
    wr16(m, r->a[4] + 0x66u, (uint16_t)(r->d[0]));  /* 0x083B7A move.w d0, $66(a4) */
    wr16(m, r->a[4] + 0x68u, (uint16_t)(r->d[1]));  /* 0x083B7E move.w d1, $68(a4) */
    wr16(m, r->a[4] + 0x6Au, (uint16_t)(r->d[0]));  /* 0x083B82 move.w d0, $6a(a4) */
    wr16(m, r->a[4] + 0x6Cu, (uint16_t)(r->d[1]));  /* 0x083B86 move.w d1, $6c(a4) */
    wr32(m, r->a[4] + 0x4u, 0x83B92u);  /* 0x083B8A move.l #$83b92, $4(a4) */
    wr8(m, r->a[4] + 0x64u, rd8(m, r->a[4] + 0x64u) - (uint8_t)(0x8u));  /* 0x083B92 subq.b #$8, $64(a4) */
    /* 0x083B96 cmpi.b #$1c, $64(a4) */
    right = (uint8_t)(0x1Cu);
    left = rd8(m, r->a[4] + 0x64u);
    value = (uint8_t)(left - right);
    zero = (uint8_t)(value) == 0u;
    if (!zero) goto pc_083EFA;  /* 0x083B9C bne.w $83efa */
    wr32(m, r->a[4] + 0x4u, 0x83BCAu);  /* 0x083BA0 (no capture reaches it yet, not counted) move.l #$83bca, $4(a4) */
    goto pc_083BCA;  /* 0x083BA8 (no capture reaches it yet, not counted) bra.b $83bca */
pc_083BCA:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x7Cu));  /* 0x083BCA (no capture reaches it yet, not counted) move.b $7c(a4), d0 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]));  /* 0x083BCE (no capture reaches it yet, not counted) move.b d0, d3 */
    /* 0x083BD0 (no capture reaches it yet, not counted) jsr $9e5e.l */
    push_long(m, r, 0x83BD6u);
    if (local_009E5E(m, r) != 0) return -1;
    r->d[1] = r->d[0];  /* 0x083BD6 (no capture reaches it yet, not counted) move.l d0, d1 */
    r->d[0] = (int32_t)(r->d[0]) >> 2;  /* 0x083BD8 (no capture reaches it yet, not counted) asr.l #$2, d0 */
    r->d[0] = r->d[0] + 0x1000u;  /* 0x083BDA (no capture reaches it yet, not counted) addi.l #$1000, d0 */
    r->d[0] = r->d[0] - 0x100u;  /* 0x083BE0 (no capture reaches it yet, not counted) subi.l #$100, d0 */
    /* 0x083BE6 (no capture reaches it yet, not counted) move.l d0, $10(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0x10u, value);
    negative = (int32_t)(value) < 0;
    if (!negative) goto pc_083C26;  /* 0x083BEA (no capture reaches it yet, not counted) bpl.b $83c26 */
    wr32(m, r->a[4] + 0x10u, 0u);  /* 0x083BEC (no capture reaches it yet, not counted) clr.l $10(a4) */
    r->d[0] = set_word(r->d[0], (uint16_t)(0x80u));  /* 0x083BF0 (no capture reaches it yet, not counted) move.w #$80, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]) - rd8(m, r->a[4] + 0x38u));  /* 0x083BF4 (no capture reaches it yet, not counted) sub.b $38(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]) + (uint8_t)(0x80u));  /* 0x083BF8 (no capture reaches it yet, not counted) addi.b #$80, d0 */
    wr8(m, r->a[4] + 0x38u, (uint8_t)(r->d[0]));  /* 0x083BFC (no capture reaches it yet, not counted) move.b d0, $38(a4) */
    /* 0x083C00 (no capture reaches it yet, not counted) tst.b $40(a4) */
    value = rd8(m, r->a[4] + 0x40u);
    negative = (int8_t)(value) < 0;
    if (!negative) goto pc_083C4A;  /* 0x083C04 (no capture reaches it yet, not counted) bpl.w $83c4a */
    wr32(m, r->a[4] + 0x4u, 0x83C7Au);  /* 0x083C08 (no capture reaches it yet, not counted) move.l #$83c7a, $4(a4) */
    wr16(m, r->a[4] + 0x62u, (uint16_t)(0x18u));  /* 0x083C10 (no capture reaches it yet, not counted) move.w #$18, $62(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x42u));  /* 0x083C16 (no capture reaches it yet, not counted) move.w $42(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) & (uint16_t)(0xFFu));  /* 0x083C1A (no capture reaches it yet, not counted) andi.w #$ff, d0 */
    wr16(m, r->a[4] + 0x62u, rd16(m, r->a[4] + 0x62u) + (uint16_t)(r->d[0]));  /* 0x083C1E (no capture reaches it yet, not counted) add.w d0, $62(a4) */
    goto pc_083C7A;  /* 0x083C22 (no capture reaches it yet, not counted) jmp $83c7a(pc) */
pc_083C26:
    r->d[1] = (int32_t)(r->d[1]) >> 8;  /* 0x083C26 (no capture reaches it yet, not counted) asr.l #$8, d1 */
    r->d[0] = rd32(m, r->a[4] + 0x70u);  /* 0x083C28 (no capture reaches it yet, not counted) move.l $70(a4), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)(r->d[1])) * (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x083C2C (no capture reaches it yet, not counted) muls.w d1, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 6;  /* 0x083C2E (no capture reaches it yet, not counted) asr.l #$6, d0 */
    wr32(m, r->a[4] + 0x1Cu, r->d[0]);  /* 0x083C30 (no capture reaches it yet, not counted) move.l d0, $1c(a4) */
    wr8(m, r->a[4] + 0x7Cu, rd8(m, r->a[4] + 0x7Cu) + (uint8_t)(0x2u));  /* 0x083C34 (no capture reaches it yet, not counted) addq.b #$2, $7c(a4) */
    /* 0x083C38 (no capture reaches it yet, not counted) movem.l $18(a4), d0-d1 */
    address = r->a[4] + 0x18u;
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[0]);  /* 0x083C3E (no capture reaches it yet, not counted) add.l d0, $8(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);  /* 0x083C42 (no capture reaches it yet, not counted) add.l d1, $c(a4) */
    goto pc_083E48;  /* 0x083C46 (no capture reaches it yet, not counted) jmp $83e48(pc) */
pc_083C4A:
    wr32(m, r->a[4] + 0x4u, 0x83CD6u);  /* 0x083C4A (no capture reaches it yet, not counted) move.l #$83cd6, $4(a4) */
    wr16(m, r->a[4] + 0x62u, (uint16_t)(0x18u));  /* 0x083C52 (no capture reaches it yet, not counted) move.w #$18, $62(a4) */
    r->d[0] = 0u;  /* 0x083C58 (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5CF0u));  /* 0x083C5A (no capture reaches it yet, not counted) move.w -$5cf0(a5), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] << 3);  /* 0x083C5E (no capture reaches it yet, not counted) asl.w #$3, d0 */
    r->d[0] = r->d[0] + 0x400u;  /* 0x083C60 (no capture reaches it yet, not counted) addi.l #$400, d0 */
    wr32(m, r->a[4] + 0x30u, r->d[0]);  /* 0x083C66 (no capture reaches it yet, not counted) move.l d0, $30(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7F08u));  /* 0x083C6A (no capture reaches it yet, not counted) move.w -$7f08(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) & (uint16_t)(0x7u));  /* 0x083C6E (no capture reaches it yet, not counted) andi.w #$7, d0 */
    wr16(m, r->a[4] + 0x62u, rd16(m, r->a[4] + 0x62u) + (uint16_t)(r->d[0]));  /* 0x083C72 (no capture reaches it yet, not counted) add.w d0, $62(a4) */
    goto pc_083CD6;  /* 0x083C76 (no capture reaches it yet, not counted) jmp $83cd6(pc) */
pc_083C7A:
    /* 0x083C7A (no capture reaches it yet, not counted) subq.w #$1, $62(a4) */
    right = (uint16_t)(0x1u);
    left = rd16(m, r->a[4] + 0x62u);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x62u, value);
    negative = (int16_t)(value) < 0;
    if (!negative) goto pc_083CC8;  /* 0x083C7E (no capture reaches it yet, not counted) bpl.b $83cc8 */
    /* 0x083C80 (no capture reaches it yet, not counted) jsr $3a8ea.l */
    push_long(m, r, 0x83C86u);
    if (local_03A8EA(m, r) != 0) return -1;
    /* 0x083C86 (no capture reaches it yet, not counted) movem.l $8(a4), d0-d1 */
    address = r->a[4] + 0x8u;
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    /* 0x083C8C (no capture reaches it yet, not counted) movem.l $8(a1), d2-d3 */
    address = r->a[1] + 0x8u;
    r->d[2] = rd32(m, address);
    r->d[3] = rd32(m, address + 0x4u);
    /* 0x083C92 (no capture reaches it yet, not counted) jsr $afa4.l */
    push_long(m, r, 0x83C98u);
    if (Gl_00AFA4(m, r) != 0) return -1;
    wr8(m, r->a[4] + 0x38u, (uint8_t)(r->d[0]));  /* 0x083C98 (no capture reaches it yet, not counted) move.b d0, $38(a4) */
    r->d[0] = 0u;  /* 0x083C9C (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5CF0u));  /* 0x083C9E (no capture reaches it yet, not counted) move.w -$5cf0(a5), d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[0]));  /* 0x083CA2 (no capture reaches it yet, not counted) move.w d0, d1 */
    r->d[0] = set_word(r->d[0], r->d[0] << 3);  /* 0x083CA4 (no capture reaches it yet, not counted) asl.w #$3, d0 */
    r->d[0] = r->d[0] + 0x580u;  /* 0x083CA6 (no capture reaches it yet, not counted) addi.l #$580, d0 */
    wr32(m, r->a[4] + 0x30u, r->d[0]);  /* 0x083CAC (no capture reaches it yet, not counted) move.l d0, $30(a4) */
    wr32(m, r->a[4] + 0x4u, 0x83D42u);  /* 0x083CB0 (no capture reaches it yet, not counted) move.l #$83d42, $4(a4) */
    wr16(m, r->a[4] + 0x62u, (uint16_t)(0x20u));  /* 0x083CB8 (no capture reaches it yet, not counted) move.w #$20, $62(a4) */
    r->d[1] = set_word(r->d[1], (int16_t)(r->d[1]) >> 1);  /* 0x083CBE (no capture reaches it yet, not counted) asr.w #$1, d1 */
    wr16(m, r->a[4] + 0x62u, rd16(m, r->a[4] + 0x62u) + (uint16_t)(r->d[1]));  /* 0x083CC0 (no capture reaches it yet, not counted) add.w d1, $62(a4) */
    goto pc_083D42;  /* 0x083CC4 (no capture reaches it yet, not counted) jmp $83d42(pc) */
pc_083CC8:
    /* 0x083CC8 (no capture reaches it yet, not counted) tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    if (zero) goto pc_083CD2;  /* 0x083CCC (no capture reaches it yet, not counted) beq.b $83cd2 */
    wr16(m, r->a[4], 0u);  /* 0x083CCE (no capture reaches it yet, not counted) clr.w (a4) */
    /* 0x083CD0 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_083CD2:
    goto pc_083D5E;  /* 0x083CD2 (no capture reaches it yet, not counted) jmp $83d5e(pc) */
pc_083CD6:
    /* 0x083CD6 (no capture reaches it yet, not counted) tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    if (zero) goto pc_083CE0;  /* 0x083CDA (no capture reaches it yet, not counted) beq.b $83ce0 */
    wr16(m, r->a[4], 0u);  /* 0x083CDC (no capture reaches it yet, not counted) clr.w (a4) */
    /* 0x083CDE (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_083CE0:
    /* 0x083CE0 (no capture reaches it yet, not counted) subq.w #$1, $62(a4) */
    right = (uint16_t)(0x1u);
    left = rd16(m, r->a[4] + 0x62u);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x62u, value);
    negative = (int16_t)(value) < 0;
    if (!negative) goto pc_083D28;  /* 0x083CE4 (no capture reaches it yet, not counted) bpl.b $83d28 */
    wr32(m, r->a[4] + 0x4u, 0x83D42u);  /* 0x083CE6 (no capture reaches it yet, not counted) move.l #$83d42, $4(a4) */
    wr16(m, r->a[4] + 0x62u, (uint16_t)(0x40u));  /* 0x083CEE (no capture reaches it yet, not counted) move.w #$40, $62(a4) */
    /* 0x083CF4 (no capture reaches it yet, not counted) jsr $3a8ea.l */
    push_long(m, r, 0x83CFAu);
    if (local_03A8EA(m, r) != 0) return -1;
    /* 0x083CFA (no capture reaches it yet, not counted) movem.l $8(a4), d0-d1 */
    address = r->a[4] + 0x8u;
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    /* 0x083D00 (no capture reaches it yet, not counted) movem.l $8(a1), d2-d3 */
    address = r->a[1] + 0x8u;
    r->d[2] = rd32(m, address);
    r->d[3] = rd32(m, address + 0x4u);
    /* 0x083D06 (no capture reaches it yet, not counted) jsr $afa4.l */
    push_long(m, r, 0x83D0Cu);
    if (Gl_00AFA4(m, r) != 0) return -1;
    wr8(m, r->a[4] + 0x7Au, (uint8_t)(r->d[0]));  /* 0x083D0C (no capture reaches it yet, not counted) move.b d0, $7a(a4) */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]));  /* 0x083D10 (no capture reaches it yet, not counted) move.b d0, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x1000u));  /* 0x083D12 (no capture reaches it yet, not counted) move.w #$1000, d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x38u));  /* 0x083D16 (no capture reaches it yet, not counted) move.w $38(a4), d0 */
    /* 0x083D1A (no capture reaches it yet, not counted) jsr $3a982.l */
    push_long(m, r, 0x83D20u);
    if (Gl_03A982(m, r) != 0) return -1;
    wr16(m, r->a[4] + 0x38u, (uint16_t)(r->d[0]));  /* 0x083D20 (no capture reaches it yet, not counted) move.w d0, $38(a4) */
    goto pc_083D42;  /* 0x083D24 (no capture reaches it yet, not counted) jmp $83d42(pc) */
pc_083D28:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x38u));  /* 0x083D28 (no capture reaches it yet, not counted) move.w $38(a4), d0 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(0xC0u));  /* 0x083D2C (no capture reaches it yet, not counted) move.b #$c0, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x400u));  /* 0x083D30 (no capture reaches it yet, not counted) move.w #$400, d1 */
    /* 0x083D34 (no capture reaches it yet, not counted) jsr $3a982.l */
    push_long(m, r, 0x83D3Au);
    if (Gl_03A982(m, r) != 0) return -1;
    wr16(m, r->a[4] + 0x38u, (uint16_t)(r->d[0]));  /* 0x083D3A (no capture reaches it yet, not counted) move.w d0, $38(a4) */
    goto pc_083DC2;  /* 0x083D3E (no capture reaches it yet, not counted) jmp $83dc2(pc) */
pc_083D42:
    /* 0x083D42 (no capture reaches it yet, not counted) tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    if (zero) goto pc_083D4C;  /* 0x083D46 (no capture reaches it yet, not counted) beq.b $83d4c */
    wr16(m, r->a[4], 0u);  /* 0x083D48 (no capture reaches it yet, not counted) clr.w (a4) */
    /* 0x083D4A (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_083D4C:
    /* 0x083D4C (no capture reaches it yet, not counted) subq.w #$1, $62(a4) */
    right = (uint16_t)(0x1u);
    left = rd16(m, r->a[4] + 0x62u);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x62u, value);
    negative = (int16_t)(value) < 0;
    if (!negative) goto pc_083D5E;  /* 0x083D50 (no capture reaches it yet, not counted) bpl.b $83d5e */
    wr32(m, r->a[4] + 0x4u, 0x83DC2u);  /* 0x083D52 (no capture reaches it yet, not counted) move.l #$83dc2, $4(a4) */
    goto pc_083DC2;  /* 0x083D5A (no capture reaches it yet, not counted) jmp $83dc2(pc) */
pc_083D5E:
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x7Au));  /* 0x083D5E (no capture reaches it yet, not counted) move.b $7a(a4), d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x100u));  /* 0x083D62 (no capture reaches it yet, not counted) move.w #$100, d1 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[5] - 0x5CF0u));  /* 0x083D66 (no capture reaches it yet, not counted) move.w -$5cf0(a5), d3 */
    r->d[3] = set_word(r->d[3], r->d[3] << 3);  /* 0x083D6A (no capture reaches it yet, not counted) asl.w #$3, d3 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(r->d[3]));  /* 0x083D6C (no capture reaches it yet, not counted) add.w d3, d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x38u));  /* 0x083D6E (no capture reaches it yet, not counted) move.w $38(a4), d0 */
    /* 0x083D72 (no capture reaches it yet, not counted) jsr $3a982.l */
    push_long(m, r, 0x83D78u);
    if (Gl_03A982(m, r) != 0) return -1;
    wr16(m, r->a[4] + 0x38u, (uint16_t)(r->d[0]));  /* 0x083D78 (no capture reaches it yet, not counted) move.w d0, $38(a4) */
    goto pc_083DC2;  /* 0x083D7C (no capture reaches it yet, not counted) jmp $83dc2(pc) */
pc_083DC2:
    /* 0x083DC2 (no capture reaches it yet, not counted) tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    if (zero) goto pc_083DCC;  /* 0x083DC6 (no capture reaches it yet, not counted) beq.b $83dcc */
    wr16(m, r->a[4], 0u);  /* 0x083DC8 (no capture reaches it yet, not counted) clr.w (a4) */
    /* 0x083DCA (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_083DCC:
    /* 0x083DCC (no capture reaches it yet, not counted) jsr $83eac(pc) */
    push_long(m, r, 0x83DD0u);
    if (local_083EAC(m, r) != 0) return -1;
    r->d[2] = rd32(m, r->a[4] + 0x8u);  /* 0x083DD0 (no capture reaches it yet, not counted) move.l $8(a4), d2 */
    r->d[4] = rd32(m, r->a[4] + 0xCu);  /* 0x083DD4 (no capture reaches it yet, not counted) move.l $c(a4), d4 */
    r->d[3] = r->d[2];  /* 0x083DD8 (no capture reaches it yet, not counted) move.l d2, d3 */
    r->d[5] = r->d[4];  /* 0x083DDA (no capture reaches it yet, not counted) move.l d4, d5 */
    r->d[2] = r->d[2] - 0xC00u;  /* 0x083DDC (no capture reaches it yet, not counted) subi.l #$c00, d2 */
    r->d[3] = r->d[3] + 0xC00u;  /* 0x083DE2 (no capture reaches it yet, not counted) addi.l #$c00, d3 */
    r->d[4] = r->d[4] - 0xC00u;  /* 0x083DE8 (no capture reaches it yet, not counted) subi.l #$c00, d4 */
    r->d[5] = r->d[5] + 0xC00u;  /* 0x083DEE (no capture reaches it yet, not counted) addi.l #$c00, d5 */
    /* 0x083DF4 (no capture reaches it yet, not counted) jsr $25930.l */
    push_long(m, r, 0x83DFAu);
    if (Gl_025930(m, r) != 0) return -1;
    r->d[0] = rd32(m, r->a[4] + 0x8u);  /* 0x083DFA (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);  /* 0x083DFE (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));  /* 0x083E02 (no capture reaches it yet, not counted) move.w $46(a4), d3 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x60u));  /* 0x083E06 (no capture reaches it yet, not counted) move.w $60(a4), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5]) & (uint16_t)(0x1u));  /* 0x083E0A (no capture reaches it yet, not counted) andi.w #$1, d5 */
    r->a[0] = 0xC374Au;  /* 0x083E0E (no capture reaches it yet, not counted) lea.l $c374a.l, a0 */
    /* 0x083E14 (no capture reaches it yet, not counted) jsr $2d844.l */
    push_long(m, r, 0x83E1Au);
    if (Gl_02D844(m, r) != 0) return -1;
    wr16(m, r->a[4] + 0x24u, (uint16_t)(r->d[0]));  /* 0x083E1A (no capture reaches it yet, not counted) move.w d0, $24(a4) */
    wr16(m, r->a[4] + 0x26u, (uint16_t)(r->d[1]));  /* 0x083E1E (no capture reaches it yet, not counted) move.w d1, $26(a4) */
    wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) + (uint16_t)(0x1u));  /* 0x083E22 (no capture reaches it yet, not counted) addq.w #$1, $60(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));  /* 0x083E26 (no capture reaches it yet, not counted) move.w $24(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));  /* 0x083E2A (no capture reaches it yet, not counted) move.w $26(a4), d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) + (uint16_t)(0x88u));  /* 0x083E2E (no capture reaches it yet, not counted) addi.w #$88, d0 */
    /* 0x083E32 (no capture reaches it yet, not counted) cmpi.w #$110, d0 */
    right = (uint16_t)(0x110u);
    left = (uint16_t)(r->d[0]);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    carry = left < right;
    if (!carry && !zero) goto pc_083E44;  /* 0x083E36 (no capture reaches it yet, not counted) bhi.b $83e44 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(0xB8u));  /* 0x083E38 (no capture reaches it yet, not counted) addi.w #$b8, d1 */
    /* 0x083E3C (no capture reaches it yet, not counted) cmpi.w #$170, d1 */
    right = (uint16_t)(0x170u);
    left = (uint16_t)(r->d[1]);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    carry = left < right;
    if (!carry && !zero) goto pc_083E44;  /* 0x083E40 (no capture reaches it yet, not counted) bhi.b $83e44 */
    /* 0x083E42 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_083E44:
    wr16(m, r->a[4], 0u);  /* 0x083E44 (no capture reaches it yet, not counted) clr.w (a4) */
    /* 0x083E46 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_083E48:
    /* 0x083E48 (no capture reaches it yet, not counted) tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    if (zero) goto pc_083E52;  /* 0x083E4C (no capture reaches it yet, not counted) beq.b $83e52 */
    wr16(m, r->a[4], 0u);  /* 0x083E4E (no capture reaches it yet, not counted) clr.w (a4) */
    /* 0x083E50 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_083E52:
    r->d[0] = rd32(m, r->a[4] + 0x8u);  /* 0x083E52 (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);  /* 0x083E56 (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);  /* 0x083E5A (no capture reaches it yet, not counted) move.l $10(a4), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));  /* 0x083E5E (no capture reaches it yet, not counted) move.w $46(a4), d3 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x60u));  /* 0x083E62 (no capture reaches it yet, not counted) move.w $60(a4), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5]) & (uint16_t)(0x1u));  /* 0x083E66 (no capture reaches it yet, not counted) andi.w #$1, d5 */
    r->a[0] = 0xC374Au;  /* 0x083E6A (no capture reaches it yet, not counted) lea.l $c374a.l, a0 */
    /* 0x083E70 (no capture reaches it yet, not counted) jsr $29bd8.l */
    push_long(m, r, 0x83E76u);
    if (Gl_029BD8(m, r) != 0) return -1;
    wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) + (uint16_t)(0x1u));  /* 0x083E76 (no capture reaches it yet, not counted) addq.w #$1, $60(a4) */
    /* 0x083E7A (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_083EFA:
    /* 0x083EFA tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_083E44;  /* 0x083EFE bne.w $83e44 */
    r->d[4] = 0u;  /* 0x083F02 moveq #$0, d4 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);  /* 0x083F04 move.l $10(a4), d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 8;  /* 0x083F08 asr.l #$8, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2]) + (uint16_t)(0x100u));  /* 0x083F0A addi.w #$100, d2 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);  /* 0x083F0E move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);  /* 0x083F12 move.l $c(a4), d1 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);  /* 0x083F16 sub.l -$2968(a5), d0 */
    r->d[0] = divide_signed(r->d[0], (uint16_t)(r->d[2]));  /* 0x083F1A divs.w d2, d0 */
    r->d[1] = divide_signed(r->d[1], (uint16_t)(r->d[2]));  /* 0x083F1C divs.w d2, d1 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));  /* 0x083F1E move.w $46(a4), d3 */
    r->d[4] = 0u;  /* 0x083F22 moveq #$0, d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x64u));  /* 0x083F24 move.b $64(a4), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x60u));  /* 0x083F28 move.w $60(a4), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5]) & (uint16_t)(0x1u));  /* 0x083F2C andi.w #$1, d5 */
    r->a[0] = 0xC374Au;  /* 0x083F30 lea.l $c374a.l, a0 */
    /* 0x083F36 jsr $2edcc.l */
    push_long(m, r, 0x83F3Cu);
    if (Gl_02EDCC(m, r) != 0) return -1;
    wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) + (uint16_t)(0x1u));  /* 0x083F3C addq.w #$1, $60(a4) */
    /* 0x083F40 rts */
    r->a[7] += 4u;
    return 0;
}
