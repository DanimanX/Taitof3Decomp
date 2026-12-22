/* ROM 0x04882C: wall of the stage that breaks (object A2, record A4), object handler: 0x04882C waits for the hits; 0x0488A2 / 0x0488C4 are the init and the handler of another wall with a swinging sprite (0x0485F0 is alike) */
#include "kk_auto.h"

/* ROM 0x048766 */
static int sKk_048766(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    w = (uint16_t)((r->d[6] & 0xFFFFu) + 0x00A0u);      /* 0x048766 addi.w #$a0,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | w;

    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x04u); /* 0x04876A movem.w 4(a4),d2-d3/d5 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x06u);
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x08u);

    w = (uint16_t)((r->d[2] & 0xFFFFu) - rd16(m, a5 - 0x7EC4u)); /* 0x048770 sub.w -$7ec4(a5),d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | w;
    w = (uint16_t)((r->d[3] & 0xFFFFu) - rd16(m, a5 - 0x7ECCu)); /* 0x048774 sub.w -$7ecc(a5),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | w;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x0Cu);     /* 0x048778 move.w $c(a4),d1 */
    r->d[4] = rd32(m, a4 + 0x0Eu);                               /* 0x04877C move.l $e(a4),d4 */
    push_long(m, r, 0x048784u);                                  /* 0x048780 jsr $48798(pc) */
    if (Kk_048798(m, r) != 0) return -1;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x12u);     /* 0x048784 move.w $12(a4),d1 */
    r->d[4] = rd32(m, a4 + 0x14u);                               /* 0x048788 move.l $14(a4),d4 */
    push_long(m, r, 0x048790u);                                  /* 0x04878C jsr $48798(pc) */
    if (Kk_048798(m, r) != 0) return -1;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x18u);     /* 0x048790 move.w $18(a4),d1 */
    r->d[4] = rd32(m, a4 + 0x1Au);                               /* 0x048794 move.l $1a(a4),d4 */
    return Kk_048798(m, r);                                      /* 0x048798 fallthrough */
}

/* ROM 0x048532: throw the 11 pieces of a broken wall */
static int sKk_048532(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->a[1] = 0x000483FEu;                                             /* 0x048532 lea.l $483fe(pc), a1 */
    r->a[3] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x048536 movea.w d0, a3 */
    r->d[5] = r->d[1];                                                 /* 0x048538 move.l d1, d5 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                    /* 0x04853A move.w d2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x00A0u)); /* 0x04853C..0x048540 subi.w #$a0, d0 ; bmi.b $48548 */
    if ((int16_t)r->d[0] < 0) goto L_048548;
    r->a[1] = 0x00048498u;                                             /* 0x048542 lea.l $48498(pc), a1 */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                       /* 0x048546 swap d5 */
L_048548:
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[2]);                    /* 0x048548 move.w d2, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + rd16(m, a5 + 0x616Au))); /* 0x04854A add.w $616a(a5), d6 */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                       /* 0x04854E swap d6 */
    r->d[6] = set_word(r->d[6], 0u);                                   /* 0x048550 clr.w d6 */
    r->d[4] = 0u;                                                      /* 0x048552 moveq #$0, d4 */
    r->d[7] = 7u;                                                      /* 0x048554 moveq #$7, d7 */
    push_long(m, r, 0x0004855Au);                                      /* 0x048556 jsr $4855e(pc) */
    if (Kk_04855E(m, r) < 0) return -1;
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                       /* 0x04855A swap d5 */
    r->d[7] = 2u;                                                      /* 0x04855C moveq #$2, d7 */
L_04855E:
    r->d[0] = rd32(m, r->a[1]); r->a[1] += 4u;                         /* 0x04855E movem.l (a1)+, d0-d2 */
    r->d[1] = rd32(m, r->a[1]); r->a[1] += 4u;
    r->d[2] = rd32(m, r->a[1]); r->a[1] += 4u;
    r->d[3] = r->d[5];                                                 /* 0x048562 move.l d5, d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[1]));                     /* 0x048564 move.w (a1)+, d3 */
    r->a[1] += 2u;
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->a[3])); /* 0x048566 add.w a3, d3 */
    r->d[2] += r->d[6];                                                /* 0x048568 add.l d6, d2 */
    push_long(m, r, 0x0004856Eu);                                      /* 0x04856A jsr $4d1ce(pc) */
    r->pc = 0x0004D1CEu;
    if (Kk_04D1CE(m, r) < 0) return -1;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x04856E dbra d7, $4855e */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_04855E;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x048572 rts  */
    return 0;
}

/* ROM 0x04837E: add the barrier A2 to the list A5+0x6178 and bring the stage limits A5+0x6156 / 0x6158 near to it */
static int sKk_04837E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x6188u, (uint16_t)(rd16(m, a5 + 0x6188u) + 0x0001u)); /* 0x04837E addq.w #$1, $6188(a5) */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x6188u));                /* 0x048382 move.w $6188(a5), d2 */
    wr32(m, a5 + 0x6178u + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u, r->a[2]); /* 0x048386 move.l a2, $6178(a5, d2.w * 4) */
    r->a[4] = rd32(m, r->a[2] - 0x8u);                                 /* 0x04838C movea.l -$8(a2), a4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x048390 move.w (a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x2u));              /* 0x048392 move.w $2(a4), d1 */
    if ((uint16_t)r->d[0] > rd16(m, a5 + 0x615Eu)) goto L_0483AC;      /* 0x048396..0x04839A cmp.w $615e(a5), d0 ; bhi.b $483ac */
    wr16(m, a5 + 0x618Au, (uint16_t)r->d[2]);                          /* 0x04839C move.w d2, $618a(a5) */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0001u)); /* 0x0483A0 addq.w #$1, d2 */
    wr16(m, a5 + 0x618Cu, (uint16_t)r->d[2]);                          /* 0x0483A2 move.w d2, $618c(a5) */
    wr16(m, a5 + 0x6156u, (uint16_t)r->d[0]);                          /* 0x0483A6 move.w d0, $6156(a5) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0483AA rts  */
    return 0;
L_0483AC:
    if ((uint16_t)r->d[1] > rd16(m, a5 + 0x6158u)) goto L_0483B6;      /* 0x0483AC..0x0483B0 cmp.w $6158(a5), d1 ; bhi.b $483b6 */
    wr16(m, a5 + 0x6158u, (uint16_t)r->d[1]);                          /* 0x0483B2 move.w d1, $6158(a5) */
L_0483B6:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0483B6 rts  */
    return 0;
}

/* ROM 0x096D0A: sound command (word in the stack), only when the sound is on: 0x096D1A */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 + 0x1398u) < 0) { const uint32_t ret = rd32(m, r->a[7]); if (Kk_096D1A(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x096D0A..0x096D0E tst.b $1398(a5) ; bmi.b $96d1a */
    if ((rd8(m, a5 + 0x3156u) & 0x40u) != 0u) { const uint32_t ret = rd32(m, r->a[7]); if (Kk_096D1A(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x096D10..0x096D16 btst.b #$6, $3156(a5) ; bne.b $96d1a */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x096D18 rts  */
    return 0;
}

/* ROM 0x0485A0: throw D7+1 pieces of a broken wall from the table A1 */
static int sKk_0485A0(const f3mem_t *m, f3regs_t *r)
{
L_0485A0:
    r->d[0] = rd32(m, r->a[1]); r->d[1] = rd32(m, r->a[1] + 0x4u); r->d[2] = rd32(m, r->a[1] + 0x8u); r->a[1] += 12u; /* 0x0485A0 movem.l (a1)+,d0/d1/d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)r->d[2] >> 1));     /* 0x0485A4 asr.w #1,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0010u)); /* 0x0485A6 addi.w #$10,d2 */
    r->d[3] = r->d[5];                                                  /* 0x0485AA move.l d5,d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[1])); r->a[1] += 2u;       /* 0x0485AC move.w (a1)+,d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->a[3])); /* 0x0485AE add.w a3,d3 */
    r->d[2] = r->d[2] + r->d[6];                                        /* 0x0485B0 add.l d6,d2 */
    push_long(m, r, 0x000485B6u); if (Kk_04D1CE(m, r) < 0) return -1;   /* 0x0485B2 jsr $4d1ce(pc) */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x0485B6 dbra d7,$485a0 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0485A0;                    /* dbra taken */
    r->a[7] += 4u; return 0;                                            /* 0x0485BA rts */
}

/* ROM 0x048574: throw the 11 pieces of the second half of a broken wall */
static int sKk_048574(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = 0x000483FEu;                                              /* 0x048574 lea $483fe(pc),a1 */
    r->a[3] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];            /* 0x048578 movea.w d0,a3 */
    r->d[5] = r->d[1];                                                  /* 0x04857A move.l d1,d5 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                     /* 0x04857C move.w d2,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x00A0u)); /* 0x04857E subi.w #$a0,d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_04858A;                  /* 0x048582 bmi $4858a */
    r->a[1] = 0x00048498u;                                              /* 0x048584 lea $48498(pc),a1 */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                        /* 0x048588 swap d5 */
L_04858A:
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[2]);                     /* 0x04858A move.w d2,d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + rd16(m, r->a[5] + 0x616Au))); /* 0x04858C add.w $616a(a5),d6 */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                        /* 0x048590 swap d6 */
    r->d[6] = set_word(r->d[6], 0u);                                    /* 0x048592 clr.w d6 */
    r->d[4] = 0u;                                                       /* 0x048594 moveq #$0,d4 */
    r->d[7] = 7u;                                                       /* 0x048596 moveq #$7,d7 */
    push_long(m, r, 0x0004859Cu); if (sKk_0485A0(m, r) < 0) return -1;  /* 0x048598 jsr $485a0(pc) */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                        /* 0x04859C swap d5 */
    r->d[7] = 2u;                                                       /* 0x04859E moveq #$2,d7 */
    return sKk_0485A0(m, r);                                            /* falls into 0x0485A0 */
}

int Kk_04882C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000488A2u: goto L_0488A2;
    case 0x000488C4u: goto L_0488C4;
    case 0x000488FAu: goto L_0488FA;
    case 0x00048A32u: goto L_048A32;                                 /* frame handler of the broken wall */
    case 0x00048A3Au: goto L_048A3A;                                 /* the wall breaks */
    case 0x0004887Cu: goto L_04887C;
    default: goto L_04882C;
    }

L_04882C:
    r->a[4] = rd32(m, r->a[2] - 0x8u);                                 /* 0x04882C movea.l -$8(a2), a4 */
    r->d[6] = 0u;                                                      /* 0x048830 moveq #$0, d6 */
    if (rd8(m, r->a[2]) == 0u) goto L_048856;                          /* 0x048832..0x048834 tst.b (a2) ; beq.w $48856 */
    if (rd8(m, r->a[2] + 0x1u) == 0u) goto L_04887C;                   /* 0x048838..0x04883C tst.b $1(a2) ; beq.w $4887c */
    push_word(m, r, 0x01EDu);                                          /* 0x048840 move.w #$1ed, -(a7) */
    push_long(m, r, 0x0004884Au);                                      /* 0x048844 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x04884A addq.l #$2, a7 */
    wr8(m, r->a[2], 0u);                                               /* 0x04884C sf.b (a2) */
    wr16(m, r->a[2] + 0x4u, 0x0040u);                                  /* 0x04884E move.w #$40, $4(a2) */
    goto L_048872;                                                     /* 0x048854 bra.b $48872 */
L_048856:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x2u));              /* 0x048856 move.w $2(a2), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x4u));              /* 0x04885A..0x04885E move.w $4(a2), d1 ; beq.b $48872 */
    if ((uint16_t)r->d[1] == 0u) goto L_048872;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x048860 add.w d1, d0 */
    if ((uint16_t)r->d[0] < 0x0400u) goto L_04886E;                    /* 0x048862..0x048866 cmpi.w #$400, d0 ; bcs.b $4886e */
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x048868 clr.w d0 */
    wr16(m, r->a[2] + 0x4u, 0u);                                       /* 0x04886A clr.w $4(a2) */
L_04886E:
    wr16(m, r->a[2] + 0x2u, (uint16_t)r->d[0]);                        /* 0x04886E move.w d0, $2(a2) */
L_048872:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 8));   /* 0x048872 lsr.w #$8, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[4] + 0xAu))); /* 0x048874 add.w $a(a4), d0 */
    { const uint32_t ret = rd32(m, r->a[7]); if (sKk_048766(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x048878 bra.w $48766 */
L_04887C:
    wr32(m, r->a[2] - 0xCu, 0x000487B6u);                              /* 0x04887C move.l #$487b6, -$c(a2) */
    push_long(m, r, 0x00048888u);                                      /* 0x048884 jsr $483b8(pc) */
    if (Kk_0483B8(m, r) < 0) return -1;
    r->d[0] = 0u;                                                      /* 0x048888 moveq #$0, d0 */
    push_long(m, r, 0x0004888Eu);                                      /* 0x04888A jsr $48872(pc) */
    if (Kk_048872(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1Eu));             /* 0x04888E move.w $1e(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x8u));              /* 0x048892 move.w $8(a4), d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                       /* 0x048896 swap d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x8u));              /* 0x048898 move.w $8(a4), d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->a[3]);                    /* 0x04889C move.w a3, d2 */
    { const uint32_t ret = rd32(m, r->a[7]); if (sKk_048532(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x04889E bra.w $48532 */
L_0488A2:
    wr32(m, r->a[2] - 0xCu, 0x000488C4u);                              /* 0x0488A2 move.l #$488c4, -$c(a2) */
    wr16(m, r->a[2] - 0x4u, 0x0006u);                                  /* 0x0488AA move.w #$6, -$4(a2) */
    wr8(m, r->a[2] + 0x1u, 0x03u);                                     /* 0x0488B0 move.b #$3, $1(a2) */
    wr8(m, r->a[2], 0u);                                               /* 0x0488B6 clr.b (a2) */
    wr16(m, r->a[2] + 0x2u, 0u);                                       /* 0x0488B8 clr.w $2(a2) */
    wr16(m, r->a[2] + 0x4u, 0u);                                       /* 0x0488BC clr.w $4(a2) */
    { const uint32_t ret = rd32(m, r->a[7]); if (sKk_04837E(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x0488C0 bra.w $4837e */
L_0488C4:
    r->a[4] = rd32(m, r->a[2] - 0x8u);                                 /* 0x0488C4 movea.l -$8(a2), a4 */
    if (rd8(m, r->a[2]) == 0u) goto L_0488EA;                          /* 0x0488C8..0x0488CA tst.b (a2) ; beq.b $488ea */
    if (rd8(m, r->a[2] + 0x1u) == 0u) { r->pc = 0x00048A3Au; return 0; } /* 0x0488CC..0x0488D0 tst.b $1(a2) ; beq.w $48a3a */
    push_word(m, r, 0x01EDu);                                          /* 0x0488D4 move.w #$1ed, -(a7) */
    push_long(m, r, 0x000488DEu);                                      /* 0x0488D8 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0488DE addq.l #$2, a7 */
    wr8(m, r->a[2], 0u);                                               /* 0x0488E0 sf.b (a2) */
    wr16(m, r->a[2] + 0x4u, 0x0006u);                                  /* 0x0488E2 move.w #$6, $4(a2) */
    goto L_0488FA;                                                     /* 0x0488E8 bra.b $488fa */
L_0488EA:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x0488EA..0x0488EE move.w $4(a2), d0 ; beq.b $488fa */
    if ((uint16_t)r->d[0] == 0u) goto L_0488FA;
    if ((int16_t)r->d[0] >= 0) goto L_0488F4;                          /* 0x0488F0 bpl.b $488f4 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x0488F2 addq.w #$1, d0 */
L_0488F4:
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x0488F4 neg.w d0 */
    wr16(m, r->a[2] + 0x4u, (uint16_t)r->d[0]);                        /* 0x0488F6 move.w d0, $4(a2) */
L_0488FA:
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x4u + 0x0u); /* 0x0488FA movem.w $4(a4), d2-d3/d5 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x4u + 0x2u);
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x4u + 0x4u);
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 - 0x7EC4u))); /* 0x048900 sub.w -$7ec4(a5), d2 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[2]);                    /* 0x048904 move.w d2, d6 */
    r->d[2] = (uint32_t)((int32_t)7168 * (int32_t)(int16_t)r->d[2]);   /* 0x048906 muls.w #$1c00, d2 */
    r->d[2] = (uint32_t)(r->d[2] << 4);                                /* 0x04890A lsl.l #$4, d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x04890C swap d2 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[2]);                    /* 0x04890E move.w d2, d7 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x00A0u)); /* 0x048910 addi.w #$a0, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 - 0x7ECCu))); /* 0x048914 sub.w -$7ecc(a5), d3 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]);                    /* 0x048918 move.w d2, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0007u)); /* 0x04891A addq.w #$7, d1 */
    {                                                                  /* 0x04891C..0x048920 subi.w #$151, d1 ; bcc.b $4893a */
        const uint16_t s = 0x0151u, d = (uint16_t)r->d[1];
        r->d[1] = set_word(r->d[1], (uint16_t)(d - s));
        if (d >= s) goto L_04893A;
    }
    r->d[4] = 0x60u;                                                   /* 0x048922 moveq #$60, d4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xAu));              /* 0x048924 move.w $a(a4), d0 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x8u));              /* 0x048928 move.w $8(a4), d5 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[2] + 0x4u))); /* 0x04892C add.w $4(a2), d2 */
    push_long(m, r, 0x00048936u);                                      /* 0x048930 jsr $4dbb6.l */
    if (Kk_04DBB6(m, r) < 0) return -1;
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[2] + 0x4u))); /* 0x048936 sub.w $4(a2), d2 */
L_04893A:
    if (rd16(m, r->a[2] + 0x2u) != 0u) goto L_04897E;                  /* 0x04893A..0x04893E tst.w $2(a2) ; bne.b $4897e */
    push_long(m, r, r->d[7]);                                          /* 0x048940 movem.l d2/d6-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[2]);
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x001Cu)); /* 0x048944 addi.w #$1c, d6 */
    {                                                                  /* 0x048948..0x04894C addi.w #$38, d7 ; bge.b $4897a */
        const int64_t v = (int64_t)56 + (int16_t)r->d[7];
        r->d[7] = set_word(r->d[7], (uint16_t)v);
        if (v >= 0) goto L_04897A; /* N ^ V */
    }
    if ((int16_t)r->d[6] <= -160) goto L_04897A;                       /* 0x04894E..0x048952 cmpi.w #$ff60, d6 ; ble.b $4897a */
    r->d[4] = 1u;                                                      /* 0x048954 moveq #$1, d4 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                    /* 0x048956 move.w d7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[6])); /* 0x048958..0x04895A sub.w d6, d0 ; bpl.b $4897a */
    if ((int16_t)r->d[0] >= 0) goto L_04897A;
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                       /* 0x04895C swap d4 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x04895E add.w d0, d0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x048960 move.b d0, d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                       /* 0x048962 swap d4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x18u));             /* 0x048964 move.w $18(a4), d0 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x16u));             /* 0x048968 move.w $16(a4), d5 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0038u)); /* 0x04896C addi.w #$38, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[2] + 0x4u))); /* 0x048970 add.w $4(a2), d2 */
    push_long(m, r, 0x0004897Au);                                      /* 0x048974 jsr $4dbb6.l */
    if (Kk_04DBB6(m, r) < 0) return -1;
L_04897A:
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x04897A movem.l (a7)+, d2/d6-d7 */
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
L_04897E:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0002u)); /* 0x04897E addq.w #$2, d6 */
    {                                                                  /* 0x048980..0x048982 addq.w #$3, d7 ; bge.b $489b8 */
        const int64_t v = (int64_t)3 + (int16_t)r->d[7];
        r->d[7] = set_word(r->d[7], (uint16_t)v);
        if (v >= 0) goto L_0489B8; /* N ^ V */
    }
    if ((int16_t)r->d[6] <= -160) goto L_0489B8;                       /* 0x048984..0x048988 cmpi.w #$ff60, d6 ; ble.b $489b8 */
    r->d[4] = 0u;                                                      /* 0x04898A moveq #$0, d4 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                    /* 0x04898C move.w d7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[6])); /* 0x04898E..0x048990 sub.w d6, d0 ; bpl.b $489b8 */
    if ((int16_t)r->d[0] >= 0) goto L_0489B8;
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                       /* 0x048992 swap d4 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x048994 add.w d0, d0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x048996 move.b d0, d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                       /* 0x048998 swap d4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xEu));              /* 0x04899A move.w $e(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[2] + 0x2u))); /* 0x04899E add.w $2(a2), d0 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0xCu));              /* 0x0489A2 move.w $c(a4), d5 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0003u)); /* 0x0489A6 addq.w #$3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[2] + 0x4u))); /* 0x0489A8 add.w $4(a2), d2 */
    push_long(m, r, 0x000489B2u);                                      /* 0x0489AC jsr $4dbb6.l */
    if (Kk_04DBB6(m, r) < 0) return -1;
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[2] + 0x4u))); /* 0x0489B2 sub.w $4(a2), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0003u)); /* 0x0489B6 subq.w #$3, d2 */
L_0489B8:
    if (rd16(m, r->a[2] + 0x2u) != 0u) goto L_0489FC;                  /* 0x0489B8..0x0489BC tst.w $2(a2) ; bne.b $489fc */
    push_long(m, r, r->d[7]);                                          /* 0x0489BE movem.l d2/d6-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[2]);
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 0x001Eu)); /* 0x0489C2 subi.w #$1e, d6 */
    {                                                                  /* 0x0489C6..0x0489CA subi.w #$3b, d7 ; ble.b $489f8 */
        const uint16_t s = 0x003Bu, d = (uint16_t)r->d[7];
        r->d[7] = set_word(r->d[7], (uint16_t)(d - s));
        if ((int16_t)d <= (int16_t)s) goto L_0489F8;
    }
    if ((int16_t)r->d[6] >= 160) goto L_0489F8;                        /* 0x0489CC..0x0489D0 cmpi.w #$a0, d6 ; bge.b $489f8 */
    r->d[4] = 1u;                                                      /* 0x0489D2 moveq #$1, d4 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                    /* 0x0489D4 move.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[7])); /* 0x0489D6..0x0489D8 sub.w d7, d0 ; bpl.b $489f8 */
    if ((int16_t)r->d[0] >= 0) goto L_0489F8;
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                       /* 0x0489DA swap d4 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0489DC add.w d0, d0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x0489DE move.b d0, d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                       /* 0x0489E0 swap d4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x18u));             /* 0x0489E2 move.w $18(a4), d0 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x16u));             /* 0x0489E6 move.w $16(a4), d5 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0038u)); /* 0x0489EA subi.w #$38, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[2] + 0x4u))); /* 0x0489EE add.w $4(a2), d2 */
    push_long(m, r, 0x000489F8u);                                      /* 0x0489F2 jsr $4dbb6.l */
    if (Kk_04DBB6(m, r) < 0) return -1;
L_0489F8:
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x0489F8 movem.l (a7)+, d2/d6-d7 */
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
L_0489FC:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 0x0004u)); /* 0x0489FC subq.w #$4, d6 */
    {                                                                  /* 0x0489FE..0x048A00 subq.w #$6, d7 ; ble.b $48a30 */
        const uint16_t s = 0x0006u, d = (uint16_t)r->d[7];
        r->d[7] = set_word(r->d[7], (uint16_t)(d - s));
        if ((int16_t)d <= (int16_t)s) goto L_048A30;
    }
    if ((int16_t)r->d[6] >= 160) goto L_048A30;                        /* 0x048A02..0x048A06 cmpi.w #$a0, d6 ; bge.b $48a30 */
    r->d[4] = 0u;                                                      /* 0x048A08 moveq #$0, d4 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                    /* 0x048A0A move.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[7])); /* 0x048A0C..0x048A0E sub.w d7, d0 ; bpl.b $48a30 */
    if ((int16_t)r->d[0] >= 0) goto L_048A30;
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                       /* 0x048A10 swap d4 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x048A12 add.w d0, d0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x048A14 move.b d0, d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                       /* 0x048A16 swap d4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x12u));             /* 0x048A18 move.w $12(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[2] + 0x2u))); /* 0x048A1C add.w $2(a2), d0 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x10u));             /* 0x048A20 move.w $10(a4), d5 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0003u)); /* 0x048A24 subq.w #$3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[2] + 0x4u))); /* 0x048A26 add.w $4(a2), d2 */
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_04DBB6(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x048A2A jmp $4dbb6.l */
L_048A30:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x048A30 rts  */
    return 0;
L_048A32:
    r->a[4] = rd32(m, r->a[2] - 0x8u);                                  /* 0x048A32 movea.l -$8(a2),a4 */
    goto L_0488FA;                                                      /* 0x048A36 bra $488fa */
L_048A3A:
    wr32(m, r->a[2] - 0xCu, 0x00048A32u);                               /* 0x048A3A move.l #$48a32,-$c(a2) */
    wr16(m, r->a[2] + 0x2u, 0x0001u);                                   /* 0x048A42 move.w #$1,$2(a2) */
    push_long(m, r, 0x00048A4Cu); if (Kk_0483B8(m, r) < 0) return -1;   /* 0x048A48 jsr $483b8(pc) */
    push_long(m, r, 0x00048A50u); r->pc = 0x000488FAu; if (Kk_04882C(m, r) < 0) return -1;    /* 0x048A4C jsr $488fa(pc) */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0008u)); /* 0x048A50 addq.w #8,d2 */
    push_long(m, r, r->d[2]);                                           /* 0x048A52 move.l d2,-(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x14u));              /* 0x048A54 move.w $14(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xCu));               /* 0x048A58 move.w $c(a4),d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x048A5C swap d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x10u));              /* 0x048A5E move.w $10(a4),d1 */
    push_long(m, r, 0x00048A66u); if (sKk_048532(m, r) < 0) return -1;  /* 0x048A62 jsr $48532(pc) */
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x048A66 move.l (a7)+,d2 */
    if ((int16_t)r->d[2] >= 160) goto L_048A74;                         /* 0x048A68 cmpi.w #$a0,d2; 0x048A6C bge $48a74 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0040u)); /* 0x048A6E addi.w #$40,d2 */
    goto L_048A78;                                                      /* 0x048A72 bra $48a78 */
L_048A74:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0040u)); /* 0x048A74 subi.w #$40,d2 */
L_048A78:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1Au));              /* 0x048A78 move.w $1a(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x16u));              /* 0x048A7C move.w $16(a4),d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x048A80 swap d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x16u));              /* 0x048A82 move.w $16(a4),d1 */
    { const uint32_t ret = rd32(m, r->a[7]); if (sKk_048574(m, r) < 0) return -1; r->pc = ret; return 0; }                                           /* 0x048A86 bra $48574 */
}
