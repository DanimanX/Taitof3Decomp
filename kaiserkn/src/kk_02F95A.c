/* ROM 0x02F95A: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02F95A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002F996u: goto L_02F996;   /* other entry of this span */
    case 0x0002FA32u: goto L_02FA32;   /* other entry of this span */
    case 0x0002F9F4u: goto L_02F9F4;   /* other entry of this span */
    case 0x0002F984u: goto L_02F984;
    case 0x0002F9C2u: goto L_02F9C2;
    case 0x0002F9D2u: goto L_02F9D2;
    case 0x0002F9FEu: goto L_02F9FE;
    case 0x0002FA20u: goto L_02FA20;
    case 0x0002FA2Eu: goto L_02FA2E;
    case 0x0002FA5Eu: goto L_02FA5E;
    default: goto L_02F95A;
    }

L_02F95A:
    r->d[0] = 4u;                                                      /* 0x02F95A moveq #$4, d0 */
    if ((uint16_t)r->d[2] > 0x90u) {                                   /* 0x02F95C cmpi.w #$90, d2; 0x02F960 bls.b $2f966 */
        r->d[0] = 5u;                                                  /* 0x02F962 moveq #$5, d0 */
        goto L_02F970;                                                 /* 0x02F964 bra.b $2f970 */
    }
    if ((uint16_t)r->d[2] > 0x70u) goto L_02F97E;                      /* 0x02F966 cmpi.w #$70, d2; 0x02F96A bhi.b $2f97e */
    r->d[0] = 6u;                                                      /* 0x02F96C moveq #$6, d0 */
    goto L_02F97E;                                                     /* 0x02F96E bra.b $2f97e */
L_02F970:
    if ((int16_t)r->d[3] <= 0x50) {                                    /* 0x02F970 cmpi.w #$50, d3; 0x02F974 bgt.b $2f97e */
        if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) return leave(r, 0x0002F782u); /* 0x02F976 tst.l $3c(a3); 0x02F97A bmi.w $2f782 */
    }
L_02F97E:
    push_long(m, r, 0x0002F984u);                                        /* 0x02F97E jsr $2aa22.l */
    return leave(r, 0x0002AA22u);
L_02F984:
    push_long(m, r, 0x0002F98Au);                                        /* 0x02F984 jsr $1ffa.l */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02F98A andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002ECFCu);           /* 0x02F98E beq.w $2ecfc */
    return leave(r, 0x0002ECD0u);                                        /* 0x02F992 bra.w $2ecd0 */
L_02F996:
    push_long(m, r, 0x0002F99Cu);                                        /* 0x02F996 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002FD90u);           /* 0x02F99C beq.w $2fd90 */
    push_long(m, r, 0x0002F9A6u);                                        /* 0x02F9A0 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
L_02F9A6:
    if (rd16(m, r->a[3] + 0x5Cu) != 2u) return leave(r, 0x0002E88Cu);    /* 0x02F9A6 cmpi.w #$2, $5c(a3); 0x02F9AC bne.w $2e88c */
    if ((uint16_t)r->d[2] <= 0x40u) goto L_02F9C4;                     /* 0x02F9B0 cmpi.w #$40, d2; 0x02F9B4 bls.b $2f9c4 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x02F9B6 move.w #$1, $58(a2) */
    push_long(m, r, 0x0002F9C2u);                                        /* 0x02F9BC jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02F9C2:
    goto L_02F9A6;                                                     /* 0x02F9C2 bra.b $2f9a6 */
L_02F9C4:
    if ((int32_t)r->d[6] >= 0) goto L_02F9D4;                          /* 0x02F9C4 tst.l d6; 0x02F9C6 bpl.b $2f9d4 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02F9C8 clr.w $58(a2) */
    push_long(m, r, 0x0002F9D2u);                                        /* 0x02F9CC jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02F9D2:
    goto L_02F9C4;                                                     /* 0x02F9D2 bra.b $2f9c4 */
L_02F9D4:
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) > 0) goto L_02FA02;          /* 0x02F9D4 tst.b $1398(a5); 0x02F9D8 bgt.b $2fa02 */
    if (rd16(m, r->a[5] + 0x13A6u) == 1u) goto L_02FA02;               /* 0x02F9DA cmpi.w #$1, $13a6(a5); 0x02F9E0 beq.b $2fa02 */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) > 0x22) goto L_02FA02;       /* 0x02F9E2 cmpi.w #$22, $60(a2); 0x02F9E8 bgt.b $2fa02 */
    push_long(m, r, 0x0002F9EEu);                                        /* 0x02F9EA jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));           /* 0x02F9EE andi.w #$f, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_02FA02;                        /* 0x02F9F2 bne.b $2fa02 */
L_02F9F4:
    r->d[0] = set_word(r->d[0], 0x46u);                                /* 0x02F9F4 move.w #$46, d0 */
    push_long(m, r, 0x0002F9FEu);                                        /* 0x02F9F8 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02F9FE:
    return leave(r, 0x0002E88Cu);                                        /* 0x02F9FE bra.w $2e88c */
L_02FA02:
    r->d[0] = 0u;                                                      /* 0x02FA02 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x02FA04 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x02FA08 btst.b #$0, $c(a2); 0x02FA0E beq.b $2fa14 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x02FA10 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02FA14 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x02FA16 move.w #$9, d0 */
    push_long(m, r, 0x0002FA20u);                                        /* 0x02FA1A jsr $2a902.l */
    return leave(r, 0x0002A902u);
L_02FA20:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0002E88Cu);                /* 0x02FA20 beq.w $2e88c */
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x02FA24 move.w #$6, d0 */
    push_long(m, r, 0x0002FA2Eu);                                        /* 0x02FA28 jsr $2aa3c.l */
    return leave(r, 0x0002AA3Cu);
L_02FA2E:
    return leave(r, 0x0002E88Cu);                                        /* 0x02FA2E bra.w $2e88c */
L_02FA32:
    push_long(m, r, 0x0002FA38u);                                        /* 0x02FA32 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002FD90u);           /* 0x02FA38 beq.w $2fd90 */
    push_long(m, r, 0x0002FA40u);                                        /* 0x02FA3C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02FA40 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002FA60u);           /* 0x02FA44 beq.b $2fa60 */
L_02FA46:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0002E88Cu);     /* 0x02FA46 btst.b #$1d, d6; 0x02FA4A beq.w $2e88c */
    push_long(m, r, 0x0002FA54u);                                        /* 0x02FA4E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02FA54 clr.w $58(a2) */
    push_long(m, r, 0x0002FA5Eu);                                        /* 0x02FA58 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02FA5E:
    goto L_02FA46;                                                     /* 0x02FA5E bra.b $2fa46 */
}
