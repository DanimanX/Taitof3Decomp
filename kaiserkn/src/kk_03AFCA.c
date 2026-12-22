/* ROM 0x03AFCA: AI handlers 0x03AFCA-0x03B0AB (reached by bgt 0x03AE04), ending in 0x02A96A, 0x02AA50, 0x03A03E */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

int Kk_03AFCA(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    switch (r->pc) {
    case 0x03AFD0u: goto L_03AFD0;
    case 0x03B000u: goto L_03B000;
    case 0x03B030u: goto L_03B030;
    case 0x03B064u: goto L_03B064;
    case 0x03B06Au: goto L_03B06A;
    case 0x03B06Eu: goto L_03B06E;
    case 0x03B080u: goto L_03B080;
    case 0x03B086u: goto L_03B086;
    case 0x03B08Au: goto L_03B08A;
    case 0x03B098u: goto L_03B098;
    case 0x03B09Cu: goto L_03B09C;
    default: goto L_03AFCA;
    }

L_03AFCA:
    push_long(m, r, 0x03AFD0u);                                        /* 0x03AFCA jsr $39fda.l */
    return leave(r, 0x039FDAu);
L_03AFD0:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03B692u);                /* 0x03AFD0 beq.w $3b692 */
    push_long(m, r, 0x03AFDAu);                                        /* 0x03AFD4 jsr $1ffa.l */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0x6DB6u;                              /* 0x03AFDA subi.w #$6db6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x6DB6u));
    if (borrow) return leave(r, 0x03A694u);                            /* 0x03AFDE bcs.w $3a694 */
L_03AFE2:
    push_long(m, r, 0x03AFE8u);                                        /* 0x03AFE2 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    if (rd16(m, r->a[3] + 0x5Cu) != 2u) return leave(r, 0x03A03Eu);    /* 0x03AFE8 cmpi.w #$2, $5c(a3); 0x03AFEE bne.w $3a03e */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_03B032;         /* 0x03AFF2 tst.l $3c(a3); 0x03AFF6 bpl.b $3b032 */
L_03AFF8:
    r->d[0] = 8u;                                                      /* 0x03AFF8 moveq #$8, d0 */
    push_long(m, r, 0x03B000u);                                        /* 0x03AFFA jsr $2ad9e.l */
    return leave(r, 0x02AD9Eu);
L_03B000:
    if ((int16_t)r->d[1] <= 0x10) {                                    /* 0x03B000 cmpi.w #$10, d1; 0x03B004 bgt.b $3b01e */
        if ((int16_t)r->d[1] >= -0x80) {                               /* 0x03B006 cmpi.w #$ff80, d1; 0x03B00A blt.b $3b01e */
            if ((uint16_t)r->d[2] > 0x4Cu) {                           /* 0x03B00C cmpi.w #$4c, d2; 0x03B010 bls.b $3b01e */
                if ((uint16_t)r->d[2] <= 0x64u) goto L_03B082;         /* 0x03B012 cmpi.w #$64, d2; 0x03B016 bls.b $3b082 */
                if ((uint16_t)r->d[2] <= 0xA0u) goto L_03B094;         /* 0x03B018 cmpi.w #$a0, d2; 0x03B01C bls.b $3b094 */
            }
        }
    }
L_03B01E:
    if ((uint16_t)r->d[2] <= 0x4Au) goto L_03B066;                     /* 0x03B01E cmpi.w #$4a, d2; 0x03B022 bls.b $3b066 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x03B024 move.w #$1, $58(a2) */
    push_long(m, r, 0x03B030u);                                        /* 0x03B02A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B030:
    goto L_03AFE2;                                                     /* 0x03B030 bra.b $3afe2 */
L_03B032:
    if ((uint16_t)r->d[2] > 0x70u) goto L_03B01E;                      /* 0x03B032 cmpi.w #$70, d2; 0x03B036 bhi.b $3b01e */
    push_long(m, r, 0x03B03Cu);                                        /* 0x03B038 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x03B03C andi.w #$1, d0 */
    r->d[0] = (uint32_t)(uint16_t)r->d[0] * 3u;                        /* 0x03B040 mulu.w #$3, d0 */
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                       /* 0x03B044 move.w d0, $58(a2) */
L_03B048:
    if (rd16(m, r->a[3] + 0x5Cu) != 2u) return leave(r, 0x03A03Eu);    /* 0x03B048 cmpi.w #$2, $5c(a3); 0x03B04E bne.w $3a03e */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_03AFF8;          /* 0x03B052 tst.l $3c(a3); 0x03B056 bmi.b $3aff8 */
    wr8(m, r->a[2] + 0x67u, 0xF1u);                                    /* 0x03B058 move.b #$f1, $67(a2) */
    push_long(m, r, 0x03B064u);                                        /* 0x03B05E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B064:
    goto L_03B048;                                                     /* 0x03B064 bra.b $3b048 */
L_03B066:
    push_long(m, r, 0x03B06Au);                                        /* 0x03B066 jsr $3a684(pc) */
    return leave(r, 0x03A684u);
L_03B06A:
    push_long(m, r, 0x03B06Eu);                                        /* 0x03B06A jsr $3a684(pc) */
    return leave(r, 0x03A684u);
L_03B06E:
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x03A668u);     /* 0x03B06E btst.b #$1f, d6; 0x03B072 beq.w $3a668 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03B076 clr.w $58(a2) */
    push_long(m, r, 0x03B080u);                                        /* 0x03B07A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B080:
    goto L_03B066;                                                     /* 0x03B080 bra.b $3b066 */
L_03B082:
    push_long(m, r, 0x03B086u);                                        /* 0x03B082 jsr $3a684(pc) */
    return leave(r, 0x03A684u);
L_03B086:
    push_long(m, r, 0x03B08Au);                                        /* 0x03B086 jsr $3a684(pc) */
    return leave(r, 0x03A684u);
L_03B08A:
    r->d[0] = set_word(r->d[0], 0xBu);                                 /* 0x03B08A move.w #$b, d0 */
    return leave(r, 0x02A96Au);                                        /* 0x03B08E jmp $2a96a.l */
L_03B094:
    push_long(m, r, 0x03B098u);                                        /* 0x03B094 jsr $3a684(pc) */
    return leave(r, 0x03A684u);
L_03B098:
    push_long(m, r, 0x03B09Cu);                                        /* 0x03B098 jsr $3a684(pc) */
    return leave(r, 0x03A684u);
L_03B09C:
    push_long(m, r, 0x03B0A0u);                                        /* 0x03B09C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] < 0x4000u) return leave(r, 0x03A5CCu);       /* 0x03B0A0 cmpi.w #$4000, d0; 0x03B0A4 bcs.w $3a5cc */
    return leave(r, 0x03A65Au);                                        /* 0x03B0A8 bra.w $3a65a */
}
