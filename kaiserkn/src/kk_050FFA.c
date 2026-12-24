/* ROM 0x050FFA: debug stage viewer, a task body: choose a stage (0x050DF0), start it and scroll it with the joystick; the buttons try its effects
 * (0x04F388, 0x048A9C, 0x04D7E2) and move the layer positions at A5+0x465C / A5+0x4678 */
#include "kk_auto.h"

/* ROM 0x000478: fill one 0xE0-word line table with D0.w, A1 += 0x200. */
static int sKk_000478(const f3mem_t *m, f3regs_t *r)
{
    for (unsigned i = 0; i < 0xE0u; i++, r->a[1] += 2u)                /* 0x000478..0x00047E move.w #$df, d1 ; move.w d0, (a1)+ ; dbra d1, $47c */
        wr16(m, r->a[1], (uint16_t)r->d[0]);
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[1] += 0x40u;                                                  /* 0x000482 lea.l $40(a1), a1 */
    r->a[7] += 4u;                                                     /* 0x000486 rts */
    return 0;
}

/* ROM 0x00041A: initialize line RAM 0x624000 from the table 0x000488, 0x620000 and 0x626000. */
static int sKk_00041A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->a[0] = 0x00000488u;                                             /* 0x00041A lea.l $488(pc), a0 */
    r->a[1] = 0x00624000u;                                             /* 0x00041E movea.l #$624000, a1 */
    r->d[3] = 7u;                                                      /* 0x000424 moveq #$7, d3 */
    r->d[0] = 2u;                                                      /* 0x000426 moveq #$2, d0 */
    if (rd8(m, a5 - 0x7EFAu) != 0u) goto L_000430;                     /* 0x000428..0x00042C tst.b -$7efa(a5) ; bne.b $430 */
    r->d[0] = 0x3Eu;                                                   /* 0x00042E moveq #$3e, d0 */
L_000430:
    r->a[1] += r->d[0];                                                /* 0x000430 adda.l d0, a1 */
    wr16(m, a5 - 0x7EF8u, (uint16_t)r->d[0]);                          /* 0x000432 move.w d0, -$7ef8(a5) */
L_000436:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x000436 move.w (a0)+, d0 */
    r->a[0] += 2u;
    push_long(m, r, 0x0000043Au);                                      /* 0x000438 bsr.b $478 */
    if (sKk_000478(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x00043A move.w (a0)+, d0 */
    r->a[0] += 2u;
    push_long(m, r, 0x0000043Eu);                                      /* 0x00043C bsr.b $478 */
    if (sKk_000478(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x00043E move.w (a0)+, d0 */
    r->a[0] += 2u;
    push_long(m, r, 0x00000442u);                                      /* 0x000440 bsr.b $478 */
    if (sKk_000478(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x000442 move.w (a0)+, d0 */
    r->a[0] += 2u;
    push_long(m, r, 0x00000446u);                                      /* 0x000444 bsr.b $478 */
    if (sKk_000478(m, r) < 0) return -1;
    r->a[1] += 0x800u;                                                 /* 0x000446 lea.l $800(a1), a1 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));             /* 0x00044A dbra d3, $436 */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_000436;
    r->a[1] = 0x00620000u;                                             /* 0x00044E movea.l #$620000, a1 */
    r->d[3] = 7u;                                                      /* 0x000454 moveq #$7, d3 */
    r->d[0] = set_word(r->d[0], 0x100Fu);                              /* 0x000456 move.w #$100f, d0 */
L_00045A:
    r->d[1] = set_word(r->d[1], 0x00FFu);                              /* 0x00045A move.w #$ff, d1 */
L_00045E:
    wr16(m, r->a[1], (uint16_t)r->d[0]);                               /* 0x00045E move.w d0, (a1)+ */
    r->a[1] += 2u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));             /* 0x000460 dbra d1, $45e */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_00045E;
    r->d[2] = (uint32_t)((r->d[2] >> 4) | (r->d[2] << 28));            /* 0x000464 ror.l #$4, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0400u)); /* 0x000466 addi.w #$400, d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));             /* 0x00046A dbra d3, $45a */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_00045A;
    wr16(m, 0x00626000u, 0x0800u);                                     /* 0x00046E move.w #$800, $626000.l */
    r->a[7] += 4u;                                                     /* 0x000476 rts  */
    return 0;
}

int Kk_050FFA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0510A2u: goto L_0510A2;
    case 0x00050FFAu: goto L_050FFA;
    case 0x00051010u: goto L_051010;
    case 0x00051032u: goto L_051032;
    case 0x0005106Au: goto L_05106A;
    case 0x0005108Eu: goto L_05108E;
    case 0x00051092u: goto L_051092;
    case 0x000510A0u: goto L_0510A0;
    case 0x000510C2u: goto L_0510C2;
    case 0x000510CAu: goto L_0510CA;
    case 0x0005120Au: goto L_05120A;
    case 0x00051230u: goto L_051230;
    default: return -1;
    }

L_050FFA:
    r->a[7] -= 0x2u;                                                   /* 0x050FFA lea.l -$2(a7), a7 */
    r->a[6] = r->a[7];                                                 /* 0x050FFE movea.l a7, a6 */
    wr8(m, r->a[6], 0xFFu);                                            /* 0x051000 st.b (a6) */
    wr16(m, a5 + 0x45ACu, 0x0005u);                                    /* 0x051002 move.w #$5, $45ac(a5) */
L_051008:
    push_word(m, r, 0x0002u);                                          /* 0x051008 move.w #$2, -(a7) */
    push_long(m, r, 0x00051010u);                                      /* 0x05100C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_051010:
    r->a[7] += 2u;                                                     /* 0x051010 addq.l #$2, a7 */
    push_long(m, r, 0x00051016u);                                      /* 0x051012 jsr $d0c.w */
    if (Kk_000D0C(m, r) < 0) return -1;
    push_long(m, r, 0x0005101Au);                                      /* 0x051016 jsr $41a.w */
    if (sKk_00041A(m, r) < 0) return -1;
    push_long(m, r, 0x0005101Eu);                                      /* 0x05101A jsr $25da.w */
    if (Kk_0025DA(m, r) < 0) return -1;
    push_long(m, r, 0x00051022u);                                      /* 0x05101E jsr $268e.w */
    if (Kk_00268E(m, r) < 0) return -1;
    push_long(m, r, 0x00051026u);                                      /* 0x051022 jsr $2640.w */
    if (Kk_002640(m, r) < 0) return -1;
    push_long(m, r, 0x0005102Au);                                      /* 0x051026 jsr $26ba.w */
    if (Kk_0026BA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x45ACu));                /* 0x05102A move.w $45ac(a5), d0 */
    push_long(m, r, 0x00051032u);                                      /* 0x05102E jsr $50df0(pc) */
    r->pc = 0x00050DF0u;
    if (Kk_050DF0(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_051032:
    wr16(m, a5 + 0x45ACu, (uint16_t)r->d[0]);                          /* 0x051032 move.w d0, $45ac(a5) */
    push_long(m, r, 0x0005103Au);                                      /* 0x051036 jsr $25da.w */
    if (Kk_0025DA(m, r) < 0) return -1;
    push_long(m, r, 0x0005103Eu);                                      /* 0x05103A jsr $276a.w */
    if (Kk_00276A(m, r) < 0) return -1;
    push_word(m, r, 0x0005u);                                          /* 0x05103E move.w #$5, -(a7) */
    push_long(m, r, 0x00051046u);                                      /* 0x051042 jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x051046 addq.l #$2, a7 */
    push_word(m, r, 0x0009u);                                          /* 0x051048 move.w #$9, -(a7) */
    push_long(m, r, 0x00051050u);                                      /* 0x05104C jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x051050 addq.l #$2, a7 */
    push_long(m, r, 0x0003D5E0u);                                      /* 0x051052 move.l #$3d5e0, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x051058 move.w #$3, -(a7) */
    push_long(m, r, 0x00051060u);                                      /* 0x05105C jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x051060 addq.l #$6, a7 */
    push_word(m, r, 0x0001u);                                          /* 0x051062 move.w #$1, -(a7) */
    push_long(m, r, 0x0005106Au);                                      /* 0x051066 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05106A:
    r->a[7] += 2u;                                                     /* 0x05106A addq.l #$2, a7 */
    r->a[2] = a5 + 0x31CCu;                                            /* 0x05106C lea.l $31cc(a5), a2 */
    r->a[3] = a5 + 0x33CCu;                                            /* 0x051070 lea.l $33cc(a5), a3 */
    push_long(m, r, 0x0005107Au);                                      /* 0x051074 jsr $80bac.l */
    if (Kk_080BAC(m, r) < 0) return -1;
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                    /* 0x05107A move.w d0, d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x05107C swap d2 */
    r->d[2] = set_word(r->d[2], 0u);                                   /* 0x05107E clr.w d2 */
    r->d[3] = 0u;                                                      /* 0x051080 moveq #$0, d3 */
    wr32(m, r->a[2] + 0x4u, r->d[2]);                                  /* 0x051082 move.l d2, $4(a2) */
    wr32(m, r->a[3] + 0x4u, r->d[2]);                                  /* 0x051086 move.l d2, $4(a3) */
    push_long(m, r, 0x0005108Eu);                                      /* 0x05108A jsr $50682(pc) */
    r->pc = 0x00050682u;
    if (Kk_050682(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
    r->a[7] += 4u;                                                     /* its rts (Kk_050682 stops at 0x0507C0) */
L_05108E:
    push_long(m, r, 0x00051092u);                                      /* 0x05108E jsr $507c2(pc) */
    r->pc = 0x000507C2u;
    if (Kk_0507C2(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_051092:
    wr16(m, a5 + 0x615Au, 0x0010u);                                    /* 0x051092 move.w #$10, $615a(a5) */
    push_word(m, r, 0x0002u);                                          /* 0x051098 move.w #$2, -(a7) */
    push_long(m, r, 0x000510A0u);                                      /* 0x05109C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0510A0:
    r->a[7] += 2u;                                                     /* 0x0510A0 addq.l #$2, a7 */
L_0510A2:
    push_long(m, r, 0x000510A6u);                                      /* 0x0510A2 jsr $50e4a(pc) */
    if (Kk_050E4A(m, r) < 0) return -1;
    push_long(m, r, 0x000510AAu);                                      /* 0x0510A6 jsr $50fd0(pc) */
    if (Kk_050FD0(m, r) < 0) return -1;
    wr32(m, r->a[2] + 0x4u, r->d[2]);                                  /* 0x0510AA move.l d2, $4(a2) */
    wr32(m, r->a[3] + 0x4u, r->d[2]);                                  /* 0x0510AE move.l d2, $4(a3) */
    wr32(m, r->a[2] + 0x8u, r->d[3]);                                  /* 0x0510B2 move.l d3, $8(a2) */
    wr32(m, r->a[3] + 0x8u, r->d[3]);                                  /* 0x0510B6 move.l d3, $8(a3) */
    push_word(m, r, 0x0001u);                                          /* 0x0510BA move.w #$1, -(a7) */
    push_long(m, r, 0x000510C2u);                                      /* 0x0510BE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0510C2:
    r->a[7] += 2u;                                                     /* 0x0510C2 addq.l #$2, a7 */
    push_long(m, r, 0x000510CAu);                                      /* 0x0510C4 jsr $4534a.l */
    if (Kk_04534A(m, r) < 0) return -1;
L_0510CA:
    if ((r->d[0] & 0x800000u) != 0u) goto L_051008;                    /* 0x0510CA..0x0510CE btst.b #$17, d0 ; bne.w $51008 */
    if ((r->d[0] & 0x100u) != 0u) goto L_0511B6;                       /* 0x0510D2..0x0510D6 btst.b #$8, d0 ; bne.w $511b6 */
    if ((r->d[0] & 0x200u) != 0u) goto L_0511F2;                       /* 0x0510DA..0x0510DE btst.b #$9, d0 ; bne.w $511f2 */
    if ((r->d[0] & 0x400u) != 0u) goto L_05123C;                       /* 0x0510E2..0x0510E6 btst.b #$a, d0 ; bne.w $5123c */
    if ((r->d[0] & 0x1000000u) != 0u) goto L_0511DC;                   /* 0x0510EA..0x0510EE btst.b #$18, d0 ; bne.w $511dc */
    if ((r->d[0] & 0x2000000u) != 0u) goto L_0511C6;                   /* 0x0510F2..0x0510F6 btst.b #$19, d0 ; bne.w $511c6 */
    if ((r->d[0] & 0x4000000u) != 0u) goto L_0511FA;                   /* 0x0510FA..0x0510FE btst.b #$1a, d0 ; bne.w $511fa */
    r->d[1] = r->d[0];                                                 /* 0x051102 move.l d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0060u)); /* 0x051104..0x051108 andi.w #$60, d1 ; bne.b $5117e */
    if ((uint16_t)r->d[1] != 0u) goto L_05117E;
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x05110A move.w d0, d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                       /* 0x05110C swap d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0060u)); /* 0x05110E..0x051112 andi.w #$60, d1 ; bne.b $51184 */
    if ((uint16_t)r->d[1] != 0u) goto L_051184;
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x051114 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x000Fu)); /* 0x051116..0x05111A andi.w #$f, d1 ; bne.b $5111e */
    if ((uint16_t)r->d[1] != 0u) goto L_05111E;
    goto L_0510A2;                                                     /* 0x05111C bra.b $510a2 */
L_05111E:
    r->d[4] = 1u;                                                      /* 0x05111E moveq #$1, d4 */
    if ((r->d[0] & 0x10u) == 0u) goto L_051128;                        /* 0x051120..0x051124 btst.b #$4, d0 ; beq.b $51128 */
    r->d[4] = 4u;                                                      /* 0x051126 moveq #$4, d4 */
L_051128:
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x051128 swap d2 */
    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);                       /* 0x05112A swap d3 */
    if ((r->d[0] & 0x1u) == 0u) goto L_051140;                         /* 0x05112C..0x051130 btst.b #$0, d0 ; beq.b $51140 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[4])); /* 0x051132 add.w d4, d3 */
    if ((uint16_t)r->d[3] <= 0x0100u) goto L_05114C;                   /* 0x051134..0x051138 cmpi.w #$100, d3 ; bls.b $5114c */
    r->d[3] = set_word(r->d[3], 0x0100u);                              /* 0x05113A move.w #$100, d3 */
    goto L_05114C;                                                     /* 0x05113E bra.b $5114c */
L_051140:
    if ((r->d[0] & 0x2u) == 0u) goto L_05114C;                         /* 0x051140..0x051144 btst.b #$1, d0 ; beq.b $5114c */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - (uint16_t)r->d[4])); /* 0x051146..0x051148 sub.w d4, d3 ; bpl.b $5114c */
    if ((int16_t)r->d[3] >= 0) goto L_05114C;
    r->d[3] = 0u;                                                      /* 0x05114A clr.l d3 */
L_05114C:
    if ((r->d[0] & 0x4u) == 0u) goto L_051164;                         /* 0x05114C..0x051150 btst.b #$2, d0 ; beq.b $51164 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[4])); /* 0x051152 add.w d4, d2 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x6158u));                /* 0x051154 move.w $6158(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0140u)); /* 0x051158 addi.w #$140, d1 */
    if ((uint16_t)r->d[2] <= (uint16_t)r->d[1]) goto L_051176;         /* 0x05115C..0x05115E cmp.w d1, d2 ; bls.b $51176 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[1]);                    /* 0x051160 move.w d1, d2 */
    goto L_051176;                                                     /* 0x051162 bra.b $51176 */
L_051164:
    if ((r->d[0] & 0x8u) == 0u) goto L_051176;                         /* 0x051164..0x051168 btst.b #$3, d0 ; beq.b $51176 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[4])); /* 0x05116A sub.w d4, d2 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x6156u));                /* 0x05116C move.w $6156(a5), d1 */
    if ((uint16_t)r->d[2] >= (uint16_t)r->d[1]) goto L_051176;         /* 0x051170..0x051172 cmp.w d1, d2 ; bcc.b $51176 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[1]);                    /* 0x051174 move.w d1, d2 */
L_051176:
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x051176 swap d2 */
    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);                       /* 0x051178 swap d3 */
    goto L_0510A2;                                                     /* 0x05117A bra.w $510a2 */
L_05117E:
    r->d[4] = 1u;                                                      /* 0x05117E moveq #$1, d4 */
    r->d[5] = 0x1Au;                                                   /* 0x051180 moveq #$1a, d5 */
    goto L_05118A;                                                     /* 0x051182 bra.b $5118a */
L_051184:
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x051184 swap d0 */
    r->d[4] = 4u;                                                      /* 0x051186 moveq #$4, d4 */
    r->d[5] = 0x16u;                                                   /* 0x051188 moveq #$16, d5 */
L_05118A:
    if ((r->d[0] & 0x10u) == 0u) goto L_051192;                        /* 0x05118A..0x05118E btst.b #$4, d0 ; beq.b $51192 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] << 2));   /* 0x051190 lsl.w #$2, d4 */
L_051192:
    r->a[0] = a5 + 0x4678u;                                            /* 0x051192 lea.l $4678(a5), a0 */
    if ((r->d[0] & 0x20u) == 0u) goto L_0511A0;                        /* 0x051196..0x05119A btst.b #$5, d0 ; beq.b $511a0 */
    r->a[0] = a5 + 0x465Cu;                                            /* 0x05119C lea.l $465c(a5), a0 */
L_0511A0:
    r->a[0] += (uint32_t)(int32_t)(int16_t)r->d[5];                    /* 0x0511A0 adda.w d5, a0 */
    if ((r->d[0] & 0x4u) == 0u) goto L_0511AA;                         /* 0x0511A2..0x0511A6 btst.b #$2, d0 ; beq.b $511aa */
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) + (uint16_t)r->d[4])); /* 0x0511A8 add.w d4, (a0) */
L_0511AA:
    if ((r->d[0] & 0x8u) == 0u) goto L_0511B2;                         /* 0x0511AA..0x0511AE btst.b #$3, d0 ; beq.b $511b2 */
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) - (uint16_t)r->d[4])); /* 0x0511B0 sub.w d4, (a0) */
L_0511B2:
    goto L_0510A2;                                                     /* 0x0511B2 bra.w $510a2 */
L_0511B6:
    wr16(m, a5 + 0x6156u, 0x0000u);                                    /* 0x0511B6 move.w #$0, $6156(a5) */
    wr16(m, a5 + 0x6158u, 0x7FFFu);                                    /* 0x0511BC move.w #$7fff, $6158(a5) */
    goto L_0510A2;                                                     /* 0x0511C2 bra.w $510a2 */
L_0511C6:
    wr8(m, r->a[2] + 0x1u, 0xFFu);                                     /* 0x0511C6 move.b #$ff, $1(a2) */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x0511CC moveq #$ff, d0 */
    push_long(m, r, 0x000511D4u);                                      /* 0x0511CE jsr $48a9c.l */
    if (Kk_048A9C(m, r) < 0) return -1;
    wr8(m, r->a[2] + 0x1u, 0u);                                        /* 0x0511D4 clr.b $1(a2) */
    goto L_0510A2;                                                     /* 0x0511D8 bra.w $510a2 */
L_0511DC:
    wr8(m, r->a[2] + 0x1u, 0xFFu);                                     /* 0x0511DC move.b #$ff, $1(a2) */
    r->d[0] = 0u;                                                      /* 0x0511E2 moveq #$0, d0 */
    push_long(m, r, 0x000511EAu);                                      /* 0x0511E4 jsr $48a9c.l */
    if (Kk_048A9C(m, r) < 0) return -1;
    wr8(m, r->a[2] + 0x1u, 0u);                                        /* 0x0511EA clr.b $1(a2) */
    goto L_0510A2;                                                     /* 0x0511EE bra.w $510a2 */
L_0511F2:
    push_long(m, r, 0x000511F6u);                                      /* 0x0511F2 jsr $4f388(pc) */
    if (Kk_04F388(m, r) < 0) return -1;
    goto L_0510A2;                                                     /* 0x0511F6 bra.w $510a2 */
L_0511FA:
    r->d[1] = r->d[2];                                                 /* 0x0511FA move.l d2, d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                       /* 0x0511FC swap d1 */
    r->d[0] = 5u;                                                      /* 0x0511FE moveq #$5, d0 */
    push_long(m, r, 0x00051206u);                                      /* 0x051200 jsr $4d7e2.l */
    if (Kk_04D7E2(m, r) < 0) return -1;
    goto L_0510A2;                                                     /* 0x051206 bra.w $510a2 */
    /* 0x05120A-0x05123A: scroll back in steps of 4 with a debris burst per frame; nothing in the ROM refers to it */
L_05120A:
    r->d[6] = r->d[2];                                                 /* 0x05120A move.l d2, d6 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x05120C swap d2 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[2]);                    /* 0x05120E move.w d2, d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x00A0u)); /* 0x051210 subi.w #$a0, d7 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x00A0u)); /* 0x051214 addi.w #$a0, d2 */
L_051218:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]);                    /* 0x051218 move.w d2, d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                       /* 0x05121A swap d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0004u)); /* 0x05121C subq.w #$4, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]);                    /* 0x05121E move.w d2, d1 */
    r->d[0] = 1u;                                                      /* 0x051220 moveq #$1, d0 */
    push_long(m, r, 0x00051228u);                                      /* 0x051222 jsr $4d7e2.l */
    if (Kk_04D7E2(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x051228 move.w #$1, -(a7) */
    push_long(m, r, 0x00051230u);                                      /* 0x05122C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_051230:
    r->a[7] += 2u;                                                     /* 0x051230 addq.l #$2, a7 */
    if ((int16_t)r->d[2] >= (int16_t)r->d[7]) goto L_051218;           /* 0x051232..0x051234 cmp.w d7, d2 ; bge.b $51218 */
    r->d[2] = r->d[6];                                                 /* 0x051236 move.l d6, d2 */
    goto L_0510A2;                                                     /* 0x051238 bra.w $510a2 */
L_05123C:
    wr8(m, r->a[6], (uint8_t)~rd8(m, r->a[6]));                        /* 0x05123C..0x05123E not.b (a6) ; bne.w $510a2 */
    if (rd8(m, r->a[6]) != 0u) goto L_0510A2;
    push_long(m, r, 0x00051246u);                                      /* 0x051242 jsr $25da.w */
    if (Kk_0025DA(m, r) < 0) return -1;
    goto L_0510A2;                                                     /* 0x051246 bra.w $510a2 */
}

