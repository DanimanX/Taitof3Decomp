/* ROM 0x02E0A0: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02E0A0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02E2CAu: goto L_02E2CA;   /* entry: handler in the weight table 0x02DF64 */
    case 0x0002E134u: goto L_02E134;   /* other entry of this span */
    case 0x0002E1FEu: goto L_02E1FE;   /* other entry of this span */
    case 0x0002E32Eu: goto L_02E32E;   /* other entry of this span */
    case 0x0002E396u: goto L_02E396;   /* other entry of this span */
    case 0x0002E100u: goto L_02E100;
    case 0x0002E122u: goto L_02E122;
    case 0x0002E130u: goto L_02E130;
    case 0x0002E164u: goto L_02E164;
    case 0x0002E19Cu: goto L_02E19C;
    case 0x0002E1B4u: goto L_02E1B4;
    case 0x0002E1E8u: goto L_02E1E8;
    case 0x0002E1FAu: goto L_02E1FA;
    case 0x0002E22Eu: goto L_02E22E;
    case 0x0002E266u: goto L_02E266;
    case 0x0002E280u: goto L_02E280;
    case 0x0002E2B4u: goto L_02E2B4;
    case 0x0002E2C6u: goto L_02E2C6;
    case 0x0002E2ECu: goto L_02E2EC;
    case 0x0002E2F8u: goto L_02E2F8;
    case 0x0002E320u: goto L_02E320;
    case 0x0002E35Au: goto L_02E35A;
    case 0x0002E36Au: goto L_02E36A;
    case 0x0002E38Au: goto L_02E38A;
    case 0x0002E392u: goto L_02E392;
    case 0x0002E3C2u: goto L_02E3C2;
    default: goto L_02E0A0;
    }

L_02E0A0:
    r->d[0] = 4u;                                                      /* 0x02E0A0 moveq #$4, d0 */
    if ((uint16_t)r->d[2] > 0x80u) {                                   /* 0x02E0A2 cmpi.w #$80, d2; 0x02E0A6 bls.b $2e0ac */
        r->d[0] = 5u;                                                  /* 0x02E0A8 moveq #$5, d0 */
        goto L_02E0B6;                                                 /* 0x02E0AA bra.b $2e0b6 */
    }
    if ((uint16_t)r->d[2] > 0x7Cu) goto L_02E102;                      /* 0x02E0AC cmpi.w #$7c, d2; 0x02E0B0 bhi.b $2e102 */
    r->d[0] = 6u;                                                      /* 0x02E0B2 moveq #$6, d0 */
    goto L_02E102;                                                     /* 0x02E0B4 bra.b $2e102 */
L_02E0B6:
    if ((int16_t)r->d[3] > 0x48) goto L_02E102;                        /* 0x02E0B6 cmpi.w #$48, d3; 0x02E0BA bgt.b $2e102 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_02E102;         /* 0x02E0BC tst.l $3c(a3); 0x02E0C0 bpl.b $2e102 */
L_02E0C2:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002D4D8u);             /* 0x02E0C2 tst.l d6; 0x02E0C4 bpl.w $2d4d8 */
    if ((uint16_t)r->d[2] > 0x58u) {                                   /* 0x02E0C8 cmpi.w #$58, d2; 0x02E0CC bls.b $2e0f0 */
        if ((uint16_t)r->d[2] < 0x7Eu) {                               /* 0x02E0CE cmpi.w #$7e, d2; 0x02E0D2 bcc.b $2e0f0 */
            if ((int16_t)r->d[3] <= 0x24) goto L_02E126;               /* 0x02E0D4 cmpi.w #$24, d3; 0x02E0D8 ble.w $2e126 */
            if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_02E324;         /* 0x02E0DC cmpi.w #$6, $5c(a3); 0x02E0E2 beq.w $2e324 */
            if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x0002E76Eu); /* 0x02E0E6 cmpi.w #$b, $5c(a3); 0x02E0EC beq.w $2e76e */
        }
    }
    push_long(m, r, 0x0002E0F6u);                                        /* 0x02E0F0 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E0F6 clr.w $58(a2) */
    push_long(m, r, 0x0002E100u);                                        /* 0x02E0FA jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E100:
    goto L_02E0C2;                                                     /* 0x02E100 bra.b $2e0c2 */
L_02E102:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02E102 swap d0 */
    r->d[0] = set_word(r->d[0], 0x23u);                                /* 0x02E104 move.w #$23, d0 */
    r->d[1] = r->d[0];                                                 /* 0x02E108 move.l d0, d1 */
    push_long(m, r, 0x0002E10Eu);                                        /* 0x02E10A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 1u;                                            /* 0x02E10E andi.l #$1, d0 */
    r->d[0] = r->d[0] + r->d[1];                                       /* 0x02E114 add.l d1, d0 */
    r->d[1] = 0x00800060u;                                               /* 0x02E116 move.l #$800060, d1 */
    push_long(m, r, 0x0002E122u);                                        /* 0x02E11C jsr $2aa50.l */
    return leave(r, 0x0002AA50u);
L_02E122:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E122 bra.w $2d4d8 */
L_02E126:
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x02E126 move.w #$1d, d0 */
    push_long(m, r, 0x0002E130u);                                        /* 0x02E12A jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02E130:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E130 bra.w $2d4d8 */
L_02E134:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002D4D8u);             /* 0x02E134 tst.l d6; 0x02E136 bpl.w $2d4d8 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_02E324;                 /* 0x02E13A cmpi.w #$6, $5c(a3); 0x02E140 beq.w $2e324 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x0002E76Eu);  /* 0x02E144 cmpi.w #$b, $5c(a3); 0x02E14A beq.w $2e76e */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_02E166;          /* 0x02E14E tst.l $3c(a3); 0x02E152 bmi.b $2e166 */
    push_long(m, r, 0x0002E15Au);                                        /* 0x02E154 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E15A clr.w $58(a2) */
    push_long(m, r, 0x0002E164u);                                        /* 0x02E15E jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E164:
    goto L_02E134;                                                     /* 0x02E164 bra.b $2e134 */
L_02E166:
    if ((uint16_t)r->d[2] < 0x68u) goto L_02E1B8;                      /* 0x02E166 cmpi.w #$68, d2; 0x02E16A bcs.b $2e1b8 */
L_02E16C:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002D4D8u);             /* 0x02E16C tst.l d6; 0x02E16E bpl.w $2d4d8 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_02E324;                 /* 0x02E172 cmpi.w #$6, $5c(a3); 0x02E178 beq.w $2e324 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x0002E76Eu);  /* 0x02E17C cmpi.w #$b, $5c(a3); 0x02E182 beq.w $2e76e */
    if ((uint16_t)r->d[2] <= 0x78u) goto L_02E19E;                     /* 0x02E186 cmpi.w #$78, d2; 0x02E18A bls.b $2e19e */
L_02E18C:
    push_long(m, r, 0x0002E192u);                                        /* 0x02E18C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E192 clr.w $58(a2) */
    push_long(m, r, 0x0002E19Cu);                                        /* 0x02E196 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E19C:
    goto L_02E16C;                                                     /* 0x02E19C bra.b $2e16c */
L_02E19E:
    if ((int16_t)r->d[3] > 0x60) goto L_02E18C;                        /* 0x02E19E cmpi.w #$60, d3; 0x02E1A2 bgt.b $2e18c */
    if ((uint16_t)r->d[2] > 0x78u) goto L_02E126;                      /* 0x02E1A4 cmpi.w #$78, d2; 0x02E1A8 bhi.w $2e126 */
    r->d[0] = 0xEu;                                                    /* 0x02E1AC moveq #$e, d0 */
    push_long(m, r, 0x0002E1B4u);                                        /* 0x02E1AE jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02E1B4:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E1B4 bra.w $2d4d8 */
L_02E1B8:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002D4D8u);             /* 0x02E1B8 tst.l d6; 0x02E1BA bpl.w $2d4d8 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_02E324;                 /* 0x02E1BE cmpi.w #$6, $5c(a3); 0x02E1C4 beq.w $2e324 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x0002E76Eu);  /* 0x02E1C8 cmpi.w #$b, $5c(a3); 0x02E1CE beq.w $2e76e */
    if ((uint16_t)r->d[2] <= 0x60u) goto L_02E1EA;                     /* 0x02E1D2 cmpi.w #$60, d2; 0x02E1D6 bls.b $2e1ea */
L_02E1D8:
    push_long(m, r, 0x0002E1DEu);                                        /* 0x02E1D8 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E1DE clr.w $58(a2) */
    push_long(m, r, 0x0002E1E8u);                                        /* 0x02E1E2 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E1E8:
    goto L_02E1B8;                                                     /* 0x02E1E8 bra.b $2e1b8 */
L_02E1EA:
    if ((int16_t)r->d[3] > 0x5C) goto L_02E1D8;                        /* 0x02E1EA cmpi.w #$5c, d3; 0x02E1EE bgt.b $2e1d8 */
    r->d[0] = set_word(r->d[0], 0xAu);                                 /* 0x02E1F0 move.w #$a, d0 */
    push_long(m, r, 0x0002E1FAu);                                        /* 0x02E1F4 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02E1FA:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E1FA bra.w $2d4d8 */
L_02E1FE:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002D4D8u);             /* 0x02E1FE tst.l d6; 0x02E200 bpl.w $2d4d8 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_02E324;                 /* 0x02E204 cmpi.w #$6, $5c(a3); 0x02E20A beq.w $2e324 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x0002E76Eu);  /* 0x02E20E cmpi.w #$b, $5c(a3); 0x02E214 beq.w $2e76e */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_02E230;          /* 0x02E218 tst.l $3c(a3); 0x02E21C bmi.b $2e230 */
    push_long(m, r, 0x0002E224u);                                        /* 0x02E21E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E224 clr.w $58(a2) */
    push_long(m, r, 0x0002E22Eu);                                        /* 0x02E228 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E22E:
    goto L_02E1FE;                                                     /* 0x02E22E bra.b $2e1fe */
L_02E230:
    if ((uint16_t)r->d[2] < 0x68u) goto L_02E284;                      /* 0x02E230 cmpi.w #$68, d2; 0x02E234 bcs.b $2e284 */
L_02E236:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002D4D8u);             /* 0x02E236 tst.l d6; 0x02E238 bpl.w $2d4d8 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_02E324;                 /* 0x02E23C cmpi.w #$6, $5c(a3); 0x02E242 beq.w $2e324 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x0002E76Eu);  /* 0x02E246 cmpi.w #$b, $5c(a3); 0x02E24C beq.w $2e76e */
    if ((uint16_t)r->d[2] <= 0x74u) goto L_02E268;                     /* 0x02E250 cmpi.w #$74, d2; 0x02E254 bls.b $2e268 */
L_02E256:
    push_long(m, r, 0x0002E25Cu);                                        /* 0x02E256 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E25C clr.w $58(a2) */
    push_long(m, r, 0x0002E266u);                                        /* 0x02E260 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E266:
    goto L_02E236;                                                     /* 0x02E266 bra.b $2e236 */
L_02E268:
    if ((int16_t)r->d[3] > 0x54) goto L_02E256;                        /* 0x02E268 cmpi.w #$54, d3; 0x02E26C bgt.b $2e256 */
    if ((uint16_t)r->d[2] > 0x72u) goto L_02E126;                      /* 0x02E26E cmpi.w #$72, d2; 0x02E272 bhi.w $2e126 */
    r->d[0] = set_word(r->d[0], 0x1Eu);                                /* 0x02E276 move.w #$1e, d0 */
    push_long(m, r, 0x0002E280u);                                        /* 0x02E27A jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02E280:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E280 bra.w $2d4d8 */
L_02E284:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002D4D8u);             /* 0x02E284 tst.l d6; 0x02E286 bpl.w $2d4d8 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_02E324;                 /* 0x02E28A cmpi.w #$6, $5c(a3); 0x02E290 beq.w $2e324 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x0002E76Eu);  /* 0x02E294 cmpi.w #$b, $5c(a3); 0x02E29A beq.w $2e76e */
    if ((uint16_t)r->d[2] <= 0x54u) goto L_02E2B6;                     /* 0x02E29E cmpi.w #$54, d2; 0x02E2A2 bls.b $2e2b6 */
L_02E2A4:
    push_long(m, r, 0x0002E2AAu);                                        /* 0x02E2A4 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E2AA clr.w $58(a2) */
    push_long(m, r, 0x0002E2B4u);                                        /* 0x02E2AE jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E2B4:
    goto L_02E284;                                                     /* 0x02E2B4 bra.b $2e284 */
L_02E2B6:
    if ((int16_t)r->d[3] > 0x58) goto L_02E2A4;                        /* 0x02E2B6 cmpi.w #$58, d3; 0x02E2BA bgt.b $2e2a4 */
    r->d[0] = set_word(r->d[0], 0x19u);                                /* 0x02E2BC move.w #$19, d0 */
    push_long(m, r, 0x0002E2C6u);                                        /* 0x02E2C0 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02E2C6:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E2C6 bra.w $2d4d8 */
L_02E2CA:
    if ((int32_t)r->d[6] >= 0) goto L_02E2FC;                          /* 0x02E2CA tst.l d6; 0x02E2CC bpl.w $2e2fc */
    if ((uint16_t)r->d[2] <= 0x40u) {                                  /* 0x02E2D0 cmpi.w #$40, d2; 0x02E2D4 bhi.b $2e2dc */
        if ((int16_t)r->d[3] <= 0x50) goto L_02E2EE;                   /* 0x02E2D6 cmpi.w #$50, d3; 0x02E2DA ble.b $2e2ee */
    }
    push_long(m, r, 0x0002E2E2u);                                        /* 0x02E2DC jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E2E2 clr.w $58(a2) */
    push_long(m, r, 0x0002E2ECu);                                        /* 0x02E2E6 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E2EC:
    goto L_02E2CA;                                                     /* 0x02E2EC bra.b $2e2ca */
L_02E2EE:
    r->d[0] = set_word(r->d[0], 0x3Cu);                                /* 0x02E2EE move.w #$3c, d0 */
    push_long(m, r, 0x0002E2F8u);                                        /* 0x02E2F2 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02E2F8:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E2F8 bra.w $2d4d8 */
L_02E2FC:
    if ((uint16_t)r->d[2] > 0x4Cu) return leave(r, 0x0002D4D8u);         /* 0x02E2FC cmpi.w #$4c, d2; 0x02E300 bhi.w $2d4d8 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x02E304 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x02E308 btst.b #$0, $c(a2); 0x02E30E beq.b $2e314 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x02E310 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02E314 swap d0 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x02E316 move.w #$18, d0 */
    push_long(m, r, 0x0002E320u);                                        /* 0x02E31A jsr $2a902.l */
    return leave(r, 0x0002A902u);
L_02E320:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E320 bra.w $2d4d8 */
L_02E324:
    push_long(m, r, 0x0002E328u);                                        /* 0x02E324 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x0002E088u);              /* 0x02E328 bmi.w $2e088 */
    goto L_02E2CA;                                                     /* 0x02E32C bra.b $2e2ca */
L_02E32E:
    push_long(m, r, 0x0002E334u);                                        /* 0x02E32E jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002E83Eu);           /* 0x02E334 beq.w $2e83e */
    push_long(m, r, 0x0002E33Eu);                                        /* 0x02E338 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
L_02E33E:
    if (rd16(m, r->a[3] + 0x5Cu) != 2u) return leave(r, 0x0002D4D8u);    /* 0x02E33E cmpi.w #$2, $5c(a3); 0x02E344 bne.w $2d4d8 */
    if ((uint16_t)r->d[2] <= 0x4Cu) goto L_02E35C;                     /* 0x02E348 cmpi.w #$4c, d2; 0x02E34C bls.b $2e35c */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x02E34E move.w #$1, $58(a2) */
    push_long(m, r, 0x0002E35Au);                                        /* 0x02E354 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E35A:
    goto L_02E33E;                                                     /* 0x02E35A bra.b $2e33e */
L_02E35C:
    if ((int32_t)r->d[6] >= 0) goto L_02E36C;                          /* 0x02E35C tst.l d6; 0x02E35E bpl.b $2e36c */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E360 clr.w $58(a2) */
    push_long(m, r, 0x0002E36Au);                                        /* 0x02E364 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E36A:
    goto L_02E35C;                                                     /* 0x02E36A bra.b $2e35c */
L_02E36C:
    r->d[0] = 0u;                                                      /* 0x02E36C moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                         /* 0x02E36E move.b #$f7, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x02E372 btst.b #$0, $c(a2); 0x02E378 beq.b $2e37e */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                     /* 0x02E37A move.b #$fb, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02E37E swap d0 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x02E380 move.w #$18, d0 */
    push_long(m, r, 0x0002E38Au);                                        /* 0x02E384 jsr $2a902.l */
    return leave(r, 0x0002A902u);
L_02E38A:
    r->d[0] = 6u;                                                      /* 0x02E38A moveq #$6, d0 */
    push_long(m, r, 0x0002E392u);                                        /* 0x02E38C jsr $2aa3c.l */
    return leave(r, 0x0002AA3Cu);
L_02E392:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E392 bra.w $2d4d8 */
L_02E396:
    push_long(m, r, 0x0002E39Cu);                                        /* 0x02E396 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002E83Eu);           /* 0x02E39C beq.w $2e83e */
    push_long(m, r, 0x0002E3A4u);                                        /* 0x02E3A0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02E3A4 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002E3C4u);           /* 0x02E3A8 beq.b $2e3c4 */
L_02E3AA:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0002D4D8u);     /* 0x02E3AA btst.b #$1d, d6; 0x02E3AE beq.w $2d4d8 */
    push_long(m, r, 0x0002E3B8u);                                        /* 0x02E3B2 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E3B8 clr.w $58(a2) */
    push_long(m, r, 0x0002E3C2u);                                        /* 0x02E3BC jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E3C2:
    goto L_02E3AA;                                                     /* 0x02E3C2 bra.b $2e3aa */
}
