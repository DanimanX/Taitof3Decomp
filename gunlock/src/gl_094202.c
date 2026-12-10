/* ROM 0x094202: Initialize the homing projectile and advance its launch state. */
#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t value)
{
    return (reg & 0xFFFFFF00u) | value;
}

static uint32_t rotate_right(uint32_t value, unsigned count)
{
    count &= 31u;
    return (value >> count) | (value << ((32u - count) & 31u));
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

/* ROM 0x0944C4: Queue the launch palette, preserving the high word of D1. */
static int queue_launch_palette(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x094526u;                                  /* 0x0944C4 */
    uint32_t palette = rd8(m, r->a[4] + 0x41u);           /* 0x0944CA–0x0944CE */
    r->d[0] = (uint16_t)((palette << 7) + 0x4984u);       /* 0x0944D0–0x0944D2 */
    r->d[1] = set_word(r->d[1], 0xEu);                     /* 0x0944D6 */
    push_long(m, r, 0x0944E0u);                            /* 0x0944DA */
    if (Gl_002C50(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                         /* 0x0944E0 */
    return 0;
}

int Gl_094202(const f3mem_t *m, f3regs_t *r)
{
    /* 0x094306 and 0x094350–0x094462 are later dispatch states (no capture reaches them yet, not counted). */
    r->d[0] = 0x0u; /* 0x094202 moveq #$0, d0 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[4] + 0x41u)); /* 0x094204 move.b $41(a4), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[0]); /* 0x094208 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x26u); /* 0x09420A addi.w #$26, d0 */
    wr16(m, r->a[4] + 0x46u, r->d[0]); /* 0x09420E move.w d0, $46(a4) */
    r->d[0] = 0xE00u; /* 0x094212 move.l #$e00, d0 */
    wr32(m, r->a[4] + 0x28u, r->d[0]); /* 0x094218 move.l d0, $28(a4) */
    wr32(m, r->a[4] + 0x2Cu, r->d[0]); /* 0x09421C move.l d0, $2c(a4) */
    wr16(m, r->a[4] + 0x36u, 0x23u); /* 0x094220 move.w #$23, $36(a4) */
    wr32(m, r->a[4] + 0x10u, 0x4000u); /* 0x094226 move.l #$4000, $10(a4) */
    wr16(m, r->a[4] + 0x44u, 0xC000u); /* 0x09422E move.w #$c000, $44(a4) */
    wr32(m, r->a[4] + 0x6Cu, rd32(m, r->a[4] + 0x8u)); /* 0x094234 move.l $8(a4), $6c(a4) */
    wr32(m, r->a[4] + 0x70u, rd32(m, r->a[4] + 0xCu)); /* 0x09423A move.l $c(a4), $70(a4) */
    r->d[0] = rd32(m, r->a[5] - 0x7F0Au); /* 0x094240 move.l -$7f0a(a5), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x2u)); /* 0x094244 move.w $2(a4), d1 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[1]); /* 0x094248 add.w d1, d0 */
    r->d[2] = 0x4000u; /* 0x09424A move.l #$4000, d2 */
    /* 0x094250 btst.b #$0, d0 */
    if ((uint8_t)(r->d[0] & (1u << 0x0u)) == 0) /* 0x094254 beq.b $94258 */
        goto calculate_target;
    r->d[2] = 0u - r->d[2]; /* 0x094256 neg.l d2 */

calculate_target:
    r->d[1] = set_word(r->d[1], r->d[1] & 0x1Fu); /* 0x094258 andi.w #$1f, d1 */
    r->d[0] = rotate_right(r->d[0], r->d[1]); /* 0x09425C ror.l d1, d0 */
    r->d[1] = r->d[0]; /* 0x09425E move.l d0, d1 */
    r->d[1] = r->d[1] & 0x1FFFu; /* 0x094260 andi.l #$1fff, d1 */
    r->d[1] = r->d[1] - 0x1000u; /* 0x094266 subi.l #$1000, d1 */
    r->d[1] = r->d[1] + r->d[2]; /* 0x09426C add.l d2, d1 */
    wr32(m, r->a[4] + 0x6Cu, rd32(m, r->a[4] + 0x6Cu) + r->d[1]); /* 0x09426E add.l d1, $6c(a4) */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16); /* 0x094272 swap d0 */
    r->d[0] = ~r->d[0]; /* 0x094274 not.l d0 */
    r->d[0] = rotate_right(r->d[0], 0x8u); /* 0x094276 ror.l #$8, d0 */
    r->d[0] = r->d[0] & 0x1FFFu; /* 0x094278 andi.l #$1fff, d0 */
    r->d[0] = r->d[0] + 0x3000u; /* 0x09427E addi.l #$3000, d0 */
    wr32(m, r->a[4] + 0x70u, rd32(m, r->a[4] + 0x70u) + r->d[0]); /* 0x094284 add.l d0, $70(a4) */
    r->d[0] = rd32(m, r->a[4] + 0x8u); /* 0x094288 move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu); /* 0x09428C move.l $c(a4), d1 */
    r->d[2] = rd32(m, r->a[4] + 0x6Cu); /* 0x094290 move.l $6c(a4), d2 */
    r->d[3] = rd32(m, r->a[4] + 0x70u); /* 0x094294 move.l $70(a4), d3 */
    push_long(m, r, 0x9429Eu); /* 0x094298 jsr $afa4.l */
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    r->d[1] = set_byte(r->d[1], r->d[0]); /* 0x09429E move.b d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] << 0x8u); /* 0x0942A0 lsl.w #$8, d1 */
    wr16(m, r->a[4] + 0x38u, r->d[1]); /* 0x0942A2 move.w d1, $38(a4) */
    r->d[1] = set_byte(r->d[1], r->d[0]); /* 0x0942A6 move.b d0, d1 */
    push_long(m, r, 0x942AEu); /* 0x0942A8 jsr $9e5e.l */
    angle_cosine(m, r);
    r->d[0] = (int32_t)r->d[0] >> 0x4u; /* 0x0942AE asr.l #$4, d0 */
    r->d[2] = r->d[0]; /* 0x0942B0 move.l d0, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x2u; /* 0x0942B2 asr.l #$2, d2 */
    r->d[0] = r->d[0] - r->d[2]; /* 0x0942B4 sub.l d2, d0 */
    wr32(m, r->a[4] + 0x74u, r->d[0]); /* 0x0942B6 move.l d0, $74(a4) */
    r->d[0] = set_byte(r->d[0], r->d[1]); /* 0x0942BA move.b d1, d0 */
    push_long(m, r, 0x942C2u); /* 0x0942BC jsr $9e4e.l */
    angle_sine(m, r);
    r->d[0] = (int32_t)r->d[0] >> 0x4u; /* 0x0942C2 asr.l #$4, d0 */
    r->d[2] = r->d[0]; /* 0x0942C4 move.l d0, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x2u; /* 0x0942C6 asr.l #$2, d2 */
    r->d[0] = r->d[0] - r->d[2]; /* 0x0942C8 sub.l d2, d0 */
    wr32(m, r->a[4] + 0x78u, r->d[0]); /* 0x0942CA move.l d0, $78(a4) */
    wr32(m, r->a[4] + 0x18u, 0); /* 0x0942CE clr.l $18(a4) */
    wr32(m, r->a[4] + 0x1Cu, 0); /* 0x0942D2 clr.l $1c(a4) */
    wr32(m, r->a[4] + 0x20u, 0xFFFFFE67u); /* 0x0942D6 move.l #$fffffe67, $20(a4) */
    wr16(m, r->a[4] + 0x86u, 0); /* 0x0942DE clr.w $86(a4) */
    push_long(m, r, 0x942E6u); /* 0x0942E2 jsr $944c4(pc) */
    if (queue_launch_palette(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x6Au, 0x2Au); /* 0x0942E6 move.w #$2a, $6a(a4) */
    wr32(m, r->a[4] + 0x4u, 0x942F4u); /* 0x0942EC move.l #$942f4, $4(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x6Au)); /* 0x0942F4 move.w $6a(a4), d0 */
    /* 0x0942F8–0x0942FE: The launch timer is 0x2A, so use the palette fade. */
    push_long(m, r, 0x94304u); /* 0x094300 jsr $944e2(pc) */
    if (Gl_0944E2(m, r) < 0)
        return -1;
    /* 0x094304 skips the late-launch palette handler. */

    r->d[0] = rd32(m, r->a[4] + 0x74u); /* 0x09430A move.l $74(a4), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x18u); /* 0x09430E sub.l $18(a4), d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x5u; /* 0x094312 asr.l #$5, d0 */
    wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) + r->d[0]); /* 0x094314 add.l d0, $18(a4) */
    r->d[0] = rd32(m, r->a[4] + 0x78u); /* 0x094318 move.l $78(a4), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x1Cu); /* 0x09431C sub.l $1c(a4), d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x5u; /* 0x094320 asr.l #$5, d0 */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) + r->d[0]); /* 0x094322 add.l d0, $1c(a4) */
    r->d[0] = rd32(m, r->a[4] + 0x18u); /* 0x094326 movem.l $18(a4), d0-d2 */
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x18u + 8u);
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[0]); /* 0x09432C add.l d0, $8(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]); /* 0x094330 add.l d1, $c(a4) */
    wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + r->d[2]); /* 0x094334 add.l d2, $10(a4) */
    /* 0x094338 tst.l $10(a4) */
    if ((int32_t)rd32(m, r->a[4] + 0x10u) >= 0) /* 0x09433C bpl.b $94342 */
        goto advance_timer;
    wr32(m, r->a[4] + 0x10u, 0); /* 0x09433E clr.l $10(a4) */

advance_timer:
    wr16(m, r->a[4] + 0x6Au, rd16(m, r->a[4] + 0x6Au) - 0x1u); /* 0x094342 subq.w #$1, $6a(a4) */
    wr16(m, r->a[4] + 0x44u, rd16(m, r->a[4] + 0x44u) - 0x492u); /* 0x094346 subi.w #$492, $44(a4) */
    return Gl_094580(m, r); /* 0x09434C bra.w $94580 */
}
