/* ROM 0x03C8F2: resolve fighter hit/guard outcome, apply hit-stop, SFX, spark/damage or guard chip, knockback/hitstun, and spawn hit-freeze task via 0x000C34. */
#include "kk_auto.h"

/* ROM 0x000C34: spawn task slot (via Kk_000B56) with D1 = 0xFFFFFFFF flag. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = r->a[6];
    uint32_t d1 = r->d[1];
    uint16_t d0_w;
    uint32_t a0 = r->a[0];
    uint32_t tbl;
    int16_t cnt;

    push_word(m, r, rd16(m, sp + 4u));                             /* 0x000C34 move.w $4(a7),-(a7) */
    push_long(m, r, 0x00000C3Cu);                                  /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2,a7 */
    d0_w = (uint16_t)r->d[0];

    push_long(m, r, a6);                                           /* 0x000C3E move.l a6,-(a7) */
    a6 = 0x00408162u;                                              /* 0x000C40 lea.l $408162.l,a6 */
    push_long(m, r, d1);                                           /* 0x000C46 move.l d1,-(a7) */
    d1 = 0xFFFFFFFFu;                                              /* 0x000C48 moveq #$ff,d1 */

    while (rd16(m, a6) != 0u) {                                    /* 0x000C62..0x000C70 */
        a6 += 0x200u;
        if (a6 >= 0x0040E162u) {
            r->d[1] = rd32(m, r->a[7]);
            r->a[6] = rd32(m, r->a[7] + 4u);
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    push_word(m, r, d0_w);                                         /* 0x000C78 move.w d0,-(a7) */
    d0_w = rd16(m, r->a[7] + 0x0Eu);                               /* 0x000C7A move.w $e(a7),d0 */
    push_long(m, r, a0);                                           /* 0x000C7E move.l a0,-(a7) */

    wr16(m, a6, 0xFF01u);                                          /* 0x000C80 move.w #$ff01,(a6)+ */
    a6 += 2u;
    a0 = a6 + 0x1BAu;                                              /* 0x000C84 lea.l $1ba(a6),a0 */
    wr32(m, a6, a0);                                               /* 0x000C88 move.l a0,(a6)+ */
    a6 += 4u;
    wr16(m, a6, d0_w);                                             /* 0x000C8A move.w d0,(a6)+ */
    a6 += 2u;
    wr32(m, a6, 0u);                                               /* 0x000C8C clr.l (a6) */
    wr16(m, a6 + 6u, (uint16_t)d1);                                /* 0x000C8E move.w d1,$6(a6) */

    tbl = (uint32_t)(0x00000FF6 + (int32_t)(int16_t)d0_w * 4);     /* 0x000C92 lea.l $362(pc,d0.w*4),a6 */
    cnt = 0x000E;                                                  /* 0x000C98 move.w #$e,d0 */
    do {
        wr32(m, a0, 0u);                                           /* 0x000C9C clr.l (a0)+ */
        a0 += 4u;
    } while (--cnt != -1);                                         /* 0x000C9E dbra d0,$c9c */

    wr32(m, a0 - 8u, 0x00410000u);                                 /* 0x000CA2 move.l #$410000,-$8(a0) */
    wr32(m, a0, rd32(m, tbl));                                     /* 0x000CAA move.l (a6),(a0)+ */
    a0 += 4u;
    wr32(m, a0, rd32(m, r->a[7] + 0x14u));                         /* 0x000CAC move.l $14(a7),(a0) */

    r->a[0] = rd32(m, r->a[7]);                                    /* 0x000CB0 movea.l (a7)+,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u));            /* 0x000CB2 move.w (a7)+,d0 */
    r->d[1] = rd32(m, r->a[7] + 6u);                               /* 0x000CB4 move.l (a7)+,d1 */
    r->a[6] = rd32(m, r->a[7] + 10u);                              /* 0x000CB6 movea.l (a7)+,a6 */
    r->a[7] = sp + 4u;                                             /* 0x000CB8 rts */
    return 0;
}

/* ROM 0x03D410: spawn hit/guard spark entry in A5+0x4488 table. */
static int sKk_03D410(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x4488u;                                    /* 0x03D410 lea.l $4488(a5),a0 */
    uint32_t a1 = r->a[1];
    uint16_t d0w;
    uint16_t d1w = 7u;                                             /* 0x03D414 moveq #$7,d1 */

    for (;;) {
        uint16_t v = (uint16_t)(rd16(m, a0) - 1u);                 /* 0x03D416 subq.w #$1,(a0) */
        wr16(m, a0, v);
        if ((int16_t)v < 0) {                                      /* 0x03D418 bmi.b $3d424 */
            wr16(m, a0, 7u);                                       /* 0x03D424 move.w #$7,(a0) */
            wr16(m, a0 + 2u, (uint16_t)r->d[2]);                   /* 0x03D428 move.w d2,$2(a0) */
            wr16(m, a0 + 4u, (uint16_t)r->d[3]);                   /* 0x03D42C move.w d3,$4(a0) */
            d0w = (uint16_t)r->d[0];
            a1 = rd32(m, 0x0003D376u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x03D430 */
            wr16(m, a0 + 6u, rd16(m, a1));                         /* 0x03D436 */
            a1 += 2u;
            wr16(m, a0 + 0x0Cu, rd16(m, a1));                      /* 0x03D43A */
            a1 += 2u;
            r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);           /* 0x03D43E swap d0 */
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) ^ (uint8_t)r->d[0])); /* 0x03D440 */
            wr32(m, a0 + 8u, a1);                                  /* 0x03D444 */
            wr8(m, a0 + 0x0Eu, 0u);                                /* 0x03D448 */
            for (;;) {                                             /* 0x03D44C bra.b $3d454 */
                a0 += 0x10u;                                       /* 0x03D454 */
                d1w = (uint16_t)(d1w - 1u);                        /* 0x03D458 */
                if (d1w == 0xFFFFu) {
                    break;
                }
                {
                    uint16_t slot = rd16(m, a0);
                    if ((int16_t)slot >= 0) {
                        wr16(m, a0, (uint16_t)(slot - 1u));
                    }
                }
            }
            break;
        }
        a0 += 0x10u;                                               /* 0x03D41A */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x03D41E */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x03D422/0x03D45C rts */
    return 0;
}

/* ROM 0x096D0A: gate sound-command dispatch on A5+0x1398 bit 7 or A5+0x3156 bit 6, tailing into Kk_096D1A. */
static int sound_096D0A(const f3mem_t *m, f3regs_t *r)
{
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) < 0 || (rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u)
        return Kk_096D1A(m, r);
    r->a[7] += 4u;
    return 0;
}


/* 68020 divu.w: quotient in the low word, remainder in the high word; returns 1 (register kept) on overflow. */
static int divu_w(uint32_t *d, uint16_t by)
{
    uint32_t q = *d / by;
    if (q > 0xFFFFu) return 1;
    *d = ((*d % by) << 16) | q;
    return 0;
}


/* ROM 0x03CC62: play the guard sound for attack strength D7 (two fixed sounds when the attacker is a projectile). */
static int sKk_03CC62(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[3] + 0x1u) & 0x80u) != 0u) goto L_03CC8C;          /* 0x03CC62 btst #7,$1(a3); 0x03CC68 bne $3cc8c */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                     /* 0x03CC6A move.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x03CC6C andi.w #$3,d0 */
    if ((r->d[4] & 0x00020000u) != 0u) goto L_03CC78;                   /* 0x03CC70 btst #17,d4; 0x03CC74 bne $3cc78 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + 0x0004u)); /* 0x03CC76 addq.w #4,d4 */
L_03CC78:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x56u));              /* 0x03CC78 move.w $56(a6),d1 */
    push_word(m, r, rd16(m, 0x0003CBDCu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x03CC7C move.w ($3cbdc,d0.w*2),-(a7) */
    push_long(m, r, 0x0003CC88u); if (sound_096D0A(m, r) < 0) return -1; /* 0x03CC82 jsr $96d0a.l */
    r->a[7] += 2u;                                                      /* 0x03CC88 addq.l #2,a7 */
    r->a[7] += 4u; return 0;                                            /* 0x03CC8A rts */
L_03CC8C:
    if ((r->d[4] & 0x00020000u) == 0u) goto L_03CCA0;                   /* 0x03CC8C btst #17,d4; 0x03CC90 beq $3cca0 */
    push_word(m, r, 0x00BBu);                                           /* 0x03CC92 move.w #$bb,-(a7) */
    push_long(m, r, 0x0003CC9Cu); if (sound_096D0A(m, r) < 0) return -1; /* 0x03CC96 jsr $96d0a.l */
    r->a[7] += 2u;                                                      /* 0x03CC9C addq.l #2,a7 */
    r->a[7] += 4u; return 0;                                            /* 0x03CC9E rts */
L_03CCA0:
    push_word(m, r, 0x01ABu);                                           /* 0x03CCA0 move.w #$1ab,-(a7) */
    push_long(m, r, 0x0003CCAAu); if (sound_096D0A(m, r) < 0) return -1; /* 0x03CCA4 jsr $96d0a.l */
    r->a[7] += 2u;                                                      /* 0x03CCAA addq.l #2,a7 */
    r->a[7] += 4u; return 0;                                            /* 0x03CCAC rts */
}

/* ROM 0x03CCE6: spawn the guard spark (none for a projectile). */
static int sKk_03CCE6(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[3] + 0x1u) & 0x80u) == 0u) goto L_03CCF0;          /* 0x03CCE6 btst #7,$1(a3); 0x03CCEC beq $3ccf0 */
    r->a[7] += 4u; return 0;                                            /* 0x03CCEE rts */
L_03CCF0:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[3] + 0xCu);         /* 0x03CCF0 move.b $c(a3),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x03CCF4 andi.w #$1,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03CCF8 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                     /* 0x03CCFA move.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x03CCFC andi.w #$3,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x03CD00 add.w d0,d0 */
    if ((rd8(m, r->a[2] + 0x1u) & 0x40u) == 0u) goto L_03CD0C;          /* 0x03CD02 btst #6,$1(a2); 0x03CD08 beq $3cd0c */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x03CD0A addq.w #1,d0 */
L_03CD0C:
    return sKk_03D410(m, r);                                            /* 0x03CD0C jmp $3d410.l */
}

/* ROM 0x03CDB4: guard chip damage from move data A0 to defender A2; D0.w = 0xFFFF on KO, else 0. */
static int sKk_03CDB4(const f3mem_t *m, f3regs_t *r)
{
    int cy;

    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x03CDB4 move.w d0,d1 */
    push_long(m, r, 0x0003CDBAu); if (Kk_001FFA(m, r) < 0) return -1;   /* 0x03CDB6 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x03CDBA andi.w #$1,d0 */
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x03CDBE move.w d0,-(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                     /* 0x03CDC0 move.w d1,d0 */
    r->d[1] = set_word(r->d[1], 0u);                                    /* 0x03CDC2 clr.w d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0x15u);        /* 0x03CDC4 move.b $15(a0),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x03CDC8 add.w d1,d1 */
    push_long(m, r, 0x0003CDCEu); if (Kk_001FFA(m, r) < 0) return -1;   /* 0x03CDCA jsr $1ffa.w */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)(uint16_t)r->d[1]); /* 0x03CDCE muls.w d1,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03CDD0 swap d0 */
    r->d[1] = set_word(r->d[1], 0u);                                    /* 0x03CDD2 clr.w d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0x14u);        /* 0x03CDD4 move.b $14(a0),d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x03CDD8 add.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x03CDDA add.w d0,d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_03CE40;                         /* 0x03CDDC bne $3ce40 */
L_03CDDE:
    wr16(m, r->a[2] + 0x90u, rd16(m, r->a[2] + 0x8Eu));                 /* 0x03CDDE move.w $8e(a2),$90(a2) */
    r->d[0] = 0u;                                                       /* 0x03CDE4 moveq #$0,d0 */
    r->a[7] += 2u;                                                      /* 0x03CDE6 addq.l #2,a7 */
    r->a[7] += 4u; return 0;                                            /* 0x03CDE8 rts */
    push_word(m, r, 0u);                                                /* 0x03CDEA clr.w -(a7) */
    if ((rd8(m, r->a[0] + 0x12u) & 0x80u) != 0u) goto L_03CDDE;         /* 0x03CDEC btst #7,$12(a0); 0x03CDF2 bne $3cdde */
    r->d[1] = set_word(r->d[1], 0u);                                    /* 0x03CDF4 clr.w d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0x15u);        /* 0x03CDF6 move.b $15(a0),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x03CDFA add.w d1,d1 */
    push_long(m, r, 0x0003CE00u); if (Kk_001FFA(m, r) < 0) return -1;   /* 0x03CDFC jsr $1ffa.w */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)(uint16_t)r->d[1]); /* 0x03CE00 muls.w d1,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03CE02 swap d0 */
    r->d[1] = set_word(r->d[1], 0u);                                    /* 0x03CE04 clr.w d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0x14u);        /* 0x03CE06 move.b $14(a0),d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x03CE0A add.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4));    /* 0x03CE0C lsl.w #4,d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03CDDE;                         /* 0x03CE0E beq $3cdde */
    if ((int16_t)rd16(m, r->a[0] + 0x10u) >= 0) goto L_03CE2E;          /* 0x03CE10 tst.w $10(a0); 0x03CE14 bpl $3ce2e */
    if (rd16(m, r->a[1] + 0xECu) < 0x00C8u) goto L_03CE2E;              /* 0x03CE16 cmpi.w #$c8,$ec(a1); 0x03CE1C bcs $3ce2e */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x03CE1E move.w d0,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 1));    /* 0x03CE20 lsr.w #1,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x03CE22 add.w d1,d0 */
    wr16(m, r->a[1] + 0xECu, 0u);                                       /* 0x03CE24 clr.w $ec(a1) */
    push_long(m, r, 0x0003CE2Eu); if (Kk_04F388(m, r) < 0) return -1;   /* 0x03CE28 jsr $4f388.l */
L_03CE2E:
    if ((rd8(m, r->a[2]) & 0x20u) == 0u) goto L_03CE40;                 /* 0x03CE2E btst #5,$0(a2); 0x03CE34 beq $3ce40 */
    r->d[1] = 0u;                                                       /* 0x03CE36 moveq #$0,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x03CE38 move.w d0,d1 */
    divu_w(&r->d[1], 0x0005u);                                    /* 0x03CE3A divu.w #$5,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x03CE3E add.w d1,d0 */
L_03CE40:
    if ((rd8(m, r->a[0] + 0x12u) & 0x20u) != 0u) goto L_03CE5C;         /* 0x03CE40 btst #5,$12(a0); 0x03CE46 bne $3ce5c */
    if ((rd8(m, r->a[2] + 0x1u) & 0x04u) == 0u) goto L_03CE5C;          /* 0x03CE48 btst #2,$1(a2); 0x03CE4E beq $3ce5c */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x90u));              /* 0x03CE50 move.w $90(a2),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 2));    /* 0x03CE54 lsr.w #2,d1 */
    wr16(m, r->a[2] + 0x90u, (uint16_t)(rd16(m, r->a[2] + 0x90u) - (uint16_t)r->d[1])); /* 0x03CE56 sub.w d1,$90(a2) */
    goto L_03CE62;                                                      /* 0x03CE5A bra $3ce62 */
L_03CE5C:
    wr16(m, r->a[2] + 0x90u, rd16(m, r->a[2] + 0x8Eu));                 /* 0x03CE5C move.w $8e(a2),$90(a2) */
L_03CE62:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x92u));              /* 0x03CE62 move.w $92(a2),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(~(uint16_t)r->d[1]));        /* 0x03CE66 not.w d1 */
    r->d[1] = (uint32_t)(uint16_t)r->d[1] * rd16(m, r->a[2] + 0x60u);   /* 0x03CE68 mulu.w $60(a2),d1 */
    divu_w(&r->d[1], 0x0064u);                                    /* 0x03CE6C divu.w #$64,d1 */
    cy = (uint64_t)(uint16_t)r->d[1] + rd16(m, r->a[2] + 0x92u) > 0xFFFFu; /* flag before the write */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, r->a[2] + 0x92u))); /* 0x03CE70 add.w $92(a2),d1 */
    if (cy != 0) goto L_03CE80;                                         /* 0x03CE74 bcs $3ce80 */
    r->d[1] = (uint32_t)(uint16_t)r->d[1] * rd16(m, r->a[2] + 0x90u);   /* 0x03CE76 mulu.w $90(a2),d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03CE7A swap d1 */
    r->d[0] = (uint32_t)(uint16_t)r->d[0] * (uint16_t)r->d[1];          /* 0x03CE7C mulu.w d1,d0 */
    goto L_03CE84;                                                      /* 0x03CE7E bra $3ce84 */
L_03CE80:
    r->d[0] = (uint32_t)(uint16_t)r->d[0] * rd16(m, r->a[2] + 0x90u);   /* 0x03CE80 mulu.w $90(a2),d0 */
L_03CE84:
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03CE84 swap d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_03CE8C;                         /* 0x03CE86 tst.w d0; 0x03CE88 bne $3ce8c */
    r->d[0] = 1u;                                                       /* 0x03CE8A moveq #$1,d0 */
L_03CE8C:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[7]))); r->a[7] += 2u; /* 0x03CE8C add.w (a7)+,d0 */
    wr16(m, r->a[2] + 0x60u, (uint16_t)(rd16(m, r->a[2] + 0x60u) - (uint16_t)r->d[0])); /* 0x03CE8E sub.w d0,$60(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) < 0) goto L_03CE98;           /* 0x03CE92 bmi $3ce98 */
    r->d[0] = 0u;                                                       /* 0x03CE94 moveq #$0,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03CE96 rts */
L_03CE98:
    wr8(m, r->a[2] + 0x2u, (uint8_t)(rd8(m, r->a[2] + 0x2u) & ~0x10u)); /* 0x03CE98 bclr #4,$2(a2) */
    wr16(m, r->a[2] + 0x60u, 0xFFFFu);                                  /* 0x03CE9E move.w #$ffff,$60(a2) */
    r->d[0] = 0u;                                                       /* 0x03CEA4 moveq #$0,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x03CEA6 subq.w #1,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03CEA8 rts */
}

static int run(const f3mem_t *m, f3regs_t *r)
{

    if (r->pc == 0x0003C976u) goto L_03C976;
    if (r->pc == 0x0003CB02u) goto L_03CB02;                            /* air hit, entered after D5/D6 are chosen */
    if (r->pc == 0x0003CB38u) goto L_03CB38;                            /* same, light hits */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                     /* 0x03C8F2 move.w d0,d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                        /* 0x03C8F4 swap d4 */
    r->a[6] = rd32(m, r->a[2] + 0x6Cu);                                 /* 0x03C8F6 movea.l $6c(a2),a6 */
    r->d[7] = rd32(m, r->a[4] + 0x10u);                                 /* 0x03C8FA move.l $10(a4),d7 */
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                        /* 0x03C8FE swap d7 */
    wr8(m, r->a[5] + 0x4487u, 0u);                                      /* 0x03C900 sf $4487(a5) */
    if ((rd8(m, r->a[3] + 0x1u) & 0x80u) == 0u) goto L_03C914;          /* 0x03C904 btst #7,$1(a3); 0x03C90A beq $3c914 */
    wr8(m, r->a[2] + 0x1u, (uint8_t)(rd8(m, r->a[2] + 0x1u) | 0x10u));  /* 0x03C90C bset #4,$1(a2) */
    goto L_03C91A;                                                      /* 0x03C912 bra $3c91a */
L_03C914:
    wr8(m, r->a[2] + 0x1u, (uint8_t)(rd8(m, r->a[2] + 0x1u) & ~0x10u)); /* 0x03C914 bclr #4,$1(a2) */
L_03C91A:
    r->d[6] = (r->d[7] >> 2) & 0x1Fu;                                   /* 0x03C91A bfextu d7{25:5},d6 */
    if ((int8_t)rd8(m, r->a[2]) < 0) goto L_03C93E;                     /* 0x03C91E tst.b $0(a2); 0x03C922 bmi $3c93e */
    if ((rd8(m, r->a[2] + 0x67u) & 0x02u) == 0u) goto L_03C952;         /* 0x03C924 btst #1,$67(a2); 0x03C92A beq $3c952 */
    if ((rd8(m, r->a[2] + 0x67u) & 0x01u) != 0u) goto L_03C964;         /* 0x03C92C btst #0,$67(a2); 0x03C932 bne $3c964 */
    if ((rd8(m, r->a[5] + 0x3160u) & 0x20u) != 0u) goto L_03C964;       /* 0x03C934 btst #5,$3160(a5); 0x03C93A bne $3c964 */
    goto L_03C97C;                                                      /* 0x03C93C bra $3c97c */
L_03C93E:
    if (rd32(m, r->a[2] + 0x8u) == 0u) goto L_03C97C;                   /* 0x03C93E tst.l $8(a2); 0x03C942 beq $3c97c */
    if ((r->d[7] & 0x00004000u) != 0u) goto L_03C98C;                   /* 0x03C944 btst #14,d7; 0x03C948 bne $3c98c */
    if ((r->d[7] & 0x00008000u) == 0u) goto L_03C98C;                   /* 0x03C94A btst #15,d7; 0x03C94E beq $3c98c */
    if ((r->d[7] & 0x00008000u) != 0u) goto L_03C994;                   /* 0x03C950 bne $3c994 */
L_03C952:
    if ((r->d[7] & 0x00001000u) == 0u) goto L_03C984;                   /* 0x03C952 btst #12,d7; 0x03C956 beq $3c984 */
    push_long(m, r, 0x0003C95Cu); if (Kk_03CF60(m, r) < 0) return -1;   /* 0x03C958 jsr $3cf60(pc) */
    if (r->d[0] == 0u) goto L_03C984;                                   /* 0x03C95C beq $3c984 */
    goto L_03CAB8;                                                      /* 0x03C960 bra $3cab8 */
L_03C964:
    if ((r->d[7] & 0x00002000u) == 0u) goto L_03C97C;                   /* 0x03C964 btst #13,d7; 0x03C968 beq $3c97c */
    push_long(m, r, 0x0003C96Eu); if (Kk_03CF60(m, r) < 0) return -1;   /* 0x03C96A jsr $3cf60(pc) */
    if (r->d[0] == 0u) goto L_03C97C;                                   /* 0x03C96E beq $3c97c */
    goto L_03CAAE;                                                      /* 0x03C972 bra $3caae */
L_03C976:
    r->d[5] = set_word(r->d[5], 0x0020u);                               /* 0x03C976 move.w #$20,d5 */
    goto L_03C99A;                                                      /* 0x03C97A bra $3c99a */
L_03C97C:
    r->d[5] = set_word(r->d[5], rd16(m, 0x0003C70Cu + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u)); /* 0x03C97C move.w ($3c70c,d6.w*2),d5 */
    goto L_03C99A;                                                      /* 0x03C982 bra $3c99a */
L_03C984:
    r->d[5] = set_word(r->d[5], rd16(m, 0x0003C732u + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u)); /* 0x03C984 move.w ($3c732,d6.w*2),d5 */
    goto L_03C99A;                                                      /* 0x03C98A bra $3c99a */
L_03C98C:
    r->d[5] = set_word(r->d[5], rd16(m, 0x0003C758u + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u)); /* 0x03C98C move.w ($3c758,d6.w*2),d5 */
    goto L_03C99A;                                                      /* 0x03C992 bra $3c99a */
L_03C994:
    r->d[5] = set_word(r->d[5], rd16(m, 0x0003C77Eu + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u)); /* 0x03C994 move.w ($3c77e,d6.w*2),d5 */
L_03C99A:
    push_long(m, r, 0x0003C99Eu); if (Kk_03CD12(m, r) < 0) return -1;   /* 0x03C99A jsr $3cd12(pc) */
    push_long(m, r, 0x0003C9A2u); if (Kk_03CBEC(m, r) < 0) return -1;   /* 0x03C99E jsr $3cbec(pc) */
    if (rd8(m, r->a[5] + 0x139Au) != 0u) goto L_03C9D8;                 /* 0x03C9A2 tst.b $139a(a5); 0x03C9A6 bne $3c9d8 */
    push_long(m, r, 0x0003C9ACu); if (Kk_03CCB8(m, r) < 0) return -1;   /* 0x03C9A8 jsr $3ccb8(pc) */
    r->a[0] = r->a[4];                                                  /* 0x03C9AC movea.l a4,a0 */
    r->a[1] = r->a[6];                                                  /* 0x03C9AE movea.l a6,a1 */
    push_long(m, r, 0x0003C9B4u); if (Kk_03CF1A(m, r) < 0) return -1;   /* 0x03C9B0 jsr $3cf1a(pc) */
    push_long(m, r, 0x0003C9B8u); if (Kk_03CDEA(m, r) < 0) return -1;   /* 0x03C9B4 jsr $3cdea(pc) */
    if ((uint16_t)r->d[0] == 0xFFFFu) goto L_03C9C8;                    /* 0x03C9B8 bcs $3c9c8 */
    push_long(m, r, 0x0003C9C0u); if (Kk_03CEAA(m, r) < 0) return -1;   /* 0x03C9BC jsr $3ceaa(pc) */
    if (r->d[0] == 0xFFFF0000u) goto L_03C9D2;                          /* 0x03C9C0 bcs $3c9d2 */
    goto L_03C9D8;                                                      /* 0x03C9C4 bra $3c9d8 */
L_03C9C8:
    r->d[5] = set_word(r->d[5], rd16(m, 0x0003C7A4u + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u)); /* 0x03C9C8 move.w ($3c7a4,d6.w*2),d5 */
    goto L_03C9D8;                                                      /* 0x03C9CE bra $3c9d8 */
L_03C9D2:
    r->d[5] = set_word(r->d[5], rd16(m, 0x0003C7CAu + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u)); /* 0x03C9D2 move.w ($3c7ca,d6.w*2),d5 */
L_03C9D8:
    r->a[1] = 0x0003C7F0u + (uint32_t)(int32_t)(int16_t)r->d[5];        /* 0x03C9D8 lea ($3c7f0,d5.w),a1 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[1]));                      /* 0x03C9DE move.w (a1),d6 */
    r->d[5] = 0u;                                                       /* 0x03C9E0 moveq #$0,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)r->d[7];               /* 0x03C9E2 move.b d7,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] & rd8(m, r->a[1] + 0x4u)); /* 0x03C9E4 and.b $4(a1),d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + rd8(m, r->a[1] + 0x5u)); /* 0x03C9E8 add.b $5(a1),d5 */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                        /* 0x03C9EC swap d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)r->d[7];               /* 0x03C9EE move.b d7,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] & rd8(m, r->a[1] + 0x2u)); /* 0x03C9F0 and.b $2(a1),d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + rd8(m, r->a[1] + 0x3u)); /* 0x03C9F4 add.b $3(a1),d5 */
    r->a[0] = r->a[1] + 0x6u;                                           /* 0x03C9F8 lea $6(a1),a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0]);            /* 0x03C9FC adda.w (a0),a0 */
    switch (r->a[0]) { case 0x0003CA00u: goto L_03CA00; case 0x0003CA2Cu: goto L_03CA2C; case 0x0003CA3Au: goto L_03CA3A; case 0x0003CA44u: goto L_03CA44; default: return -1; } /* 0x03C9FE BAD jsr (an) op=4ED0 */
L_03CA00:
    push_long(m, r, 0x0003CA04u); if (Kk_03CD7A(m, r) < 0) return -1;   /* 0x03CA00 jsr $3cd7a(pc) */
    wr8(m, r->a[2] + 0xCu, (uint8_t)r->d[0]);                           /* 0x03CA04 move.b d0,$c(a2) */
    wr8(m, r->a[2] + 0x84u, (uint8_t)r->d[0]);                          /* 0x03CA08 move.b d0,$84(a2) */
    if ((r->d[7] & 0x00000080u) != 0u) goto L_03CA28;                   /* 0x03CA0C btst #7,d7; 0x03CA10 bne $3ca28 */
    if ((int8_t)rd8(m, r->a[3]) >= 0) goto L_03CA28;                    /* 0x03CA12 tst.b $0(a3); 0x03CA16 bpl $3ca28 */
    r->d[6] = 0x0000001Fu;                                              /* 0x03CA18 moveq #$1f,d6 */
    r->d[5] = 0u;                                                       /* 0x03CA1A moveq #$0,d5 */
    if ((rd8(m, r->a[2]) & 0x40u) == 0u) goto L_03CA50;                 /* 0x03CA1C btst #6,$0(a2); 0x03CA22 beq $3ca50 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x03CA24 addq.w #1,d6 */
    goto L_03CA50;                                                      /* 0x03CA26 bra $3ca50 */
L_03CA28:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[5])); /* 0x03CA28 add.w d5,d6 */
    goto L_03CA50;                                                      /* 0x03CA2A bra $3ca50 */
L_03CA2C:
    push_long(m, r, 0x0003CA30u); if (Kk_03CD7A(m, r) < 0) return -1;   /* 0x03CA2C jsr $3cd7a(pc) */
    wr8(m, r->a[2] + 0xCu, (uint8_t)r->d[0]);                           /* 0x03CA30 move.b d0,$c(a2) */
    wr8(m, r->a[2] + 0x84u, (uint8_t)r->d[0]);                          /* 0x03CA34 move.b d0,$84(a2) */
    goto L_03CA50;                                                      /* 0x03CA38 bra $3ca50 */
L_03CA3A:
    push_long(m, r, 0x0003CA3Eu); if (Kk_03CD7A(m, r) < 0) return -1;   /* 0x03CA3A jsr $3cd7a(pc) */
    wr8(m, r->a[2] + 0x84u, (uint8_t)r->d[0]);                          /* 0x03CA3E move.b d0,$84(a2) */
    goto L_03CA50;                                                      /* 0x03CA42 bra $3ca50 */
L_03CA44:
    push_long(m, r, 0x0003CA48u); if (Kk_03CD7A(m, r) < 0) return -1;   /* 0x03CA44 jsr $3cd7a(pc) */
    wr8(m, r->a[2] + 0xCu, (uint8_t)r->d[0]);                           /* 0x03CA48 move.b d0,$c(a2) */
    wr8(m, r->a[2] + 0x84u, (uint8_t)r->d[0]);                          /* 0x03CA4C move.b d0,$84(a2) */
L_03CA50:
    if ((int8_t)(uint8_t)r->d[5] < 0) goto L_03CA70;                    /* 0x03CA50 tst.b d5; 0x03CA52 bmi $3ca70 */
    r->d[2] = rd32(m, 0x0003C8BAu + (uint32_t)(int32_t)(int16_t)r->d[5] * 8u); /* 0x03CA54 move.l ($3c8ba,d5.w*8),d2 */
    r->d[3] = rd32(m, 0x0003C8BEu + (uint32_t)(int32_t)(int16_t)r->d[5] * 8u); /* 0x03CA5A move.l ($3c8be,d5.w*8),d3 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] - 0x03u); /* 0x03CA60 subq.b #3,d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_03CA68;                          /* 0x03CA62 beq $3ca68 */
    r->d[2] = 0u - r->d[2];                                             /* 0x03CA64 neg.l d2 */
    r->d[3] = 0u - r->d[3];                                             /* 0x03CA66 neg.l d3 */
L_03CA68:
    wr32(m, r->a[2] + 0x7Cu, r->d[2]);                                  /* 0x03CA68 move.l d2,$7c(a2) */
    wr32(m, r->a[2] + 0x80u, r->d[3]);                                  /* 0x03CA6C move.l d3,$80(a2) */
L_03CA70:
    if ((uint16_t)r->d[6] > 0x0011u) goto L_03CA84;                     /* 0x03CA70 cmpi.w #$11,d6; 0x03CA74 bhi $3ca84 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2]);                /* 0x03CA76 move.b $0(a2),d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & rd8(m, r->a[3])); /* 0x03CA7A and.b $0(a3),d1 */
    if ((int8_t)(uint8_t)r->d[1] >= 0) goto L_03CA84;                   /* 0x03CA7E bpl $3ca84 */
    r->d[5] = 1u;                                                       /* 0x03CA80 moveq #$1,d5 */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                        /* 0x03CA82 swap d5 */
L_03CA84:
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                        /* 0x03CA84 swap d5 */
    if ((int8_t)(uint8_t)r->d[5] < 0) goto L_03CA9A;                    /* 0x03CA86 tst.b d5; 0x03CA88 bmi $3ca9a */
    r->d[1] = rd32(m, 0x0003C8DAu + (uint32_t)(int32_t)(int16_t)r->d[5] * 4u); /* 0x03CA8A move.l ($3c8da,d5.w*4),d1 */
    wr16(m, r->a[2] + 0x64u, (uint16_t)r->d[1]);                        /* 0x03CA90 move.w d1,$64(a2) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03CA94 swap d1 */
    wr16(m, r->a[3] + 0x64u, (uint16_t)r->d[1]);                        /* 0x03CA96 move.w d1,$64(a3) */
L_03CA9A:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x03CA9A addq.w #1,d6 */
    wr16(m, r->a[2] + 0x1Au, (uint16_t)r->d[6]);                        /* 0x03CA9C move.w d6,$1a(a2) */
    push_long(m, r, r->a[2]);                                           /* 0x03CAA0 move.l a2,-(a7) */
    push_word(m, r, rd16(m, r->a[2] + 0x14u));                          /* 0x03CAA2 move.w $14(a2),-(a7) */
    push_long(m, r, 0x0003CAAAu); if (sKk_000C34(m, r) < 0) return -1;  /* 0x03CAA6 jsr $c34.w */
    r->a[7] += 6u;                                                      /* 0x03CAAA addq.l #6,a7 */
    r->a[7] += 4u; return 0;                                            /* 0x03CAAC rts */
L_03CAAE:
    r->d[5] = set_word(r->d[5], rd16(m, 0x0003C70Cu + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u)); /* 0x03CAAE move.w ($3c70c,d6.w*2),d5 */
    r->d[6] = 0x00000012u;                                              /* 0x03CAB4 moveq #$12,d6 */
    goto L_03CAC0;                                                      /* 0x03CAB6 bra $3cac0 */
L_03CAB8:
    r->d[5] = set_word(r->d[5], rd16(m, 0x0003C732u + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u)); /* 0x03CAB8 move.w ($3c732,d6.w*2),d5 */
    r->d[6] = 0x00000016u;                                              /* 0x03CABE moveq #$16,d6 */
L_03CAC0:
    if ((r->d[7] & 0x00008000u) != 0u) goto L_03CAD0;                   /* 0x03CAC0 btst #15,d7; 0x03CAC4 bne $3cad0 */
    push_long(m, r, 0x0003CACAu); if (sKk_03CC62(m, r) < 0) return -1;  /* 0x03CAC6 jsr $3cc62(pc) */
    push_long(m, r, 0x0003CACEu); if (Kk_03CD66(m, r) < 0) return -1;   /* 0x03CACA jsr $3cd66(pc) */
    goto L_03CB02;                                                      /* 0x03CACE bra $3cb02 */
L_03CAD0:
    if (rd8(m, r->a[5] + 0x139Au) != 0u) goto L_03CAE0;                 /* 0x03CAD0 tst.b $139a(a5); 0x03CAD4 bne $3cae0 */
    r->a[0] = r->a[4];                                                  /* 0x03CAD6 movea.l a4,a0 */
    r->a[1] = r->a[6];                                                  /* 0x03CAD8 movea.l a6,a1 */
    push_long(m, r, 0x0003CADEu); if (sKk_03CDB4(m, r) < 0) return -1;  /* 0x03CADA jsr $3cdb4(pc) */
    if ((uint16_t)r->d[0] == 0xFFFFu) goto L_03CAEA;                    /* 0x03CADE bcs $3caea */
L_03CAE0:
    push_long(m, r, 0x0003CAE4u); if (sKk_03CC62(m, r) < 0) return -1;  /* 0x03CAE0 jsr $3cc62(pc) */
    push_long(m, r, 0x0003CAE8u); if (sKk_03CCE6(m, r) < 0) return -1;  /* 0x03CAE4 jsr $3cce6(pc) */
    goto L_03CB02;                                                      /* 0x03CAE8 bra $3cb02 */
L_03CAEA:
    push_long(m, r, 0x0003CAEEu); if (Kk_03CF1A(m, r) < 0) return -1;   /* 0x03CAEA jsr $3cf1a(pc) */
    push_long(m, r, 0x0003CAF2u); if (Kk_03CBEC(m, r) < 0) return -1;   /* 0x03CAEE jsr $3cbec(pc) */
    push_long(m, r, 0x0003CAF6u); if (Kk_03CD12(m, r) < 0) return -1;   /* 0x03CAF2 jsr $3cd12(pc) */
    push_long(m, r, 0x0003CAFAu); if (Kk_03CCB8(m, r) < 0) return -1;   /* 0x03CAF6 jsr $3ccb8(pc) */
    r->d[6] = (r->d[7] >> 2) & 0x1Fu;                                   /* 0x03CAFA bfextu d7{25:5},d6 */
    goto L_03C9C8;                                                      /* 0x03CAFE bra $3c9c8 */
L_03CB02:
    r->a[1] = 0x0003C7F0u + (uint32_t)(int32_t)(int16_t)r->d[5];        /* 0x03CB02 lea ($3c7f0,d5.w),a1 */
    if (rd16(m, r->a[1]) <= 0x0011u) goto L_03CB38;                     /* 0x03CB08 cmpi.w #$11,(a1); 0x03CB0C bls $3cb38 */
    if ((rd8(m, r->a[1] + 0x9u) & 0x01u) == 0u) goto L_03CB38;          /* 0x03CB0E btst #0,$9(a1); 0x03CB14 beq $3cb38 */
    r->d[5] = 0u;                                                       /* 0x03CB16 moveq #$0,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)r->d[7];               /* 0x03CB18 move.b d7,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] & rd8(m, r->a[1] + 0x4u)); /* 0x03CB1A and.b $4(a1),d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + rd8(m, r->a[1] + 0x5u)); /* 0x03CB1E add.b $5(a1),d5 */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                        /* 0x03CB22 swap d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)r->d[7];               /* 0x03CB24 move.b d7,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] & rd8(m, r->a[1] + 0x2u)); /* 0x03CB26 and.b $2(a1),d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + rd8(m, r->a[1] + 0x3u)); /* 0x03CB2A add.b $3(a1),d5 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                     /* 0x03CB2E move.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x03CB30 andi.w #$3,d0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[0])); /* 0x03CB34 add.w d0,d6 */
    goto L_03CB5C;                                                      /* 0x03CB36 bra $3cb5c */
L_03CB38:
    if (rd8(m, r->a[5] + 0x4487u) == 0u) goto L_03CB4E;                 /* 0x03CB38 tst.b $4487(a5); 0x03CB3C beq $3cb4e */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                     /* 0x03CB3E move.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x03CB40 andi.w #$3,d0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[0])); /* 0x03CB44 add.w d0,d6 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[0]);                     /* 0x03CB46 move.w d0,d5 */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                        /* 0x03CB48 swap d5 */
    r->d[5] = set_word(r->d[5], 0u);                                    /* 0x03CB4A clr.w d5 */
    goto L_03CB5C;                                                      /* 0x03CB4C bra $3cb5c */
L_03CB4E:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                     /* 0x03CB4E move.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x03CB50 andi.w #$3,d0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[0])); /* 0x03CB54 add.w d0,d6 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[0]);                     /* 0x03CB56 move.w d0,d5 */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                        /* 0x03CB58 swap d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[0]);                     /* 0x03CB5A move.w d0,d5 */
L_03CB5C:
    push_long(m, r, 0x0003CB60u); if (Kk_03CD7A(m, r) < 0) return -1;   /* 0x03CB5C jsr $3cd7a(pc) */
    wr8(m, r->a[2] + 0xCu, (uint8_t)r->d[0]);                           /* 0x03CB60 move.b d0,$c(a2) */
    wr8(m, r->a[2] + 0x84u, (uint8_t)r->d[0]);                          /* 0x03CB64 move.b d0,$84(a2) */
    goto L_03CA50;                                                      /* 0x03CB68 bra $3ca50 */
}

/* 0x03C976 is dead code after a bra: 0x03C976 is entered directly (0x03CB02 and 0x03CB38 too, for the captures), and pc is then where the rts returned to. */
int Kk_03C8F2(const f3mem_t *m, f3regs_t *r)
{
    const int direct = r->pc == 0x0003C976u || r->pc == 0x0003CB02u || r->pc == 0x0003CB38u;
    const int rc = run(m, r);

    if (direct && rc == 0) r->pc = rd32(m, r->a[7] - 4u);
    return rc;
}
