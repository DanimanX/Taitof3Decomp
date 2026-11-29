/* ROM 0x010108: cold-start initialisation of the sprite/video hardware. It
 * takes over the CPU (SR = 0x2700, cache off), clears the two F3 control
 * bytes at 0x4A0004/0x4A0014, then runs the video and text initialisers and
 * prints a string through 0x0069F4, and finally spins forever:
 *
 *   010108  ori.w #$700,sr ; d0 = 0 ; movec d0,cacr
 *   010112  byte 0 -> 0x4A0004 ; byte 0 -> 0x4A0014
 *   010122  a0 saved on the stack ; jsr $4E38 ; jsr $6D96 ; jsr $6DC2 ;
 *           jsr $123E ; a0 restored
 *   010136  push 8, push 0x61C792, push a0 ; jsr $69F4 (Text_DrawString) ;
 *           SP += 10
 *   01014A  bra.s $1014A (the routine never returns)
 *
 * The callees already translated are called through ea_auto.h; the four that
 * are not (0x4E38, 0x508A, 0x6C0E/0x6CDE/0x6D3A) are static helpers here.
 * The sprite writes use the F3 full-format EA (extension word 0x8170: base A0,
 * index suppressed) with a 0x8002/0x8000 base displacement, i.e. the second
 * sprite-RAM half at 0x608000. */
#include "ea_auto.h"

/* ROM 0x00508A: recycle the two sprite records at the queue head into the
 * two "empty" records of this frame's sprite list. */
static void s_00508A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, a0, a1;
    uint16_t w;

    d0 = set_word(r->d[0], rd16(m, a5 + 0x1CE4u));     /* 0x00508A move.w $1ce4(a5),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x7FF0u)); /* 0x00508E andi.w #$7ff0 */
    if ((uint16_t)d0 > 0x3FF0u) {                      /* 0x005092 cmpi.w ; 0x005096 bls */
        w = (uint16_t)(rd16(m, a5 + 0x1CE4u) & 0x8000u); /* 0x00509A andi.w #$8000 */
        wr16(m, a5 + 0x1CE4u, w);
        wr16(m, a5 + 0x1CE4u, (uint16_t)(w | 0x3FF0u)); /* 0x0050A0 ori.w #$3ff0 */
    }
    /* 0x0050A6 bfextu $1ce2(a5){16:1},d0 = bit 15 of the word at A5+0x1CE4. */
    d0 = set_word(d0, (uint16_t)((rd16(m, a5 + 0x1CE4u) >> 15) & 1u));
    a0 = a5 + 0x1CE6u + (uint32_t)(uint16_t)d0 * 4u;   /* 0x0050AC lea (a5,d0.w*4) */
    a1 = rd32(m, a0);                                  /* 0x0050B2 movea.l (a0),a1 */
    wr16(m, a1 + 0x0Cu, 0u);                           /* 0x0050B4 clr.w $c(a1) */
    a1 = rd32(m, a5 + 0x1CE2u);                        /* 0x0050B8 movea.l $1ce2(a5),a1 */
    wr32(m, a0, a1);                                   /* 0x0050BC move.l a1,(a0) */
    wr16(m, a1, 0u);                                   /* 0x0050BE clr.w (a1) */
    d0 = set_word(d0, (uint16_t)(((uint16_t)d0 >> 5) | ((uint16_t)d0 << 11))); /* 0x0050C0 ror.w #5 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x83FFu)); /* 0x0050C2 ori.w #$83ff */
    wr16(m, a1 + 0x0Cu, (uint16_t)d0);                 /* 0x0050C6 */
    d0 = rd32(m, a5 + 0x1CE2u);                        /* 0x0050CA move.l $1ce2(a5),d0 */
    d0 &= 0xFFFF8000u;                                 /* 0x0050CE andi.l #$ffff8000 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x3FF0u)); /* 0x0050D4 ori.w #$3ff0 */
    a1 = d0;                                           /* 0x0050D8 movea.l d0,a1 */
    wr16(m, a1, 0u);                                   /* 0x0050DA clr.w (a1) */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 4));  /* 0x0050DC lsr.w #4,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x8000u)); /* 0x0050DE ori.w #$8000 */
    wr16(m, a1 + 0x0Cu, (uint16_t)d0);                 /* 0x0050E2 */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                     /* 0x0050E6 rts */
}

/* ROM 0x004E38: program the first sprite records of both halves and the
 * scroll/foreground records, then hand over to 0x00508A. */
static void s_004E38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0, a0, a1;
    uint16_t w;

    r->a[7] = sp - 12u;                                /* 0x004E38 movem.l d0/a0-a1 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);

    push_long(m, r, 0x00004E40u);                      /* 0x004E3C bsr.w $4f82 */
    Ea_004F82(m, r);

    a0 = 0x00600000u;                                  /* 0x004E40 lea $600000,a0 */
    a1 = 0x00600010u;                                  /* 0x004E46 lea $600010,a1 */
    wr16(m, a0 + 0x0002u, 0xFFFFu);                    /* 0x004E4C */
    wr16(m, a0 + 0x8002u, 0xFFFFu);                    /* 0x004E52 */
    wr16(m, a0 + 0x0006u, 0x8000u);                    /* 0x004E5C */
    wr16(m, a0 + 0x8006u, 0x8000u);                    /* 0x004E62 */
    wr16(m, a1 + 0x0002u, 0xFFFFu);                    /* 0x004E6C */
    wr16(m, a1 + 0x8002u, 0xFFFFu);                    /* 0x004E72 */

    d0 = set_word(r->d[0], rd16(m, a5 - 0x7EC2u));     /* 0x004E7C move.w -$7ec2(a5),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 1u));  /* 0x004E80 andi.w #$1 */
    if ((uint16_t)d0 != 0u) {                          /* 0x004E84 bne -> 0x004EA8 */
        wr16(m, a1 + 0x0004u, 0xA092u);                /* 0x004EA8 */
        wr16(m, a1 + 0x8004u, 0xA092u);                /* 0x004EAE */
        wr16(m, a1 + 0x0006u, 0x0000u);                /* 0x004EB8 */
        wr16(m, a1 + 0x8006u, 0x0000u);                /* 0x004EBE */
    } else {
        wr16(m, a1 + 0x0004u, 0xA02Eu);                /* 0x004E86 */
        wr16(m, a1 + 0x8004u, 0xA02Eu);                /* 0x004E8C */
        wr16(m, a1 + 0x0006u, 0x0018u);                /* 0x004E96 */
        wr16(m, a1 + 0x8006u, 0x0018u);                /* 0x004E9C */
    }

    w = (uint16_t)d0;                                  /* 0x004EC8 ror.w #3,d0 */
    w = (uint16_t)((w >> 3) | (w << 13));
    w = (uint16_t)(w | 0x0100u);                       /* 0x004ECA ori.w #$100 */
    d0 = set_word(d0, w);
    r->d[0] = d0;
    wr16(m, a0 + 0x000Au, w);                          /* 0x004ECE */
    wr16(m, a0 + 0x800Au, w);                          /* 0x004ED2 */
    wr16(m, a5 + 0x1CDEu, w);                          /* 0x004EDA */

    a0 = 0x00600020u;                                  /* 0x004EDE lea $600020,a0 */
    wr16(m, a0 + 0x0002u, 0xFFFFu);                    /* 0x004EE4 */
    wr16(m, a0 + 0x8002u, 0xFFFFu);                    /* 0x004EEA */
    wr16(m, a0 + 0x0004u, 0x5000u);                    /* 0x004EF4 */
    wr16(m, a0 + 0x8004u, 0x5000u);                    /* 0x004EFA */

    a0 = 0x00603FF0u;                                  /* 0x004F04 lea $603ff0,a0 */
    wr16(m, a0 + 0x0000u, 0u);                         /* 0x004F0A */
    wr16(m, a0 + 0x8000u, 0u);                         /* 0x004F0E */
    wr16(m, a0 + 0x0004u, 0u);                         /* 0x004F18 */
    wr16(m, a0 + 0x8004u, 0u);                         /* 0x004F1E */
    wr16(m, a0 + 0x0006u, 0u);                         /* 0x004F28 */
    wr16(m, a0 + 0x8006u, 0u);                         /* 0x004F2E */
    wr16(m, a0 + 0x0008u, 0u);                         /* 0x004F38 */
    wr16(m, a0 + 0x8008u, 0u);                         /* 0x004F3E */
    wr16(m, a0 + 0x000Au, 0u);                         /* 0x004F48 */
    wr16(m, a0 + 0x800Au, 0u);                         /* 0x004F4E */
    wr16(m, a0 + 0x000Cu, 0x83FFu);                    /* 0x004F58 */
    wr16(m, a0 + 0x800Cu, 0x8BFFu);                    /* 0x004F5E */
    wr16(m, a0 + 0x000Eu, 0u);                         /* 0x004F68 */
    wr16(m, a0 + 0x800Eu, 0u);                         /* 0x004F6E */

    push_long(m, r, 0x00004F7Cu);                      /* 0x004F78 bsr.w $508a */
    s_00508A(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x004F7C movem.l (a7)+ */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u + 4u;                               /* 0x004F80 rts */
}

/* ROM 0x006C0E: blank the playfield block at 0x61C000 and four A5 latches. */
static void s_006C0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0, d1;

    r->a[7] = sp - 12u;                                /* 0x006C0E movem.l d0-d1/a0 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    a0 = 0x0061C000u;                                  /* 0x006C12 lea $61c000,a0 */
    d0 = set_word(r->d[0], 0x07FFu);                   /* 0x006C18 move.w #$7ff,d0 */
    d1 = set_word(r->d[1], 0u);                        /* 0x006C1C moveq #0,d1 */
    for (;;) {                                         /* 0x006C1E move.l d1,(a0)+ ; dbra */
        wr32(m, a0, (uint32_t)d1);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    wr16(m, a5 - 0x7EF2u, d1);                         /* 0x006C24 */
    wr16(m, a5 - 0x7EEEu, d1);                         /* 0x006C28 */
    wr32(m, a5 - 0x7ECAu, (uint32_t)d1);               /* 0x006C2C */
    wr16(m, a5 - 0x7EC6u, d1);                         /* 0x006C30 */

    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x006C34 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u + 4u;                               /* 0x006C38 rts */
}

/* ROM 0x006CDE: blank 0x614000, the 0x62A400 row, and the two 0x628400 /
 * 0x624400 row planes, plus four A5 latches. */
static void s_006CDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0, d1, d2;

    r->a[7] = sp - 20u;                                /* 0x006CDE movem.l d0-d2/a0-a1 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);

    a0 = 0x00614000u;                                  /* 0x006CE2 */
    d0 = set_word(r->d[0], 0x07FFu);
    d1 = set_word(r->d[1], 0u);
    for (;;) {                                         /* 0x006CEE move.l d1,(a0)+ */
        wr32(m, a0, (uint32_t)d1);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    a0 = 0x0062A400u;                                  /* 0x006CF4 */
    d0 = set_word(d0, 0x00FFu);                        /* 0x006CFA */
    for (;;) {                                         /* 0x006CFE move.w d1,(a0)+ */
        wr16(m, a0, d1);
        a0 += 2u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    a0 = 0x00628400u;                                  /* 0x006D04 */
    a1 = 0x00624400u;                                  /* 0x006D0A */
    d0 = set_word(d0, 0x00FFu);                        /* 0x006D10 */
    d1 = set_word(d1, 0x0080u);                        /* 0x006D14 */
    d2 = set_word(r->d[2], 0u);                        /* 0x006D18 */
    for (;;) {                                         /* 0x006D1C move.w d1,(a0)+ ; d2,(a1)+ */
        wr16(m, a0, d1);
        a0 += 2u;
        wr16(m, a1, d2);
        a1 += 2u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    wr16(m, a5 - 0x7F02u, d2);                         /* 0x006D24 */
    wr16(m, a5 - 0x7EFEu, d2);                         /* 0x006D28 */
    wr16(m, a5 - 0x7EDAu, d2);                         /* 0x006D2C */
    wr16(m, a5 - 0x7ED6u, d2);                         /* 0x006D30 */

    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x006D34 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u + 4u;                               /* 0x006D38 rts */
}

/* ROM 0x006D3A: the same clear for the 0x616000 block and its row planes. */
static void s_006D3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0, d1, d2;

    r->a[7] = sp - 20u;                                /* 0x006D3A movem.l d0-d2/a0-a1 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);

    a0 = 0x00616000u;                                  /* 0x006D3E */
    d0 = set_word(r->d[0], 0x07FFu);
    d1 = set_word(r->d[1], 0u);
    for (;;) {                                         /* 0x006D4A move.l d1,(a0)+ */
        wr32(m, a0, (uint32_t)d1);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    a0 = 0x0062A600u;                                  /* 0x006D50 */
    d0 = set_word(d0, 0x00FFu);                        /* 0x006D56 */
    for (;;) {                                         /* 0x006D5A move.w d1,(a0)+ */
        wr16(m, a0, d1);
        a0 += 2u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    a0 = 0x00628600u;                                  /* 0x006D60 */
    a1 = 0x00624600u;                                  /* 0x006D66 */
    d0 = set_word(d0, 0x00FFu);                        /* 0x006D6C */
    d1 = set_word(d1, 0x0080u);                        /* 0x006D70 */
    d2 = set_word(r->d[2], 0u);                        /* 0x006D74 */
    for (;;) {                                         /* 0x006D78 */
        wr16(m, a0, d1);
        a0 += 2u;
        wr16(m, a1, d2);
        a1 += 2u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    wr16(m, a5 - 0x7EFAu, d2);                         /* 0x006D80 */
    wr16(m, a5 - 0x7EF6u, d2);                         /* 0x006D84 */
    wr16(m, a5 - 0x7ED2u, d2);                         /* 0x006D88 */
    wr16(m, a5 - 0x7ECEu, d2);                         /* 0x006D8C */

    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x006D90 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u + 4u;                               /* 0x006D94 rts */
}

/* ROM 0x006D96: run the five plane clears and the tile-set init. */
static void s_006D96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x00006D9Au);                      /* 0x006D96 jsr $6c0e.w */
    s_006C0E(m, r);
    push_long(m, r, 0x00006D9Eu);                      /* 0x006D9A jsr $6c66.w */
    Ea_006C66(m, r);
    push_long(m, r, 0x00006DA2u);                      /* 0x006D9E jsr $6ca2.w */
    Ea_006CA2(m, r);
    push_long(m, r, 0x00006DA6u);                      /* 0x006DA2 jsr $6cde.w */
    s_006CDE(m, r);
    push_long(m, r, 0x00006DAAu);                      /* 0x006DA6 jsr $6d3a.w */
    s_006D3A(m, r);
    push_long(m, r, 0x00006DAEu);                      /* 0x006DAA jsr $6eae.w */
    Ea_006EAE(m, r);
    r->a[7] = sp + 4u;                                 /* 0x006DAE rts */
}

int Ea_010108(const f3mem_t *m, f3regs_t *r)
{
    /* 0x010108 ori.w #$700,sr ; 0x01010C moveq #0,d0 ; 0x01010E movec d0,cacr:
     * the SR change and the cache control are not part of the register file
     * the capture compares. */
    wr8(m, 0x004A0004u, 0u);                           /* 0x010112 */
    wr8(m, 0x004A0014u, 0u);                           /* 0x01011A */

    push_long(m, r, r->a[0]);                          /* 0x010122 move.l a0,-(a7) */
    push_long(m, r, 0x00010128u);                      /* 0x010124 jsr $4e38.w */
    s_004E38(m, r);
    push_long(m, r, 0x0001012Cu);                      /* 0x010128 jsr $6d96.w */
    s_006D96(m, r);
    push_long(m, r, 0x00010130u);                      /* 0x01012C jsr $6dc2.w */
    Ea_006DC2(m, r);
    push_long(m, r, 0x00010134u);                      /* 0x010130 jsr $123e.w */
    Ea_00123E(m, r);
    r->a[0] = rd32(m, r->a[7]);                        /* 0x010134 movea.l (a7)+,a0 */
    r->a[7] += 4u;

    push_word(m, r, 0x0008u);                          /* 0x010136 move.w #$8,-(a7) */
    push_long(m, r, 0x0061C792u);                      /* 0x01013A */
    push_long(m, r, r->a[0]);                          /* 0x010140 pea.l (a0) */
    push_long(m, r, 0x00010146u);                      /* 0x010142 jsr $69f4.w */
    Ea_0069F4(m, r);
    r->a[7] += 10u;                                    /* 0x010146 lea $a(a7),a7 */
    return 0;                                          /* 0x01014A bra.s $1014a */
}
