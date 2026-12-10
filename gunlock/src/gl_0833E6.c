/* ROM 0x0833E6: Build the damaged-section mask and dispatch the corresponding effect. */
#include "gl_auto.h"
#include <stdbool.h>
static int local_009E4E(const f3mem_t *m, f3regs_t *r);
static int local_009E5E(const f3mem_t *m, f3regs_t *r);
static int local_03C830(const f3mem_t *m, f3regs_t *r);

/* 0x03C830 (no capture reaches it yet, not counted). */
static int local_03C830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    bool zero = false;

    /* 0x03C830 (no capture reaches it yet, not counted) jsr $3c61c(pc) */
    push_long(m, r, 0x3C834u);
    if (Gl_03C61C(m, r) != 0) return -1;
    if (r->a[1] == 0u) {
        r->a[7] += 4u;
        return 0;
    }
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4]) & (uint16_t)(0x3u));  /* 0x03C834 (no capture reaches it yet, not counted) andi.w #$3, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] << 4);  /* 0x03C838 (no capture reaches it yet, not counted) lsl.w #$4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4]) + rd16(m, r->a[5] - 0x5CF0u));  /* 0x03C83A (no capture reaches it yet, not counted) add.w -$5cf0(a5), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, 0x3C59Cu + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u));  /* 0x03C83E (no capture reaches it yet, not counted) move.w $fd5c(a16, d4.w * 2), d4 */
    /* 0x03C844 (no capture reaches it yet, not counted) tst.b -$34ef(a5) */
    value = rd8(m, r->a[5] - 0x34EFu);
    zero = (uint8_t)(value) == 0u;
    if (zero) goto pc_03C87A;  /* 0x03C848 (no capture reaches it yet, not counted) beq.w $3c87a */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[5]));  /* 0x03C84C (no capture reaches it yet, not counted) move.b d5, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]));  /* 0x03C84E (no capture reaches it yet, not counted) move.b d0, d1 */
    /* 0x03C850 (no capture reaches it yet, not counted) jsr $9e5e.l */
    push_long(m, r, 0x3C856u);
    if (local_009E5E(m, r) != 0) return -1;
    r->d[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)(r->d[4])) * (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x03C856 (no capture reaches it yet, not counted) muls.w d4, d0 */
    r->d[0] = r->d[0] << 6;  /* 0x03C858 (no capture reaches it yet, not counted) asl.l #$6, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);  /* 0x03C85A (no capture reaches it yet, not counted) swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x03C85C (no capture reaches it yet, not counted) ext.l d0 */
    wr32(m, r->a[1] + 0x14u, r->d[0]);  /* 0x03C85E (no capture reaches it yet, not counted) move.l d0, $14(a1) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[1]));  /* 0x03C862 (no capture reaches it yet, not counted) move.b d1, d0 */
    /* 0x03C864 (no capture reaches it yet, not counted) jsr $9e4e.l */
    push_long(m, r, 0x3C86Au);
    if (local_009E4E(m, r) != 0) return -1;
    r->d[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)(r->d[4])) * (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x03C86A (no capture reaches it yet, not counted) muls.w d4, d0 */
    r->d[0] = r->d[0] << 6;  /* 0x03C86C (no capture reaches it yet, not counted) asl.l #$6, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);  /* 0x03C86E (no capture reaches it yet, not counted) swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x03C870 (no capture reaches it yet, not counted) ext.l d0 */
    wr32(m, r->a[1] + 0x18u, r->d[0]);  /* 0x03C872 (no capture reaches it yet, not counted) move.l d0, $18(a1) */
    /* 0x03C876 (no capture reaches it yet, not counted) tst.l a1 */
    /* 0x03C878 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_03C87A:
    wr32(m, r->a[1], 0xFFFFFFFFu);  /* 0x03C87A (no capture reaches it yet, not counted) move.l #$ffffffff, (a1) */
    r->a[1] = r->a[1] - r->a[1];  /* 0x03C880 (no capture reaches it yet, not counted) suba.l a1, a1 */
    /* 0x03C882 (no capture reaches it yet, not counted) tst.l a1 */
    /* 0x03C884 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x009E5E (no capture reaches it yet, not counted). */
static int local_009E5E(const f3mem_t *m, f3regs_t *r)
{

    r->a[0] = 0x9F76u;  /* 0x009E5E (no capture reaches it yet, not counted) lea.l $9f76(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) & (uint16_t)(0xFFu));  /* 0x009E62 (no capture reaches it yet, not counted) andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));  /* 0x009E66 (no capture reaches it yet, not counted) move.w (a0, d0.w * 2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x009E6A (no capture reaches it yet, not counted) ext.l d0 */
    /* 0x009E6C (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x009E4E (no capture reaches it yet, not counted). */
static int local_009E4E(const f3mem_t *m, f3regs_t *r)
{

    r->a[0] = 0x9EF6u;  /* 0x009E4E (no capture reaches it yet, not counted) lea.l $9ef6(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) & (uint16_t)(0xFFu));  /* 0x009E52 (no capture reaches it yet, not counted) andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));  /* 0x009E56 (no capture reaches it yet, not counted) move.w (a0, d0.w * 2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x009E5A (no capture reaches it yet, not counted) ext.l d0 */
    /* 0x009E5C (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_0833E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t address;
    uint32_t left;
    uint32_t right;
    uint32_t bit;
    bool negative = false;
    bool zero = false;

    wr16(m, r->a[4] + 0xE8u, 0u);  /* 0x0833E6 clr.w $e8(a4) */
    /* 0x0833EA cmpi.w #$3, $6c(a4) */
    right = (uint16_t)(0x3u);
    left = rd16(m, r->a[4] + 0x6Cu);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_0833F8;  /* 0x0833F0 bne.b $833f8 */
    /* 0x0833F2 (no capture reaches it yet, not counted) bset.b #$0, $e9(a4) */
    bit = 1u << (0u & 7u);
    value = rd8(m, r->a[4] + 0xE9u);
    wr8(m, r->a[4] + 0xE9u, value | bit);
pc_0833F8:
    /* 0x0833F8 cmpi.w #$3, $6e(a4) */
    right = (uint16_t)(0x3u);
    left = rd16(m, r->a[4] + 0x6Eu);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_083406;  /* 0x0833FE bne.b $83406 */
    /* 0x083400 bset.b #$1, $e9(a4) */
    bit = 1u << (0x1u & 7u);
    value = rd8(m, r->a[4] + 0xE9u);
    wr8(m, r->a[4] + 0xE9u, value | bit);
pc_083406:
    /* 0x083406 cmpi.w #$4, $6c(a4) */
    right = (uint16_t)(0x4u);
    left = rd16(m, r->a[4] + 0x6Cu);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_083414;  /* 0x08340C bne.b $83414 */
    /* 0x08340E (no capture reaches it yet, not counted) bset.b #$0, $e8(a4) */
    bit = 1u << (0u & 7u);
    value = rd8(m, r->a[4] + 0xE8u);
    wr8(m, r->a[4] + 0xE8u, value | bit);
pc_083414:
    /* 0x083414 cmpi.w #$4, $6e(a4) */
    right = (uint16_t)(0x4u);
    left = rd16(m, r->a[4] + 0x6Eu);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_083422;  /* 0x08341A bne.b $83422 */
    /* 0x08341C (no capture reaches it yet, not counted) bset.b #$1, $e8(a4) */
    bit = 1u << (0x1u & 7u);
    value = rd8(m, r->a[4] + 0xE8u);
    wr8(m, r->a[4] + 0xE8u, value | bit);
pc_083422:
    /* 0x083422 tst.w $e8(a4) */
    value = rd16(m, r->a[4] + 0xE8u);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_08342A;  /* 0x083426 bne.b $8342a */
    /* 0x083428 rts */
    r->a[7] += 4u;
    return 0;
pc_08342A:
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x34EFu));  /* 0x08342A move.b -$34ef(a5), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5]) & (uint16_t)(0x3u));  /* 0x08342E andi.w #$3, d5 */
    r->d[5] = set_word(r->d[5], rd16(m, 0x8343Cu + (uint32_t)(int32_t)(int16_t)r->d[5] * 2u));  /* 0x083432 move.w $8343c(pc, d5.w), d5 */
    /* 0x083436 nop */
    /* 0x083438 jmp $8343c(pc, d5.w) */
    switch ((int16_t)r->d[5]) {
    case 202: goto pc_083506;
    case 8: goto pc_083444;
    case 32: goto pc_08345C;
    case 204: goto pc_083508;
    default: return -1;
    }
pc_083444:
    r->d[2] = rd32(m, r->a[5] - 0x34E4u);  /* 0x083444 move.l -$34e4(a5), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[5] - 0x34C6u));  /* 0x083448 move.w -$34c6(a5), d3 */
    /* 0x08344C tst.w -$34ec(a5) */
    value = rd16(m, r->a[5] - 0x34ECu);
    zero = (uint16_t)(value) == 0u;
    if (zero) goto pc_083472;  /* 0x083450 beq.b $83472 */
    r->d[2] = rd32(m, r->a[5] - 0x33E4u);  /* 0x083452 (no capture reaches it yet, not counted) move.l -$33e4(a5), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[5] - 0x33C6u));  /* 0x083456 (no capture reaches it yet, not counted) move.w -$33c6(a5), d3 */
    goto pc_083472;  /* 0x08345A (no capture reaches it yet, not counted) bra.b $83472 */
pc_08345C:
    r->d[2] = rd32(m, r->a[5] - 0x34E4u);  /* 0x08345C (no capture reaches it yet, not counted) move.l -$34e4(a5), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[5] - 0x34C6u));  /* 0x083460 (no capture reaches it yet, not counted) move.w -$34c6(a5), d3 */
    /* 0x083464 (no capture reaches it yet, not counted) tst.w -$34ec(a5) */
    value = rd16(m, r->a[5] - 0x34ECu);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_083472;  /* 0x083468 (no capture reaches it yet, not counted) bne.b $83472 */
    r->d[2] = rd32(m, r->a[5] - 0x33E4u);  /* 0x08346A (no capture reaches it yet, not counted) move.l -$33e4(a5), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[5] - 0x33C6u));  /* 0x08346E (no capture reaches it yet, not counted) move.w -$33c6(a5), d3 */
pc_083472:
    /* 0x083472 cmpi.w #$8, d3 */
    right = (uint16_t)(0x8u);
    left = (uint16_t)(r->d[3]);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    if (negative) goto pc_083506;  /* 0x083476 bmi.w $83506 */
pc_08347A:
    /* 0x08347A tst.b $e9(a4) */
    value = rd8(m, r->a[4] + 0xE9u);
    zero = (uint8_t)(value) == 0u;
    if (zero) goto pc_083506;  /* 0x08347E beq.w $83506 */
    /* 0x083482 cmpi.w #$a, $a4(a4) */
    right = (uint16_t)(0xAu);
    left = rd16(m, r->a[4] + 0xA4u);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    if (!negative) goto pc_08352A;  /* 0x083488 bpl.w $8352a */
    wr16(m, r->a[4] + 0xA4u, rd16(m, r->a[4] + 0xA4u) + (uint16_t)(0x1u));  /* 0x08348C addq.w #$1, $a4(a4) */
    /* 0x083490 rts */
    r->a[7] += 4u;
    return 0;
pc_083506:
    /* 0x083506 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_083508:
    r->d[2] = rd32(m, r->a[5] - 0x34E4u);  /* 0x083508 (no capture reaches it yet, not counted) move.l -$34e4(a5), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[5] - 0x34C6u));  /* 0x08350C (no capture reaches it yet, not counted) move.w -$34c6(a5), d3 */
    /* 0x083510 (no capture reaches it yet, not counted) cmpi.w #$8, d3 */
    right = (uint16_t)(0x8u);
    left = (uint16_t)(r->d[3]);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    if (!negative) goto pc_08347A;  /* 0x083514 (no capture reaches it yet, not counted) bpl.w $8347a */
    r->d[2] = rd32(m, r->a[5] - 0x33E4u);  /* 0x083518 (no capture reaches it yet, not counted) move.l -$33e4(a5), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[5] - 0x33C6u));  /* 0x08351C (no capture reaches it yet, not counted) move.w -$33c6(a5), d3 */
    /* 0x083520 (no capture reaches it yet, not counted) cmpi.w #$8, d3 */
    right = (uint16_t)(0x8u);
    left = (uint16_t)(r->d[3]);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    if (!negative) goto pc_08347A;  /* 0x083524 (no capture reaches it yet, not counted) bpl.w $8347a */
    /* 0x083528 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_08352A:
    wr16(m, r->a[4] + 0xA4u, 0u);  /* 0x08352A (no capture reaches it yet, not counted) clr.w $a4(a4) */
    /* 0x08352E (no capture reaches it yet, not counted) cmpi.b #$1, $e9(a4) */
    right = (uint8_t)(0x1u);
    left = rd8(m, r->a[4] + 0xE9u);
    value = (uint8_t)(left - right);
    zero = (uint8_t)(value) == 0u;
    if (zero) goto pc_083542;  /* 0x083534 (no capture reaches it yet, not counted) beq.b $83542 */
    /* 0x083536 (no capture reaches it yet, not counted) cmpi.b #$2, $e9(a4) */
    right = (uint8_t)(0x2u);
    left = rd8(m, r->a[4] + 0xE9u);
    value = (uint8_t)(left - right);
    zero = (uint8_t)(value) == 0u;
    if (zero) goto pc_08355E;  /* 0x08353C (no capture reaches it yet, not counted) beq.b $8355e */
    /* 0x08353E (no capture reaches it yet, not counted) tst.l d2 */
    value = r->d[2];
    negative = (int32_t)(value) < 0;
    if (!negative) goto pc_08355E;  /* 0x083540 (no capture reaches it yet, not counted) bpl.b $8355e */
pc_083542:
    r->d[0] = rd32(m, r->a[4] + 0x8u);  /* 0x083542 (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = r->d[0] + 0xFFFFB800u;  /* 0x083546 (no capture reaches it yet, not counted) addi.l #$ffffb800, d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);  /* 0x08354C (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = r->d[1] + 0xFFFFE200u;  /* 0x083550 (no capture reaches it yet, not counted) addi.l #$ffffe200, d1 */
    /* 0x083556 (no capture reaches it yet, not counted) movem.l d0-d1, $e0(a4) */
    address = r->a[4] + 0xE0u;
    wr32(m, address, r->d[0]);
    wr32(m, address + 0x4u, r->d[1]);
    goto pc_083578;  /* 0x08355C (no capture reaches it yet, not counted) bra.b $83578 */
pc_08355E:
    r->d[0] = rd32(m, r->a[4] + 0x8u);  /* 0x08355E (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = r->d[0] + 0x4800u;  /* 0x083562 (no capture reaches it yet, not counted) addi.l #$4800, d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);  /* 0x083568 (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = r->d[1] + 0xFFFFE200u;  /* 0x08356C (no capture reaches it yet, not counted) addi.l #$ffffe200, d1 */
    /* 0x083572 (no capture reaches it yet, not counted) movem.l d0-d1, $e0(a4) */
    address = r->a[4] + 0xE0u;
    wr32(m, address, r->d[0]);
    wr32(m, address + 0x4u, r->d[1]);
pc_083578:
    r->d[3] = (uint32_t)(int32_t)(int16_t)r->d[3];  /* 0x083578 (no capture reaches it yet, not counted) ext.l d3 */
    r->d[3] = r->d[3] << 8;  /* 0x08357A (no capture reaches it yet, not counted) asl.l #$8, d3 */
    /* 0x08357C (no capture reaches it yet, not counted) jsr $afa4.l */
    push_long(m, r, 0x83582u);
    if (Gl_00AFA4(m, r) != 0) return -1;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]));  /* 0x083582 (no capture reaches it yet, not counted) move.b d0, d5 */
    r->d[0] = rd32(m, r->a[4] + 0xE0u);  /* 0x083584 (no capture reaches it yet, not counted) move.l $e0(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xE4u);  /* 0x083588 (no capture reaches it yet, not counted) move.l $e4(a4), d1 */
    r->d[4] = 0x7u;  /* 0x08358C (no capture reaches it yet, not counted) moveq #$7, d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);  /* 0x08358E (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(0x1u));  /* 0x083590 (no capture reaches it yet, not counted) move.w #$1, d4 */
    r->a[0] = r->a[4] + 0x8u;  /* 0x083594 (no capture reaches it yet, not counted) lea.l $8(a4), a0 */
    /* 0x083598 (no capture reaches it yet, not counted) jsr $3c830.l */
    push_long(m, r, 0x8359Eu);
    if (local_03C830(m, r) != 0) return -1;
    /* 0x08359E (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}
