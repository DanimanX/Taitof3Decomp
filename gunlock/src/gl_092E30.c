/* ROM 0x092E30: Initialize and move the arcing projectile. */
#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t value)
{
    return (reg & 0xFFFFFF00u) | value;
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void angle_sine(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff, d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009EF6u + (uint32_t)idx * 2u); /* 0x009E56 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void angle_cosine(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff, d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009F76u + (uint32_t)idx * 2u); /* 0x009E66 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

int Gl_092E30(const f3mem_t *m, f3regs_t *r)
{
    /* 0x092F10–0x093148 are later dispatch states (no capture reaches them yet, not counted). */
    /* 0x092E30 tst.w -$5ce4(a5) */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) != 0) /* 0x092E34 bne.w $92ffa */
        goto clear_object;
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[5] - 0x34EFu)); /* 0x092E38 move.b -$34ef(a5), d0 */
    r->d[0] = set_byte(r->d[0], r->d[0] & 0x3u); /* 0x092E3C andi.b #$3, d0 */
    if ((uint8_t)r->d[0] == 0) /* 0x092E40 beq.w $92ffa */
        goto clear_object;
    wr32(m, r->a[4] + 0x28u, 0xC00u); /* 0x092E44 move.l #$c00, $28(a4) */
    wr32(m, r->a[4] + 0x2Cu, 0xC00u); /* 0x092E4C move.l #$c00, $2c(a4) */
    wr16(m, r->a[4] + 0x36u, 0x23u); /* 0x092E54 move.w #$23, $36(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5CF0u)); /* 0x092E5A move.w -$5cf0(a5), d0 */
    wr16(m, r->a[4] + 0x60u, rd16(m, 0x92D90u + 2u * (int16_t)r->d[0])); /* 0x092E5E move.w $ff30(a16, d0.w * 2), $60(a4) */
    wr32(m, r->a[4] + 0x64u, rd32(m, 0x92DB0u + 4u * (int16_t)r->d[0])); /* 0x092E66 move.l $ff48(a16, d0.w * 4), $64(a4) */
    wr32(m, r->a[4] + 0x68u, rd32(m, 0x92DF0u + 4u * (int16_t)r->d[0])); /* 0x092E6E move.l $92df0(pc, d0.w), $68(a4) */
    wr16(m, r->a[4] + 0x74u, 0); /* 0x092E74 clr.w $74(a4) */
    wr8(m, r->a[4] + 0x38u, rd8(m, r->a[4] + 0x41u)); /* 0x092E78 move.b $41(a4), $38(a4) */
    wr8(m, r->a[4] + 0x39u, 0); /* 0x092E7E clr.b $39(a4) */
    r->d[1] = set_byte(r->d[1], rd8(m, r->a[4] + 0x41u)); /* 0x092E82 move.b $41(a4), d1 */
    r->d[0] = set_byte(r->d[0], r->d[1]); /* 0x092E86 move.b d1, d0 */
    push_long(m, r, 0x92E8Eu); /* 0x092E88 jsr $9e5e.l */
    angle_cosine(m, r);
    r->d[0] = (int32_t)(int16_t)r->d[0] * (int16_t)rd16(m, r->a[4] + 0x60u); /* 0x092E8E muls.w $60(a4), d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x8u; /* 0x092E92 asr.l #$8, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x6u; /* 0x092E94 asr.l #$6, d0 */
    wr32(m, r->a[4] + 0x18u, r->d[0]); /* 0x092E96 move.l d0, $18(a4) */
    r->d[0] = set_byte(r->d[0], r->d[1]); /* 0x092E9A move.b d1, d0 */
    push_long(m, r, 0x92EA2u); /* 0x092E9C jsr $9e4e.l */
    angle_sine(m, r);
    r->d[0] = (int32_t)(int16_t)r->d[0] * (int16_t)rd16(m, r->a[4] + 0x60u); /* 0x092EA2 muls.w $60(a4), d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x8u; /* 0x092EA6 asr.l #$8, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x6u; /* 0x092EA8 asr.l #$6, d0 */
    wr32(m, r->a[4] + 0x1Cu, r->d[0]); /* 0x092EAA move.l d0, $1c(a4) */
    wr32(m, r->a[4] + 0x20u, 0); /* 0x092EAE clr.l $20(a4) */
    wr32(m, r->a[4] + 0x6Cu, rd32(m, r->a[4] + 0x8u)); /* 0x092EB2 move.l $8(a4), $6c(a4) */
    wr32(m, r->a[4] + 0x70u, rd32(m, r->a[4] + 0xCu)); /* 0x092EB8 move.l $c(a4), $70(a4) */
    wr32(m, r->a[4] + 0x10u, 0x4400u); /* 0x092EBE move.l #$4400, $10(a4) */
    wr32(m, r->a[4] + 0x4u, 0x92ECEu); /* 0x092EC6 move.l #$92ece, $4(a4) */
    /* 0x092ECE tst.w -$5ce4(a5) */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) != 0) /* 0x092ED2 bne.w $92ffa */
        goto clear_object;
    r->d[0] = rd32(m, r->a[4] + 0x6Cu); /* 0x092ED6 move.l $6c(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0x70u); /* 0x092EDA move.l $70(a4), d1 */
    r->d[2] = rd32(m, r->a[4] + 0x8u); /* 0x092EDE move.l $8(a4), d2 */
    r->d[3] = rd32(m, r->a[4] + 0xCu); /* 0x092EE2 move.l $c(a4), d3 */
    push_long(m, r, 0x92EECu); /* 0x092EE6 jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    /* 0x092EEC–0x092EF0: The launch point equals the current position, so the distance is zero. */
    r->d[0] = rd32(m, r->a[4] + 0x18u); /* 0x092EF2 move.l $18(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0x1Cu); /* 0x092EF6 move.l $1c(a4), d1 */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[0]); /* 0x092EFA add.l d0, $8(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]); /* 0x092EFE add.l d1, $c(a4) */
    wr16(m, r->a[4] + 0x74u, rd16(m, r->a[4] + 0x74u) + 0x1u); /* 0x092F02 addq.w #$1, $74(a4) */
    wr16(m, r->a[4] + 0x74u, rd16(m, r->a[4] + 0x74u) & 0x3u); /* 0x092F06 andi.w #$3, $74(a4) */
    goto draw_airborne; /* 0x092F0C bra.w $93088 */

clear_object:
    wr16(m, r->a[4], 0); /* 0x092FFA clr.w (a4) */
    r->a[7] += 4u; /* 0x092FFC rts */
    return 0;

draw_airborne:
    r->a[0] = 0xC472Au; /* 0x093088 lea.l $c472a.l, a0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u); /* 0x09308E movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    r->d[3] = set_word(r->d[3], 0x38u); /* 0x093094 move.w #$38, d3 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x74u)); /* 0x093098 move.w $74(a4), d5 */
    push_long(m, r, 0x930A2u); /* 0x09309C jsr $29b76.l */
    if (Gl_029B76(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], r->d[0] + 0x80u); /* 0x0930A2 addi.w #$80, d0 */
    /* 0x0930A6 cmpi.w #$100, d0 */
    if ((uint16_t)r->d[0] > (uint16_t)0x100u) /* 0x0930AA bhi.b $930b6 */
        goto at_0930B6;
    r->d[1] = set_word(r->d[1], r->d[1] + 0xB0u); /* 0x0930AC addi.w #$b0, d1 */
    /* 0x0930B0 cmpi.w #$160, d1 */
    if ((uint16_t)r->d[1] <= (uint16_t)0x160u) /* 0x0930B4 bls.b $930b8 */
        goto at_0930B8;

at_0930B6:
    wr16(m, r->a[4], 0); /* 0x0930B6 clr.w (a4) */

at_0930B8:
    r->a[7] += 4u; /* 0x0930B8 rts */
    return 0;
}
