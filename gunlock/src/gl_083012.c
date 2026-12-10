/* ROM 0x083012: Reset the effect timers and start the sound when effects are enabled. */
#include "gl_auto.h"
#include <stdbool.h>
static int local_0835A0(const f3mem_t *m, f3regs_t *r);
static int local_0B55EA(const f3mem_t *m, f3regs_t *r);
static int local_0B562A(const f3mem_t *m, f3regs_t *r);
static int local_0B5698(const f3mem_t *m, f3regs_t *r);
static int local_0B570A(const f3mem_t *m, f3regs_t *r);
static int local_0B574E(const f3mem_t *m, f3regs_t *r);
static int local_0B57BA(const f3mem_t *m, f3regs_t *r);
static int local_0B57D0(const f3mem_t *m, f3regs_t *r);

/* ROM 0x0B562A: Check the sound state and dispatch the requested slot command. */
static int local_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t address;
    uint32_t left;
    uint32_t right;
    bool negative = false;
    bool overflow = false;
    bool zero = false;

    /* 0x0B562A tst.b -$5d1c(a5) */
    value = rd8(m, r->a[5] - 0x5D1Cu);
    negative = (int8_t)(value) < 0;
    if (negative) goto pc_0B563E;  /* 0x0B562E bmi.b $b563e */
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
    /* 0x0B563E tst.b -$7f5c(a5) */
    value = rd8(m, r->a[5] - 0x7F5Cu);
    negative = (int8_t)(value) < 0;
    if (negative) goto pc_0B563C;  /* 0x0B5642 bmi.b $b563c */
    /* 0x0B5644 movem.l d0-d2/a0-a2, -(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x0B5648 tst.b $70a0(a5) */
    value = rd8(m, r->a[5] + 0x70A0u);
    zero = (uint8_t)(value) == 0u;
    if (!zero) goto pc_0B5688;  /* 0x0B564C bne.b $b5688 */
    /* 0x0B564E move.w $1c(a7), d0 */
    value = rd16(m, r->a[7] + 0x1Cu);
    r->d[0] = set_word(r->d[0], value);
    negative = (int16_t)(value) < 0;
    if (negative) goto pc_0B5688;  /* 0x0B5652 bmi.b $b5688 */
    r->d[2] = set_word(r->d[2], rd16(m, 0xB5EB4u));  /* 0x0B5654 move.w $b5eb4.l, d2 */
    /* 0x0B565A cmp.w d2, d0 */
    right = (uint16_t)(r->d[2]);
    left = (uint16_t)(r->d[0]);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    zero = (uint16_t)(value) == 0u;
    overflow = ((left ^ right) & (left ^ value) & 0x8000u) != 0u;
    if (!zero && negative == overflow) goto pc_0B5688;  /* 0x0B565C bgt.b $b5688 */
    r->a[1] = 0xC00000u;  /* 0x0B565E lea.l $c00000.l, a1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 0x480u));  /* 0x0B5664 move.w $480(a1), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) >> 1);  /* 0x0B5668 lsr.w #$1, d1 */
    r->a[0] = rd32(m, r->a[5] + 0x709Cu);  /* 0x0B566A movea.l $709c(a5), a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u);  /* 0x0B566E movea.l (a0, d0.w * 4), a0 */
    r->d[0] = 0u;  /* 0x0B5672 moveq #$0, d0 */
    /* 0x0B5674 move.b (a0)+, d0 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    r->d[0] = set_word(r->d[0], rd16(m, 0xB568Eu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));  /* 0x0B5676 move.w $b568e(pc, d0.w), d0 */
    /* 0x0B567A nop */
    /* 0x0B567C nop */
    /* 0x0B567E jsr $b568e(pc, d0.w) */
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
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(r->d[1]));  /* 0x0B5682 add.w d1, d1 */
    wr16(m, r->a[1] + 0x480u, (uint16_t)(r->d[1]));  /* 0x0B5684 move.w d1, $480(a1) */
pc_0B5688:
    /* 0x0B5688 movem.l (a7)+, d0-d2/a0-a2 */
    address = r->a[7];
    r->d[0] = rd32(m, address);
    r->d[1] = rd32(m, address + 0x4u);
    r->d[2] = rd32(m, address + 0x8u);
    r->a[0] = rd32(m, address + 0xCu);
    r->a[1] = rd32(m, address + 0x10u);
    r->a[2] = rd32(m, address + 0x14u);
    r->a[7] = address + 24u;
    /* 0x0B568C rts */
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

/* ROM 0x0B55EA: Execute the shared object-update code. */
static int local_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;

    r->a[2] = r->a[5] + 0x7122u;  /* 0x0B55EA lea.l $7122(a5), a2 */
    r->d[0] = 0u;  /* 0x0B55EE moveq #$0, d0 */
    /* 0x0B55F0 move.b (a2)+, d0 */
    value = rd8(m, r->a[2]);
    r->a[2] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[1], (uint8_t)(r->d[0]));  /* 0x0B55F2 move.b d0, (a1, d1.w) */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) - (uint16_t)(0x1u));  /* 0x0B55F6 subq.w #$1, d0 */
    goto pc_0B55FE;  /* 0x0B55F8 bra.b $b55fe */
pc_0B55FA:
    /* 0x0B55FA move.b (a2)+, (a1, d1.w) */
    value = rd8(m, r->a[2]);
    r->a[2] += 1u;
    wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[1], value);
pc_0B55FE:
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(0x1u));  /* 0x0B55FE addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) & (uint16_t)(0x3FFu));  /* 0x0B5600 andi.w #$3ff, d1 */
    /* 0x0B5604 dbra d0, $b55fa */
    r->d[0] = set_word(r->d[0], r->d[0] - 1u);
    if ((uint16_t)r->d[0] != 0xFFFFu) goto pc_0B55FA;
    /* 0x0B5608 rts */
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

/* ROM 0x0B574E: Execute the shared object-update code. */
static int local_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    bool zero = false;

    r->d[0] = 0u;  /* 0x0B574E moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));  /* 0x0B5750 move.b (a0), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) - (uint16_t)(0x1u));  /* 0x0B5752 subi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] << 3);  /* 0x0B5756 asl.w #$3, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(r->d[0]) + rd8(m, r->a[0] + 0x2u));  /* 0x0B5758 add.b $2(a0), d0 */
    push_long(m, r, r->a[5] + 0x7075u + (uint32_t)(int32_t)(int16_t)r->d[0]);  /* 0x0B575C pea.l $7075(a5, d0.w) */
    /* 0x0B5762 move.b $7075(a5, d0.w), d0 */
    value = rd8(m, r->a[5] + 0x7075u + (uint32_t)(int32_t)(int16_t)r->d[0]);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    zero = (uint8_t)(value) == 0u;
    if (zero) goto pc_0B577E;  /* 0x0B5768 beq.b $b577e */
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
    r->a[2] = r->a[5] + 0x7122u;  /* 0x0B577E lea.l $7122(a5), a2 */
    /* 0x0B5782 move.w #$68d, (a2)+ */
    wr16(m, r->a[2], (uint16_t)(0x68Du));
    r->a[2] += 2u;
    /* 0x0B5786 move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0]));
    r->a[2] += 1u;
    /* 0x0B5788 move.b $2(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x2u));
    r->a[2] += 1u;
    /* 0x0B578C move.b $3(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x3u));
    r->a[2] += 1u;
    /* 0x0B5790 move.b $4(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x4u));
    r->a[2] += 1u;
    /* 0x0B5794 bsr.w $b55ea */
    push_long(m, r, 0xB5798u);
    if (local_0B55EA(m, r) != 0) return -1;
    r->a[2] = r->a[5] + 0x7122u;  /* 0x0B5798 lea.l $7122(a5), a2 */
    /* 0x0B579C move.w #$68e, (a2)+ */
    wr16(m, r->a[2], (uint16_t)(0x68Eu));
    r->a[2] += 2u;
    /* 0x0B57A0 move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0]));
    r->a[2] += 1u;
    /* 0x0B57A2 move.b $2(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x2u));
    r->a[2] += 1u;
    /* 0x0B57A6 move.b $5(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x5u));
    r->a[2] += 1u;
    /* 0x0B57AA move.b $1(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x1u));
    r->a[2] += 1u;
    /* 0x0B57AE bsr.w $b55ea */
    push_long(m, r, 0xB57B2u);
    if (local_0B55EA(m, r) != 0) return -1;
    /* 0x0B57B2 movea.l (a7)+, a2 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = value;
    wr8(m, r->a[2], rd8(m, r->a[0] + 0x5u));  /* 0x0B57B4 move.b $5(a0), (a2) */
    /* 0x0B57B8 rts */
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

/* ROM 0x0835A0: Initialize a pair of effect timers. */
static int local_0835A0(const f3mem_t *m, f3regs_t *r)
{

    wr16(m, r->a[3], (uint16_t)(r->d[0]));  /* 0x0835A0 move.w d0, (a3) */
    wr16(m, r->a[3] + 0x2u, (uint16_t)(0xFFFFu));  /* 0x0835A2 move.w #$ffff, $2(a3) */
    /* 0x0835A8 rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_083012(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    bool zero = false;

    /* 0x083012 tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    if (!zero) goto pc_08303C;  /* 0x083016 bne.b $8303c */
    /* 0x083018 tst.b -$34ef(a5) */
    value = rd8(m, r->a[5] - 0x34EFu);
    zero = (uint8_t)(value) == 0u;
    if (zero) goto pc_08303C;  /* 0x08301C beq.b $8303c */
pc_08301E:
    /* 0x08301E jsr $835a0(pc) */
    push_long(m, r, 0x83022u);
    if (local_0835A0(m, r) != 0) return -1;
    r->a[3] = r->a[3] + 0x4u;  /* 0x083022 lea.l $4(a3), a3 */
    /* 0x083026 dbra d7, $8301e */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_08301E;
    push_word(m, r, (uint16_t)(0x4Fu));  /* 0x08302A move.w #$4f, -(a7) */
    /* 0x08302E jsr $b562a.l */
    push_long(m, r, 0x83034u);
    if (local_0B562A(m, r) != 0) return -1;
    r->a[7] = r->a[7] + 0x2u;  /* 0x083034 addq.l #$2, a7 */
    wr8(m, r->a[4] + 0x96u, 0u);  /* 0x083036 sf.b $96(a4) */
    /* 0x08303A rts */
    r->a[7] += 4u;
    return 0;
pc_08303C:
    wr8(m, r->a[4] + 0x96u, 0xFFu);  /* 0x08303C (no capture reaches it yet, not counted) st.b $96(a4) */
    /* 0x083040 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}
