/* ROM 0x05DE70: motion path player, slot D0&15 (table 0x05E07A). D0 < 0: start path (D0>>16)&0xFF (table 0x05E0BA).
 * D0 >= 0: step it; returns D1 = Y:X position and D0.w = 0 running, 1 next leg, 0xFFFF ended. */
#include "kk_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t byte)
{
    return (reg & 0xFFFFFF00u) | byte;
}

/* dbra: decrement the low word, true while the loop goes on */
static int dbra(uint32_t *reg)
{
    *reg = set_word(*reg, (uint16_t)(*reg - 1u));
    return (uint16_t)*reg != 0xFFFFu;
}

static void pop_long(const f3mem_t *m, f3regs_t *r, uint32_t *reg)
{
    *reg = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

int Kk_05DE70(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, r->a[4]);                                       /* 0x05DE70 movem.l d2-d6/a0-a4, -(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    if ((int32_t)r->d[0] < 0) goto L_05DE84; else goto L_05DF26;    /* 0x05DE74..0x05DE7A tst.l d0 ; bmi.w $5de84 ; bra.w $5df26 */
L_05DE7E:
    pop_long(m, r, &r->d[2]);                                       /* 0x05DE7E movem.l (a7)+, d2-d6/a0-a4 */
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->d[4]);
    pop_long(m, r, &r->d[5]);
    pop_long(m, r, &r->d[6]);
    pop_long(m, r, &r->a[0]);
    pop_long(m, r, &r->a[1]);
    pop_long(m, r, &r->a[2]);
    pop_long(m, r, &r->a[3]);
    pop_long(m, r, &r->a[4]);
    r->a[7] += 4u; return 0;                                        /* 0x05DE82 rts */
L_05DE84:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu)); /* 0x05DE84 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DE88 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DE8A add.w d0, d0 */
    r->a[0] = 0x0005E07Au;                                          /* 0x05DE8C lea.l $5e07a(pc), a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x05DE90 movea.l (a0, d0.w), a0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x05DE94 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x05DE96 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DE9A add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DE9C add.w d0, d0 */
    r->a[1] = 0x0005E0BAu;                                          /* 0x05DE9E lea.l $5e0ba(pc), a1 */
    r->a[1] = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x05DEA2 movea.l (a1, d0.w), a1 */
    wr32(m, r->a[0], r->a[1]);                                      /* 0x05DEA6 move.l a1, (a0) */
    wr32(m, r->a[0] + 0x0006u, 0x00000000u);                        /* 0x05DEA8 move.l #$0, $6(a0) */
    wr32(m, r->a[0] + 0x000Au, 0x00000000u);                        /* 0x05DEB0 move.l #$0, $a(a0) */
    r->a[1] = rd32(m, r->a[1]);                                     /* 0x05DEB8 movea.l (a1), a1 */
    wr8(m, r->a[0] + 0x0004u, rd8(m, r->a[1] + 0x0006u));           /* 0x05DEBA move.b $6(a1), $4(a0) */
    wr8(m, r->a[0] + 0x0005u, rd8(m, r->a[1] + 0x000Cu));           /* 0x05DEC0 move.b $c(a1), $5(a0) */
    wr16(m, r->a[0] + 0x000Eu, rd16(m, r->a[1] + 0x0002u));         /* 0x05DEC6 move.w $2(a1), $e(a0) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x0002u));        /* 0x05DECC move.w $2(a1), d0 */
    if (call(m, r, 0x0005DED6u, Kk_05E04C) < 0) return -1;          /* 0x05DED0 jsr $5e04c.l */
    wr32(m, r->a[0] + 0x0006u, rd32(m, a5 + 0x67B2u));              /* 0x05DED6 move.l $67b2(a5), $6(a0) */
    wr32(m, r->a[0] + 0x000Au, rd32(m, a5 + 0x67B6u)); goto L_05DE7E; /* 0x05DEDC move.l $67b6(a5), $a(a0) ; 0x05DEE2 bra.w $5de7e */
L_05DEE6:
    r->a[1] = rd32(m, r->a[1]);                                     /* 0x05DEE6 movea.l (a1), a1 */
    wr8(m, r->a[0] + 0x0004u, rd8(m, r->a[1] + 0x0006u));           /* 0x05DEE8 move.b $6(a1), $4(a0) */
    wr8(m, r->a[0] + 0x0005u, rd8(m, r->a[1] + 0x000Cu));           /* 0x05DEEE move.b $c(a1), $5(a0) */
    wr16(m, r->a[0] + 0x000Eu, rd16(m, r->a[1] + 0x0002u));         /* 0x05DEF4 move.w $2(a1), $e(a0) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x0002u));        /* 0x05DEFA move.w $2(a1), d0 */
    if (call(m, r, 0x0005DF04u, Kk_05E04C) < 0) return -1;          /* 0x05DEFE jsr $5e04c.l */
    r->d[0] = rd32(m, r->a[0] + 0x0006u);                           /* 0x05DF04 move.l $6(a0), d0 */
    r->d[1] = rd32(m, r->a[0] + 0x000Au);                           /* 0x05DF08 move.l $a(a0), d1 */
    r->d[0] = r->d[0] + rd32(m, a5 + 0x67B2u);                      /* 0x05DF0C add.l $67b2(a5), d0 */
    r->d[1] = r->d[1] + rd32(m, a5 + 0x67B6u);                      /* 0x05DF10 add.l $67b6(a5), d1 */
    wr32(m, r->a[0] + 0x0006u, r->d[0]);                            /* 0x05DF14 move.l d0, $6(a0) */
    wr32(m, r->a[0] + 0x000Au, r->d[1]);                            /* 0x05DF18 move.l d1, $a(a0) */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x05DF1C swap d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                 /* 0x05DF1E move.w d0, d1 */
    r->d[0] = 0x00000001u; goto L_05DE7E;                           /* 0x05DF20 moveq #$1, d0 ; 0x05DF22 bra.w $5de7e */
L_05DF26:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x05DF26 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DF2A add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DF2C add.w d0, d0 */
    r->a[0] = 0x0005E07Au;                                          /* 0x05DF2E lea.l $5e07a(pc), a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x05DF32 movea.l (a0, d0.w), a0 */
    r->a[1] = rd32(m, r->a[0]);                                     /* 0x05DF36 movea.l (a0), a1 */
    r->a[2] = rd32(m, r->a[1]);                                     /* 0x05DF38 movea.l (a1), a2 */
    if ((int32_t)rd32(m, r->a[0]) < 0) goto L_05E03E;               /* 0x05DF3A..0x05DF3C tst.l (a0) ; bmi.w $5e03e */
    r->d[0] = 0x00000000u;                                          /* 0x05DF40 moveq #$0, d0 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + 0x0004u));         /* 0x05DF42 move.b $4(a0), d0 */
    if ((uint8_t)r->d[0] == rd8(m, r->a[2] + 0x0006u)) goto L_05DF62; /* 0x05DF46..0x05DF4A cmp.b $6(a2), d0 ; beq.w $5df62 */
    wr8(m, r->a[0] + 0x0004u, (uint8_t)(rd8(m, r->a[0] + 0x0004u) + 0x01u)); /* 0x05DF4E addq.b #$1, $4(a0) */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x000Au));        /* 0x05DF52 move.w $a(a0), d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                    /* 0x05DF56 swap d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x0006u));        /* 0x05DF58 move.w $6(a0), d1 */
    r->d[0] = 0x00000000u; goto L_05DE7E;                           /* 0x05DF5C moveq #$0, d0 ; 0x05DF5E bra.w $5de7e */
L_05DF62:
    if (rd8(m, r->a[2]) != 0u) goto L_05DFDC;                       /* 0x05DF62..0x05DF68 tst.b (a2) ; beq.w $5df6c ; bra.w $5dfdc */
    wr8(m, r->a[0] + 0x0004u, 0x00u);                               /* 0x05DF6C move.b #$0, $4(a0) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x000Eu));        /* 0x05DF72 move.w $e(a0), d0 */
    if (call(m, r, 0x0005DF7Cu, Kk_05E04C) < 0) return -1;          /* 0x05DF76 jsr $5e04c.l */
    r->d[1] = rd32(m, r->a[0] + 0x0006u);                           /* 0x05DF7C move.l $6(a0), d1 */
    r->d[2] = rd32(m, r->a[0] + 0x000Au);                           /* 0x05DF80 move.l $a(a0), d2 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x0008u));        /* 0x05DF84 move.w $8(a2), d0 */
L_05DF88:
    r->d[1] = r->d[1] + rd32(m, a5 + 0x67B2u);                      /* 0x05DF88 add.l $67b2(a5), d1 */
    r->d[2] = r->d[2] + rd32(m, a5 + 0x67B6u);                      /* 0x05DF8C add.l $67b6(a5), d2 */
    if (dbra(&r->d[0])) goto L_05DF88;                              /* 0x05DF90 dbra d0, $5df88 */
    wr32(m, r->a[0] + 0x0006u, r->d[1]);                            /* 0x05DF94 move.l d1, $6(a0) */
    wr32(m, r->a[0] + 0x000Au, r->d[2]);                            /* 0x05DF98 move.l d2, $a(a0) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x000Eu));        /* 0x05DF9C move.w $e(a0), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[2] + 0x000Au))); /* 0x05DFA0 add.w $a(a2), d0 */
    if ((int16_t)rd16(m, r->a[2] + 0x000Au) < 0) goto L_05DFBC;     /* 0x05DFA4..0x05DFAC tst.w $a(a2) ; bpl.w $5dfb0 ; bra.w $5dfbc */
    if ((int16_t)(uint16_t)r->d[0] >= (int16_t)rd16(m, r->a[2] + 0x0004u)) goto L_05E018; else goto L_05DFC8; /* 0x05DFB0..0x05DFB8 cmp.w $4(a2), d0 ; bge.w $5e018 ; bra.w $5dfc8 */
L_05DFBC:
    if ((int16_t)(uint16_t)r->d[0] <= (int16_t)rd16(m, r->a[2] + 0x0004u)) goto L_05E018; else goto L_05DFC8; /* 0x05DFBC..0x05DFC4 cmp.w $4(a2), d0 ; ble.w $5e018 ; bra.w $5dfc8 */
L_05DFC8:
    wr16(m, r->a[0] + 0x000Eu, (uint16_t)r->d[0]);                  /* 0x05DFC8 move.w d0, $e(a0) */
    r->d[0] = 0x00000000u;                                          /* 0x05DFCC moveq #$0, d0 */
L_05DFCE:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x000Au));        /* 0x05DFCE move.w $a(a0), d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                    /* 0x05DFD2 swap d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x0006u)); goto L_05DE7E; /* 0x05DFD4 move.w $6(a0), d1 ; 0x05DFD8 bra.w $5de7e */
L_05DFDC:
    wr8(m, r->a[0] + 0x0004u, 0x00u);                               /* 0x05DFDC move.b #$0, $4(a0) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x000Eu));        /* 0x05DFE2 move.w $e(a0), d0 */
    if (call(m, r, 0x0005DFECu, Kk_05E04C) < 0) return -1;          /* 0x05DFE6 jsr $5e04c.l */
    r->d[1] = rd32(m, r->a[0] + 0x0006u);                           /* 0x05DFEC move.l $6(a0), d1 */
    r->d[2] = rd32(m, r->a[0] + 0x000Au);                           /* 0x05DFF0 move.l $a(a0), d2 */
    r->d[1] = r->d[1] + rd32(m, a5 + 0x67B2u);                      /* 0x05DFF4 add.l $67b2(a5), d1 */
    r->d[2] = r->d[2] + rd32(m, a5 + 0x67B6u);                      /* 0x05DFF8 add.l $67b6(a5), d2 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x0008u));        /* 0x05DFFC move.w $8(a2), d0 */
L_05E000:
    r->d[1] = r->d[1] + rd32(m, a5 + 0x67B2u);                      /* 0x05E000 add.l $67b2(a5), d1 */
    r->d[2] = r->d[2] + rd32(m, a5 + 0x67B6u);                      /* 0x05E004 add.l $67b6(a5), d2 */
    if (dbra(&r->d[0])) goto L_05E000;                              /* 0x05E008 dbra d0, $5e000 */
    wr32(m, r->a[0] + 0x0006u, r->d[1]);                            /* 0x05E00C move.l d1, $6(a0) */
    wr32(m, r->a[0] + 0x000Au, r->d[2]); goto L_05E018;             /* 0x05E010 move.l d2, $a(a0) ; 0x05E014 bra.w $5e018 */
L_05E018:
    wr8(m, r->a[0] + 0x0005u, (uint8_t)(rd8(m, r->a[0] + 0x0005u) - 0x01u)); /* 0x05E018 subq.b #$1, $5(a0) */
    if (rd8(m, r->a[0] + 0x0005u) == 0u) goto L_05E030;             /* 0x05E01C..0x05E020 tst.b $5(a0) ; beq.w $5e030 */
    wr16(m, r->a[0] + 0x000Eu, rd16(m, r->a[2] + 0x0002u));         /* 0x05E024 move.w $2(a2), $e(a0) */
    r->d[0] = 0x00000000u; goto L_05DFCE;                           /* 0x05E02A moveq #$0, d0 ; 0x05E02C bra.w $5dfce */
L_05E030:
    wr32(m, r->a[0], rd32(m, r->a[0]) + 0x00000004u);               /* 0x05E030 addq.l #$4, (a0) */
    r->a[1] = rd32(m, r->a[0]);                                     /* 0x05E032 movea.l (a0), a1 */
    if (rd32(m, r->a[1]) != 0u) goto L_05DEE6;                      /* 0x05E034..0x05E03A tst.l (a1) ; beq.w $5e03e ; bra.w $5dee6 */
L_05E03E:
    r->d[0] = set_word(r->d[0], 0xFFFFu);                           /* 0x05E03E move.w #$ffff, d0 */
    wr32(m, r->a[0], rd32(m, r->a[0]) - 0xFFFFFFFCu); goto L_05DFCE; /* 0x05E042 subi.l #$fffffffc, (a0) ; 0x05E048 bra.w $5dfce */
}
