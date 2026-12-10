/* ROM 0x08E8C2: Project attached or detached wings */
#include "gl_auto.h"


static int rom_02EB26(const f3mem_t *m, f3regs_t *r);
static int rom_08E6F8(const f3mem_t *m, f3regs_t *r);
static int rom_08E7DC(const f3mem_t *m, f3regs_t *r);

int Gl_08E8C2(const f3mem_t *m, f3regs_t *r)
{
    int negative = 0;

    /* 0x08E8C2 move.l (a7)+, $17c(a4) */
    wr32(m, r->a[4] + 0x17cu, rd32(m, r->a[7]));
    r->a[7] += 4u;
    /* 0x08E8C6 tst.w $21a(a4) */
    negative = (int16_t)(rd16(m, r->a[4] + 0x21au)) < 0;
    /* 0x08E8CA bpl.b $8e8d6 */
    if (!negative) goto L_08E8D6;
    /* 0x08E8CC jsr $8e6f8(pc) */
    push_long(m, r, 0x08E8D0u);
    if (rom_08E6F8(m, r) < 0)
        return -1;
    /* 0x08E8D0 jsr $8e7dc(pc) */
    push_long(m, r, 0x08E8D4u);
    if (rom_08E7DC(m, r) < 0)
        return -1;
    /* 0x08E8D4 bra.b $8e926 */
    goto L_08E926;
L_08E8D6:
    /* 0x08E8D6 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E8DA move.l $84(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x84u);
    /* 0x08E8DE move.l $88(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x88u);
    /* 0x08E8E2 sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x08E8E6 divs.w d2, d0 */
    {
        int32_t divisor = (int16_t)((uint16_t)r->d[2]);
        int64_t dividend = (int32_t)r->d[0];
        if (divisor == 0) return -1;
        int64_t quotient = dividend / divisor;
        if (quotient >= INT16_MIN && quotient <= INT16_MAX)
            r->d[0] = ((uint32_t)(uint16_t)(dividend % divisor) << 16) | (uint16_t)quotient;
    }
    /* 0x08E8E8 divs.w d2, d1 */
    {
        int32_t divisor = (int16_t)((uint16_t)r->d[2]);
        int64_t dividend = (int32_t)r->d[1];
        if (divisor == 0) return -1;
        int64_t quotient = dividend / divisor;
        if (quotient >= INT16_MIN && quotient <= INT16_MAX)
            r->d[1] = ((uint32_t)(uint16_t)(dividend % divisor) << 16) | (uint16_t)quotient;
    }
    /* 0x08E8EA move.w d0, $19c(a4) */
    wr16(m, r->a[4] + 0x19cu, (uint16_t)r->d[0]);
    /* 0x08E8EE move.w d1, $19e(a4) */
    wr16(m, r->a[4] + 0x19eu, (uint16_t)r->d[1]);
    /* 0x08E8F2 movem.l d0-d5, -(a7) */
    for (int i = 5; i >= 0; --i)
        push_long(m, r, r->d[i]);
    /* 0x08E8F6 jsr $8e6f8(pc) */
    push_long(m, r, 0x08E8FAu);
    if (rom_08E6F8(m, r) < 0)
        return -1;
    /* 0x08E8FA movem.l (a7)+, d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    r->a[7] += 24u;
    /* 0x08E8FE movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E902 move.l $90(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x90u);
    /* 0x08E906 move.l $94(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x94u);
    /* 0x08E90A sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x08E90E divs.w d2, d0 */
    {
        int32_t divisor = (int16_t)((uint16_t)r->d[2]);
        int64_t dividend = (int32_t)r->d[0];
        if (divisor == 0) return -1;
        int64_t quotient = dividend / divisor;
        if (quotient >= INT16_MIN && quotient <= INT16_MAX)
            r->d[0] = ((uint32_t)(uint16_t)(dividend % divisor) << 16) | (uint16_t)quotient;
    }
    /* 0x08E910 divs.w d2, d1 */
    {
        int32_t divisor = (int16_t)((uint16_t)r->d[2]);
        int64_t dividend = (int32_t)r->d[1];
        if (divisor == 0) return -1;
        int64_t quotient = dividend / divisor;
        if (quotient >= INT16_MIN && quotient <= INT16_MAX)
            r->d[1] = ((uint32_t)(uint16_t)(dividend % divisor) << 16) | (uint16_t)quotient;
    }
    /* 0x08E912 move.w d0, $1a0(a4) */
    wr16(m, r->a[4] + 0x1a0u, (uint16_t)r->d[0]);
    /* 0x08E916 move.w d1, $1a2(a4) */
    wr16(m, r->a[4] + 0x1a2u, (uint16_t)r->d[1]);
    /* 0x08E91A movem.l d0-d5, -(a7) */
    for (int i = 5; i >= 0; --i)
        push_long(m, r, r->d[i]);
    /* 0x08E91E jsr $8e7dc(pc) */
    push_long(m, r, 0x08E922u);
    if (rom_08E7DC(m, r) < 0)
        return -1;
    /* 0x08E922 movem.l (a7)+, d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    r->a[7] += 24u;
L_08E926:
    /* 0x08E926 movea.l $17c(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x17cu);
    /* 0x08E92A jmp (a0) */
    return 0;
}

/* ROM 0x02EB26: Queue a projected sprite with the alternate render handler */
static int rom_02EB26(const f3mem_t *m, f3regs_t *r)
{
    int negative = 0;
    int less = 0;
    int equal = 0;

    /* 0x02EB26 move.l d6, -(a7) */
    push_long(m, r, r->d[6]);
    /* 0x02EB28 move.w -$291a(a5), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] - 0x291au));
    /* 0x02EB2C cmpi.w #$7f, d6 */
    equal = (uint16_t)((uint16_t)r->d[6] - 0x7fu) == 0;
    negative = (int16_t)((uint16_t)r->d[6] - 0x7fu) < 0;
    less = (int16_t)((uint16_t)r->d[6]) < (int16_t)(0x7fu);
    /* 0x02EB30 bge.b $2eb6a */
    if (!less) goto L_02EB6A;
    /* 0x02EB32 tst.w d2 */
    equal = (uint16_t)((uint16_t)r->d[2]) == 0;
    negative = (int16_t)((uint16_t)r->d[2]) < 0;
    less = negative;
    /* 0x02EB34 beq.b $2eb6a */
    if (equal) goto L_02EB6A;
    /* 0x02EB36 bmi.b $2eb6a */
    if (negative) goto L_02EB6A;
    /* 0x02EB38 addq.w #$1, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] + 0x1u);
    /* 0x02EB3A move.w d6, -$291a(a5) */
    wr16(m, r->a[5] - 0x291au, (uint16_t)r->d[6]);
    /* 0x02EB3E movea.l -$2918(a5), a1 */
    r->a[1] = rd32(m, r->a[5] - 0x2918u);
    /* 0x02EB42 move.w d6, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[6]);
    r->a[1] += 2u;
    /* 0x02EB44 move.w d2, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[2]);
    r->a[1] += 2u;
    /* 0x02EB46 move.l a1, -$2918(a5) */
    wr32(m, r->a[5] - 0x2918u, r->a[1]);
    /* 0x02EB4A movea.l -$2914(a5), a1 */
    r->a[1] = rd32(m, r->a[5] - 0x2914u);
    /* 0x02EB4E clr.w (a1)+ */
    wr16(m, r->a[1], 0u);
    r->a[1] += 2u;
    /* 0x02EB50 move.w d4, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[4]);
    r->a[1] += 2u;
    /* 0x02EB52 move.w d3, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[3]);
    r->a[1] += 2u;
    /* 0x02EB54 move.w d0, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[0]);
    r->a[1] += 2u;
    /* 0x02EB56 move.w d1, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[1]);
    r->a[1] += 2u;
    /* 0x02EB58 move.w d5, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[5]);
    r->a[1] += 2u;
    /* 0x02EB5A move.l a0, (a1)+ */
    wr32(m, r->a[1], r->a[0]);
    r->a[1] += 4u;
    /* 0x02EB5C move.l #$326e4, (a1)+ */
    wr32(m, r->a[1], 0x326e4u);
    r->a[1] += 4u;
    /* 0x02EB62 move.l a1, -$2914(a5) */
    wr32(m, r->a[5] - 0x2914u, r->a[1]);
    /* 0x02EB66 move.l (a7)+, d6 */
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x02EB68 rts */
    r->a[7] += 4u;
    return 0;
L_02EB6A:
    /* 0x02EB6A (no capture reaches it yet, not counted) move.l (a7)+, d6 */
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x02EB6C (no capture reaches it yet, not counted) move.w #$7ff, d0 */
    r->d[0] = set_word(r->d[0], 0x7ffu);
    /* 0x02EB70 (no capture reaches it yet, not counted) move.w #$7ff, d1 */
    r->d[1] = set_word(r->d[1], 0x7ffu);
    /* 0x02EB74 (no capture reaches it yet, not counted) move.w #$ffff, d2 */
    r->d[2] = set_word(r->d[2], 0xffffu);
    /* 0x02EB78 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x08E6F8: Queue the left wing and update its flash timers */
static int rom_08E6F8(const f3mem_t *m, f3regs_t *r)
{
    int negative = 0;
    int less = 0;
    int equal = 0;

    /* 0x08E6F8 move.l (a7)+, $178(a4) */
    wr32(m, r->a[4] + 0x178u, rd32(m, r->a[7]));
    r->a[7] += 4u;
    /* 0x08E6FC tst.w $1c0(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c0u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c0u)) < 0;
    less = negative;
    /* 0x08E700 bpl.b $8e70e */
    if (!negative) goto L_08E70E;
    /* 0x08E702 tst.w $212(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x212u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x212u)) < 0;
    less = negative;
    /* 0x08E706 bmi.w $8e7d6 */
    if (negative) goto L_08E7D6;
    /* 0x08E70A subq.w #$1, $212(a4) */
    wr16(m, r->a[4] + 0x212u, rd16(m, r->a[4] + 0x212u) - 0x1u);
L_08E70E:
    /* 0x08E70E lea.l $c41ee.l, a0 */
    r->a[0] = 0x0C41EEu;
    /* 0x08E714 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E718 move.w #$30, d6 */
    r->d[6] = set_word(r->d[6], 0x30u);
    /* 0x08E71C muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E71E asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E720 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08E722 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08E726 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E728 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E72A add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E72C subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x1u);
    /* 0x08E72E cmpi.w #$88, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0x88u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0x88u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0x88u);
    /* 0x08E732 bne.b $8e73c */
    if (!equal) goto L_08E73C;
    /* 0x08E734 tst.w $1d2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d2u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d2u)) < 0;
    less = negative;
    /* 0x08E738 ble.b $8e73c */
    if (less || equal) goto L_08E73C;
    /* 0x08E73A moveq #$2, d3 */
    r->d[3] = 0x2u;
L_08E73C:
    /* 0x08E73C move.w $188(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x188u));
    /* 0x08E740 jsr $2edcc.l */
    push_long(m, r, 0x08E746u);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x08E746 lea.l $c421e.l, a0 */
    r->a[0] = 0x0C421Eu;
    /* 0x08E74C movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E750 move.w #$30, d6 */
    r->d[6] = set_word(r->d[6], 0x30u);
    /* 0x08E754 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E756 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E758 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08E75A move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08E75E muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E760 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E762 sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08E764 subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x1u);
    /* 0x08E766 cmpi.w #$88, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0x88u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0x88u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0x88u);
    /* 0x08E76A bne.b $8e78e */
    if (!equal) goto L_08E78E;
    /* 0x08E76C cmpi.b #$5, $1f2(a4) */
    equal = (uint8_t)(rd8(m, r->a[4] + 0x1f2u) - 0x5u) == 0;
    negative = (int8_t)(rd8(m, r->a[4] + 0x1f2u) - 0x5u) < 0;
    less = (int8_t)(rd8(m, r->a[4] + 0x1f2u)) < (int8_t)(0x5u);
    /* 0x08E772 bne.b $8e77e */
    if (!equal) goto L_08E77E;
    /* 0x08E774 tst.w $1d2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d2u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d2u)) < 0;
    less = negative;
    /* 0x08E778 ble.b $8e78e */
    if (less || equal) goto L_08E78E;
    /* 0x08E77A moveq #$2, d3 */
    r->d[3] = 0x2u;
    /* 0x08E77C bra.b $8e78e */
    goto L_08E78E;
L_08E77E:
    /* 0x08E77E tst.w $1ce(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1ceu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1ceu)) < 0;
    less = negative;
    /* 0x08E782 bmi.b $8e78e */
    if (negative) goto L_08E78E;
    /* 0x08E784 subq.w #$1, $1ce(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1ceu) - 0x1u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1ceu) - 0x1u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1ceu)) < (int16_t)(0x1u);
    wr16(m, r->a[4] + 0x1ceu, rd16(m, r->a[4] + 0x1ceu) - 0x1u);
    /* 0x08E788 bmi.b $8e78e */
    if (negative) goto L_08E78E;
    /* 0x08E78A move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xa0u);
L_08E78E:
    /* 0x08E78E moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08E790 move.b $1f2(a4), d5 */
    r->d[5] = (r->d[5] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[4] + 0x1f2u));
    /* 0x08E794 jsr $2ecce.l */
    push_long(m, r, 0x08E79Au);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E79A cmpi.w #$a0, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0xa0u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0xa0u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0xa0u);
    /* 0x08E79E bne.b $8e7cc */
    if (!equal) goto L_08E7CC;
    /* 0x08E7A0 move.w #$ffc1, d6 */
    r->d[6] = set_word(r->d[6], 0xffc1u);
    /* 0x08E7A4 lea.l $8b824(pc), a0 */
    r->a[0] = 0x08B824u;
    /* 0x08E7A8 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E7AC muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E7AE asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E7B0 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08E7B2 move.w #$fff4, d6 */
    r->d[6] = set_word(r->d[6], 0xfff4u);
    /* 0x08E7B6 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E7B8 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E7BA add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E7BC subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x2u);
    /* 0x08E7BE move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xa0u);
    /* 0x08E7C2 move.w #$ff90, d4 */
    r->d[4] = set_word(r->d[4], 0xff90u);
    /* 0x08E7C6 jsr $2eb26.l */
    push_long(m, r, 0x08E7CCu);
    if (rom_02EB26(m, r) < 0)
        return -1;
L_08E7CC:
    /* 0x08E7CC tst.w $1d2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d2u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d2u)) < 0;
    less = negative;
    /* 0x08E7D0 bmi.b $8e7d6 */
    if (negative) goto L_08E7D6;
    /* 0x08E7D2 subq.w #$1, $1d2(a4) */
    wr16(m, r->a[4] + 0x1d2u, rd16(m, r->a[4] + 0x1d2u) - 0x1u);
L_08E7D6:
    /* 0x08E7D6 movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x08E7DA jmp (a0) */
    return 0;
}

/* ROM 0x08E7DC: Queue the right wing and update its flash timers */
static int rom_08E7DC(const f3mem_t *m, f3regs_t *r)
{
    int negative = 0;
    int less = 0;
    int equal = 0;

    /* 0x08E7DC move.l (a7)+, $178(a4) */
    wr32(m, r->a[4] + 0x178u, rd32(m, r->a[7]));
    r->a[7] += 4u;
    /* 0x08E7E0 tst.w $1c2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c2u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c2u)) < 0;
    less = negative;
    /* 0x08E7E4 bpl.b $8e7f2 */
    if (!negative) goto L_08E7F2;
    /* 0x08E7E6 tst.w $214(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x214u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x214u)) < 0;
    less = negative;
    /* 0x08E7EA bmi.w $8e8bc */
    if (negative) goto L_08E8BC;
    /* 0x08E7EE subq.w #$1, $214(a4) */
    wr16(m, r->a[4] + 0x214u, rd16(m, r->a[4] + 0x214u) - 0x1u);
L_08E7F2:
    /* 0x08E7F2 lea.l $c41ee.l, a0 */
    r->a[0] = 0x0C41EEu;
    /* 0x08E7F8 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E7FC move.w #$30, d6 */
    r->d[6] = set_word(r->d[6], 0x30u);
    /* 0x08E800 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E802 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E804 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08E806 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08E80A muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E80C asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E80E add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E810 subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x1u);
    /* 0x08E812 cmpi.w #$88, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0x88u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0x88u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0x88u);
    /* 0x08E816 bne.b $8e820 */
    if (!equal) goto L_08E820;
    /* 0x08E818 tst.w $1d4(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d4u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d4u)) < 0;
    less = negative;
    /* 0x08E81C ble.b $8e820 */
    if (less || equal) goto L_08E820;
    /* 0x08E81E moveq #$2, d3 */
    r->d[3] = 0x2u;
L_08E820:
    /* 0x08E820 move.w $188(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x188u));
    /* 0x08E824 addq.w #$4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] + 0x4u);
    /* 0x08E826 jsr $2edcc.l */
    push_long(m, r, 0x08E82Cu);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x08E82C lea.l $c421e.l, a0 */
    r->a[0] = 0x0C421Eu;
    /* 0x08E832 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E836 move.w #$30, d6 */
    r->d[6] = set_word(r->d[6], 0x30u);
    /* 0x08E83A muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E83C asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E83E add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08E840 move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08E844 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E846 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E848 sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08E84A subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x1u);
    /* 0x08E84C cmpi.w #$88, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0x88u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0x88u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0x88u);
    /* 0x08E850 bne.b $8e874 */
    if (!equal) goto L_08E874;
    /* 0x08E852 cmpi.b #$5, $1f4(a4) */
    equal = (uint8_t)(rd8(m, r->a[4] + 0x1f4u) - 0x5u) == 0;
    negative = (int8_t)(rd8(m, r->a[4] + 0x1f4u) - 0x5u) < 0;
    less = (int8_t)(rd8(m, r->a[4] + 0x1f4u)) < (int8_t)(0x5u);
    /* 0x08E858 bne.b $8e864 */
    if (!equal) goto L_08E864;
    /* 0x08E85A tst.w $1d4(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d4u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d4u)) < 0;
    less = negative;
    /* 0x08E85E ble.b $8e874 */
    if (less || equal) goto L_08E874;
    /* 0x08E860 moveq #$2, d3 */
    r->d[3] = 0x2u;
    /* 0x08E862 bra.b $8e874 */
    goto L_08E874;
L_08E864:
    /* 0x08E864 tst.w $1d0(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d0u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d0u)) < 0;
    less = negative;
    /* 0x08E868 bmi.b $8e874 */
    if (negative) goto L_08E874;
    /* 0x08E86A subq.w #$1, $1d0(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d0u) - 0x1u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d0u) - 0x1u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1d0u)) < (int16_t)(0x1u);
    wr16(m, r->a[4] + 0x1d0u, rd16(m, r->a[4] + 0x1d0u) - 0x1u);
    /* 0x08E86E bmi.b $8e874 */
    if (negative) goto L_08E874;
    /* 0x08E870 move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xa0u);
L_08E874:
    /* 0x08E874 moveq #$6, d5 */
    r->d[5] = 0x6u;
    /* 0x08E876 add.b $1f4(a4), d5 */
    r->d[5] = (r->d[5] & 0xffffff00u) | (uint8_t)((uint8_t)r->d[5] + rd8(m, r->a[4] + 0x1f4u));
    /* 0x08E87A jsr $2ecce.l */
    push_long(m, r, 0x08E880u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E880 cmpi.w #$a0, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0xa0u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0xa0u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0xa0u);
    /* 0x08E884 bne.b $8e8b2 */
    if (!equal) goto L_08E8B2;
    /* 0x08E886 lea.l $8b824(pc), a0 */
    r->a[0] = 0x08B824u;
    /* 0x08E88A movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E88E move.w #$3e, d6 */
    r->d[6] = set_word(r->d[6], 0x3eu);
    /* 0x08E892 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E894 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E896 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08E898 move.w #$fff4, d6 */
    r->d[6] = set_word(r->d[6], 0xfff4u);
    /* 0x08E89C muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E89E asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E8A0 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E8A2 subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x2u);
    /* 0x08E8A4 move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xa0u);
    /* 0x08E8A8 move.w #$ff90, d4 */
    r->d[4] = set_word(r->d[4], 0xff90u);
    /* 0x08E8AC jsr $2eb26.l */
    push_long(m, r, 0x08E8B2u);
    if (rom_02EB26(m, r) < 0)
        return -1;
L_08E8B2:
    /* 0x08E8B2 tst.w $1d4(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d4u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d4u)) < 0;
    less = negative;
    /* 0x08E8B6 bmi.b $8e8bc */
    if (negative) goto L_08E8BC;
    /* 0x08E8B8 subq.w #$1, $1d4(a4) */
    wr16(m, r->a[4] + 0x1d4u, rd16(m, r->a[4] + 0x1d4u) - 0x1u);
L_08E8BC:
    /* 0x08E8BC movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x08E8C0 jmp (a0) */
    return 0;
}
