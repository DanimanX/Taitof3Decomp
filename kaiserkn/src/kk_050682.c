/* ROM 0x050682: start of the stage scenery: tiles, line scroll, variables and tasks, a task body */
#include "kk_auto.h"

int Kk_050682(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0507C0u) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x0507C0 rts */
        r->a[7] += 4u;
        return 0;
    }

    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00050682u: goto L_050682;
    case 0x00050702u: goto L_050702;
    case 0x000506FAu: goto L_0506FA;
    case 0x000506F4u: goto L_0506F4;
    default: goto L_050682;
    }

L_050682:
    push_word(m, r, 0xC464u);                                          /* 0x050682 move.w #$c464, -(a7) */
    push_long(m, r, 0x00611000u);                                      /* 0x050686 pea.l $611000.l */
    push_long(m, r, 0x0010884Eu);                                      /* 0x05068C pea.l $10884e.l */
    push_long(m, r, 0x00050696u);                                      /* 0x050692 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x050696 lea.l $a(a7), a7 */
    push_word(m, r, 0xC464u);                                          /* 0x05069A move.w #$c464, -(a7) */
    push_long(m, r, 0x00610FD0u);                                      /* 0x05069E pea.l $610fd0.l */
    push_long(m, r, 0x0010884Eu);                                      /* 0x0506A4 pea.l $10884e.l */
    push_long(m, r, 0x000506AEu);                                      /* 0x0506AA jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x0506AE lea.l $a(a7), a7 */
    r->a[0] = 0x0062B000u;                                             /* 0x0506B2 lea.l $62b000.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);      /* 0x0506B8 adda.w -$7ef8(a5), a0 */
    r->d[1] = set_word(r->d[1], 0x00DFu);                              /* 0x0506BC move.w #$df, d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x0506C0 move.w (a0), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x3FFFu)); /* 0x0506C2 andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x8000u)); /* 0x0506C6 ori.w #$8000, d0 */
L_0506CA:
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x0506CA move.w d0, (a0)+ */
    r->a[0] += 2u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));             /* 0x0506CC dbra d1, $506ca */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_0506CA;
    r->a[0] = 0x00627200u;                                             /* 0x0506D0 lea.l $627200.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);      /* 0x0506D6 adda.w -$7ef8(a5), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x0506DA move.w (a0), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x3FFFu)); /* 0x0506DC andi.w #$3fff, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x0506E0 move.w d0, d1 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x0506E2 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                    /* 0x0506E4 move.w d1, d0 */
    wr32(m, r->a[0], r->d[0]);                                         /* 0x0506E6 move.l d0, (a0)+ */
    r->a[0] += 4u;
    wr32(m, r->a[0], r->d[0]);                                         /* 0x0506E8 move.l d0, (a0)+ */
    r->a[0] += 4u;
    wr32(m, r->a[0], r->d[0]);                                         /* 0x0506EA move.l d0, (a0)+ */
    r->a[0] += 4u;
    wr32(m, r->a[0], r->d[0]);                                         /* 0x0506EC move.l d0, (a0)+ */
    r->a[0] += 4u;
    push_long(m, r, 0x000506F4u);                                      /* 0x0506EE jsr $4fd3e.l */
    if (Kk_04FD3E(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0506F4:
    push_long(m, r, 0x000506FAu);                                      /* 0x0506F4 jsr $4ccd6.l */
    r->pc = 0x0004CCD6u;
    if (Kk_04CCD6(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0506FA:
    push_word(m, r, 0x0001u);                                          /* 0x0506FA move.w #$1, -(a7) */
    push_long(m, r, 0x00050702u);                                      /* 0x0506FE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_050702:
    r->a[7] += 2u;                                                     /* 0x050702 addq.l #$2, a7 */
    wr16(m, a5 + 0x6158u, 0x7FFFu);                                    /* 0x050704 move.w #$7fff, $6158(a5) */
    wr16(m, a5 + 0x6156u, 0u);                                         /* 0x05070A clr.w $6156(a5) */
    wr16(m, a5 + 0x618Au, 0u);                                         /* 0x05070E clr.w $618a(a5) */
    wr16(m, a5 + 0x618Cu, 0xFFFFu);                                    /* 0x050712 move.w #$ffff, $618c(a5) */
    wr16(m, a5 + 0x6188u, 0xFFFFu);                                    /* 0x050718 move.w #$ffff, $6188(a5) */
    wr8(m, a5 + 0x5EA0u, 0u);                                          /* 0x05071E sf.b $5ea0(a5) */
    wr8(m, a5 + 0x5EA2u, 0u);                                          /* 0x050722 sf.b $5ea2(a5) */
    wr8(m, a5 + 0x5EA1u, 0u);                                          /* 0x050726 sf.b $5ea1(a5) */
    wr8(m, a5 + 0x6176u, 0u);                                          /* 0x05072A sf.b $6176(a5) */
    wr8(m, a5 + 0x6177u, 0u);                                          /* 0x05072E sf.b $6177(a5) */
    push_word(m, r, 0x004Eu);                                          /* 0x050732 move.w #$4e, -(a7) */
    push_long(m, r, 0x0005073Au);                                      /* 0x050736 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x05073A addq.l #$2, a7 */
    push_word(m, r, 0x000Cu);                                          /* 0x05073C move.w #$c, -(a7) */
    push_long(m, r, 0x00050744u);                                      /* 0x050740 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050744 addq.l #$2, a7 */
    push_word(m, r, 0x000Du);                                          /* 0x050746 move.w #$d, -(a7) */
    push_long(m, r, 0x0005074Eu);                                      /* 0x05074A jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x05074E addq.l #$2, a7 */
    push_word(m, r, 0x0057u);                                          /* 0x050750 move.w #$57, -(a7) */
    push_long(m, r, 0x00050758u);                                      /* 0x050754 jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050758 addq.l #$2, a7 */
    push_word(m, r, 0x0052u);                                          /* 0x05075A move.w #$52, -(a7) */
    push_long(m, r, 0x00050762u);                                      /* 0x05075E jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050762 addq.l #$2, a7 */
    push_long(m, r, 0x0004F570u);                                      /* 0x050764 move.l #$4f570, -(a7) */
    push_word(m, r, 0x0053u);                                          /* 0x05076A move.w #$53, -(a7) */
    push_long(m, r, 0x00050772u);                                      /* 0x05076E jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x050772 addq.l #$6, a7 */
    push_long(m, r, 0x0004F570u);                                      /* 0x050774 move.l #$4f570, -(a7) */
    push_word(m, r, 0x0054u);                                          /* 0x05077A move.w #$54, -(a7) */
    push_long(m, r, 0x00050782u);                                      /* 0x05077E jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x050782 addq.l #$6, a7 */
    push_word(m, r, 0x005Au);                                          /* 0x050784 move.w #$5a, -(a7) */
    push_long(m, r, 0x0005078Cu);                                      /* 0x050788 jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x05078C addq.l #$2, a7 */
    push_word(m, r, 0x000Cu);                                          /* 0x05078E move.w #$c, -(a7) */
    push_long(m, r, 0x00050796u);                                      /* 0x050792 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x050796 addq.l #$2, a7 */
    push_word(m, r, 0x000Du);                                          /* 0x050798 move.w #$d, -(a7) */
    push_long(m, r, 0x000507A0u);                                      /* 0x05079C jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x0507A0 addq.l #$2, a7 */
    push_word(m, r, 0x0052u);                                          /* 0x0507A2 move.w #$52, -(a7) */
    push_long(m, r, 0x000507AAu);                                      /* 0x0507A6 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x0507AA addq.l #$2, a7 */
    push_word(m, r, 0x0057u);                                          /* 0x0507AC move.w #$57, -(a7) */
    push_long(m, r, 0x000507B4u);                                      /* 0x0507B0 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x0507B4 addq.l #$2, a7 */
    push_word(m, r, 0x005Au);                                          /* 0x0507B6 move.w #$5a, -(a7) */
    push_long(m, r, 0x000507BEu);                                      /* 0x0507BA jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x0507BE addq.l #$2, a7 */
    r->pc = 0x000507C0u;                                               /* Stop before the return instruction. */
    return 0;
}
