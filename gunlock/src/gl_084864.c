/* ROM 0x084864: Initialize the segmented projectile and update its first frame. */
#include "gl_auto.h"
#include <stdbool.h>
static int local_03A8EA(const f3mem_t *m, f3regs_t *r);
static int local_048FA0(const f3mem_t *m, f3regs_t *r);
static int local_0B55EA(const f3mem_t *m, f3regs_t *r);
static int local_0B562A(const f3mem_t *m, f3regs_t *r);
static int local_0B5698(const f3mem_t *m, f3regs_t *r);
static int local_0B570A(const f3mem_t *m, f3regs_t *r);
static int local_0B574E(const f3mem_t *m, f3regs_t *r);
static int local_0B57BA(const f3mem_t *m, f3regs_t *r);
static int local_0B57D0(const f3mem_t *m, f3regs_t *r);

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

/* 0x0B562A (no capture reaches it yet, not counted). */
static int local_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t address;
    uint32_t left;
    uint32_t right;
    bool negative = false;
    bool overflow = false;
    bool zero = false;

    /* 0x0B562A (no capture reaches it yet, not counted) tst.b -$5d1c(a5) */
    value = rd8(m, r->a[5] - 0x5D1Cu);
    negative = (int8_t)(value) < 0;
    if (negative) goto pc_0B563E;  /* 0x0B562E (no capture reaches it yet, not counted) bmi.b $b563e */
    /* 0x0B5630 (no capture reaches it yet, not counted) tst.b -$5d50(a5) */
    value = rd8(m, r->a[5] - 0x5D50u);
    zero = (uint8_t)(value) == 0u;
    if (zero) goto pc_0B563C;  /* 0x0B5634 (no capture reaches it yet, not counted) beq.b $b563c */
    /* 0x0B5636 (no capture reaches it yet, not counted) tst.b -$5cf7(a5) */
    value = rd8(m, r->a[5] - 0x5CF7u);
    zero = (uint8_t)(value) == 0u;
    if (!zero) goto pc_0B563E;  /* 0x0B563A (no capture reaches it yet, not counted) bne.b $b563e */
pc_0B563C:
    /* 0x0B563C (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_0B563E:
    /* 0x0B563E (no capture reaches it yet, not counted) tst.b -$7f5c(a5) */
    value = rd8(m, r->a[5] - 0x7F5Cu);
    negative = (int8_t)(value) < 0;
    if (negative) goto pc_0B563C;  /* 0x0B5642 (no capture reaches it yet, not counted) bmi.b $b563c */
    /* 0x0B5644 (no capture reaches it yet, not counted) movem.l d0-d2/a0-a2, -(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x0B5648 (no capture reaches it yet, not counted) tst.b $70a0(a5) */
    value = rd8(m, r->a[5] + 0x70A0u);
    zero = (uint8_t)(value) == 0u;
    if (!zero) goto pc_0B5688;  /* 0x0B564C (no capture reaches it yet, not counted) bne.b $b5688 */
    /* 0x0B564E (no capture reaches it yet, not counted) move.w $1c(a7), d0 */
    value = rd16(m, r->a[7] + 0x1Cu);
    r->d[0] = set_word(r->d[0], value);
    negative = (int16_t)(value) < 0;
    if (negative) goto pc_0B5688;  /* 0x0B5652 (no capture reaches it yet, not counted) bmi.b $b5688 */
    r->d[2] = set_word(r->d[2], rd16(m, 0xB5EB4u));  /* 0x0B5654 (no capture reaches it yet, not counted) move.w $b5eb4.l, d2 */
    /* 0x0B565A (no capture reaches it yet, not counted) cmp.w d2, d0 */
    right = (uint16_t)(r->d[2]);
    left = (uint16_t)(r->d[0]);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    zero = (uint16_t)(value) == 0u;
    overflow = ((left ^ right) & (left ^ value) & 0x8000u) != 0u;
    if (!zero && negative == overflow) goto pc_0B5688;  /* 0x0B565C (no capture reaches it yet, not counted) bgt.b $b5688 */
    r->a[1] = 0xC00000u;  /* 0x0B565E (no capture reaches it yet, not counted) lea.l $c00000.l, a1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 0x480u));  /* 0x0B5664 (no capture reaches it yet, not counted) move.w $480(a1), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) >> 1);  /* 0x0B5668 (no capture reaches it yet, not counted) lsr.w #$1, d1 */
    r->a[0] = rd32(m, r->a[5] + 0x709Cu);  /* 0x0B566A (no capture reaches it yet, not counted) movea.l $709c(a5), a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u);  /* 0x0B566E (no capture reaches it yet, not counted) movea.l (a0, d0.w * 4), a0 */
    r->d[0] = 0u;  /* 0x0B5672 (no capture reaches it yet, not counted) moveq #$0, d0 */
    /* 0x0B5674 (no capture reaches it yet, not counted) move.b (a0)+, d0 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    r->d[0] = set_word(r->d[0], rd16(m, 0xB568Eu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));  /* 0x0B5676 (no capture reaches it yet, not counted) move.w $b568e(pc, d0.w), d0 */
    /* 0x0B567A (no capture reaches it yet, not counted) nop */
    /* 0x0B567C (no capture reaches it yet, not counted) nop */
    /* 0x0B567E (no capture reaches it yet, not counted) jsr $b568e(pc, d0.w) */
    switch ((int16_t)r->d[0]) {
    case 10:
        push_long(m, r, 0xB5682u);
        if (local_0B5698(m, r) != 0) return -1;
        break;
    case 124:
        push_long(m, r, 0xB5682u);
        if (local_0B570A(m, r) != 0) return -1;
        break;
    case 192:
        push_long(m, r, 0xB5682u);
        if (local_0B574E(m, r) != 0) return -1;
        break;
    case 300:
        push_long(m, r, 0xB5682u);
        if (local_0B57BA(m, r) != 0) return -1;
        break;
    case 322:
        push_long(m, r, 0xB5682u);
        if (local_0B57D0(m, r) != 0) return -1;
        break;
    default: return -1;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(r->d[1]));  /* 0x0B5682 (no capture reaches it yet, not counted) add.w d1, d1 */
    wr16(m, r->a[1] + 0x480u, (uint16_t)(r->d[1]));  /* 0x0B5684 (no capture reaches it yet, not counted) move.w d1, $480(a1) */
pc_0B5688:
    /* 0x0B5688 (no capture reaches it yet, not counted) movem.l (a7)+, d0-d2/a0-a2 */
    address = r->a[7];
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    r->d[2] = rd32(m, address + 0x8u);
    r->a[0] = rd32(m, address + 0xCu);
    r->a[1] = rd32(m, address + 0x10u);
    r->a[2] = rd32(m, address + 0x14u);
    r->a[7] = address + 24u;
    /* 0x0B568C (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x0B57BA (no capture reaches it yet, not counted). */
static int local_0B57BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;

    r->d[0] = 0u;  /* 0x0B57BA (no capture reaches it yet, not counted) moveq #$0, d0 */
    /* 0x0B57BC (no capture reaches it yet, not counted) move.b (a0)+, d0 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    goto pc_0B57CA;  /* 0x0B57BE (no capture reaches it yet, not counted) bra.b $b57ca */
pc_0B57C0:
    /* 0x0B57C0 (no capture reaches it yet, not counted) move.b (a0)+, (a1, d1.w) */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[1], value);
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(0x1u));  /* 0x0B57C4 (no capture reaches it yet, not counted) addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) & (uint16_t)(0x3FFu));  /* 0x0B57C6 (no capture reaches it yet, not counted) andi.w #$3ff, d1 */
pc_0B57CA:
    /* 0x0B57CA (no capture reaches it yet, not counted) dbra d0, $b57c0 */
    r->d[0] = set_word(r->d[0], r->d[0] - 1u);
    if ((uint16_t)r->d[0] != 0xFFFFu) goto pc_0B57C0;
    /* 0x0B57CE (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x0B5698 (no capture reaches it yet, not counted). */
static int local_0B5698(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    bool negative = false;

    r->d[0] = 0u;  /* 0x0B5698 (no capture reaches it yet, not counted) moveq #$0, d0 */
    /* 0x0B569A (no capture reaches it yet, not counted) move.b (a0), d0 */
    value = rd8(m, r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    negative = (int8_t)(value) < 0;
    if (negative) goto pc_0B56C8;  /* 0x0B569C (no capture reaches it yet, not counted) bmi.b $b56c8 */
    r->a[2] = r->a[5] + 0x70A2u;  /* 0x0B569E (no capture reaches it yet, not counted) lea.l $70a2(a5), a2 */
    wr8(m, r->a[2] + (uint32_t)(int32_t)(int16_t)r->d[0], rd8(m, r->a[0]));  /* 0x0B56A2 (no capture reaches it yet, not counted) move.b (a0), (a2, d0.w) */
    r->a[2] = r->a[5] + 0x7122u;  /* 0x0B56A6 (no capture reaches it yet, not counted) lea.l $7122(a5), a2 */
    /* 0x0B56AA (no capture reaches it yet, not counted) move.w #$381, (a2)+ */
    wr16(m, r->a[2], (uint16_t)(0x381u));
    r->a[2] += 2u;
    /* 0x0B56AE (no capture reaches it yet, not counted) move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0]));
    r->a[2] += 1u;
    /* 0x0B56B0 (no capture reaches it yet, not counted) bsr.w $b55ea */
    push_long(m, r, 0xB56B4u);
    if (local_0B55EA(m, r) != 0) return -1;
    r->a[2] = r->a[5] + 0x7122u;  /* 0x0B56B4 (no capture reaches it yet, not counted) lea.l $7122(a5), a2 */
    /* 0x0B56B8 (no capture reaches it yet, not counted) move.w #$486, (a2)+ */
    wr16(m, r->a[2], (uint16_t)(0x486u));
    r->a[2] += 2u;
    /* 0x0B56BC (no capture reaches it yet, not counted) move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0]));
    r->a[2] += 1u;
    /* 0x0B56BE (no capture reaches it yet, not counted) move.b $1(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x1u));
    r->a[2] += 1u;
    /* 0x0B56C2 (no capture reaches it yet, not counted) bsr.w $b55ea */
    push_long(m, r, 0xB56C6u);
    if (local_0B55EA(m, r) != 0) return -1;
    /* 0x0B56C6 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_0B56C8:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]) & (uint8_t)(0x7Fu));  /* 0x0B56C8 (no capture reaches it yet, not counted) andi.b #$7f, d0 */
    r->a[2] = r->a[5] + 0x70A2u;  /* 0x0B56CC (no capture reaches it yet, not counted) lea.l $70a2(a5), a2 */
    wr8(m, r->a[2] + (uint32_t)(int32_t)(int16_t)r->d[0], rd8(m, r->a[0]));  /* 0x0B56D0 (no capture reaches it yet, not counted) move.b (a0), (a2, d0.w) */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]));  /* 0x0B56D4 (no capture reaches it yet, not counted) move.b d0, d2 */
    r->a[2] = r->a[5] + 0x7122u;  /* 0x0B56D6 (no capture reaches it yet, not counted) lea.l $7122(a5), a2 */
    /* 0x0B56DA (no capture reaches it yet, not counted) move.w #$381, (a2)+ */
    wr16(m, r->a[2], (uint16_t)(0x381u));
    r->a[2] += 2u;
    /* 0x0B56DE (no capture reaches it yet, not counted) move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0]));
    r->a[2] += 1u;
    /* 0x0B56E0 (no capture reaches it yet, not counted) bsr.w $b55ea */
    push_long(m, r, 0xB56E4u);
    if (local_0B55EA(m, r) != 0) return -1;
    r->a[2] = r->a[5] + 0x7122u;  /* 0x0B56E4 (no capture reaches it yet, not counted) lea.l $7122(a5), a2 */
    /* 0x0B56E8 (no capture reaches it yet, not counted) move.w #$486, (a2)+ */
    wr16(m, r->a[2], (uint16_t)(0x486u));
    r->a[2] += 2u;
    /* 0x0B56EC (no capture reaches it yet, not counted) move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0]));
    r->a[2] += 1u;
    /* 0x0B56EE (no capture reaches it yet, not counted) move.b $1(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x1u));
    r->a[2] += 1u;
    /* 0x0B56F2 (no capture reaches it yet, not counted) bsr.w $b55ea */
    push_long(m, r, 0xB56F6u);
    if (local_0B55EA(m, r) != 0) return -1;
    r->a[2] = r->a[5] + 0x7122u;  /* 0x0B56F6 (no capture reaches it yet, not counted) lea.l $7122(a5), a2 */
    /* 0x0B56FA (no capture reaches it yet, not counted) move.w #$486, (a2)+ */
    wr16(m, r->a[2], (uint16_t)(0x486u));
    r->a[2] += 2u;
    /* 0x0B56FE (no capture reaches it yet, not counted) move.b d2, (a2)+ */
    wr8(m, r->a[2], (uint8_t)(r->d[2]));
    r->a[2] += 1u;
    /* 0x0B5700 (no capture reaches it yet, not counted) move.b $1(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x1u));
    r->a[2] += 1u;
    /* 0x0B5704 (no capture reaches it yet, not counted) bsr.w $b55ea */
    push_long(m, r, 0xB5708u);
    if (local_0B55EA(m, r) != 0) return -1;
    /* 0x0B5708 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x0B55EA (no capture reaches it yet, not counted). */
static int local_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;

    r->a[2] = r->a[5] + 0x7122u;  /* 0x0B55EA (no capture reaches it yet, not counted) lea.l $7122(a5), a2 */
    r->d[0] = 0u;  /* 0x0B55EE (no capture reaches it yet, not counted) moveq #$0, d0 */
    /* 0x0B55F0 (no capture reaches it yet, not counted) move.b (a2)+, d0 */
    value = rd8(m, r->a[2]);
    r->a[2] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[1], (uint8_t)(r->d[0]));  /* 0x0B55F2 (no capture reaches it yet, not counted) move.b d0, (a1, d1.w) */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) - (uint16_t)(0x1u));  /* 0x0B55F6 (no capture reaches it yet, not counted) subq.w #$1, d0 */
    goto pc_0B55FE;  /* 0x0B55F8 (no capture reaches it yet, not counted) bra.b $b55fe */
pc_0B55FA:
    /* 0x0B55FA (no capture reaches it yet, not counted) move.b (a2)+, (a1, d1.w) */
    value = rd8(m, r->a[2]);
    r->a[2] += 1u;
    wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[1], value);
pc_0B55FE:
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(0x1u));  /* 0x0B55FE (no capture reaches it yet, not counted) addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) & (uint16_t)(0x3FFu));  /* 0x0B5600 (no capture reaches it yet, not counted) andi.w #$3ff, d1 */
    /* 0x0B5604 (no capture reaches it yet, not counted) dbra d0, $b55fa */
    r->d[0] = set_word(r->d[0], r->d[0] - 1u);
    if ((uint16_t)r->d[0] != 0xFFFFu) goto pc_0B55FA;
    /* 0x0B5608 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x0B57D0 (no capture reaches it yet, not counted). */
static int local_0B57D0(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    /* 0x0B57D0 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x0B574E (no capture reaches it yet, not counted). */
static int local_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    bool zero = false;

    r->d[0] = 0u;  /* 0x0B574E (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));  /* 0x0B5750 (no capture reaches it yet, not counted) move.b (a0), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) - (uint16_t)(0x1u));  /* 0x0B5752 (no capture reaches it yet, not counted) subi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] << 3);  /* 0x0B5756 (no capture reaches it yet, not counted) asl.w #$3, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]) + rd8(m, r->a[0] + 0x2u));  /* 0x0B5758 (no capture reaches it yet, not counted) add.b $2(a0), d0 */
    push_long(m, r, r->a[5] + 0x7075u + (uint32_t)(int32_t)(int16_t)r->d[0]);  /* 0x0B575C (no capture reaches it yet, not counted) pea.l $7075(a5, d0.w) */
    /* 0x0B5762 (no capture reaches it yet, not counted) move.b $7075(a5, d0.w), d0 */
    value = rd8(m, r->a[5] + 0x7075u + (uint32_t)(int32_t)(int16_t)r->d[0]);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    zero = (uint8_t)(value) == 0u;
    if (zero) goto pc_0B577E;  /* 0x0B5768 (no capture reaches it yet, not counted) beq.b $b577e */
    r->a[2] = r->a[5] + 0x7122u;  /* 0x0B576A (no capture reaches it yet, not counted) lea.l $7122(a5), a2 */
    /* 0x0B576E (no capture reaches it yet, not counted) move.w #$58f, (a2)+ */
    wr16(m, r->a[2], (uint16_t)(0x58Fu));
    r->a[2] += 2u;
    /* 0x0B5772 (no capture reaches it yet, not counted) move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0]));
    r->a[2] += 1u;
    /* 0x0B5774 (no capture reaches it yet, not counted) move.b $2(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x2u));
    r->a[2] += 1u;
    /* 0x0B5778 (no capture reaches it yet, not counted) move.b d0, (a2)+ */
    wr8(m, r->a[2], (uint8_t)(r->d[0]));
    r->a[2] += 1u;
    /* 0x0B577A (no capture reaches it yet, not counted) bsr.w $b55ea */
    push_long(m, r, 0xB577Eu);
    if (local_0B55EA(m, r) != 0) return -1;
pc_0B577E:
    r->a[2] = r->a[5] + 0x7122u;  /* 0x0B577E (no capture reaches it yet, not counted) lea.l $7122(a5), a2 */
    /* 0x0B5782 (no capture reaches it yet, not counted) move.w #$68d, (a2)+ */
    wr16(m, r->a[2], (uint16_t)(0x68Du));
    r->a[2] += 2u;
    /* 0x0B5786 (no capture reaches it yet, not counted) move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0]));
    r->a[2] += 1u;
    /* 0x0B5788 (no capture reaches it yet, not counted) move.b $2(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x2u));
    r->a[2] += 1u;
    /* 0x0B578C (no capture reaches it yet, not counted) move.b $3(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x3u));
    r->a[2] += 1u;
    /* 0x0B5790 (no capture reaches it yet, not counted) move.b $4(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x4u));
    r->a[2] += 1u;
    /* 0x0B5794 (no capture reaches it yet, not counted) bsr.w $b55ea */
    push_long(m, r, 0xB5798u);
    if (local_0B55EA(m, r) != 0) return -1;
    r->a[2] = r->a[5] + 0x7122u;  /* 0x0B5798 (no capture reaches it yet, not counted) lea.l $7122(a5), a2 */
    /* 0x0B579C (no capture reaches it yet, not counted) move.w #$68e, (a2)+ */
    wr16(m, r->a[2], (uint16_t)(0x68Eu));
    r->a[2] += 2u;
    /* 0x0B57A0 (no capture reaches it yet, not counted) move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0]));
    r->a[2] += 1u;
    /* 0x0B57A2 (no capture reaches it yet, not counted) move.b $2(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x2u));
    r->a[2] += 1u;
    /* 0x0B57A6 (no capture reaches it yet, not counted) move.b $5(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x5u));
    r->a[2] += 1u;
    /* 0x0B57AA (no capture reaches it yet, not counted) move.b $1(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x1u));
    r->a[2] += 1u;
    /* 0x0B57AE (no capture reaches it yet, not counted) bsr.w $b55ea */
    push_long(m, r, 0xB57B2u);
    if (local_0B55EA(m, r) != 0) return -1;
    /* 0x0B57B2 (no capture reaches it yet, not counted) movea.l (a7)+, a2 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = value;
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x5u));  /* 0x0B57B4 (no capture reaches it yet, not counted) move.b $5(a0), (a2) */
    /* 0x0B57B8 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x0B570A (no capture reaches it yet, not counted). */
static int local_0B570A(const f3mem_t *m, f3regs_t *r)
{

    r->d[0] = 0u;  /* 0x0B570A (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));  /* 0x0B570C (no capture reaches it yet, not counted) move.b (a0), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) & (uint16_t)(0x7Fu));  /* 0x0B570E (no capture reaches it yet, not counted) andi.w #$7f, d0 */
    r->a[2] = r->a[5] + 0x70A2u;  /* 0x0B5712 (no capture reaches it yet, not counted) lea.l $70a2(a5), a2 */
    wr8(m, r->a[2] + (uint32_t)(int32_t)(int16_t)r->d[0], rd8(m, r->a[0]));  /* 0x0B5716 (no capture reaches it yet, not counted) move.b (a0), (a2, d0.w) */
    r->a[2] = r->a[5] + 0x7122u;  /* 0x0B571A (no capture reaches it yet, not counted) lea.l $7122(a5), a2 */
    /* 0x0B571E (no capture reaches it yet, not counted) move.w #$381, (a2)+ */
    wr16(m, r->a[2], (uint16_t)(0x381u));
    r->a[2] += 2u;
    /* 0x0B5722 (no capture reaches it yet, not counted) move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0]));
    r->a[2] += 1u;
    /* 0x0B5724 (no capture reaches it yet, not counted) bsr.w $b55ea */
    push_long(m, r, 0xB5728u);
    if (local_0B55EA(m, r) != 0) return -1;
    r->a[2] = r->a[5] + 0x7122u;  /* 0x0B5728 (no capture reaches it yet, not counted) lea.l $7122(a5), a2 */
    /* 0x0B572C (no capture reaches it yet, not counted) move.w #$486, (a2)+ */
    wr16(m, r->a[2], (uint16_t)(0x486u));
    r->a[2] += 2u;
    /* 0x0B5730 (no capture reaches it yet, not counted) move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0]));
    r->a[2] += 1u;
    /* 0x0B5732 (no capture reaches it yet, not counted) move.b $1(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x1u));
    r->a[2] += 1u;
    /* 0x0B5736 (no capture reaches it yet, not counted) bsr.w $b55ea */
    push_long(m, r, 0xB573Au);
    if (local_0B55EA(m, r) != 0) return -1;
    r->a[2] = r->a[5] + 0x7122u;  /* 0x0B573A (no capture reaches it yet, not counted) lea.l $7122(a5), a2 */
    /* 0x0B573E (no capture reaches it yet, not counted) move.w #$488, (a2)+ */
    wr16(m, r->a[2], (uint16_t)(0x488u));
    r->a[2] += 2u;
    /* 0x0B5742 (no capture reaches it yet, not counted) move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0]));
    r->a[2] += 1u;
    /* 0x0B5744 (no capture reaches it yet, not counted) move.b $2(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x2u));
    r->a[2] += 1u;
    /* 0x0B5748 (no capture reaches it yet, not counted) bsr.w $b55ea */
    push_long(m, r, 0xB574Cu);
    if (local_0B55EA(m, r) != 0) return -1;
    /* 0x0B574C (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x048FA0: Look up rotated X and Y offsets for the angle and radius. */
static int local_048FA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t left;

    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[1]));  /* 0x048FA0 move.w d1, d2 */
    r->d[1] = set_word(r->d[1], r->d[1] << 2);  /* 0x048FA2 lsl.w #$2, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(r->d[2]));  /* 0x048FA4 add.w d2, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] << 3);  /* 0x048FA6 lsl.w #$3, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]) + (uint8_t)(0x4u));  /* 0x048FA8 addq.b #$4, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) & (uint16_t)(0xF8u));  /* 0x048FAA andi.w #$f8, d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[0]));  /* 0x048FAE move.w d0, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2]) >> 5);  /* 0x048FB0 lsr.w #$5, d2 */
    /* 0x048FB2 jmp ([$48fb8, pc, d2.w * 4]) */
    switch ((int16_t)r->d[2]) {
    case 0: goto pc_048FD8;
    case 1: goto pc_048FE6;
    case 2: goto pc_048FFA;
    case 3: goto pc_04900E;
    case 4: goto pc_049024;
    case 5: goto pc_04903A;
    case 6: goto pc_049052;
    case 7: goto pc_049066;
    default: return -1;
    }
pc_048FD8:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) + (uint16_t)(r->d[1]));  /* 0x048FD8 add.w d1, d0 */
    r->a[0] = 0x49078u + (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x048FDA lea.l $9c(a16, d0.w), a0 */
    /* 0x048FE0 move.l (a0)+, d0 */
    value = rd32(m, r->a[0]);
    r->a[0] += 4u;
    r->d[0] = value;
    r->d[1] = rd32(m, r->a[0]);  /* 0x048FE2 move.l (a0), d1 */
    /* 0x048FE4 rts */
    r->a[7] += 4u;
    return 0;
pc_048FE6:
    /* 0x048FE6 neg.b d0 */
    left = (uint8_t)(r->d[0]);
    value = 0u - left;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]) + (uint8_t)(0x40u));  /* 0x048FE8 addi.b #$40, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) + (uint16_t)(r->d[1]));  /* 0x048FEC add.w d1, d0 */
    r->a[0] = 0x49078u + (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x048FEE lea.l $88(a16, d0.w), a0 */
    /* 0x048FF4 move.l (a0)+, d1 */
    value = rd32(m, r->a[0]);
    r->a[0] += 4u;
    r->d[1] = value;
    r->d[0] = rd32(m, r->a[0]);  /* 0x048FF6 move.l (a0), d0 */
    /* 0x048FF8 rts */
    r->a[7] += 4u;
    return 0;
pc_048FFA:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]) - (uint8_t)(0x40u));  /* 0x048FFA subi.b #$40, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) + (uint16_t)(r->d[1]));  /* 0x048FFE add.w d1, d0 */
    r->a[0] = 0x49078u + (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x049000 lea.l $76(a16, d0.w), a0 */
    /* 0x049006 move.l (a0)+, d1 */
    value = rd32(m, r->a[0]);
    r->a[0] += 4u;
    r->d[1] = value;
    r->d[0] = rd32(m, r->a[0]);  /* 0x049008 move.l (a0), d0 */
    /* 0x04900A neg.l d0 */
    left = r->d[0];
    value = 0u - left;
    r->d[0] = value;
    /* 0x04900C rts */
    r->a[7] += 4u;
    return 0;
pc_04900E:
    /* 0x04900E neg.b d0 */
    left = (uint8_t)(r->d[0]);
    value = 0u - left;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]) + (uint8_t)(0x80u));  /* 0x049010 addi.b #$80, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) + (uint16_t)(r->d[1]));  /* 0x049014 add.w d1, d0 */
    r->a[0] = 0x49078u + (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x049016 lea.l $60(a16, d0.w), a0 */
    /* 0x04901C move.l (a0)+, d0 */
    value = rd32(m, r->a[0]);
    r->a[0] += 4u;
    r->d[0] = value;
    r->d[1] = rd32(m, r->a[0]);  /* 0x04901E move.l (a0), d1 */
    /* 0x049020 neg.l d0 */
    left = r->d[0];
    value = 0u - left;
    r->d[0] = value;
    /* 0x049022 rts */
    r->a[7] += 4u;
    return 0;
pc_049024:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]) - (uint8_t)(0x80u));  /* 0x049024 subi.b #$80, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) + (uint16_t)(r->d[1]));  /* 0x049028 add.w d1, d0 */
    r->a[0] = 0x49078u + (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x04902A lea.l $4c(a16, d0.w), a0 */
    /* 0x049030 move.l (a0)+, d0 */
    value = rd32(m, r->a[0]);
    r->a[0] += 4u;
    r->d[0] = value;
    r->d[1] = rd32(m, r->a[0]);  /* 0x049032 move.l (a0), d1 */
    /* 0x049034 neg.l d0 */
    left = r->d[0];
    value = 0u - left;
    r->d[0] = value;
    /* 0x049036 neg.l d1 */
    left = r->d[1];
    value = 0u - left;
    r->d[1] = value;
    /* 0x049038 rts */
    r->a[7] += 4u;
    return 0;
pc_04903A:
    /* 0x04903A neg.b d0 */
    left = (uint8_t)(r->d[0]);
    value = 0u - left;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]) + (uint8_t)(0xC0u));  /* 0x04903C addi.b #$c0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) + (uint16_t)(r->d[1]));  /* 0x049040 add.w d1, d0 */
    r->a[0] = 0x49078u + (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x049042 lea.l $34(a16, d0.w), a0 */
    /* 0x049048 move.l (a0)+, d1 */
    value = rd32(m, r->a[0]);
    r->a[0] += 4u;
    r->d[1] = value;
    r->d[0] = rd32(m, r->a[0]);  /* 0x04904A move.l (a0), d0 */
    /* 0x04904C neg.l d0 */
    left = r->d[0];
    value = 0u - left;
    r->d[0] = value;
    /* 0x04904E neg.l d1 */
    left = r->d[1];
    value = 0u - left;
    r->d[1] = value;
    /* 0x049050 rts */
    r->a[7] += 4u;
    return 0;
pc_049052:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]) - (uint8_t)(0xC0u));  /* 0x049052 subi.b #$c0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) + (uint16_t)(r->d[1]));  /* 0x049056 add.w d1, d0 */
    r->a[0] = 0x49078u + (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x049058 lea.l $1e(a16, d0.w), a0 */
    /* 0x04905E move.l (a0)+, d1 */
    value = rd32(m, r->a[0]);
    r->a[0] += 4u;
    r->d[1] = value;
    r->d[0] = rd32(m, r->a[0]);  /* 0x049060 move.l (a0), d0 */
    /* 0x049062 neg.l d1 */
    left = r->d[1];
    value = 0u - left;
    r->d[1] = value;
    /* 0x049064 rts */
    r->a[7] += 4u;
    return 0;
pc_049066:
    /* 0x049066 (no capture reaches it yet, not counted) neg.b d0 */
    left = (uint8_t)(r->d[0]);
    value = 0u - left;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) + (uint16_t)(r->d[1]));  /* 0x049068 (no capture reaches it yet, not counted) add.w d1, d0 */
    r->a[0] = 0x49078u + (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x04906A (no capture reaches it yet, not counted) lea.l $c(a16, d0.w), a0 */
    /* 0x049070 (no capture reaches it yet, not counted) move.l (a0)+, d0 */
    value = rd32(m, r->a[0]);
    r->a[0] += 4u;
    r->d[0] = value;
    r->d[1] = rd32(m, r->a[0]);  /* 0x049072 (no capture reaches it yet, not counted) move.l (a0), d1 */
    /* 0x049074 (no capture reaches it yet, not counted) neg.l d1 */
    left = r->d[1];
    value = 0u - left;
    r->d[1] = value;
    /* 0x049076 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_084864(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t address;
    uint32_t left;
    uint32_t right;
    bool negative = false;
    bool carry = false;
    bool overflow = false;
    bool zero = false;

    /* 0x084864 tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_084970;  /* 0x084868 bne.w $84970 */
    /* 0x08486C tst.b -$34ef(a5) */
    value = rd8(m, r->a[5] - 0x34EFu);
    zero = (uint8_t)(value) == 0u;
    if (zero) goto pc_084970;  /* 0x084870 beq.w $84970 */
    wr8(m, r->a[4] + 0x46u, rd8(m, r->a[4] + 0x40u));  /* 0x084874 move.b $40(a4), $46(a4) */
    wr8(m, r->a[4] + 0x3Au, rd8(m, r->a[4] + 0x42u));  /* 0x08487A move.b $42(a4), $3a(a4) */
    wr8(m, r->a[4] + 0x38u, rd8(m, r->a[4] + 0x43u));  /* 0x084880 move.b $43(a4), $38(a4) */
    wr32(m, r->a[4] + 0x68u, rd32(m, r->a[4] + 0x8u));  /* 0x084886 move.l $8(a4), $68(a4) */
    wr32(m, r->a[4] + 0x6Cu, rd32(m, r->a[4] + 0xCu));  /* 0x08488C move.l $c(a4), $6c(a4) */
    wr32(m, r->a[4] + 0x4u, 0x84900u);  /* 0x084892 move.l #$84900, $4(a4) */
    wr16(m, r->a[4] + 0x34u, (uint16_t)(0x10u));  /* 0x08489A move.w #$10, $34(a4) */
    wr16(m, r->a[4] + 0x17Eu, (uint16_t)(0x80u));  /* 0x0848A0 move.w #$80, $17e(a4) */
    wr16(m, r->a[4] + 0x48u, (uint16_t)(0x1u));  /* 0x0848A6 move.w #$1, $48(a4) */
    wr16(m, r->a[4] + 0x4Au, (uint16_t)(0x280u));  /* 0x0848AC move.w #$280, $4a(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));  /* 0x0848B2 move.b $38(a4), d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x8u));  /* 0x0848B6 move.w #$8, d1 */
    /* 0x0848BA jsr $48fa0.l */
    push_long(m, r, 0x848C0u);
    if (local_048FA0(m, r) != 0) return -1;
    /* 0x0848C0 movem.l $8(a4), d2-d3 */
    address = r->a[4] + 0x8u;
    r->d[2] = rd32(m, address);
    r->d[3] = rd32(m, address + 0x4u);
    /* 0x0848C6 movem.l d2-d3, $28(a4) */
    address = r->a[4] + 0x28u;
    wr32(m, address, r->d[2]);
    wr32(m, address + 0x4u, r->d[3]);
    r->d[0] = r->d[0] + r->d[2];  /* 0x0848CC add.l d2, d0 */
    r->d[1] = r->d[1] + r->d[3];  /* 0x0848CE add.l d3, d1 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);  /* 0x0848D0 move.l $10(a4), d2 */
    r->d[3] = 0u;  /* 0x0848D4 moveq #$0, d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x38u));  /* 0x0848D6 move.w $38(a4), d3 */
    r->d[7] = 0xFu;  /* 0x0848DA moveq #$f, d7 */
    r->a[3] = r->a[4] + 0x70u;  /* 0x0848DC lea.l $70(a4), a3 */
pc_0848E0:
    /* 0x0848E0 move.l d3, (a3)+ */
    wr32(m, r->a[3], r->d[3]);
    r->a[3] += 4u;
    /* 0x0848E2 move.l d0, (a3)+ */
    wr32(m, r->a[3], r->d[0]);
    r->a[3] += 4u;
    /* 0x0848E4 move.l d1, (a3)+ */
    wr32(m, r->a[3], r->d[1]);
    r->a[3] += 4u;
    /* 0x0848E6 move.l d2, (a3)+ */
    wr32(m, r->a[3], r->d[2]);
    r->a[3] += 4u;
    /* 0x0848E8 dbra d7, $848e0 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_0848E0;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));  /* 0x0848EC move.b $38(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x4Au));  /* 0x0848F0 move.w $4a(a4), d1 */
    /* 0x0848F4 jsr $4b638.l */
    push_long(m, r, 0x848FAu);
    if (Gl_04B638(m, r) != 0) return -1;
    /* 0x0848FA movem.l d0-d1, $60(a4) */
    address = r->a[4] + 0x60u;
    wr32(m, address, r->d[0]);
    wr32(m, address + 0x4u, r->d[1]);
    /* 0x084900 tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_084970;  /* 0x084904 bne.b $84970 */
    wr8(m, r->a[4] + 0x36u, 0u);  /* 0x084906 sf.b $36(a4) */
    r->d[7] = 0xFu;  /* 0x08490A moveq #$f, d7 */
    r->a[3] = r->a[4] + 0x70u;  /* 0x08490C lea.l $70(a4), a3 */
    /* 0x084910 tst.w $34(a4) */
    value = rd16(m, r->a[4] + 0x34u);
    negative = (int16_t)(value) < 0;
    if (negative) goto pc_08495E;  /* 0x084914 bmi.b $8495e */
    /* 0x084916 subq.w #$1, $34(a4) */
    right = (uint16_t)(0x1u);
    left = rd16(m, r->a[4] + 0x34u);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x34u, value);
    negative = (int16_t)(value) < 0;
    if (negative) goto pc_08495E;  /* 0x08491A bmi.b $8495e */
    /* 0x08491C movem.l $68(a4), d0-d1 */
    address = r->a[4] + 0x68u;
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    r->d[2] = 0x1E00u;  /* 0x084922 move.l #$1e00, d2 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x34u));  /* 0x084928 move.w $34(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, 0x84D10u + (uint32_t)(int32_t)(int16_t)r->d[5] * 2u));  /* 0x08492C move.w $3e2(a16, d5.w * 2), d5 */
    r->a[0] = 0xC0598u;  /* 0x084932 lea.l $c0598.l, a0 */
    /* 0x084938 tst.b $41(a4) */
    value = rd8(m, r->a[4] + 0x41u);
    negative = (int8_t)(value) < 0;
    if (negative) goto pc_084944;  /* 0x08493C bmi.b $84944 */
    r->a[0] = 0xC05AEu;  /* 0x08493E (no capture reaches it yet, not counted) lea.l $c05ae.l, a0 */
pc_084944:
    /* 0x084944 cmpi.w #$6, $34(a4) */
    right = (uint16_t)(0x6u);
    left = rd16(m, r->a[4] + 0x34u);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    carry = left < right;
    if (carry || zero) goto pc_084952;  /* 0x08494A bls.b $84952 */
    r->a[0] = 0xC0BB4u;  /* 0x08494C lea.l $c0bb4.l, a0 */
pc_084952:
    r->d[3] = set_word(r->d[3], (uint16_t)(0x30u));  /* 0x084952 move.w #$30, d3 */
    /* 0x084956 jsr $29b76.l */
    push_long(m, r, 0x8495Cu);
    if (Gl_029B76(m, r) != 0) return -1;
    goto pc_084978;  /* 0x08495C bra.b $84978 */
pc_08495E:
    wr8(m, r->a[4] + 0x36u, 0xFFu);  /* 0x08495E (no capture reaches it yet, not counted) st.b $36(a4) */
pc_084962:
    /* 0x084962 (no capture reaches it yet, not counted) tst.w (a3) */
    value = rd16(m, r->a[3]);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_084978;  /* 0x084964 (no capture reaches it yet, not counted) bne.w $84978 */
    r->a[3] = r->a[3] + 0x10u;  /* 0x084968 (no capture reaches it yet, not counted) lea.l $10(a3), a3 */
    /* 0x08496C (no capture reaches it yet, not counted) dbra d7, $84962 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_084962;
pc_084970:
    wr32(m, r->a[4] + 0x50u, 0u);  /* 0x084970 (no capture reaches it yet, not counted) clr.l $50(a4) */
    wr16(m, r->a[4], 0u);  /* 0x084974 (no capture reaches it yet, not counted) clr.w (a4) */
    /* 0x084976 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_084978:
    /* 0x084978 cmpi.l #$ffff0000, $8(a4) */
    right = 0xFFFF0000u;
    left = rd32(m, r->a[4] + 0x8u);
    value = left - right;
    negative = (int32_t)(value) < 0;
    overflow = ((left ^ right) & (left ^ value) & 0x80000000u) != 0u;
    if (negative != overflow) goto pc_084B04;  /* 0x084980 blt.w $84b04 */
    /* 0x084984 cmpi.l #$10000, $8(a4) */
    right = 0x10000u;
    left = rd32(m, r->a[4] + 0x8u);
    value = left - right;
    negative = (int32_t)(value) < 0;
    zero = value == 0u;
    overflow = ((left ^ right) & (left ^ value) & 0x80000000u) != 0u;
    if (!zero && negative == overflow) goto pc_084B04;  /* 0x08498C bgt.w $84b04 */
    /* 0x084990 cmpi.l #$ffff5000, $c(a4) */
    right = 0xFFFF5000u;
    left = rd32(m, r->a[4] + 0xCu);
    value = left - right;
    negative = (int32_t)(value) < 0;
    overflow = ((left ^ right) & (left ^ value) & 0x80000000u) != 0u;
    if (negative != overflow) goto pc_084B04;  /* 0x084998 blt.w $84b04 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x48u));  /* 0x08499C move.w $48(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) - (uint16_t)(0x1u));  /* 0x0849A0 subq.w #$1, d0 */
    /* 0x0849A2 jmp ([$849a8, pc, d0.w * 4]) */
    switch ((int16_t)r->d[0]) {
    case 0: goto pc_0849B4;
    case 1: goto pc_0849D2;
    case 2: goto pc_084A5C;
    default: return -1;
    }
pc_0849B4:
    /* 0x0849B4 subq.b #$1, $46(a4) */
    right = (uint8_t)(0x1u);
    left = rd8(m, r->a[4] + 0x46u);
    value = (uint8_t)(left - right);
    wr8(m, r->a[4] + 0x46u, value);
    negative = (int8_t)(value) < 0;
    if (!negative) goto pc_084AF6;  /* 0x0849B8 bpl.w $84af6 */
    push_long(m, r, r->a[3]);  /* 0x0849BC (no capture reaches it yet, not counted) move.l a3, -(a7) */
    /* 0x0849BE (no capture reaches it yet, not counted) jsr $3a8ea.l */
    push_long(m, r, 0x849C4u);
    if (local_03A8EA(m, r) != 0) return -1;
    wr32(m, r->a[4] + 0x3Cu, r->a[1]);  /* 0x0849C4 (no capture reaches it yet, not counted) move.l a1, $3c(a4) */
    /* 0x0849C8 (no capture reaches it yet, not counted) movem.l (a7)+, a3 */
    address = r->a[7];
    r->a[3] = rd32(m, address);
    r->a[7] = address + 4u;
    wr16(m, r->a[4] + 0x48u, (uint16_t)(0x2u));  /* 0x0849CC (no capture reaches it yet, not counted) move.w #$2, $48(a4) */
pc_0849D2:
    r->d[0] = rd32(m, r->a[4] + 0x50u);  /* 0x0849D2 (no capture reaches it yet, not counted) move.l $50(a4), d0 */
    /* 0x0849D6 (no capture reaches it yet, not counted) sub.l d0, $10(a4) */
    right = r->d[0];
    left = rd32(m, r->a[4] + 0x10u);
    value = left - right;
    wr32(m, r->a[4] + 0x10u, value);
    negative = (int32_t)(value) < 0;
    if (!negative) goto pc_0849E4;  /* 0x0849DA (no capture reaches it yet, not counted) bpl.b $849e4 */
    wr32(m, r->a[4] + 0x10u, 0u);  /* 0x0849DC (no capture reaches it yet, not counted) clr.l $10(a4) */
    goto pc_084A4A;  /* 0x0849E0 (no capture reaches it yet, not counted) jmp $84a4a(pc) */
pc_0849E4:
    /* 0x0849E4 (no capture reaches it yet, not counted) tst.b $41(a4) */
    value = rd8(m, r->a[4] + 0x41u);
    zero = (uint8_t)(value) == 0u;
    if (zero) goto pc_0849F0;  /* 0x0849E8 (no capture reaches it yet, not counted) beq.b $849f0 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x42u));  /* 0x0849EA (no capture reaches it yet, not counted) move.b $42(a4), d2 */
    goto pc_084A0C;  /* 0x0849EE (no capture reaches it yet, not counted) bra.b $84a0c */
pc_0849F0:
    r->a[1] = rd32(m, r->a[4] + 0x3Cu);  /* 0x0849F0 (no capture reaches it yet, not counted) movea.l $3c(a4), a1 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);  /* 0x0849F4 (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);  /* 0x0849F8 (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[2] = rd32(m, r->a[1] + 0x8u);  /* 0x0849FC (no capture reaches it yet, not counted) move.l $8(a1), d2 */
    r->d[3] = rd32(m, r->a[1] + 0xCu);  /* 0x084A00 (no capture reaches it yet, not counted) move.l $c(a1), d3 */
    /* 0x084A04 (no capture reaches it yet, not counted) jsr $a6c2.l */
    push_long(m, r, 0x84A0Au);
    if (Gl_00A6C2(m, r) != 0) return -1;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]));  /* 0x084A0A (no capture reaches it yet, not counted) move.b d0, d2 */
pc_084A0C:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x54u));  /* 0x084A0C (no capture reaches it yet, not counted) move.w $54(a4), d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x38u));  /* 0x084A10 (no capture reaches it yet, not counted) move.w $38(a4), d0 */
    /* 0x084A14 (no capture reaches it yet, not counted) jsr $3a982.l */
    push_long(m, r, 0x84A1Au);
    if (Gl_03A982(m, r) != 0) return -1;
    wr16(m, r->a[4] + 0x38u, (uint16_t)(r->d[0]));  /* 0x084A1A (no capture reaches it yet, not counted) move.w d0, $38(a4) */
    wr16(m, r->a[4] + 0x4Au, rd16(m, r->a[4] + 0x4Au) - (uint16_t)(0x40u));  /* 0x084A1E (no capture reaches it yet, not counted) subi.w #$40, $4a(a4) */
    /* 0x084A24 (no capture reaches it yet, not counted) cmpi.w #$240, $4a(a4) */
    right = (uint16_t)(0x240u);
    left = rd16(m, r->a[4] + 0x4Au);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    if (!negative) goto pc_084A32;  /* 0x084A2A (no capture reaches it yet, not counted) bpl.b $84a32 */
    wr16(m, r->a[4] + 0x4Au, (uint16_t)(0x240u));  /* 0x084A2C (no capture reaches it yet, not counted) move.w #$240, $4a(a4) */
pc_084A32:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));  /* 0x084A32 (no capture reaches it yet, not counted) move.b $38(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x4Au));  /* 0x084A36 (no capture reaches it yet, not counted) move.w $4a(a4), d1 */
    /* 0x084A3A (no capture reaches it yet, not counted) jsr $4b638.l */
    push_long(m, r, 0x84A40u);
    if (Gl_04B638(m, r) != 0) return -1;
    /* 0x084A40 (no capture reaches it yet, not counted) movem.l d0-d1, $60(a4) */
    address = r->a[4] + 0x60u;
    wr32(m, address, r->d[0]);
    wr32(m, address + 0x4u, r->d[1]);
    goto pc_084AF6;  /* 0x084A46 (no capture reaches it yet, not counted) jmp $84af6(pc) */
pc_084A4A:
    wr16(m, r->a[4] + 0x48u, (uint16_t)(0x3u));  /* 0x084A4A (no capture reaches it yet, not counted) move.w #$3, $48(a4) */
    push_word(m, r, (uint16_t)(0x23u));  /* 0x084A50 (no capture reaches it yet, not counted) move.w #$23, -(a7) */
    /* 0x084A54 (no capture reaches it yet, not counted) jsr $b562a.l */
    push_long(m, r, 0x84A5Au);
    if (local_0B562A(m, r) != 0) return -1;
    r->a[7] = r->a[7] + 0x2u;  /* 0x084A5A (no capture reaches it yet, not counted) addq.l #$2, a7 */
pc_084A5C:
    /* 0x084A5C (no capture reaches it yet, not counted) tst.b $41(a4) */
    value = rd8(m, r->a[4] + 0x41u);
    negative = (int8_t)(value) < 0;
    if (negative) goto pc_084AAE;  /* 0x084A60 (no capture reaches it yet, not counted) bmi.b $84aae */
    /* 0x084A62 (no capture reaches it yet, not counted) tst.w $17e(a4) */
    value = rd16(m, r->a[4] + 0x17Eu);
    negative = (int16_t)(value) < 0;
    if (negative) goto pc_084AAE;  /* 0x084A66 (no capture reaches it yet, not counted) bmi.b $84aae */
    wr16(m, r->a[4] + 0x17Eu, rd16(m, r->a[4] + 0x17Eu) - (uint16_t)(0x1u));  /* 0x084A68 (no capture reaches it yet, not counted) subq.w #$1, $17e(a4) */
    r->a[1] = rd32(m, r->a[4] + 0x3Cu);  /* 0x084A6C (no capture reaches it yet, not counted) movea.l $3c(a4), a1 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);  /* 0x084A70 (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);  /* 0x084A74 (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[2] = rd32(m, r->a[1] + 0x8u);  /* 0x084A78 (no capture reaches it yet, not counted) move.l $8(a1), d2 */
    r->d[3] = rd32(m, r->a[1] + 0xCu);  /* 0x084A7C (no capture reaches it yet, not counted) move.l $c(a1), d3 */
    /* 0x084A80 (no capture reaches it yet, not counted) jsr $a6c2.l */
    push_long(m, r, 0x84A86u);
    if (Gl_00A6C2(m, r) != 0) return -1;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]));  /* 0x084A86 (no capture reaches it yet, not counted) move.b d0, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xE0u));  /* 0x084A88 (no capture reaches it yet, not counted) move.w #$e0, d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x38u));  /* 0x084A8C (no capture reaches it yet, not counted) move.w $38(a4), d0 */
    /* 0x084A90 (no capture reaches it yet, not counted) jsr $3a982.l */
    push_long(m, r, 0x84A96u);
    if (Gl_03A982(m, r) != 0) return -1;
    wr16(m, r->a[4] + 0x38u, (uint16_t)(r->d[0]));  /* 0x084A96 (no capture reaches it yet, not counted) move.w d0, $38(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));  /* 0x084A9A (no capture reaches it yet, not counted) move.b $38(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x4Au));  /* 0x084A9E (no capture reaches it yet, not counted) move.w $4a(a4), d1 */
    /* 0x084AA2 (no capture reaches it yet, not counted) jsr $4b638.l */
    push_long(m, r, 0x84AA8u);
    if (Gl_04B638(m, r) != 0) return -1;
    /* 0x084AA8 (no capture reaches it yet, not counted) movem.l d0-d1, $60(a4) */
    address = r->a[4] + 0x60u;
    wr32(m, address, r->d[0]);
    wr32(m, address + 0x4u, r->d[1]);
pc_084AAE:
    wr16(m, r->a[4] + 0x4Au, rd16(m, r->a[4] + 0x4Au) + (uint16_t)(0x80u));  /* 0x084AAE (no capture reaches it yet, not counted) addi.w #$80, $4a(a4) */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] - 0x5CF0u));  /* 0x084AB4 (no capture reaches it yet, not counted) move.w -$5cf0(a5), d1 */
    wr16(m, r->a[4] + 0x4Au, rd16(m, r->a[4] + 0x4Au) + (uint16_t)(r->d[1]));  /* 0x084AB8 (no capture reaches it yet, not counted) add.w d1, $4a(a4) */
    r->d[1] = set_word(r->d[1], r->d[1] << 3);  /* 0x084ABC (no capture reaches it yet, not counted) lsl.w #$3, d1 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[1]));  /* 0x084ABE (no capture reaches it yet, not counted) move.w d1, d3 */
    r->d[3] = set_word(r->d[3], (int16_t)(r->d[3]) >> 2);  /* 0x084AC0 (no capture reaches it yet, not counted) asr.w #$2, d3 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(r->d[3]));  /* 0x084AC2 (no capture reaches it yet, not counted) add.w d3, d1 */
    r->d[2] = 0u;  /* 0x084AC4 (no capture reaches it yet, not counted) moveq #$0, d2 */
    /* 0x084AC6 (no capture reaches it yet, not counted) tst.b $41(a4) */
    value = rd8(m, r->a[4] + 0x41u);
    negative = (int8_t)(value) < 0;
    if (!negative) goto pc_084ACE;  /* 0x084ACA (no capture reaches it yet, not counted) bpl.b $84ace */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[1]));  /* 0x084ACC (no capture reaches it yet, not counted) move.w d1, d2 */
pc_084ACE:
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(r->d[1]));  /* 0x084ACE (no capture reaches it yet, not counted) add.w d1, d1 */
    r->d[2] = set_word(r->d[2], (int16_t)(r->d[2]) >> 2);  /* 0x084AD0 (no capture reaches it yet, not counted) asr.w #$2, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(r->d[2]));  /* 0x084AD2 (no capture reaches it yet, not counted) add.w d2, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(0x480u));  /* 0x084AD4 (no capture reaches it yet, not counted) addi.w #$480, d1 */
    /* 0x084AD8 (no capture reaches it yet, not counted) cmp.w $4a(a4), d1 */
    right = rd16(m, r->a[4] + 0x4Au);
    left = (uint16_t)(r->d[1]);
    value = (uint16_t)(left - right);
    carry = left < right;
    if (!carry) goto pc_084AE2;  /* 0x084ADC (no capture reaches it yet, not counted) bcc.b $84ae2 */
    wr16(m, r->a[4] + 0x4Au, (uint16_t)(r->d[1]));  /* 0x084ADE (no capture reaches it yet, not counted) move.w d1, $4a(a4) */
pc_084AE2:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));  /* 0x084AE2 (no capture reaches it yet, not counted) move.b $38(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x4Au));  /* 0x084AE6 (no capture reaches it yet, not counted) move.w $4a(a4), d1 */
    /* 0x084AEA (no capture reaches it yet, not counted) jsr $4b638.l */
    push_long(m, r, 0x84AF0u);
    if (Gl_04B638(m, r) != 0) return -1;
    /* 0x084AF0 (no capture reaches it yet, not counted) movem.l d0-d1, $60(a4) */
    address = r->a[4] + 0x60u;
    wr32(m, address, r->d[0]);
    wr32(m, address + 0x4u, r->d[1]);
pc_084AF6:
    /* 0x084AF6 movem.l $60(a4), d0-d1 */
    address = r->a[4] + 0x60u;
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[0]);  /* 0x084AFC add.l d0, $8(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);  /* 0x084B00 add.l d1, $c(a4) */
pc_084B04:
    /* 0x084B04 movem.l $8(a4), d0-d1 */
    address = r->a[4] + 0x8u;
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));  /* 0x084B0A move.b $38(a4), d2 */
    r->d[3] = rd32(m, r->a[4] + 0x10u);  /* 0x084B0E move.l $10(a4), d3 */
    /* 0x084B12 movem.l d0-d2, $18(a4) */
    address = r->a[4] + 0x18u;
    wr32(m, address, r->d[0]);
    wr32(m, address + 0x4u, r->d[1]);
    wr32(m, address + 0x8u, r->d[2]);
    wr32(m, r->a[4] + 0x4Cu, r->d[3]);  /* 0x084B18 move.l d3, $4c(a4) */
pc_084B1C:
    /* 0x084B1C tst.w (a3) */
    value = rd16(m, r->a[3]);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_084B30;  /* 0x084B1E bne.b $84b30 */
    /* 0x084B20 tst.b $36(a4) */
    value = rd8(m, r->a[4] + 0x36u);
    zero = (uint8_t)(value) == 0u;
    if (!zero) goto pc_084B78;  /* 0x084B24 bne.w $84b78 */
    wr8(m, r->a[4] + 0x36u, 0xFFu);  /* 0x084B28 st.b $36(a4) */
    wr16(m, r->a[3], (uint16_t)(0xFFFFu));  /* 0x084B2C move.w #$ffff, (a3) */
pc_084B30:
    /* 0x084B30 movem.l $4(a3), d0-d1 */
    address = r->a[3] + 0x4u;
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[3] + 0x2u));  /* 0x084B36 move.b $2(a3), d2 */
    r->d[3] = rd32(m, r->a[3] + 0xCu);  /* 0x084B3A move.l $c(a3), d3 */
    wr32(m, r->a[3] + 0x4u, rd32(m, r->a[4] + 0x18u));  /* 0x084B3E move.l $18(a4), $4(a3) */
    wr32(m, r->a[3] + 0x8u, rd32(m, r->a[4] + 0x1Cu));  /* 0x084B44 move.l $1c(a4), $8(a3) */
    wr8(m, r->a[3] + 0x2u, rd8(m, r->a[4] + 0x23u));  /* 0x084B4A move.b $23(a4), $2(a3) */
    wr32(m, r->a[3] + 0xCu, rd32(m, r->a[4] + 0x4Cu));  /* 0x084B50 move.l $4c(a4), $c(a3) */
    /* 0x084B56 movem.l d0-d2, $18(a4) */
    address = r->a[4] + 0x18u;
    wr32(m, address, r->d[0]);
    wr32(m, address + 0x4u, r->d[1]);
    wr32(m, address + 0x8u, r->d[2]);
    wr32(m, r->a[4] + 0x4Cu, r->d[3]);  /* 0x084B5C move.l d3, $4c(a4) */
    /* 0x084B60 cmpi.w #$3, d7 */
    right = (uint16_t)(0x3u);
    left = (uint16_t)(r->d[7]);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    carry = left < right;
    if (carry || zero) goto pc_084B78;  /* 0x084B64 bls.b $84b78 */
    /* 0x084B66 tst.l $c(a3) */
    value = rd32(m, r->a[3] + 0xCu);
    zero = value == 0u;
    if (!zero) goto pc_084B78;  /* 0x084B6A bne.b $84b78 */
    /* 0x084B6C (no capture reaches it yet, not counted) movem.l $4(a3), d0-d1 */
    address = r->a[3] + 0x4u;
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    /* 0x084B72 (no capture reaches it yet, not counted) jsr $258d8.l */
    push_long(m, r, 0x84B78u);
    if (Gl_0258D8(m, r) != 0) return -1;
pc_084B78:
    r->a[3] = r->a[3] + 0x10u;  /* 0x084B78 lea.l $10(a3), a3 */
    /* 0x084B7C dbra d7, $84b1c */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_084B1C;
    /* 0x084B80 move.l $4c(a4), d0 */
    value = rd32(m, r->a[4] + 0x4Cu);
    r->d[0] = value;
    zero = value == 0u;
    if (zero) goto pc_084B96;  /* 0x084B84 beq.b $84b96 */
    r->d[0] = (int32_t)(r->d[0]) >> 8;  /* 0x084B86 asr.l #$8, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) + (uint16_t)(0x100u));  /* 0x084B88 addi.w #$100, d0 */
    r->a[0] = 0x84BA4u;  /* 0x084B8C lea.l $84ba4(pc), a0 */
    return Gl_02941E(m, r);  /* 0x084B90 jmp $2941e.l */
pc_084B96:
    r->d[0] = set_word(r->d[0], (uint16_t)(0x100u));  /* 0x084B96 (no capture reaches it yet, not counted) move.w #$100, d0 */
    r->a[0] = 0x84BA4u;  /* 0x084B9A (no capture reaches it yet, not counted) lea.l $84ba4(pc), a0 */
    return Gl_02947A(m, r);  /* 0x084B9E (no capture reaches it yet, not counted) jmp $2947a.l */
}
