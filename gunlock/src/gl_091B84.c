/* ROM 0x091B84: Initialize 6-part cluster state, tick sub-timers, and draw. */
#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t v)
{
    return (reg & 0xFFFFFF00u) | v;
}

static uint32_t rotate_right(uint32_t v, uint32_t cnt)
{
    cnt &= 31u;
    return (v >> cnt) | (v << ((32u - cnt) & 31u));
}

static uint32_t divs_word(uint32_t reg, uint16_t div)
{
    int32_t n = (int32_t)reg;
    int32_t d = (int16_t)div;
    if (d == 0 || (n == INT32_MIN && d == -1))
        return reg;
    int32_t q = n / d;
    if (q < INT16_MIN || q > INT16_MAX)
        return reg;
    return ((uint32_t)(uint16_t)(n % d) << 16) | (uint16_t)q;
}

/* ROM 0x091D30: Clear 17x16-byte slots at A4+0x80 and pick 6 entry flags from RNG. */
static int sGl_091D30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t a0 = r->a[0];
    uint32_t a3;

    /* 0x091D30 lea.l $80(a4), a3 */
    a3 = r->a[4] + 0x80u;
    /* 0x091D34 moveq #$10, d0 */
    d0 = 0x10u;
    /* 0x091D36 moveq #$0, d1 */
    d1 = 0u;
loc_091D38:
    /* 0x091D38 move.l d1, (a3) */
    wr32(m, a3, d1);
    /* 0x091D3A move.l d1, $4(a3) */
    wr32(m, a3 + 4u, d1);
    /* 0x091D3E move.l d1, $8(a3) */
    wr32(m, a3 + 8u, d1);
    /* 0x091D42 lea.l $10(a3), a3 */
    a3 += 0x10u;
    /* 0x091D46 dbra d0, $91d38 */
    d0 = set_word(d0, d0 - 1u);
    if ((uint16_t)d0 != 0xFFFFu)
        goto loc_091D38;

    /* 0x091D4A move.l -$7f0a(a5), d0 */
    d0 = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x091D4E move.l d0, d1 */
    d1 = d0;
    /* 0x091D50 andi.l #$ff, d1 */
    d1 &= 0xFFu;
    /* 0x091D56 divs.w #$5, d1 */
    d1 = divs_word(d1, 5u);
    /* 0x091D5A swap d1 */
    d1 = rotate_right(d1, 16u);
    /* 0x091D5C move.b d1, d2 */
    d2 = set_byte(d2, (uint8_t)d1);

    /* 0x091D5E ror.l #$3, d0 */
    d0 = rotate_right(d0, 3u);
    /* 0x091D60 move.l d0, d1 */
    d1 = d0;
    /* 0x091D62 andi.l #$ff, d1 */
    d1 &= 0xFFu;
    /* 0x091D68 divs.w #$5, d1 */
    d1 = divs_word(d1, 5u);
    /* 0x091D6C swap d1 */
    d1 = rotate_right(d1, 16u);
    /* 0x091D6E move.b d1, d3 */
    d3 = set_byte(d3, (uint8_t)d1);

    /* 0x091D70 ror.l #$3, d0 */
    d0 = rotate_right(d0, 3u);
    /* 0x091D72 move.l d0, d1 */
    d1 = d0;
    /* 0x091D74 andi.l #$ff, d1 */
    d1 &= 0xFFu;
    /* 0x091D7A divs.w #$17, d1 */
    d1 = divs_word(d1, 0x17u);
    /* 0x091D7E swap d1 */
    d1 = rotate_right(d1, 16u);
    /* 0x091D80 move.b d1, d4 */
    d4 = set_byte(d4, (uint8_t)d1);

    /* 0x091D82 lea.l $80(a4), a3 */
    a3 = r->a[4] + 0x80u;
    /* 0x091D86 ext.w d2 */
    d2 = set_word(d2, (uint16_t)(int16_t)(int8_t)d2);
    /* 0x091D88 move.w d2, d1 */
    d1 = set_word(d1, (uint16_t)d2);
    /* 0x091D8A muls.w #$10, d2 */
    d2 = (uint32_t)((int32_t)(int16_t)d2 * 0x10);
    /* 0x091D8E move.w #$8000, (a3, d2.w) */
    wr16(m, a3 + (int16_t)d2, 0x8000u);

    /* 0x091D94 cmp.b d1, d3 */
    /* 0x091D96 bne.b $91da4 */
    if ((uint8_t)d3 != (uint8_t)d1)
        goto loc_091DA4;
    /* 0x091D98 cmpi.b #$3, d3 */
    /* 0x091D9C bgt.b $91da2 */
    if ((int8_t)d3 > 3)
        goto loc_091DA2;
    /* 0x091D9E addq.b #$1, d3 */
    d3 = set_byte(d3, (uint8_t)d3 + 1u);
    /* 0x091DA0 bra.b $91da4 */
    goto loc_091DA4;
loc_091DA2:
    /* 0x091DA2 subq.b #$1, d3 */
    d3 = set_byte(d3, (uint8_t)d3 - 1u);
loc_091DA4:
    /* 0x091DA4 ext.w d3 */
    d3 = set_word(d3, (uint16_t)(int16_t)(int8_t)d3);
    /* 0x091DA6 muls.w #$10, d3 */
    d3 = (uint32_t)((int32_t)(int16_t)d3 * 0x10);
    /* 0x091DAA move.w #$8005, (a3, d3.w) */
    wr16(m, a3 + (int16_t)d3, 0x8005u);

    /* 0x091DB0 ext.w d4 */
    d4 = set_word(d4, (uint16_t)(int16_t)(int8_t)d4);
    /* 0x091DB2 lea.l $91dd4(pc, d4.w * 8), a0 */
    a0 = 0x091DD4u + (uint32_t)((int32_t)(int16_t)d4 * 8);
    /* 0x091DB6 nop */
    /* 0x091DB8 moveq #$5, d1 */
    d1 = 5u;
    /* 0x091DBA moveq #$0, d2 */
    d2 = 0u;
loc_091DBC:
    /* 0x091DBC tst.w (a3) */
    /* 0x091DBE bmi.b $91dca */
    if ((int16_t)rd16(m, a3) < 0)
        goto loc_091DCA;
    /* 0x091DC0 move.w (a0, d2.w * 2), (a3) */
    wr16(m, a3, rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d2 * 2)));
    /* 0x091DC4 addi.w #$8000, (a3) */
    wr16(m, a3, rd16(m, a3) + 0x8000u);
    /* 0x091DC8 addq.w #$1, d2 */
    d2 = set_word(d2, d2 + 1u);
loc_091DCA:
    /* 0x091DCA lea.l $10(a3), a3 */
    a3 += 0x10u;
    /* 0x091DCE dbra d1, $91dbc */
    d1 = set_word(d1, d1 - 1u);
    if ((uint16_t)d1 != 0xFFFFu)
        goto loc_091DBC;

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[3] = a3;
    /* 0x091DD2 rts */
    r->a[7] = sp + 4u;
    return 0;
}

int Gl_091B84(const f3mem_t *m, f3regs_t *r)
{
    /* 0x091B84 move.w #$6, $64(a4) */
    wr16(m, r->a[4] + 0x64u, 6u);
    /* 0x091B8A clr.w $66(a4) */
    wr16(m, r->a[4] + 0x66u, 0u);
    /* 0x091B8E jsr $91d30(pc) */
    push_long(m, r, 0x091B92u);
    if (sGl_091D30(m, r) < 0)
        return -1;
    /* 0x091B92 move.l #$91b9a, $4(a4) */
    wr32(m, r->a[4] + 4u, 0x091B9Au);
    /* 0x091B9A tst.w -$5ce4(a5) */
    /* 0x091B9E bne.w $91d14 */
    if ((int16_t)rd16(m, r->a[5] - 0x5CE4u) != 0) {
        /* 0x091D14 clr.w (a4) */
        wr16(m, r->a[4], 0u);
        /* 0x091D16 rts */
        r->a[7] += 4u;
        return 0;
    }
    /* 0x091BA2 movea.l $60(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x60u);
    /* 0x091BA6 move.l (a0)+, $8(a4) */
    wr32(m, r->a[4] + 8u, rd32(m, r->a[0]));
    r->a[0] += 4u;
    /* 0x091BAA move.l (a0), $c(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[0]));
    /* 0x091BAE tst.w $64(a4) */
    /* 0x091BB2 beq.b $91bcc */
    if ((int16_t)rd16(m, r->a[4] + 0x64u) != 0) {
        /* 0x091BB4 tst.w $66(a4) */
        /* 0x091BB8 bne.b $91bc8 */
        if ((int16_t)rd16(m, r->a[4] + 0x66u) == 0) {
            /* 0x091BBA jsr $91c1c(pc) */
            push_long(m, r, 0x091BBEu);
            if (Gl_091C1C(m, r) < 0)
                return -1;
            /* 0x091BBE move.w #$a, $66(a4) */
            wr16(m, r->a[4] + 0x66u, 0xAu);
            /* 0x091BC4 subq.w #$1, $64(a4) */
            wr16(m, r->a[4] + 0x64u, rd16(m, r->a[4] + 0x64u) - 1u);
        }
        /* 0x091BC8 subq.w #$1, $66(a4) */
        wr16(m, r->a[4] + 0x66u, rd16(m, r->a[4] + 0x66u) - 1u);
    }
    /* 0x091BCC jsr $91bd4(pc) */
    push_long(m, r, 0x091BD0u);
    if (Gl_091BD4(m, r) < 0)
        return -1;
    /* 0x091BD0 bra.w $91c6e */
    return Gl_091C6E(m, r);
}
