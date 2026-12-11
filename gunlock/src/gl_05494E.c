/* ROM 0x05494E: initialize flying enemy object, aim toward player, steer/step position, draw body and shadow sprites, and run hit/despawn checks. */
#include "gl_auto.h"

#define W16(reg, v) (((reg) & 0xFFFF0000u) | (uint16_t)(v))
#define B8(reg, v)  (((reg) & 0xFFFFFF00u) | (uint8_t)(v))

/* ROM 0x047DEA: initialize animation record at A3 from tables 0x47ECC (D1.w) and 0x47EEC (D0.w). */
static int sGl_047DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a0;

    wr16(m, a3, 0xFFFFu);                                       /* 0x047DEA move.w #$ffff, (a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, 0x0047ECCu + (uint32_t)(int32_t)(int16_t)r->d[1] * 4u)); /* 0x047DEE */
    a0 = rd32(m, 0x0047EECu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x047DF6 */
    r->a[0] = a0;
    wr32(m, a3 + 8u, rd32(m, a0));                              /* 0x047DFC move.l (a0)+, $8(a3) */
    a0 += 4u;
    wr16(m, a3 + 2u, rd16(m, a0));                              /* 0x047E00 move.w (a0)+, $2(a3) */
    a0 += 2u;
    wr32(m, a3 + 4u, a0);                                       /* 0x047E04 move.l a0, $4(a3) */
    r->a[0] = a0;
    r->a[7] += 4u;                                              /* 0x047E08 rts */
    return 0;
}

/* ROM 0x047E0A: apply sprite lookup 0x04B65C, add object coords, advance animation script, and tail-jump. */
static int sGl_047E0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a3 = r->a[3], a0;
    uint32_t tgt;
    uint16_t w;

    push_long(m, r, 0x00047E10u);                               /* 0x047E0A jsr $4b65c.l */
    if (Gl_04B65C(m, r) < 0)
        return -1;

    r->d[0] += rd32(m, a4 + 8u);                                /* 0x047E10 add.l $8(a4), d0 */
    r->d[1] += rd32(m, a4 + 0x0Cu);                             /* 0x047E14 add.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                              /* 0x047E18 move.l $10(a4), d2 */
    r->d[3] = W16(r->d[3], rd16(m, a4 + 0x46u));                /* 0x047E1C move.w $46(a4), d3 */

    r->d[2] += 0x00000100u;                                     /* 0x047E32 addi.l #$100, d2 */
    a0 = rd32(m, a3 + 4u);                                      /* 0x047E38 movea.l $4(a3), a0 */
    r->a[0] = a0;
    w = (uint16_t)(rd16(m, a3) + 1u);                           /* 0x047E3C addq.w #$1, (a3) */
    wr16(m, a3, w);
    r->d[6] = W16(r->d[6], w);                                  /* 0x047E3E move.w (a3), d6 */
    w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)w * 2u);       /* 0x047E40 move.w (a0, d6.w * 2), d6 */
    r->d[6] = W16(r->d[6], w);
    if ((int16_t)w < 0) {                                       /* 0x047E44 bpl.b $47e4a */
        r->d[6] = 0u;                                           /* 0x047E46 moveq #$0, d6 */
        wr16(m, a3, 0u);                                        /* 0x047E48 clr.w (a3) */
    }
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);                /* 0x047E4A swap d3 */
    r->d[3] = W16(r->d[3], rd16(m, a3 + 2u));                   /* 0x047E4C move.w $2(a3), d3 */
    tgt = rd32(m, 0x00047E56u + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u); /* 0x047E50 */

    switch (tgt) {
    case 0x00047E6Au:                                           /* 0x047E6A */
        r->d[6] = W16(r->d[6], (uint16_t)r->d[6] << 5);
        r->d[5] = W16(r->d[5], (uint16_t)r->d[5] + 4u);
        r->d[5] = W16(r->d[5], r->d[5] & 0x00FFu);
        r->d[5] = W16(r->d[5], (uint16_t)r->d[5] >> 3);
        break;
    case 0x00047E76u:                                           /* 0x047E76 (no capture reaches it yet, not counted) */
        r->d[6] = W16(r->d[6], (uint16_t)r->d[6] << 4);
        r->d[5] = W16(r->d[5], (uint16_t)r->d[5] + 8u);
        r->d[5] = W16(r->d[5], r->d[5] & 0x00FFu);
        r->d[5] = W16(r->d[5], (uint16_t)r->d[5] >> 4);
        break;
    case 0x00047E82u:                                           /* 0x047E82 (no capture reaches it yet, not counted) */
        w = (uint16_t)r->d[6];
        r->d[3] = W16(r->d[3], w);
        r->d[6] = W16(r->d[6], ((uint16_t)r->d[6] << 3) - w);
        break;
    case 0x00047E8Au:                                           /* 0x047E8A (no capture reaches it yet, not counted) */
        w = (uint16_t)r->d[6];
        r->d[3] = W16(r->d[3], w);
        r->d[6] = W16(r->d[6], ((uint16_t)r->d[6] << 3) - w);
        w = (uint16_t)r->d[5];
        r->d[3] = W16(r->d[3], (w >> 8) & 0x00F0u);
        r->d[5] = W16(r->d[5], w & 0x000Fu);
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        r->d[5] = W16(r->d[5], (uint16_t)r->d[3]);
        r->d[3] = W16(r->d[3], (uint16_t)r->d[3] >> 3);
        r->d[5] = W16(r->d[5], (uint16_t)r->d[5] - (uint16_t)r->d[3]);
        r->d[6] = W16(r->d[6], (uint16_t)r->d[6] + (uint16_t)r->d[5]);
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        break;
    case 0x00047EAAu:                                           /* 0x047EAA (no capture reaches it yet, not counted) */
        {
            uint32_t t = r->d[5];
            r->d[5] = r->d[6];
            r->d[6] = t;
        }
        r->d[6] = W16(r->d[6], (uint16_t)r->d[6] + (uint16_t)r->d[6]);
        break;
    default:
        return -1;
    }

    w = (uint16_t)r->d[6];                                      /* 0x047EAE..0x047EB4 d6 *= 6, d3 = d6*2 */
    r->d[3] = W16(r->d[3], (uint16_t)(w << 1));
    r->d[6] = W16(r->d[6], (uint16_t)((w << 2) + (w << 1)));
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);                /* 0x047EB6 swap d3 */
    r->d[3] = W16(r->d[3], ((uint16_t)r->d[3] & 0x00C0u) + 0x12u); /* 0x047EB8..0x047EBC */
    a0 = rd32(m, a3 + 8u) + (uint32_t)(int32_t)(int16_t)r->d[6]; /* 0x047EC0..0x047EC4 */
    r->a[0] = a0;
    r->a[3] = rd32(m, a3 + 0x0Cu);                              /* 0x047EC6 */
    if (r->a[3] == 0x00029BD8u)                                 /* 0x047ECA jmp (a3) */
        return Gl_029BD8(m, r);
    return -1;
}

/* ROM 0x0551DE: draw jet flame sprite around A4+0xB0 using facing A4+0x38. */
static int sGl_0551DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t d5;

    r->d[0] = W16(r->d[0], 0x0080u);                            /* 0x0551DE move.w #$80, d0 */
    r->d[1] = 0x0Cu;                                            /* 0x0551E2 moveq #$c, d1 */
    d5 = (uint8_t)(rd8(m, a4 + 0x38u) + 8u);                    /* 0x0551E4..0x0551E8 */
    d5 &= 0xF0u;                                                /* 0x0551EC andi.b #$f0, d5 */
    r->d[5] = B8(r->d[5], d5);
    r->d[0] = B8(r->d[0], (uint8_t)r->d[0] + d5);               /* 0x0551F0 add.b d5, d0 */
    r->a[3] = a4 + 0xB0u;                                       /* 0x0551F2 lea.l $b0(a4), a3 */
    return sGl_047E0A(m, r);                                    /* 0x0551F6 jmp $47e0a.l */
}

/* ROM 0x0307F4: read hit masks from A4+0x3C via Gl_0307F8. */
static int sGl_0307F4(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;                                  /* 0x0307F4 lea.l $3c(a4), a0 */
    return Gl_0307F8(m, r);                                     /* 0x0307F8 jmp $307f8.l */
}

int Gl_05494E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2, d3;
    int16_t s0, s1;

    wr16(m, a4 + 0x36u, 0x029Fu);                               /* 0x05494E move.w #$29f, $36(a4) */
    wr16(m, a4 + 0x46u, 0x006Eu);                               /* 0x054954 move.w #$6e, $46(a4) */
    d0 = 0x00001400u;                                           /* 0x05495A move.l #$1400, d0 */
    wr32(m, a4 + 0x28u, d0);                                    /* 0x054960 */
    wr32(m, a4 + 0x2Cu, d0);                                    /* 0x054964 */
    d0 = rd32(m, a4 + 8u);                                      /* 0x054968 movem.l $8(a4), d0-d1 */
    d1 = rd32(m, a4 + 0x0Cu);
    wr32(m, a4 + 0x6Cu, d0);                                    /* 0x05496E movem.l d0-d1, $6c(a4) */
    wr32(m, a4 + 0x70u, d1);
    wr32(m, a4 + 8u, 0x00017000u);                              /* 0x054974 move.l #$17000, $8(a4) */
    wr32(m, a4 + 0x10u, 0x00020000u);                           /* 0x05497C move.l #$20000, $10(a4) */
    d0 = (uint32_t)((int32_t)(int16_t)rd16(m, a4 + 0x42u) << 8); /* 0x054984..0x05498A */
    wr32(m, a4 + 0x0Cu, d0);                                    /* 0x05498C move.l d0, $c(a4) */

    r->d[0] = rd32(m, a4 + 8u);                                 /* 0x054990 movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x6Cu);                              /* 0x054996 movem.l $6c(a4), d2-d3 */
    r->d[3] = rd32(m, a4 + 0x70u);
    push_long(m, r, 0x000549A2u);                               /* 0x05499C jsr $afa4.l */
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    r->d[0] = W16(r->d[0], (uint16_t)r->d[0] << 8);             /* 0x0549A2 lsl.w #$8, d0 */
    wr16(m, a4 + 0x38u, (uint16_t)r->d[0]);                     /* 0x0549A4 */
    wr16(m, a4 + 0x68u, (uint16_t)r->d[0]);                     /* 0x0549A8 */
    wr16(m, a4 + 0x80u, (uint16_t)r->d[0]);                     /* 0x0549AC */
    wr16(m, a4 + 0x6Au, 0u);                                    /* 0x0549B0 */

    d0 = rd32(m, a4 + 8u);                                      /* 0x0549B6 movem.l $8(a4), d0-d2 */
    d1 = rd32(m, a4 + 0x0Cu);
    d2 = rd32(m, a4 + 0x10u);
    wr32(m, a4 + 0x84u, d0);                                    /* 0x0549BC movem.l d0-d2, $84(a4) */
    wr32(m, a4 + 0x88u, d1);
    wr32(m, a4 + 0x8Cu, d2);

    r->d[0] = 2u;                                               /* 0x0549C2 moveq #$2, d0 */
    r->d[1] = 6u;                                               /* 0x0549C4 moveq #$6, d1 */
    r->d[2] = d2;
    r->a[3] = a4 + 0xB0u;                                       /* 0x0549C6 lea.l $b0(a4), a3 */
    push_long(m, r, 0x000549D0u);                               /* 0x0549CA jsr $47dea.l */
    sGl_047DEA(m, r);

    r->d[0] = B8(r->d[0], rd8(m, a4 + 0x68u));                  /* 0x0549D0 move.b $68(a4), d0 */
    r->d[1] = W16(r->d[1], 0x0800u);                            /* 0x0549D4 move.w #$800, d1 */
    push_long(m, r, 0x000549DEu);                               /* 0x0549D8 jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x18u, r->d[0]);                               /* 0x0549DE movem.l d0-d1, $18(a4) */
    wr32(m, a4 + 0x1Cu, r->d[1]);
    wr32(m, a4 + 0x20u, 0u);                                    /* 0x0549E4 clr.l $20(a4) */
    wr32(m, a4 + 4u, 0x000549F0u);                              /* 0x0549E8 move.l #$549f0, $4(a4) */

    /* 0x0549F0: fly toward target (A4+0x6C/70) */
    r->d[0] = rd32(m, a4 + 8u);                                 /* 0x0549F0 movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x6Cu);                              /* 0x0549F6 movem.l $6c(a4), d2-d3 */
    r->d[3] = rd32(m, a4 + 0x70u);
    push_long(m, r, 0x00054A02u);                               /* 0x0549FC jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] <= 0x0030u) {                         /* 0x054A02 cmpi.w #$30, d1 ; 0x054A06 bls.b $54a80 */
        /* 0x054A80 (no capture reaches it yet, not counted) */
        wr32(m, a4 + 4u, 0x00054A88u);
        return -1;
    }

    r->d[0] = rd32(m, a4 + 8u);                                 /* 0x054A08 */
    r->d[1] = rd32(m, a4 + 0x10u);                              /* 0x054A0C */
    r->d[2] = rd32(m, a4 + 0x6Cu);                              /* 0x054A10 */
    r->d[3] = 0u;                                               /* 0x054A14 */
    push_long(m, r, 0x00054A1Cu);                               /* 0x054A16 jsr $afa4.l */
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    r->d[2] = B8(r->d[2], (uint8_t)r->d[0]);                    /* 0x054A1C move.b d0, d2 */
    r->d[0] = W16(r->d[0], rd16(m, a4 + 0x6Au));                /* 0x054A1E move.w $6a(a4), d0 */
    r->d[1] = W16(r->d[1], 0x0080u);                            /* 0x054A22 move.w #$80, d1 */
    push_long(m, r, 0x00054A2Cu);                               /* 0x054A26 jsr $3a982.l */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[0]);                     /* 0x054A2C move.w d0, $6a(a4) */
    r->d[0] = B8(r->d[0], rd8(m, a4 + 0x6Au));                  /* 0x054A30 move.b $6a(a4), d0 */
    r->d[1] = W16(r->d[1], 0x0800u);                            /* 0x054A34 move.w #$800, d1 */
    push_long(m, r, 0x00054A3Eu);                               /* 0x054A38 jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x7Cu, r->d[1]);                               /* 0x054A3E move.l d1, $7c(a4) */
    d1 = r->d[0];                                               /* 0x054A42 move.l d0, d1 */
    if ((int32_t)d1 < 0)                                        /* 0x054A44 bpl.b $54a48 */
        d1 = 0u - d1;                                           /* 0x054A46 neg.l d1 */
    r->d[1] = d1;
    r->d[0] = B8(r->d[0], rd8(m, a4 + 0x68u));                  /* 0x054A48 move.b $68(a4), d0 */
    push_long(m, r, 0x00054A52u);                               /* 0x054A4C jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x74u, r->d[0]);                               /* 0x054A52 movem.l d0-d1, $74(a4) */
    wr32(m, a4 + 0x78u, r->d[1]);

    d0 = (uint32_t)((int32_t)(rd32(m, a4 + 0x74u) - rd32(m, a4 + 0x18u)) >> 3); /* 0x054A58..0x054A6A */
    d1 = (uint32_t)((int32_t)(rd32(m, a4 + 0x78u) - rd32(m, a4 + 0x1Cu)) >> 3);
    d2 = (uint32_t)((int32_t)(rd32(m, a4 + 0x7Cu) - rd32(m, a4 + 0x20u)) >> 3);
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + d0);              /* 0x054A70 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + d1);              /* 0x054A74 */
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + d2);              /* 0x054A78 */

    /* 0x054DEC: integrate position, update shadow target, draw, check collision/bounds */
    d0 = rd32(m, a4 + 0x18u);                                   /* 0x054DEC movem.l $18(a4), d0-d2 */
    d1 = rd32(m, a4 + 0x1Cu);
    d2 = rd32(m, a4 + 0x20u);
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + d0);                    /* 0x054DF2 add.l d0, $8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);              /* 0x054DF6 add.l d1, $c(a4) */
    {
        int32_t z = (int32_t)(rd32(m, a4 + 0x10u) + d2);        /* 0x054DFA add.l d2, $10(a4) */
        wr32(m, a4 + 0x10u, (uint32_t)z);
        if (z < 0) {                                            /* 0x054DFE bpl.b $54e08 (no capture reaches it yet, not counted) */
            wr32(m, a4 + 0x10u, 0u);                            /* 0x054E00 */
            wr32(m, a4 + 0x20u, 0u);                            /* 0x054E04 */
        }
    }
    wr32(m, a4 + 0x8Cu, rd32(m, a4 + 0x10u));                   /* 0x054E08 move.l $10(a4), $8c(a4) */

    r->d[0] = 0u;                                               /* 0x054E0E moveq #$0, d0 */
    r->d[1] = 0u;                                               /* 0x054E10 moveq #$0, d1 */
    r->d[2] = rd32(m, a4 + 0x84u) - rd32(m, a4 + 8u);           /* 0x054E12..0x054E16 */
    r->d[3] = rd32(m, a4 + 0x88u) - rd32(m, a4 + 0x0Cu);        /* 0x054E1A..0x054E1E */
    push_long(m, r, 0x00054E28u);                               /* 0x054E22 jsr $a6ea.l */
    if (Gl_00A6EA(m, r) < 0)
        return -1;

    if ((uint16_t)r->d[1] <= 0x0100u) {                         /* 0x054E28 cmpi.w #$100, d1 ; bls.b $54e6a */
        wr32(m, a4 + 0x84u, rd32(m, a4 + 8u));                  /* 0x054E6A (no capture reaches it yet, not counted) */
        wr32(m, a4 + 0x88u, rd32(m, a4 + 0x0Cu));                /* 0x054E70 */
    } else if ((uint16_t)r->d[1] >= 0x0500u) {                  /* 0x054E2E cmpi.w #$500, d1 ; bcc.b $54e50 */
        /* 0x054E50 (no capture reaches it yet, not counted) */
        r->d[1] = W16(r->d[1], 0x0400u);
        push_long(m, r, 0x00054E5Au);
        if (Gl_04B638(m, r) < 0)
            return -1;
        r->d[0] += rd32(m, a4 + 8u);
        r->d[1] += rd32(m, a4 + 0x0Cu);
        wr32(m, a4 + 0x84u, r->d[0]);
        wr32(m, a4 + 0x88u, r->d[1]);
    } else {
        uint16_t dist = (uint16_t)r->d[1] >> 2;                 /* 0x054E34 lsr.w #$2, d1 */
        if (dist < 0x0080u)                                     /* 0x054E36 cmpi.w #$80, d1 ; bcc.b $54e40 */
            dist = 0x0080u;                                     /* 0x054E3C move.w #$80, d1 */
        r->d[1] = W16(r->d[1], dist);
        push_long(m, r, 0x00054E46u);                           /* 0x054E40 jsr $4b638.l */
        if (Gl_04B638(m, r) < 0)
            return -1;
        wr32(m, a4 + 0x84u, rd32(m, a4 + 0x84u) - r->d[0]);     /* 0x054E46 */
        wr32(m, a4 + 0x88u, rd32(m, a4 + 0x88u) - r->d[1]);     /* 0x054E4A */
    }

    if (rd32(m, a4 + 0x10u) == 0u) {                            /* 0x054E76 tst.l $10(a4) ; bne.b $54ea4 */
        /* 0x054E7C (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x00054EAAu);                               /* 0x054EA4 jsr $307f4.l */
    if (sGl_0307F4(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                              /* 0x054EAA beq.w $54ec8 */
        /* 0x054EAE (no capture reaches it yet, not counted) */
        uint16_t dmg = (uint16_t)r->d[1] & 0x3FFFu;
        int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
        r->d[0] = W16(r->d[0], dmg);
        wr16(m, a4 + 0x36u, (uint16_t)hp);
        if (hp < 0)
            return -1;                                          /* 0x054EB8 bmi.w $54fac */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
            wr16(m, a4 + 0x3Au, 1u);
    }

    d3 = W16(r->d[3], rd16(m, a4 + 0x46u));                     /* 0x054EC8 move.w $46(a4), d3 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {                    /* 0x054ECC tst.w $3a(a4) ; bmi.b $54ee0 */
        /* 0x054ED2 (no capture reaches it yet, not counted) */
        int16_t fl = (int16_t)(rd16(m, a4 + 0x3Au) - 1u);
        wr16(m, a4 + 0x3Au, (uint16_t)fl);
        if (fl >= 0)
            d3 = W16(d3, ((uint16_t)d3 & 0x00C0u) + 2u);
    }

    r->d[0] = rd32(m, a4 + 8u);                                 /* 0x054EE0 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = d3;
    r->d[5] = (uint32_t)(uint8_t)(rd8(m, a4 + 0x38u) + 8u) >> 4; /* 0x054EE6..0x054EF0 */
    r->a[0] = 0x000C1078u;                                      /* 0x054EF2 lea.l $c1078.l, a0 */
    if (r->d[2] == 0u) {                                        /* 0x054EF8 tst.l d2 ; bne.b $54f04 */
        push_long(m, r, 0x00054F0Au);                           /* 0x054EFC (no capture reaches it yet, not counted) */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x00054F0Au);                           /* 0x054F04 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                     /* 0x054F0A movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                       /* 0x054F10 move.b d4, $44(a4) */

    r->d[0] = rd32(m, a4 + 0x84u);                              /* 0x054F14 movem.l $84(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x88u);
    r->d[2] = rd32(m, a4 + 0x8Cu);
    r->d[5] = (uint32_t)(uint8_t)(rd8(m, a4 + 0x80u) + 8u) >> 4; /* 0x054F1A..0x054F24 */
    r->a[0] = 0x000C10D8u;                                      /* 0x054F26 lea.l $c10d8.l, a0 */
    if (r->d[2] == 0u) {                                        /* 0x054F2C tst.l d2 ; bne.b $54f38 */
        push_long(m, r, 0x00054F44u);                           /* 0x054F30 (no capture reaches it yet, not counted) */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        r->d[2] += 0x00000100u;                                 /* 0x054F38 addi.l #$100, d2 */
        push_long(m, r, 0x00054F44u);                           /* 0x054F3E jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    if (rd32(m, a4 + 0x10u) != 0u) {                            /* 0x054F44 tst.l $10(a4) ; beq.b $54f4e */
        push_long(m, r, 0x00054F4Eu);                           /* 0x054F4A jsr $551de(pc) */
        if (sGl_0551DE(m, r) < 0)
            return -1;
    }

    s0 = (int16_t)rd16(m, a4 + 0x24u);                          /* 0x054F4E movem.w $24(a4), d0-d1 */
    s1 = (int16_t)rd16(m, a4 + 0x26u);
    r->d[0] = (uint32_t)(int32_t)s0;
    r->d[1] = (uint32_t)(int32_t)s1;
    r->d[0] = W16(r->d[0], (uint16_t)(s0 + 0x0120));            /* 0x054F54 addi.w #$120, d0 */
    if ((uint16_t)r->d[0] > 0x0240u)                            /* 0x054F58 cmpi.w #$240, d0 ; bhi.b $54f68 */
        goto offscreen;
    r->d[1] = W16(r->d[1], (uint16_t)(s1 + 0x0110));            /* 0x054F5E addi.w #$110, d1 */
    if ((uint16_t)r->d[1] > 0x0220u)                            /* 0x054F62 cmpi.w #$220, d1 ; bls.b $54f72 */
        goto offscreen;

    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {                     /* 0x054F72 tst.w $36(a4) ; bmi.b $54f92 */
        r->a[7] += 4u;                                          /* 0x054F92 rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u)                              /* 0x054F78 tst.l $10(a4) ; bne.w $54f86 */
        return Gl_030738(m, r);                                 /* 0x054F80 jmp $30738.l */
    r->d[2] = 5u;                                               /* 0x054F86 moveq #$5, d2 */
    r->d[4] = B8(r->d[4], rd8(m, a4 + 0x44u));                  /* 0x054F88 move.b $44(a4), d4 */
    return Gl_03058A(m, r);                                     /* 0x054F8C jmp $3058a.l */

offscreen:
    /* 0x054F68 (no capture reaches it yet, not counted) */
    return -1;
}
