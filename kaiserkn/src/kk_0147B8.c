/* ROM 0x0147B8: initialize throw and start vertical motion. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0147B8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x014850u: goto L_014850;   /* other entry of this span */
    case 0x0147C6u: goto L_0147C6;
    case 0x0147FEu: goto L_0147FE;
    default: goto L_0147B8;
    }

L_0147B8:
    push_long(m, r, r->d[0]);                                          /* 0x0147B8 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x0147BC move.w $14(a3), d0 */
    push_long(m, r, 0x0147C6u);                                        /* 0x0147C0 jsr $7c2e.l */
    return leave(r, 0x007C2Eu);
L_0147C6:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x0147C6 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr16(m, r->a[3] + 0xCu, rd16(m, r->a[2] + 0xCu));                  /* 0x0147CA move.w $c(a2), $c(a3) */
    wr16(m, r->a[2] + 0xCu, (uint16_t)(rd16(m, r->a[2] + 0xCu) ^ 0x100u)); /* 0x0147D0 eori.w #$100, $c(a2) */
    wr16(m, r->a[3] + 0x1Au, 0x25u);                                   /* 0x0147D6 move.w #$25, $1a(a3) */
    wr16(m, r->a[2] + 0x5Au, 0x53u);                                   /* 0x0147DC move.w #$53, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x0147E2 clr.w $5a(a3) */
    wr16(m, r->a[2] + 0x10u, 0xBu);                                    /* 0x0147E6 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0xAu);                                    /* 0x0147EC move.w #$a, $10(a3) */
    wr16(m, r->a[2] + 0xB0u, 0u);                                      /* 0x0147F2 clr.w $b0(a2) */
    wr16(m, r->a[2] + 0xB2u, 0u);                                      /* 0x0147F6 clr.w $b2(a2) */
    push_long(m, r, 0x0147FEu);                                        /* 0x0147FA jsr $66d0.w */
    return leave(r, 0x0066D0u);
L_0147FE:
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 4u));                  /* 0x0147FE bset.b #$2, $0(a3) */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 1u));                  /* 0x014804 bset.b #$0, $0(a3) */
    wr8(m, r->a[2] + 2u, (uint8_t)(rd8(m, r->a[2] + 2u) | 4u));        /* 0x01480A bset.b #$2, $2(a2) */
    wr8(m, r->a[2] + 3u, (uint8_t)(rd8(m, r->a[2] + 3u) & ~ 8u));      /* 0x014810 bclr.b #$3, $3(a2) */
    wr32(m, r->a[3] + 4u, rd32(m, r->a[2] + 4u));                      /* 0x014816 move.l $4(a2), $4(a3) */
    wr32(m, r->a[2] + 0x34u, 0u);                                      /* 0x01481C clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x014820 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x014824 clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x014828 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x01482C clr.w $62(a2) */
    wr16(m, r->a[2] + 0x1Eu, 0u);                                      /* 0x014830 clr.w $1e(a2) */
    r->d[7] = 0u;                                                      /* 0x014834 moveq #$0, d7 */
    return leave(r, 0x014836u);
L_014850:
    if (rd16(m, r->a[2] + 0x40u) != 0u) return leave(r, 0x014898u);    /* 0x014850 tst.w $40(a2); 0x014854 bne.b $14898 */
    if (rd8(m, r->a[4] + 6u) != 3u) return leave(r, 0x0148B2u);        /* 0x014856 cmpi.b #$3, $6(a4); 0x01485C bne.w $148b2 */
    wr32(m, r->a[2] + 0x3Cu, 0x30000u);                                /* 0x014860 move.l #$30000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0xFFFFD000u);                             /* 0x014868 move.l #$ffffd000, $40(a2) */
    push_long(m, r, r->d[0]);                                          /* 0x014870 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x1Au);                                /* 0x014874 move.w #$1a, d0 */
    push_long(m, r, 0x01487Eu);                                        /* 0x014878 jsr $7c16.l */
    return leave(r, 0x007C16u);
}
