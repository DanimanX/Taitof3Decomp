/* ROM 0x0429A8: spawn/step the homing "target marker" object: on spawn it seeds
   the speed from the angle byte A4+0x38 and installs handler 0x42AA2; the tick
   integrates A4+0x18/+0x1C, advances the sprite index and projects two sprites. */
#include "gl_auto.h"

/* ROM 0x009E26: sin table at 0x9EF6, sign-extended and scaled by 4. */
static int sGl_009E26(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);

    r->a[0] = 0x00009EF6u;                                      /* 0x009E26 lea.l $9ef6(pc),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->d[0] += r->d[0];                                         /* 0x009E34 add.l d0,d0 */
    r->d[0] += r->d[0];                                         /* 0x009E36 add.l d0,d0 */
    r->a[7] += 4u;                                              /* 0x009E38 rts */
    return 0;
}

/* ROM 0x009E3A: cosine table at 0x9F76, sign-extended and scaled by 4. */
static int sGl_009E3A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);

    r->a[0] = 0x00009F76u;                                      /* 0x009E3A lea.l $9f76(pc),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->d[0] += r->d[0];                                         /* 0x009E48 add.l d0,d0 */
    r->d[0] += r->d[0];                                         /* 0x009E4A add.l d0,d0 */
    r->a[7] += 4u;                                              /* 0x009E4C rts */
    return 0;
}

/* ROM 0x009E5E: cosine table at 0x9F76, sign-extended. */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);

    r->a[0] = 0x00009F76u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x009E4E: sine table at 0x9EF6, sign-extended. */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);

    r->a[0] = 0x00009EF6u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x042CB2: velocity A4+0x74/+0x78 from the angle A4+0x41 while the sprite
   index A4+0x70 is below 6, else from the per-index table at 0x42CFC/0x42D00. */
static int sGl_042CB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t idx;

    /* 0x042CB2 move.w $70(a4),d1 ; 0x042CB6 cmpi.w #$6,d1 ; 0x042CBA bge.b $42ce6 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x70u);
    if ((int16_t)(uint16_t)r->d[1] < 6) {
        /* 0x042CBC addq.w #$1,d1 ; 0x042CBE add.w d1,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 1u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
        /* 0x042CC0 move.b $41(a4),d0 ; 0x042CC4 jsr $9e5e.l */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u);
        push_long(m, r, 0x00042CCAu);
        sGl_009E5E(m, r);
        /* 0x042CCA muls.w d1,d0 ; 0x042CCC asr.l #$6,d0 ; 0x042CCE move.l d0,$74(a4) */
        r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[1]);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
        wr32(m, a4 + 0x74u, r->d[0]);
        /* 0x042CD2 move.b $41(a4),d0 ; 0x042CD6 jsr $9e4e.l */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u);
        push_long(m, r, 0x00042CDCu);
        sGl_009E4E(m, r);
        /* 0x042CDC muls.w d1,d0 ; 0x042CDE asr.l #$6,d0 ; 0x042CE0 move.l d0,$78(a4) */
        r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[1]);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
        wr32(m, a4 + 0x78u, r->d[0]);
        r->a[7] += 4u;                                          /* 0x042CE4 rts */
        return 0;
    }
    /* 0x042CE6 move.w $68(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x68u);
    idx = (uint32_t)(int32_t)(int16_t)r->d[0] * 8u;
    /* 0x042CEA move.l $42cfc(pc,d0.w*8),$74(a4) */
    wr32(m, a4 + 0x74u, rd32(m, 0x00042CFCu + idx));
    /* 0x042CF2 move.l $42d00(pc,d0.w*8),$78(a4) */
    wr32(m, a4 + 0x78u, rd32(m, 0x00042D00u + idx));
    r->a[7] += 4u;                                              /* 0x042CFA rts */
    return 0;
}

/* ROM 0x042BE4: sprite codes A4+0x6C/+0x6E from the 32-word table at 0x42C04. */
static int sGl_042BE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->a[0] = 0x00042C04u;                                      /* 0x042BE4 lea.l $42c04(pc),a0 */
    /* 0x042BEA move.w $68(a4),d0 ; 0x042BEE move.w (a0,d0.w*2),$6c(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x68u);
    wr16(m, a4 + 0x6Cu, rd16(m, 0x00042C04u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));
    /* 0x042BF4 addi.w #$10,d0 ; 0x042BF8 andi.w #$1f,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x10u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x1Fu);
    /* 0x042BFC move.w (a0,d0.w*2),$6e(a4) */
    wr16(m, a4 + 0x6Eu, rd16(m, 0x00042C04u + (uint32_t)(uint16_t)r->d[0] * 2u));
    r->a[7] += 4u;                                              /* 0x042C02 rts */
    return 0;
}

/* ROM 0x042C44: pick the sprite code A4+0x6A from 0xC7A62 for the frame A4+0x70. */
static int sGl_042C44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x042C44 btst.b #$0,$71(a4) ; 0x042C4A sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
            | ((rd8(m, a4 + 0x71u) & 0x01u) ? 0xFFu : 0x00u);
    /* 0x042C4C andi.b #$24,d0 ; 0x042C50 ext.w d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((uint8_t)r->d[0] & 0x24u);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint16_t)(int16_t)(int8_t)(uint8_t)r->d[0];
    /* 0x042C52 lea.l $42c72(pc),a0 ; 0x042C58 move.w $68(a4),d1 */
    r->a[0] = 0x00042C72u;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x68u);
    /* 0x042C5C add.w (a0,d1.w*2),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint16_t)((uint16_t)r->d[0]
                         + rd16(m, 0x00042C72u + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u));
    /* 0x042C60 lea.l $c7a62.l,a0 */
    r->a[0] = 0x000C7A62u;
    /* 0x042C66 move.w $4a(a0,d0.w),$6a(a4) */
    wr16(m, a4 + 0x6Au, rd16(m, 0x000C7A62u + 0x4Au
                              + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]));
    /* 0x042C6C addq.w #$1,$70(a4) */
    wr16(m, a4 + 0x70u, (uint16_t)(rd16(m, a4 + 0x70u) + 1u));
    r->a[7] += 4u;                                              /* 0x042C70 rts */
    return 0;
}

/* ROM 0x042B7C: emit the marker/enemy sprite through 0x02D184, one per frame. */
static int sGl_042B7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1;

    /* 0x042B7C tst.l $60(a4) ; 0x042B80 bmi.b $42bd4 */
    if ((rd32(m, a4 + 0x60u) & 0x80000000u) != 0u) {
        r->a[7] += 4u;                                          /* 0x042BD4 rts */
        return 0;
    }
    /* 0x042B82 move.w $64(a4),d0 ; 0x042B86 move.w $66(a4),d1 ; ext/lsl #8 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x64u) << 8;
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x66u) << 8;
    /* 0x042B92 tst.b $40(a4) ; 0x042B96 beq.b $42ba4 */
    if (rd8(m, a4 + 0x40u) != 0u) {
        /* 0x042B98 movea.l $60(a4),a1 ; 0x042B9C add.l $8(a1),d0 ; 0x042BA0 add.l $c(a1),d1 */
        a1 = rd32(m, a4 + 0x60u);
        r->a[1] = a1;
        r->d[0] += rd32(m, a1 + 0x08u);
        r->d[1] += rd32(m, a1 + 0x0Cu);
    }
    /* 0x042BA4 move.w #$32,d3 ; 0x042BA8 move.w $70(a4),d5 ; 0x042BAC subq.w #$1,d5 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0032u;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x70u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] - 1u);
    /* 0x042BAE lea.l $42bd6(pc),a1 ; 0x042BB4 move.w (a1,d5.w*2),d5 */
    r->a[1] = 0x00042BD6u;
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | rd16(m, 0x00042BD6u + (uint32_t)(int32_t)(int16_t)r->d[5] * 2u);
    /* 0x042BB8 lea.l $c05ae.l,a0 ; 0x042BBE jsr $2d184.l */
    r->a[0] = 0x000C05AEu;
    push_long(m, r, 0x00042BC4u);
    Gl_02D184(m, r);
    /* 0x042BC4 cmpi.w #$7,$70(a4) ; 0x042BCA bne.b $42bd4 */
    if (rd16(m, a4 + 0x70u) != 7u) {
        r->a[7] += 4u;                                          /* 0x042BD4 rts */
        return 0;
    }
    /* 0x042BCC move.l #$ffffffff,$60(a4) */
    wr32(m, a4 + 0x60u, 0xFFFFFFFFu);
    r->a[7] += 4u;                                              /* 0x042BD4 rts */
    return 0;
}

int Gl_0429A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    /* 0x0429A8 tst.w -$5ce4(a5) ; 0x0429AC bne.b $429d8 */
    if (rd16(m, r->a[5] - 0x5CE4u) != 0u) {
        goto kill;
    }
    /* 0x0429AE move.l $8(a4),d0 ; 0x0429B2 asr.l #$8,d0 ; 0x0429B4 addi.w #$c8,d0 */
    r->d[0] = (uint32_t)((int32_t)rd32(m, a4 + 0x08u) >> 8);
    w = (uint16_t)((uint16_t)r->d[0] + 0xC8u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    /* 0x0429B8 cmpi.w #$190,d0 ; 0x0429BC bhi.b $429d8 */
    if (w > 0x190u) {
        goto kill;
    }
    /* 0x0429BE move.l $c(a4),d0 ; 0x0429C2 asr.l #$8,d0 ; 0x0429C4 addi.w #$b0,d0 */
    r->d[0] = (uint32_t)((int32_t)rd32(m, a4 + 0x0Cu) >> 8);
    w = (uint16_t)((uint16_t)r->d[0] + 0xB0u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    /* 0x0429C8 cmpi.w #$160,d0 ; 0x0429CC bhi.b $429d8 */
    if (w > 0x160u) {
        goto kill;
    }
    /* 0x0429CE move.b -$34ef(a5),d0 ; 0x0429D2 andi.b #$3,d0 ; 0x0429D6 bne.b $429dc */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] - 0x34EFu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((uint8_t)r->d[0] & 0x3u);
    if ((uint8_t)r->d[0] == 0u) {
        goto kill;                                              /* 0x0429D8 */
    }

    /* 0x0429DC clr.l $10(a4) ; 0x0429E0 move.w #$32,$46(a4) */
    wr32(m, a4 + 0x10u, 0u);
    wr16(m, a4 + 0x46u, 0x0032u);
    /* 0x0429E6 move.l #$800,d0 ; 0x0429EC move.l d0,$28(a4) ; 0x0429F0 move.l d0,$2c(a4) */
    r->d[0] = 0x00000800u;
    wr32(m, a4 + 0x28u, r->d[0]);
    wr32(m, a4 + 0x2Cu, r->d[0]);
    /* 0x0429F4 move.w #$ffff,$36(a4) ; 0x0429FA clr.w $70(a4) */
    wr16(m, a4 + 0x36u, 0xFFFFu);
    wr16(m, a4 + 0x70u, 0u);
    /* 0x0429FE tst.b $40(a4) ; 0x042A02 bne.b $42a20 */
    if (rd8(m, a4 + 0x40u) == 0u) {
        /* 0x042A04 move.l $8(a4),d0 ; 0x042A08 move.l $c(a4),d1 ; asr.l #$8 */
        r->d[0] = (uint32_t)((int32_t)rd32(m, a4 + 0x08u) >> 8);
        r->d[1] = (uint32_t)((int32_t)rd32(m, a4 + 0x0Cu) >> 8);
        /* 0x042A10 move.w d0,$64(a4) ; 0x042A14 move.w d1,$66(a4) */
        wr16(m, a4 + 0x64u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x66u, (uint16_t)r->d[1]);
        /* 0x042A18 move.l #$0,$60(a4) */
        wr32(m, a4 + 0x60u, 0u);
    }

    /* 0x042A20 move.b $41(a4),d0 ; 0x042A24 move.b d0,$38(a4) ; 0x042A28 clr.b $39(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u);
    wr8(m, a4 + 0x38u, (uint8_t)r->d[0]);
    wr8(m, a4 + 0x39u, 0u);
    /* 0x042A2C moveq #$0,d1 ; 0x042A2E move.b $42(a4),d1 ; 0x042A32 move.b $38(a4),d0 */
    r->d[1] = 0u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x42u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);
    /* 0x042A36 jsr $9e3a.l */
    push_long(m, r, 0x00042A3Cu);
    sGl_009E3A(m, r);
    /* 0x042A3C move.l d0,d7 ; 0x042A3E asr.l #$2,d0 ; 0x042A40 muls.w d1,d0 */
    r->d[7] = r->d[0];
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[1]);
    /* 0x042A42 asr.l #$8,d0 ; 0x042A44 asr.l #$2,d0 ; 0x042A46 move.l d0,$18(a4) */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);
    wr32(m, a4 + 0x18u, r->d[0]);
    /* 0x042A4A asr.l #$5,d7 ; 0x042A4C move.l d7,d0 ; 0x042A4E asr.l #$2,d0 */
    r->d[7] = (uint32_t)((int32_t)r->d[7] >> 5);
    r->d[0] = r->d[7];
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);
    /* 0x042A50 sub.l d0,d7 ; 0x042A52 add.l d7,$8(a4) */
    r->d[7] -= r->d[0];
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[7]);
    /* 0x042A56 move.b $38(a4),d0 ; 0x042A5A jsr $9e26.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);
    push_long(m, r, 0x00042A60u);
    sGl_009E26(m, r);
    /* 0x042A60 move.l d0,d7 ; 0x042A62 asr.l #$2,d0 ; 0x042A64 muls.w d1,d0 */
    r->d[7] = r->d[0];
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[1]);
    /* 0x042A66 asr.l #$8,d0 ; 0x042A68 asr.l #$2,d0 ; 0x042A6A move.l d0,$1c(a4) */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);
    wr32(m, a4 + 0x1Cu, r->d[0]);
    /* 0x042A6E asr.l #$5,d7 ; 0x042A70 move.l d7,d0 ; 0x042A72 asr.l #$2,d0 */
    r->d[7] = (uint32_t)((int32_t)r->d[7] >> 5);
    r->d[0] = r->d[7];
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);
    /* 0x042A74 sub.l d0,d7 ; 0x042A76 add.l d7,$c(a4) */
    r->d[7] -= r->d[0];
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[7]);
    /* 0x042A7A clr.l $20(a4) */
    wr32(m, a4 + 0x20u, 0u);
    /* 0x042A7E moveq #$0,d0 ; 0x042A80 move.b $38(a4),d0 ; 0x042A84 addq.b #$4,d0 */
    r->d[0] = 0u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 4u);
    /* 0x042A86 lsr.b #$3,d0 ; 0x042A88 move.w d0,$68(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] >> 3);
    wr16(m, a4 + 0x68u, (uint16_t)r->d[0]);
    /* 0x042A8C jsr $42cb2(pc) */
    push_long(m, r, 0x00042A90u);
    sGl_042CB2(m, r);
    /* 0x042A90 jsr $42be4(pc) */
    push_long(m, r, 0x00042A94u);
    sGl_042BE4(m, r);
    /* 0x042A94 move.b #$ff,$6214(a5) */
    wr8(m, r->a[5] + 0x6214u, 0xFFu);
    /* 0x042A9A move.l #$42aa2,$4(a4) */
    wr32(m, a4 + 0x04u, 0x00042AA2u);

    /* 0x042AA2 tst.w -$5ce4(a5) ; 0x042AA6 bne.w $429d8 */
    if (rd16(m, r->a[5] - 0x5CE4u) != 0u) {
        goto kill;
    }
    /* 0x042AAA move.l $18(a4),d0 ; 0x042AAE add.l d0,$8(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
    /* 0x042AB2 move.l $1c(a4),d0 ; 0x042AB6 add.l d0,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    /* 0x042ABA jsr $42cb2(pc) */
    push_long(m, r, 0x00042ABEu);
    sGl_042CB2(m, r);
    /* 0x042ABE jsr $42c44(pc) */
    push_long(m, r, 0x00042AC2u);
    sGl_042C44(m, r);
    /* 0x042AC2 jsr $42b7c(pc) */
    push_long(m, r, 0x00042AC6u);
    sGl_042B7C(m, r);
    /* 0x042AC6 movem.l $8(a4),d0-d1 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    /* 0x042ACC jsr $258d8.l */
    push_long(m, r, 0x00042AD2u);
    Gl_0258D8(m, r);
    /* 0x042AD2 movem.l $8(a4),d0-d1 ; 0x042AD8 add.l $74(a4),d0 ; 0x042ADC add.l $78(a4),d1 */
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0x74u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x78u);
    /* 0x042AE0 jsr $258d8.l */
    push_long(m, r, 0x00042AE6u);
    Gl_0258D8(m, r);
    /* 0x042AE6 lea.l $42af2(pc),a0 ; 0x042AEA jsr $2947a.l */
    r->a[0] = 0x00042AF2u;
    push_long(m, r, 0x00042AF0u);
    Gl_02947A(m, r);

    r->a[7] += 4u;                                              /* 0x042AF0 rts */
    return 0;

kill:
    /* 0x0429D8 clr.w (a4) ; 0x0429DA rts */
    wr16(m, a4, 0u);
    r->a[7] += 4u;
    return 0;
}
