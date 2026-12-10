#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t value)
{
    return (reg & 0xFFFFFF00u) | value;
}

static int local_09229A(const f3mem_t *m, f3regs_t *r);

static int local_0921BC(const f3mem_t *m, f3regs_t *r);

static int local_09217A(const f3mem_t *m, f3regs_t *r);

static int local_092252(const f3mem_t *m, f3regs_t *r);

static int local_009E4E(const f3mem_t *m, f3regs_t *r);

static int local_009E5E(const f3mem_t *m, f3regs_t *r);

/* ROM 0x09229A: Initialize the twelve projectile slots and their velocity vectors. */
static int local_09229A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x09229A move.b $41(a4), d1 */
    r->d[1] = set_byte(r->d[1], rd8(m, r->a[4] + 0x41u));
    /* 0x09229E lea.l $80(a4), a3 */
    r->a[3] = r->a[4] + 0x80u;
    /* 0x0922A2 move.w #$b, d7 */
    r->d[7] = set_word(r->d[7], 0xBu);
loc_0922A6:
    /* 0x0922A6 clr.w (a3) */
    wr16(m, r->a[3], 0u);
    /* 0x0922A8 moveq #$0, d2 */
    r->d[2] = 0u;
    /* 0x0922AA move.b d1, d2 */
    r->d[2] = set_byte(r->d[2], r->d[1]);
    /* 0x0922AC addq.b #$4, d2 */
    r->d[2] = set_byte(r->d[2], r->d[2] + 4u);
    /* 0x0922AE lsr.w #$3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2]) >> 3u);
    /* 0x0922B0 move.w d2, $2(a3) */
    wr16(m, r->a[3] + 2u, r->d[2]);
    /* 0x0922B4 move.w $72(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x72u));
    /* 0x0922B8 move.b d1, d0 */
    r->d[0] = set_byte(r->d[0], r->d[1]);
    /* 0x0922BA jsr $9e5e.l */
    push_long(m, r, 0x922C0u);
    if (local_009E5E(m, r) < 0)
        return -1;
    /* 0x0922C0 muls.w d2, d0 */
    r->d[0] = (uint32_t)(int16_t)(r->d[0]) * (uint32_t)(int16_t)(r->d[2]);
    /* 0x0922C2 asr.l #$4, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 4u;
    /* 0x0922C4 asr.l #$6, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 6u;
    /* 0x0922C6 move.w d0, $c(a3) */
    wr16(m, r->a[3] + 0xCu, r->d[0]);
    /* 0x0922CA move.b d1, d0 */
    r->d[0] = set_byte(r->d[0], r->d[1]);
    /* 0x0922CC jsr $9e4e.l */
    push_long(m, r, 0x922D2u);
    if (local_009E4E(m, r) < 0)
        return -1;
    /* 0x0922D2 muls.w d2, d0 */
    r->d[0] = (uint32_t)(int16_t)(r->d[0]) * (uint32_t)(int16_t)(r->d[2]);
    /* 0x0922D4 asr.l #$4, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 4u;
    /* 0x0922D6 asr.l #$6, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 6u;
    /* 0x0922D8 move.w d0, $e(a3) */
    wr16(m, r->a[3] + 0xEu, r->d[0]);
    /* 0x0922DC clr.l $4(a3) */
    wr32(m, r->a[3] + 4u, 0u);
    /* 0x0922E0 clr.l $8(a3) */
    wr32(m, r->a[3] + 8u, 0u);
    /* 0x0922E4 add.b $70(a4), d1 */
    r->d[1] = set_byte(r->d[1], r->d[1] + rd8(m, r->a[4] + 0x70u));
    /* 0x0922E8 adda.w #$10, a3 */
    r->a[3] = r->a[3] + 0x10u;
    /* 0x0922EC dbra d7, $922a6 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != UINT16_MAX)
        goto loc_0922A6;
    /* 0x0922F0 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0921BC: Start the next free projectile slot. */
static int local_0921BC(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0921BC lea.l $80(a4), a1 */
    r->a[1] = r->a[4] + 0x80u;
    /* 0x0921C0 move.w #$b, d6 */
    r->d[6] = set_word(r->d[6], 0xBu);
loc_0921C4:
    /* 0x0921C4 tst.w (a1) */
    /* 0x0921C6 beq.b $921d2 */
    if ((uint16_t)(rd16(m, r->a[1])) == 0)
        goto loc_0921D2;
    /* 0x0921C8 adda.w #$10, a1 */
    r->a[1] = r->a[1] + 0x10u;
    /* 0x0921CC dbra d6, $921c4 */
    r->d[6] = set_word(r->d[6], r->d[6] - 1u);
    if ((uint16_t)r->d[6] != UINT16_MAX)
        goto loc_0921C4;
    /* 0x0921D0 rts */
    r->a[7] += 4u;
    return 0;
loc_0921D2:
    /* 0x0921D2 move.b -$34ef(a5), d0 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[5] - 0x34EFu));
    /* 0x0921D6 andi.b #$3, d0 */
    r->d[0] = set_byte(r->d[0], r->d[0] & 3u);
    /* 0x0921DA beq.w $9224c */
    if ((uint8_t)(r->d[0]) == 0)
        goto loc_09224C;
    /* 0x0921DE tst.b $43(a4) */
    /* 0x0921E2 bne.w $9224c */
    if ((uint8_t)(rd8(m, r->a[4] + 0x43u)) != 0)
        goto loc_09224C;
    /* 0x0921E6 move.w #$1, (a1) */
    wr16(m, r->a[1], 1u);
    /* 0x0921EA move.l $8(a4), $4(a1) */
    wr32(m, r->a[1] + 4u, rd32(m, r->a[4] + 8u));
    /* 0x0921F0 move.l $c(a4), $8(a1) */
    wr32(m, r->a[1] + 8u, rd32(m, r->a[4] + 0xCu));
    /* 0x0921F6 move.b $71(a4), d1 */
    r->d[1] = set_byte(r->d[1], rd8(m, r->a[4] + 0x71u));
    /* 0x0921FA move.b d1, d0 */
    r->d[0] = set_byte(r->d[0], r->d[1]);
    /* 0x0921FC jsr $9e5e.l */
    push_long(m, r, 0x92202u);
    if (local_009E5E(m, r) < 0)
        return -1;
    /* 0x092202 muls.w #$c, d0 */
    r->d[0] = (uint32_t)(int16_t)(r->d[0]) * (uint32_t)(int16_t)(0xCu);
    /* 0x092206 asr.l #$6, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 6u;
    /* 0x092208 add.l d0, $4(a1) */
    wr32(m, r->a[1] + 4u, rd32(m, r->a[1] + 4u) + r->d[0]);
    /* 0x09220C move.b d1, d0 */
    r->d[0] = set_byte(r->d[0], r->d[1]);
    /* 0x09220E jsr $9e4e.l */
    push_long(m, r, 0x92214u);
    if (local_009E4E(m, r) < 0)
        return -1;
    /* 0x092214 muls.w #$c, d0 */
    r->d[0] = (uint32_t)(int16_t)(r->d[0]) * (uint32_t)(int16_t)(0xCu);
    /* 0x092218 asr.l #$6, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 6u;
    /* 0x09221A add.l d0, $8(a1) */
    wr32(m, r->a[1] + 8u, rd32(m, r->a[1] + 8u) + r->d[0]);
    /* 0x09221E move.b $70(a4), d0 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[4] + 0x70u));
    /* 0x092222 add.b d0, $71(a4) */
    wr8(m, r->a[4] + 0x71u, rd8(m, r->a[4] + 0x71u) + r->d[0]);
    /* 0x092226 move.l $4(a1), d0 */
    r->d[0] = rd32(m, r->a[1] + 4u);
    /* 0x09222A move.l $8(a1), d1 */
    r->d[1] = rd32(m, r->a[1] + 8u);
    /* 0x09222E sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x092232 asr.l #$8, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 8u;
    /* 0x092234 asr.l #$8, d1 */
    r->d[1] = (int32_t)(r->d[1]) >> 8u;
    /* 0x092236 addi.w #$80, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x80u);
    /* 0x09223A cmpi.w #$100, d0 */
    /* 0x09223E bhi.b $9224c */
    if ((uint16_t)(r->d[0]) > (uint16_t)(0x100u))
        goto loc_09224C;
    /* 0x092240 addi.w #$b0, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0xB0u);
    /* 0x092244 cmpi.w #$160, d1 */
    /* 0x092248 bhi.b $9224c */
    if ((uint16_t)(r->d[1]) > (uint16_t)(0x160u))
        goto loc_09224C;
    /* 0x09224A rts */
    r->a[7] += 4u;
    return 0;
loc_09224C:
    /* 0x09224C move.w #$ffff, (a1) */
    wr16(m, r->a[1], 0xFFFFu);
    /* 0x092250 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x09217A: Draw the central effect and advance its animation. */
static int local_09217A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x09217A cmpi.w #$3, $74(a4) */
    /* 0x092180 bge.b $921b4 */
    if ((int16_t)(rd16(m, r->a[4] + 0x74u)) >= (int16_t)(3u))
        goto loc_0921B4;
    /* 0x092182 lea.l $c0bb4.l, a0 */
    r->a[0] = 0xC0BB4u;
    /* 0x092188 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    /* 0x09218C move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x092190 move.w #$c, d3 */
    r->d[3] = set_word(r->d[3], 0xCu);
    /* 0x092194 move.w $74(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x74u));
    /* 0x092198 move.w $921b6(pc, d5.w), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, 0x921B6u + (uint32_t)(int32_t)(int16_t)r->d[5] * 2u));
    /* 0x09219C nop */
    /* 0x09219E jsr $2d184.l */
    push_long(m, r, 0x921A4u);
    if (Gl_02D184(m, r) < 0)
        return -1;
    /* 0x0921A4 addq.w #$1, $74(a4) */
    wr16(m, r->a[4] + 0x74u, rd16(m, r->a[4] + 0x74u) + 1u);
    /* 0x0921A8 tst.w $6e(a4) */
    /* 0x0921AC bmi.b $921b4 */
    if ((int16_t)(rd16(m, r->a[4] + 0x6Eu)) < 0)
        goto loc_0921B4;
    /* 0x0921AE andi.w #$1, $74(a4) */
    wr16(m, r->a[4] + 0x74u, rd16(m, r->a[4] + 0x74u) & 1u);
loc_0921B4:
    /* 0x0921B4 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x092252: Draw active projectiles and retire those outside the screen. */
static int local_092252(const f3mem_t *m, f3regs_t *r)
{
    /* 0x092252 lea.l $80(a4), a3 */
    r->a[3] = r->a[4] + 0x80u;
    /* 0x092256 move.w #$b, d7 */
    r->d[7] = set_word(r->d[7], 0xBu);
loc_09225A:
    /* 0x09225A tst.w (a3) */
    /* 0x09225C ble.b $92290 */
    if ((int16_t)(rd16(m, r->a[3])) <= 0)
        goto loc_092290;
    /* 0x09225E lea.l $c445c.l, a0 */
    r->a[0] = 0xC445Cu;
    /* 0x092264 movem.l $4(a3), d0-d2 */
    r->d[0] = rd32(m, r->a[3] + 4u);
    r->d[1] = rd32(m, r->a[3] + 4u + 4u);
    r->d[2] = rd32(m, r->a[3] + 4u + 8u);
    /* 0x09226A move.w #$1c, d3 */
    r->d[3] = set_word(r->d[3], 0x1Cu);
    /* 0x09226E move.w $2(a3), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[3] + 2u));
    /* 0x092272 jsr $2d784.l */
    push_long(m, r, 0x92278u);
    if (Gl_02D784(m, r) < 0)
        return -1;
    /* 0x092278 addi.w #$80, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x80u);
    /* 0x09227C cmpi.w #$100, d0 */
    /* 0x092280 bhi.b $9228c */
    if ((uint16_t)(r->d[0]) > (uint16_t)(0x100u))
        goto loc_09228C;
    /* 0x092282 addi.w #$b0, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0xB0u);
    /* 0x092286 cmpi.w #$160, d1 */
    /* 0x09228A bls.b $92290 */
    if ((uint16_t)(r->d[1]) <= (uint16_t)(0x160u))
        goto loc_092290;
loc_09228C:
    /* 0x09228C move.w #$ffff, (a3) */
    wr16(m, r->a[3], 0xFFFFu);
loc_092290:
    /* 0x092290 adda.w #$10, a3 */
    r->a[3] = r->a[3] + 0x10u;
    /* 0x092294 dbra d7, $9225a */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != UINT16_MAX)
        goto loc_09225A;
    /* 0x092298 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x009E4E: Look up the signed sine component. */
static int local_009E4E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->a[0] = 0x9EF6u;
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

/* ROM 0x009E5E: Look up the signed cosine component. */
static int local_009E5E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E5E lea.l $9f76(pc), a0 */
    r->a[0] = 0x9F76u;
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

/* ROM 0x092064: Initialize, update, and draw the rotating projectile pattern. */
int Gl_092064(const f3mem_t *m, f3regs_t *r)
{
    /* 0x092064 move.b -$34ef(a5), d0 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[5] - 0x34EFu));
    /* 0x092068 andi.b #$3, d0 */
    r->d[0] = set_byte(r->d[0], r->d[0] & 3u);
    /* 0x09206C beq.w $9215a */
    if ((uint8_t)(r->d[0]) == 0)
        goto loc_09215A;
    /* 0x092070 tst.w -$5ce4(a5) */
    /* 0x092074 bne.w $9215a */
    if ((uint16_t)(rd16(m, r->a[5] - 0x5CE4u)) != 0)
        goto loc_09215A;
    /* 0x092078 tst.b $43(a4) */
    /* 0x09207C bne.w $9215a */
    if ((uint8_t)(rd8(m, r->a[4] + 0x43u)) != 0)
        goto loc_09215A;
    /* 0x092080 movea.l $60(a4), a1 */
    r->a[1] = rd32(m, r->a[4] + 0x60u);
    /* 0x092084 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    /* 0x092088 sub.l $8(a1), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[1] + 8u);
    /* 0x09208C move.l d0, $64(a4) */
    wr32(m, r->a[4] + 0x64u, r->d[0]);
    /* 0x092090 move.l $c(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xCu);
    /* 0x092094 sub.l $c(a1), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[1] + 0xCu);
    /* 0x092098 move.l d0, $68(a4) */
    wr32(m, r->a[4] + 0x68u, r->d[0]);
    /* 0x09209C move.w #$b, $6e(a4) */
    wr16(m, r->a[4] + 0x6Eu, 0xBu);
    /* 0x0920A2 clr.w $6c(a4) */
    wr16(m, r->a[4] + 0x6Cu, 0u);
    /* 0x0920A6 clr.w $74(a4) */
    wr16(m, r->a[4] + 0x74u, 0u);
    /* 0x0920AA move.b $41(a4), $71(a4) */
    wr8(m, r->a[4] + 0x71u, rd8(m, r->a[4] + 0x41u));
    /* 0x0920B0 move.b #$8, d0 */
    r->d[0] = set_byte(r->d[0], 8u);
    /* 0x0920B4 tst.b $42(a4) */
    /* 0x0920B8 beq.b $920bc */
    if ((uint8_t)(rd8(m, r->a[4] + 0x42u)) == 0)
        goto loc_0920BC;
    /* 0x0920BA neg.b d0 */
    r->d[0] = set_byte(r->d[0], 0u - r->d[0]);
loc_0920BC:
    /* 0x0920BC move.b d0, $70(a4) */
    wr8(m, r->a[4] + 0x70u, r->d[0]);
    /* 0x0920C0 move.w -$5cf0(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5CF0u));
    /* 0x0920C4 move.w $22c(a16, d0.w * 2), $72(a4) */
    wr16(m, r->a[4] + 0x72u, rd16(m, 0x922F2u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));
    /* 0x0920CC jsr $9229a(pc) */
    push_long(m, r, 0x920D0u);
    if (local_09229A(m, r) < 0)
        return -1;
    /* 0x0920D0 move.l #$920d8, $4(a4) */
    wr32(m, r->a[4] + 4u, 0x920D8u);
    /* 0x0920D8 tst.w -$5ce4(a5) */
    /* 0x0920DC bne.w $9215a */
    if ((uint16_t)(rd16(m, r->a[5] - 0x5CE4u)) != 0)
        goto loc_09215A;
    /* 0x0920E0 movea.l $60(a4), a1 */
    r->a[1] = rd32(m, r->a[4] + 0x60u);
    /* 0x0920E4 move.l $8(a1), d0 */
    r->d[0] = rd32(m, r->a[1] + 8u);
    /* 0x0920E8 add.l $64(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x64u);
    /* 0x0920EC move.l $c(a1), d1 */
    r->d[1] = rd32(m, r->a[1] + 0xCu);
    /* 0x0920F0 add.l $68(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x68u);
    /* 0x0920F4 move.l d0, $8(a4) */
    wr32(m, r->a[4] + 8u, r->d[0]);
    /* 0x0920F8 move.l d1, $c(a4) */
    wr32(m, r->a[4] + 0xCu, r->d[1]);
    /* 0x0920FC jsr $9215e(pc) */
    push_long(m, r, 0x92100u);
    if (Gl_09215E(m, r) < 0)
        return -1;
    /* 0x092100 bne.b $9215a */
    if ((uint32_t)(r->d[0]) != 0)
        goto loc_09215A;
    /* 0x092102 tst.w $6e(a4) */
    /* 0x092106 bmi.b $9211c */
    if ((int16_t)(rd16(m, r->a[4] + 0x6Eu)) < 0)
        goto loc_09211C;
    /* 0x092108 subq.w #$1, $6c(a4) */
    wr16(m, r->a[4] + 0x6Cu, rd16(m, r->a[4] + 0x6Cu) - 1u);
    /* 0x09210C bpl.b $9211c */
    if ((int16_t)(rd16(m, r->a[4] + 0x6Cu)) >= 0)
        goto loc_09211C;
    /* 0x09210E jsr $921bc(pc) */
    push_long(m, r, 0x92112u);
    if (local_0921BC(m, r) < 0)
        return -1;
    /* 0x092112 subq.w #$1, $6e(a4) */
    wr16(m, r->a[4] + 0x6Eu, rd16(m, r->a[4] + 0x6Eu) - 1u);
    /* 0x092116 move.w #$1, $6c(a4) */
    wr16(m, r->a[4] + 0x6Cu, 1u);
loc_09211C:
    /* 0x09211C lea.l $80(a4), a3 */
    r->a[3] = r->a[4] + 0x80u;
    /* 0x092120 move.w #$b, d7 */
    r->d[7] = set_word(r->d[7], 0xBu);
loc_092124:
    /* 0x092124 tst.w (a3) */
    /* 0x092126 ble.b $9214a */
    if ((int16_t)(rd16(m, r->a[3])) <= 0)
        goto loc_09214A;
    /* 0x092128 move.w $c(a3), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0xCu));
    /* 0x09212C ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    /* 0x09212E add.l d0, $4(a3) */
    wr32(m, r->a[3] + 4u, rd32(m, r->a[3] + 4u) + r->d[0]);
    /* 0x092132 move.w $e(a3), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0xEu));
    /* 0x092136 ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    /* 0x092138 add.l d0, $8(a3) */
    wr32(m, r->a[3] + 8u, rd32(m, r->a[3] + 8u) + r->d[0]);
    /* 0x09213C move.l $4(a3), d0 */
    r->d[0] = rd32(m, r->a[3] + 4u);
    /* 0x092140 move.l $8(a3), d1 */
    r->d[1] = rd32(m, r->a[3] + 8u);
    /* 0x092144 jsr $258d8.l */
    push_long(m, r, 0x9214Au);
    if (Gl_0258D8(m, r) < 0)
        return -1;
loc_09214A:
    /* 0x09214A adda.w #$10, a3 */
    r->a[3] = r->a[3] + 0x10u;
    /* 0x09214E dbra d7, $92124 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != UINT16_MAX)
        goto loc_092124;
    /* 0x092152 jsr $9217a(pc) */
    push_long(m, r, 0x92156u);
    if (local_09217A(m, r) < 0)
        return -1;
    /* 0x092156 bra.w $92252 */
    /* The tail preserves the high words of D3, D5 and D7. */
    return local_092252(m, r);
loc_09215A:
    /* 0x09215A clr.w (a4) */
    wr16(m, r->a[4], 0u);
    /* 0x09215C rts */
    r->a[7] += 4u;
    return 0;
}
