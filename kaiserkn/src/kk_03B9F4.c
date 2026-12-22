/* ROM 0x03B9F4: AI handlers 0x03B9F4-0x03BAC7 (bgt 03BA16), ending in 0x03B6E0 */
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

int Kk_03B9F4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03BA4Cu: goto L_03BA4C;
    case 0x03BA64u: goto L_03BA64;
    case 0x03BA72u: goto L_03BA72;
    case 0x03BA90u: goto L_03BA90;
    case 0x03BA9Cu: goto L_03BA9C;
    case 0x03BAB2u: goto L_03BAB2;
    case 0x03BAC4u: goto L_03BAC4;
    default: goto L_03B9F4;
    }

L_03B9F4:
    r->a[7] = rd32(m, r->a[2] + 0x120u);                               /* 0x03B9F4 movea.l $120(a2), a7 */
    if ((int32_t)r->d[7] < 0) goto L_03BA76;                           /* 0x03B9F8 tst.l d7; 0x03B9FA bmi.w $3ba76 */
    if ((int16_t)r->d[2] < 0) return leave(r, 0x03B6E0u);              /* 0x03B9FE tst.w d2; 0x03BA00 bmi.w $3b6e0 */
    if ((uint16_t)r->d[2] > 0x4Cu) return leave(r, 0x03B6E0u);         /* 0x03BA04 cmpi.w #$4c, d2; 0x03BA08 bhi.w $3b6e0 */
    push_long(m, r, 0x03BA12u);                                        /* 0x03BA0C jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= 0xA0) {                                    /* 0x03BA12 cmpi.w #$a0, d0; 0x03BA16 bgt.b $3ba1e */
        if ((int16_t)r->d[0] >= 0) return leave(r, 0x03B6E0u);         /* 0x03BA18 tst.w d0; 0x03BA1A bpl.w $3b6e0 */
    }
    if ((int32_t)r->d[6] < 0) goto L_03BA50;                           /* 0x03BA1E tst.l d6; 0x03BA20 bmi.b $3ba50 */
    if ((r->d[6] & 0x4000000u) != 0u) goto L_03BA68;                   /* 0x03BA22 btst.b #$1a, d6; 0x03BA26 bne.b $3ba68 */
    if ((uint16_t)r->d[2] > 0x40u) return leave(r, 0x03B6E0u);         /* 0x03BA28 cmpi.w #$40, d2; 0x03BA2C bhi.w $3b6e0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x03BA30 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x03BA34 btst.b #$0, $c(a2); 0x03BA3A beq.b $3ba40 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x03BA3C move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03BA40 swap d0 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x03BA42 move.w #$18, d0 */
    push_long(m, r, 0x03BA4Cu);                                        /* 0x03BA46 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03BA4C:
    return leave(r, 0x03B6E0u);                                        /* 0x03BA4C bra.w $3b6e0 */
L_03BA50:
    push_long(m, r, 0x03BA54u);                                        /* 0x03BA50 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03BA54 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03BA68;                        /* 0x03BA58 beq.b $3ba68 */
    r->d[0] = set_word(r->d[0], 0xBu);                                 /* 0x03BA5A move.w #$b, d0 */
    push_long(m, r, 0x03BA64u);                                        /* 0x03BA5E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03BA64:
    return leave(r, 0x03B6E0u);                                        /* 0x03BA64 bra.w $3b6e0 */
L_03BA68:
    r->d[0] = set_word(r->d[0], 0x1Au);                                /* 0x03BA68 move.w #$1a, d0 */
    push_long(m, r, 0x03BA72u);                                        /* 0x03BA6C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03BA72:
    return leave(r, 0x03B6E0u);                                        /* 0x03BA72 bra.w $3b6e0 */
L_03BA76:
    push_long(m, r, 0x03BA7Au);                                        /* 0x03BA76 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_03BAA0;                           /* 0x03BA7A bmi.b $3baa0 */
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x4C) goto L_03BA92;         /* 0x03BA7C cmpi.w #$4c, $8(a2); 0x03BA82 bge.b $3ba92 */
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x03B6E0u);             /* 0x03BA84 tst.l d7; 0x03BA86 bpl.w $3b6e0 */
    push_long(m, r, 0x03BA90u);                                        /* 0x03BA8A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03BA90:
    goto L_03BA76;                                                     /* 0x03BA90 bra.b $3ba76 */
L_03BA92:
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x03BA92 move.w #$2c, d0 */
    push_long(m, r, 0x03BA9Cu);                                        /* 0x03BA96 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_03BA9C:
    return leave(r, 0x03B6E0u);                                        /* 0x03BA9C bra.w $3b6e0 */
L_03BAA0:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x03B6E0u);             /* 0x03BAA0 tst.l d7; 0x03BAA2 bpl.w $3b6e0 */
    if ((uint16_t)r->d[2] <= 0x50u) goto L_03BAB4;                     /* 0x03BAA6 cmpi.w #$50, d2; 0x03BAAA bls.b $3bab4 */
L_03BAAC:
    push_long(m, r, 0x03BAB2u);                                        /* 0x03BAAC jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03BAB2:
    goto L_03BAA0;                                                     /* 0x03BAB2 bra.b $3baa0 */
L_03BAB4:
    if ((uint16_t)r->d[3] > 0x30u) goto L_03BAAC;                      /* 0x03BAB4 cmpi.w #$30, d3; 0x03BAB8 bhi.b $3baac */
    r->d[0] = set_word(r->d[0], 0x22u);                                /* 0x03BABA move.w #$22, d0 */
    push_long(m, r, 0x03BAC4u);                                        /* 0x03BABE jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_03BAC4:
    return leave(r, 0x03B6E0u);                                        /* 0x03BAC4 bra.w $3b6e0 */
}
