/* ROM 0x0959F0: Pick target player, aim with RNG jitter, and compute X/Y velocities. */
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

/* ROM 0x009E4E: Signed 256-entry word table lookup at 0x009EF6 (cos). */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->a[0] = 0x009EF6u;
    /* 0x009E52 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFu);
    /* 0x009E56 move.w (a0, d0.w * 2), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));
    /* 0x009E5A ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    /* 0x009E5C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x009E5E: Signed 256-entry word table lookup at 0x009F76 (sin). */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E5E lea.l $9f76(pc), a0 */
    r->a[0] = 0x009F76u;
    /* 0x009E62 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFu);
    /* 0x009E66 move.w (a0, d0.w * 2), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));
    /* 0x009E6A ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    /* 0x009E6C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03A8EA: Select nearer active player slot into A1. */
static int sGl_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03A8EA movem.l $8(a4), d0-d1 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x03A8F0 move.b -$34ee(a5), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[5] - 0x34EEu));
    /* 0x03A8F4 beq.b $3a92a */
    if ((uint8_t)r->d[4] == 0)
        goto loc_03A92A;
    /* 0x03A8F6 btst.b #$1, d4 */
    /* 0x03A8FA beq.b $3a92a */
    if ((r->d[4] & 2u) == 0)
        goto loc_03A92A;
    /* 0x03A8FC btst.b #$0, d4 */
    /* 0x03A900 beq.b $3a930 */
    if ((r->d[4] & 1u) == 0)
        goto loc_03A930;
    /* 0x03A902 movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x03A906 movem.l -$34e4(a5), d2-d3 */
    r->d[2] = rd32(m, r->a[5] - 0x34E4u);
    r->d[3] = rd32(m, r->a[5] - 0x34E0u);
    /* 0x03A90C jsr $b7b6.l */
    push_long(m, r, 0x03A912u);
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    /* 0x03A912 move.w d1, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);
    /* 0x03A914 movem.l (a7)+, d0-d1 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0x03A918 movem.l -$33e4(a5), d2-d3 */
    r->d[2] = rd32(m, r->a[5] - 0x33E4u);
    r->d[3] = rd32(m, r->a[5] - 0x33E0u);
    /* 0x03A91E jsr $b7b6.l */
    push_long(m, r, 0x03A924u);
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    /* 0x03A924 cmp.w d4, d1 */
    /* 0x03A926 bls.b $3a930 */
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4])
        goto loc_03A930;
    /* 0x03A928 move.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
loc_03A92A:
    /* 0x03A92A lea.l -$34ec(a5), a1 */
    r->a[1] = r->a[5] - 0x34ECu;
    /* 0x03A92E rts */
    r->a[7] += 4u;
    return 0;
loc_03A930:
    /* 0x03A930 lea.l -$33ec(a5), a1 */
    r->a[1] = r->a[5] - 0x33ECu;
    /* 0x03A934 rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_0959F0(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0959F0 jsr $3a8ea.l */
    push_long(m, r, 0x0959F6u);
    if (sGl_03A8EA(m, r) < 0)
        return -1;
    /* 0x0959F6 move.l a1, $70(a4) */
    wr32(m, r->a[4] + 0x70u, r->a[1]);
    /* 0x0959FA move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    /* 0x0959FE move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x095A02 move.l $8(a1), d2 */
    r->d[2] = rd32(m, r->a[1] + 8u);
    /* 0x095A06 move.l $c(a1), d3 */
    r->d[3] = rd32(m, r->a[1] + 0xCu);
    /* 0x095A0A jsr $a6c2.l */
    push_long(m, r, 0x095A10u);
    if (Gl_00A6C2(m, r) < 0)
        return -1;
    /* 0x095A10 addq.b #$4, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)r->d[0] + 4u);
    /* 0x095A12 lsr.b #$3, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)r->d[0] >> 3u);
    /* 0x095A14 move.l -$7f0a(a5), d2 */
    r->d[2] = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x095A18 cmpi.w #$38, d1 */
    /* 0x095A1C bgt.b $95a30 */
    if ((int16_t)r->d[1] > 0x38) {
        /* 0x095A30 andi.l #$fff, d2 */
        r->d[2] &= 0xFFFu;
        /* 0x095A36 divs.w #$a, d2 */
        r->d[2] = divs_word(r->d[2], 0xAu);
        /* 0x095A3A swap d2 */
        r->d[2] = rotate_right(r->d[2], 16u);
        /* 0x095A3C subq.b #$6, d2 */
        r->d[2] = set_byte(r->d[2], (uint8_t)r->d[2] - 6u);
        /* 0x095A3E add.b d2, d0 */
        r->d[0] = set_byte(r->d[0], (uint8_t)r->d[0] + (uint8_t)r->d[2]);
    } else {
        /* 0x095A1E andi.l #$fff, d2 */
        r->d[2] &= 0xFFFu;
        /* 0x095A24 divs.w #$6, d2 */
        r->d[2] = divs_word(r->d[2], 6u);
        /* 0x095A28 swap d2 */
        r->d[2] = rotate_right(r->d[2], 16u);
        /* 0x095A2A subq.b #$4, d2 */
        r->d[2] = set_byte(r->d[2], (uint8_t)r->d[2] - 4u);
        /* 0x095A2C add.b d2, d0 */
        r->d[0] = set_byte(r->d[0], (uint8_t)r->d[0] + (uint8_t)r->d[2]);
        /* 0x095A2E bra.b $95a40 */
    }
    /* 0x095A40 lsl.b #$3, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] << 3u));
    /* 0x095A42 move.b d0, d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)r->d[0]);
    /* 0x095A44 lsl.w #$8, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] << 8u);
    /* 0x095A46 move.w d0, $38(a4) */
    wr16(m, r->a[4] + 0x38u, (uint16_t)r->d[0]);
    /* 0x095A4A move.w $74(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x74u));
    /* 0x095A4E move.b d1, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)r->d[1]);
    /* 0x095A50 jsr $9e5e.l */
    push_long(m, r, 0x095A56u);
    if (sGl_009E5E(m, r) < 0)
        return -1;
    /* 0x095A56 muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[2]);
    /* 0x095A58 asr.l #$8, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    /* 0x095A5A asr.l #$6, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    /* 0x095A5C move.l d0, $18(a4) */
    wr32(m, r->a[4] + 0x18u, r->d[0]);
    /* 0x095A60 move.b d1, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)r->d[1]);
    /* 0x095A62 jsr $9e4e.l */
    push_long(m, r, 0x095A68u);
    if (sGl_009E4E(m, r) < 0)
        return -1;
    /* 0x095A68 muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[2]);
    /* 0x095A6A asr.l #$8, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    /* 0x095A6C asr.l #$6, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    /* 0x095A6E move.l d0, $1c(a4) */
    wr32(m, r->a[4] + 0x1Cu, r->d[0]);
    /* 0x095A72 rts */
    r->a[7] += 4u;
    return 0;
}
