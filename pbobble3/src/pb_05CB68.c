/* ROM 0x05CB68: draw 1P/2P selection cursors from A5+0x3080/0x3082 and A4+0x28 ready mask via 0x12BD1E (dead code; callee 0x12BD1E holds ROM data, captured segment-by-segment). */
#include "pb_auto.h"

static int call_12BD1E(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                       uint32_t desc, uint16_t x, uint16_t y, uint16_t arg5)
{
    push_word(m, r, arg5);
    push_word(m, r, 0x01A0u);
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x0000u);
    push_word(m, r, y);
    push_word(m, r, x);
    push_long(m, r, desc);
    push_long(m, r, ret_pc);                        /* jsr $12bd1e.l (ROM data at 0x12BD1E, not code) */
    r->pc = 0x0012BD1Eu;
    return 0;
}

int Pb_05CB68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w;
    uint16_t d6w = (uint16_t)r->d[6];
    uint16_t d7w = (uint16_t)r->d[7];

    /* Game never reaches 0x05CB68 or resumes past 0x12BD1E; segment entries are for capture coverage. */
    switch (r->pc) {
    case 0x0005CBCEu: goto L_05CBCE;
    case 0x0005CBF2u: goto L_05CBF2;
    case 0x0005CC1Au: goto L_05CC1A;
    case 0x0005CC42u: goto L_05CC42;
    case 0x0005CC74u: goto L_05CC74;
    case 0x0005CCA0u: goto L_05CCA0;
    case 0x0005CCEAu: goto L_05CCEA;
    default: break;
    }

    if (rd8(m, a5 + 0x3084u) != 0u) {               /* 0x05CB68..0x05CB6C tst.b $3084(a5) ; bne.w $5ccf8 */
        goto L_05CCF8;
    }
    if (rd8(m, a5 + 0x3074u) != 0u) {               /* 0x05CB70..0x05CB74 tst.b $3074(a5) ; bne.w $5ccf8 */
        goto L_05CCF8;
    }

    a0 = a5 + 0x3080u;                              /* 0x05CB78 lea.l $3080(a5), a0 */
    r->a[0] = a0;
    a1 = 0x0013E84Cu;                               /* 0x05CB7C lea.l $13e84c.l, a1 */
    r->a[1] = a1;
    d6w = (uint16_t)((rd16(m, a5 - 0x0622u) & 2u) >> 1); /* 0x05CB82..0x05CB8A move.w -$622(a5), d6 ; andi.w #2, d6 ; lsr.w #1, d6 */
    r->d[6] = set_word(r->d[6], d6w);
    d0w = rd16(m, a0 + 2u);                         /* 0x05CB8C move.w $2(a0), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != rd16(m, a0)) {                       /* 0x05CB90..0x05CB92 cmp.w (a0), d0 ; bne.w $5cca8 */
        goto L_05CCA8;
    }

    d1w = rd16(m, a1 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x05CB96 move.w (a1, d0.w * 4), d1 */
    d2w = rd16(m, a1 + 2u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x05CB9A move.w $2(a1, d0.w * 4), d2 */
    d1w = (uint16_t)(d1w - 8u);                     /* 0x05CB9E subq.w #$8, d1 */
    d2w = (uint16_t)(d2w - 8u);                     /* 0x05CBA0 subq.w #$8, d2 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    if (rd8(m, a4 + 0x28u) != 3u) {                 /* 0x05CBA2..0x05CBA8 cmpi.b #$3, $28(a4) ; bne.b $5cc22 */
        goto L_05CC22;
    }
    if (d6w == 0u) {                                /* 0x05CBAA..0x05CBAC tst.w d6 ; beq.b $5cbfa */
        goto L_05CBFA;
    }
    /* 0x05CBAE..0x05CBC8: push 9, $1a0, 0, 0, d2, d1, $16644e ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005CBCEu, 0x0016644Eu, d1w, d2w, 0x0009u);

L_05CBCE:
    r->a[7] += 16u;                                 /* 0x05CBCE lea.l $10(a7), a7 */
    /* 0x05CBD2..0x05CBEC: push $a, $1a0, 0, 0, d2, d1, $1664c0 ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005CBF2u, 0x001664C0u, d1w, d2w, 0x000Au);

L_05CBF2:
    r->a[7] += 16u;                                 /* 0x05CBF2 lea.l $10(a7), a7 */
    goto L_05CCF8;                                  /* 0x05CBF6 bra.w $5ccf8 */

L_05CBFA:
    /* 0x05CBFA..0x05CC14: push 9, $1a0, 0, 0, d2, d1, $1664e6 ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005CC1Au, 0x001664E6u, d1w, d2w, 0x0009u);

L_05CC1A:
    r->a[7] += 16u;                                 /* 0x05CC1A lea.l $10(a7), a7 */
    goto L_05CCF8;                                  /* 0x05CC1E bra.w $5ccf8 */

L_05CC22:
    /* 0x05CC22..0x05CC3C: push 9, $1a0, 0, 0, d2, d1, $1664e6 ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005CC42u, 0x001664E6u, d1w, d2w, 0x0009u);

L_05CC42:
    r->a[7] += 16u;                                 /* 0x05CC42 lea.l $10(a7), a7 */
    if (d6w == 0u) {                                /* 0x05CC46..0x05CC48 tst.w d6 ; beq.w $5ccf8 */
        goto L_05CCF8;
    }
    if ((rd8(m, a4 + 0x28u) & 1u) == 0u) {          /* 0x05CC4C..0x05CC52 btst.b #$0, $28(a4) ; beq.b $5cc78 */
        goto L_05CC78;
    }
    /* 0x05CC54..0x05CC6E: push $a, $1a0, 0, 0, d2, d1, $16644e ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005CC74u, 0x0016644Eu, d1w, d2w, 0x000Au);

L_05CC74:
    r->a[7] += 16u;                                 /* 0x05CC74 lea.l $10(a7), a7 */

L_05CC78:
    if ((rd8(m, a4 + 0x28u) & 2u) == 0u) {          /* 0x05CC78..0x05CC7E btst.b #$1, $28(a4) ; beq.b $5ccf8 */
        goto L_05CCF8;
    }
    /* 0x05CC80..0x05CC9A: push $a, $1a0, 0, 0, d2, d1, $1664c0 ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005CCA0u, 0x001664C0u, d1w, d2w, 0x000Au);

L_05CCA0:
    r->a[7] += 16u;                                 /* 0x05CCA0 lea.l $10(a7), a7 */
    goto L_05CCF8;                                  /* 0x05CCA4 bra.w $5ccf8 */

L_05CCA8:
    a2 = 0x0013E68Au;                               /* 0x05CCA8 lea.l $13e68a.l, a2 */
    r->a[2] = a2;
    d7w = 0u;                                       /* 0x05CCAE moveq #$0, d7 */
    r->d[7] = 0u;

L_05CCB0:
    d0w = rd16(m, a0);                              /* 0x05CCB0 move.w (a0)+, d0 */
    a0 += 2u;
    r->a[0] = a0;
    d1w = rd16(m, a1 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x05CCB2 move.w (a1, d0.w * 4), d1 */
    d2w = rd16(m, a1 + 2u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x05CCB6 move.w $2(a1, d0.w * 4), d2 */
    d1w = (uint16_t)(d1w - 8u);                     /* 0x05CCBA subq.w #$8, d1 */
    d2w = (uint16_t)(d2w - 8u);                     /* 0x05CCBC subq.w #$8, d2 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = rd32(m, a2);                          /* 0x05CCBE move.l (a2), d0 */
    if ((rd8(m, a4 + 0x28u) & (1u << (d7w & 7u))) != 0u) { /* 0x05CCC0..0x05CCC4 btst.l d7, $28(a4) ; beq.b $5ccca */
        r->d[0] = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)d6w * 4)); /* 0x05CCC6 move.l (a2, d6.w * 4), d0 */
    }
    d3w = (uint16_t)(9u + d7w);                     /* 0x05CCCA..0x05CCCE move.w #$9, d3 ; add.w d7, d3 */
    r->d[3] = set_word(r->d[3], d3w);
    /* 0x05CCD0..0x05CCE4: push d3, $1a0, 0, 0, d2, d1, d0 ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005CCEAu, r->d[0], d1w, d2w, d3w);

L_05CCEA:
    r->a[7] += 16u;                                 /* 0x05CCEA lea.l $10(a7), a7 */
    a2 += 8u;                                       /* 0x05CCEE addq.w #$8, a2 */
    r->a[2] = a2;
    d7w = (uint16_t)(d7w + 1u);                     /* 0x05CCF0 addq.w #$1, d7 */
    r->d[7] = set_word(r->d[7], d7w);
    if ((int16_t)d7w < 2) {                         /* 0x05CCF2..0x05CCF6 cmpi.w #$2, d7 ; blt.b $5ccb0 */
        goto L_05CCB0;
    }

L_05CCF8:
    r->pc = rd32(m, r->a[7]);                       /* 0x05CCF8 rts */
    r->a[7] += 4u;
    return 0;
}
