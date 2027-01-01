/* ROM 0x07074C: test-mode task menu loop (dead code; captured segment-by-segment). */
#include "pb_auto.h"

/* helper 0x000F9E: TRAP #2 handler (clear task bits in A5-0x29B8 matching mask at SP+8). */
static void trap2_07074C(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, save_sp;
    uint32_t d0;
    uint16_t d1w;

    push_word(m, r, 0x0088u);
    push_long(m, r, ret_pc);
    push_word(m, r, r->sr);
    sp = r->a[7];
    r->sr |= 0x0700u;
    save_sp = sp - 8u;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    d0 = rd32(m, sp + 8u);
    d1w = rd16(m, a5 - 0x29BAu);
    d0 &= ~(1u << (d1w & 31u));
    d0 &= 0xFFFFFFFEu;
    d0 = ~d0;
    wr32(m, a5 - 0x29B8u, rd32(m, a5 - 0x29B8u) & d0);

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->sr = rd16(m, sp);
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
}

int Pb_07074C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved_pc;
    uint16_t d2w, d7w;
    uint8_t d2b;
    int rc;

    switch (r->pc) {
    case 0x00070762u: goto L_070762;
    case 0x0007076Au: goto L_07076A;
    case 0x00070784u: goto L_070784;
    case 0x000707A0u: goto L_0707A0;
    case 0x000707BCu: goto L_0707BC;
    case 0x000707D8u: goto L_0707D8;
    case 0x000707F4u: goto L_0707F4;
    case 0x00070810u: goto L_070810;
    case 0x0007082Cu: goto L_07082C;
    case 0x00070878u: goto L_070878;
    case 0x00070894u: goto L_070894;
    case 0x0007089Eu: goto L_07089E;
    case 0x000708B4u: goto L_0708B4;
    case 0x000708B8u: goto L_0708B8;
    case 0x000708C2u: goto L_0708C2;
    default: break;
    }

    push_word(m, r, 0x0005u);                       /* 0x07074C move.w #$5, -(a7) */
    push_long(m, r, 0x0061C214u);                   /* 0x070750 pea.l $61c214.l */
    push_long(m, r, 0x000708F0u);                   /* 0x070756..0x07075A pea.l $708f0(pc) ; nop */
    push_long(m, r, 0x00070762u);                   /* 0x07075C jsr $6b44.l (mid-insn 0x01CE of 0x006B42) */
    r->pc = 0x00006B44u;
    return 0;

L_070762:
    r->a[7] += 10u;                                 /* 0x070762 lea.l $a(a7), a7 */
    r->d[7] = set_word(r->d[7], 0u);                /* 0x070766 clr.w d7 */

L_070768:
    r->pc = 0x00070768u;                            /* 0x070768 trap #$5 */
    return 0;

L_07076A:
    r->d[6] = set_word(r->d[6], 0u);                /* 0x07076A clr.w d6 */

    push_long(m, r, 0x00070770u);                   /* 0x07076C bsr.w $708c4 */
    if ((rc = Pb_0708C4(m, r)) < 0) return rc;
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x070770 move.w d2, -(a7) */
    push_long(m, r, 0x0061C418u);                   /* 0x070772 pea.l $61c418.l */
    push_long(m, r, 0x000708FFu);                   /* 0x070778..0x07077C pea.l $708ff(pc) ; nop */
    push_long(m, r, 0x00070784u);                   /* 0x07077E jsr $6b44.l (mid-insn 0x01CE of 0x006B42) */
    r->pc = 0x00006B44u;
    return 0;

L_070784:
    r->a[7] += 10u;                                 /* 0x070784 lea.l $a(a7), a7 */
    push_long(m, r, 0x0007078Cu);                   /* 0x070788 bsr.w $708c4 */
    if ((rc = Pb_0708C4(m, r)) < 0) return rc;
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x07078C move.w d2, -(a7) */
    push_long(m, r, 0x0061C518u);                   /* 0x07078E pea.l $61c518.l */
    push_long(m, r, 0x0007090Cu);                   /* 0x070794..0x070798 pea.l $7090c(pc) ; nop */
    push_long(m, r, 0x000707A0u);                   /* 0x07079A jsr $6b44.l (mid-insn 0x01CE of 0x006B42) */
    r->pc = 0x00006B44u;
    return 0;

L_0707A0:
    r->a[7] += 10u;                                 /* 0x0707A0 lea.l $a(a7), a7 */
    push_long(m, r, 0x000707A8u);                   /* 0x0707A4 bsr.w $708c4 */
    if ((rc = Pb_0708C4(m, r)) < 0) return rc;
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0707A8 move.w d2, -(a7) */
    push_long(m, r, 0x0061C618u);                   /* 0x0707AA pea.l $61c618.l */
    push_long(m, r, 0x00070919u);                   /* 0x0707B0..0x0707B4 pea.l $70919(pc) ; nop */
    push_long(m, r, 0x000707BCu);                   /* 0x0707B6 jsr $6b44.l (mid-insn 0x01CE of 0x006B42) */
    r->pc = 0x00006B44u;
    return 0;

L_0707BC:
    r->a[7] += 10u;                                 /* 0x0707BC lea.l $a(a7), a7 */
    push_long(m, r, 0x000707C4u);                   /* 0x0707C0 bsr.w $708c4 */
    if ((rc = Pb_0708C4(m, r)) < 0) return rc;
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0707C4 move.w d2, -(a7) */
    push_long(m, r, 0x0061C718u);                   /* 0x0707C6 pea.l $61c718.l */
    push_long(m, r, 0x00070926u);                   /* 0x0707CC..0x0707D0 pea.l $70926(pc) ; nop */
    push_long(m, r, 0x000707D8u);                   /* 0x0707D2 jsr $6b44.l (mid-insn 0x01CE of 0x006B42) */
    r->pc = 0x00006B44u;
    return 0;

L_0707D8:
    r->a[7] += 10u;                                 /* 0x0707D8 lea.l $a(a7), a7 */
    push_long(m, r, 0x000707E0u);                   /* 0x0707DC bsr.w $708c4 */
    if ((rc = Pb_0708C4(m, r)) < 0) return rc;
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0707E0 move.w d2, -(a7) */
    push_long(m, r, 0x0061C818u);                   /* 0x0707E2 pea.l $61c818.l */
    push_long(m, r, 0x00070933u);                   /* 0x0707E8..0x0707EC pea.l $70933(pc) ; nop */
    push_long(m, r, 0x000707F4u);                   /* 0x0707EE jsr $6b44.l (mid-insn 0x01CE of 0x006B42) */
    r->pc = 0x00006B44u;
    return 0;

L_0707F4:
    r->a[7] += 10u;                                 /* 0x0707F4 lea.l $a(a7), a7 */
    push_long(m, r, 0x000707FCu);                   /* 0x0707F8 bsr.w $708c4 */
    if ((rc = Pb_0708C4(m, r)) < 0) return rc;
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0707FC move.w d2, -(a7) */
    push_long(m, r, 0x0061C918u);                   /* 0x0707FE pea.l $61c918.l */
    push_long(m, r, 0x00070940u);                   /* 0x070804..0x070808 pea.l $70940(pc) ; nop */
    push_long(m, r, 0x00070810u);                   /* 0x07080A jsr $6b44.l (mid-insn 0x01CE of 0x006B42) */
    r->pc = 0x00006B44u;
    return 0;

L_070810:
    r->a[7] += 10u;                                 /* 0x070810 lea.l $a(a7), a7 */
    push_long(m, r, 0x00070818u);                   /* 0x070814 bsr.w $708c4 */
    if ((rc = Pb_0708C4(m, r)) < 0) return rc;
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x070818 move.w d2, -(a7) */
    push_long(m, r, 0x0061CA18u);                   /* 0x07081A pea.l $61ca18.l */
    push_long(m, r, 0x0007094Du);                   /* 0x070820..0x070824 pea.l $7094d(pc) ; nop */
    push_long(m, r, 0x0007082Cu);                   /* 0x070826 jsr $6b44.l (mid-insn 0x01CE of 0x006B42) */
    r->pc = 0x00006B44u;
    return 0;

L_07082C:
    r->a[7] += 10u;                                 /* 0x07082C lea.l $a(a7), a7 */
    d2b = rd8(m, a5 - 0x7F47u);                     /* 0x070830 move.b -$7f47(a5), d2 */
    d2b |= rd8(m, a5 - 0x7F43u);                    /* 0x070834 or.b -$7f43(a5), d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint32_t)d2b;

    d7w = (uint16_t)r->d[7];
    if ((d2b & 0x02u) != 0u) {                      /* 0x070838..0x07083C btst.b #$1, d2 ; beq.b $70840 */
        d7w = (uint16_t)(d7w + 1u);                 /* 0x07083E addq.w #$1, d7 */
    }
    if ((d2b & 0x01u) != 0u) {                      /* 0x070840..0x070844 btst.b #$0, d2 ; beq.b $7084a */
        d7w = (uint16_t)(d7w + 0xFFFFu);            /* 0x070846 addi.w #$ffff, d7 */
    }
    if ((int16_t)d7w < 0) {                         /* 0x07084A..0x07084C tst.w d7 ; bge.b $70852 */
        d7w = 6u;                                   /* 0x07084E move.w #$6, d7 */
    }
    if ((int16_t)d7w >= 7) {                        /* 0x070852..0x070856 cmpi.w #$7, d7 ; blt.b $7085c */
        d7w = 0u;                                   /* 0x070858 move.w #$0, d7 */
    }
    r->d[7] = set_word(r->d[7], d7w);

    if ((d2b & 0x10u) == 0u) {                      /* 0x07085C..0x070860 btst.b #$4, d2 ; bne.b $70866 */
        goto L_070768;                              /* 0x070862 bra.w $70768 */
    }
    if (d7w == 6u) {                                /* 0x070866..0x07086A cmpi.w #$6, d7 ; beq.w $708bc */
        goto L_0708BC;
    }

    d2w = (uint16_t)(d7w << 2);                     /* 0x07086E..0x070870 move.w d7, d2 ; lsl.w #$2, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x00070878u);                   /* 0x070872 jsr $6ef0.l (mid-insn 0x000A of 0x006EEE) */
    r->pc = 0x00006EF0u;
    return 0;

L_070878:
    d2w = (uint16_t)r->d[2];
    r->a[2] = 0x000108D8u;                          /* 0x070878 movea.l #$108d8, a2 */
    r->d[2] = rd32(m, r->a[2] + (uint32_t)(int32_t)(int16_t)d2w); /* 0x07087E move.l (a2, d2.w), d2 */
    if (r->d[2] == 0u) {                            /* 0x070882 beq.b $708b8 */
        goto L_0708B8;
    }
    r->a[2] = r->d[2];                              /* 0x070884 movea.l d2, a2 */
    push_long(m, r, 0x0000000Du);                   /* 0x070886 move.l #$d, -(a7) */
    r->sr &= ~0x000Fu;                              /* move.l #imm,-(a7) clears N,Z,V,C */
    push_long(m, r, r->a[2]);                       /* 0x07088C pea.l (a2) */
    push_word(m, r, 0x0084u);                       /* 0x07088E trap #$1 (vec 33 -> 0x001006) */
    push_long(m, r, 0x00070890u);
    push_word(m, r, r->sr);
    if ((rc = Pb_001006(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x070890 addq.l #$8, a7 */

L_070892:
    r->pc = 0x00070892u;                            /* 0x070892 trap #$5 */
    return 0;

L_070894:
    push_long(m, r, 0x0007089Au);                   /* 0x070894 jsr $a2f4c.l */
    if ((rc = Pb_0A2F4C(m, r)) < 0) return rc;

    saved_pc = r->pc;
    push_long(m, r, 0x0007089Eu);                   /* 0x07089A bsr.w $7058c */
    if ((rc = Pb_07058C(m, r)) < 0) return rc;
    if (r->pc != saved_pc) {
        return 0;
    }

L_07089E:
    if ((rd8(m, a5 - 0x7F48u) & 0x80u) != 0u) {     /* 0x07089E..0x0708A4 btst.b #$7, -$7f48(a5) ; bne.b $70892 */
        goto L_070892;
    }

    push_long(m, r, 0x00003FFEu);                   /* 0x0708A6 move.l #$3ffe, -(a7) */
    r->sr &= ~0x000Fu;                              /* move.l #imm,-(a7) clears N,Z,V,C */
    trap2_07074C(m, r, 0x000708AEu);                /* 0x0708AC trap #$2 */
    r->a[7] += 4u;                                  /* 0x0708AE addq.l #$4, a7 */

    saved_pc = r->pc;
    push_long(m, r, 0x000708B4u);                   /* 0x0708B0 jsr $4f34.w */
    if ((rc = Pb_004F34(m, r)) < 0) return rc;
    if (r->pc != saved_pc) {
        return 0;
    }

L_0708B4:
    push_long(m, r, 0x000708B8u);                   /* 0x0708B4 jsr $6ef0.w (mid-insn 0x000A of 0x006EEE) */
    r->pc = 0x00006EF0u;
    return 0;

L_0708B8:
    goto L_070768;                                  /* 0x0708B8 bra.w $70768 */

L_0708BC:
    push_long(m, r, 0x000708C2u);                   /* 0x0708BC jsr $6ef0.l (mid-insn 0x000A of 0x006EEE) */
    r->pc = 0x00006EF0u;
    return 0;

L_0708C2:
    r->pc = rd32(m, r->a[7]);                       /* 0x0708C2 rts */
    r->a[7] += 4u;
    return 0;
}
