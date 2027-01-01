/* ROM 0x07048C: test-mode memory edit/display task loop (0x07048C falls inside 0x07048A pea.l $1096c.l of task starting at 0x0703F8; dead code captured segment-by-segment). */
#include "pb_auto.h"

/* helper 0x000F9E: TRAP #2 handler (clear task bits in A5-0x29B8 matching mask at SP+8). */
static void trap2_07048C(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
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

int Pb_07048C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved_pc;
    uint16_t d0w;
    int rc;

    switch (r->pc) {
    case 0x0007040Cu: goto L_07040C;
    case 0x00070482u: goto L_070482;
    case 0x000704AAu: goto L_0704AA;
    case 0x000704B0u: goto L_0704B0;
    case 0x000704B6u: goto L_0704B6;
    case 0x000704B8u: goto L_0704B8;
    case 0x000704BEu: goto L_0704BE;
    case 0x000704C2u: goto L_0704C2;
    case 0x000704C8u: goto L_0704C8;
    case 0x000704CAu: goto L_0704CA;
    case 0x000704D2u: goto L_0704D2;
    case 0x000704D8u: goto L_0704D8;
    case 0x000704DEu: goto L_0704DE;
    case 0x000704F6u: goto L_0704F6;
    case 0x000704FAu: goto L_0704FA;
    case 0x00070524u: goto L_070524;
    case 0x00070538u: goto L_070538;
    case 0x0007053Cu: goto L_07053C;
    case 0x00070542u: goto L_070542;
    case 0x00070544u: goto L_070544;
    case 0x00070548u: goto L_070548;
    case 0x0007054Eu: goto L_07054E;
    case 0x0007056Cu: goto L_07056C;
    case 0x00070570u: goto L_070570;
    default: goto L_0703F8;
    }

L_0703F8:
    push_long(m, r, 0x000703FEu);                   /* 0x0703F8 jsr $6f1c.l (mid-insn of 0x006F1A) */
    r->pc = 0x00006F1Cu;
    return 0;

    push_long(m, r, 0x00070404u);                   /* 0x0703FE jsr $67c0.l (mid-insn of 0x0067BE) */
    r->pc = 0x000067C0u;
    return 0;

    if (r->d[0] != 0u) {                            /* 0x070404..0x070406 tst.l d0 ; bne.w $706fa */
        push_long(m, r, 0x00070700u);               /* 0x0706FA jsr $d2e.l (mid-insn of 0x000D2A) */
        r->pc = 0x00000D2Eu;
        return 0;
    }
    r->pc = 0x0007040Au;                            /* 0x07040A trap #$5 */
    return 0;

L_07040C:
    push_long(m, r, 0x00070412u);                   /* 0x07040C jsr $170cbc.l (ROM data table) */
    r->pc = 0x00170CBCu;
    return 0;

    push_word(m, r, 0x0008u);                       /* 0x070412 move.w #$8, -(a7) */
    push_long(m, r, 0x0061C79Cu);                   /* 0x070416 pea.l $61c79c.l */
    push_long(m, r, 0x0007095Cu);                   /* 0x07041C..0x070420 pea.l $7095c(pc) ; nop */
    push_long(m, r, 0x00070428u);                   /* 0x070422 jsr $6b44.l (mid-insn of 0x006B42) */
    r->pc = 0x00006B44u;
    return 0;

    r->a[7] += 10u;                                 /* 0x070428 lea.l $a(a7), a7 */
    push_long(m, r, 0x000000B4u);                   /* 0x07042C move.l #$b4, -(a7) */
    push_word(m, r, 0x0090u);                       /* 0x070432 trap #$4 */
    push_long(m, r, 0x00070434u);
    push_word(m, r, r->sr);
    if ((rc = Pb_0010C0(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x070434 addq.l #$4, a7 */

    push_word(m, r, 0x0000u);                       /* 0x070436 move.w #$0, -(a7) */
    push_long(m, r, 0x00070440u);                   /* 0x07043A jsr $2ff8.l */
    if ((rc = Pb_002FF8(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x070440 lea.l $2(a7), a7 */

    push_word(m, r, 0x01DCu);                       /* 0x070444 move.w #$1dc, -(a7) */
    push_long(m, r, 0x0007044Eu);                   /* 0x070448 jsr $2ff8.l */
    if ((rc = Pb_002FF8(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x07044E lea.l $2(a7), a7 */

    push_long(m, r, 0x000000B4u);                   /* 0x070452 move.l #$b4, -(a7) */
    push_word(m, r, 0x0090u);                       /* 0x070458 trap #$4 */
    push_long(m, r, 0x0007045Au);
    push_word(m, r, r->sr);
    if ((rc = Pb_0010C0(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x07045A addq.l #$4, a7 */

    push_word(m, r, 0x01DDu);                       /* 0x07045C move.w #$1dd, -(a7) */
    push_long(m, r, 0x00070466u);                   /* 0x070460 jsr $2ff8.l */
    if ((rc = Pb_002FF8(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x070466 lea.l $2(a7), a7 */

    r->d[0] = 0u;                                   /* 0x07046A moveq #$0, d0 */
    /* 0x07046C movec d0, cacr */
    d0w = rd16(m, a5 - 0x7F2Cu);                    /* 0x070470 move.w -$7f2c(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, d0w);                           /* 0x070474 move.w d0, -(a7) */
    push_word(m, r, d0w);                           /* 0x070476 move.w d0, -(a7) */
    push_word(m, r, d0w);                           /* 0x070478 move.w d0, -(a7) */
    push_word(m, r, d0w);                           /* 0x07047A move.w d0, -(a7) */
    push_long(m, r, 0x00070482u);                   /* 0x07047C jsr $3362.l (ROM data table) */
    r->pc = 0x00003362u;
    return 0;

L_070482:
    r->a[7] += 8u;                                  /* 0x070482 addq.w #$8, a7 */
    push_long(m, r, 0x0000000Fu);                   /* 0x070484 move.l #$f, -(a7) */
    r->sr &= ~0x000Fu;                              /* move.l #imm,-(a7) clears N,Z,V,C */
    push_long(m, r, 0x0001096Cu);                   /* 0x07048A pea.l $1096c.l (0x07048C is operand word 0001 096C) */
    push_word(m, r, 0x0084u);                       /* 0x070490 trap #$1 */
    push_long(m, r, 0x00070492u);
    push_word(m, r, r->sr);
    if ((rc = Pb_001006(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x070492 addq.l #$8, a7 */

    push_long(m, r, 0x0000000Eu);                   /* 0x070494 move.l #$e, -(a7) */
    r->sr &= ~0x000Fu;                              /* move.l #imm,-(a7) clears N,Z,V,C */
    push_long(m, r, 0x000051FCu);                   /* 0x07049A pea.l $51fc.l */
    push_word(m, r, 0x0084u);                       /* 0x0704A0 trap #$1 */
    push_long(m, r, 0x000704A2u);
    push_word(m, r, r->sr);
    if ((rc = Pb_001006(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x0704A2 addq.l #$8, a7 */

    push_long(m, r, 0x000704AAu);                   /* 0x0704A4 jsr $6f1c.l (mid-insn at $6f1c) */
    r->pc = 0x00006F1Cu;
    return 0;

L_0704AA:
    push_long(m, r, 0x000704B0u);                   /* 0x0704AA jsr $a513a.l (ROM data table) */
    r->pc = 0x000A513Au;
    return 0;

L_0704B0:
    push_long(m, r, 0x000704B6u);                   /* 0x0704B0 jsr $6f1c.l (mid-insn at $6f1c) */
    r->pc = 0x00006F1Cu;
    return 0;

L_0704B6:
    {
        uint32_t sp = r->a[7];                      /* 0x0704B6 trap #$5 -> 0x001108 */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x000704B8u);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }

L_0704B8:
    push_long(m, r, 0x000704BEu);                   /* 0x0704B8 jsr $6ef0.l (mid-insn at $6ef0) */
    r->pc = 0x00006EF0u;
    return 0;

L_0704BE:
    push_long(m, r, 0x000704C2u);                   /* 0x0704BE bsr.w $7074c */
    return Pb_07074C(m, r);

L_0704C2:
    push_long(m, r, 0x000704C8u);                   /* 0x0704C2 jsr $6f1c.l (mid-insn at $6f1c) */
    r->pc = 0x00006F1Cu;
    return 0;

L_0704C8:
    {
        uint32_t sp = r->a[7];                      /* 0x0704C8 trap #$5 -> 0x001108 */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x000704CAu);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }

L_0704CA:
    wr32(m, a5 - 0x7854u, 0u);                      /* 0x0704CA clr.l -$7854(a5) */
    saved_pc = r->pc;
    push_long(m, r, 0x000704D2u);                   /* 0x0704CE jsr $4f34.w */
    if ((rc = Pb_004F34(m, r)) < 0) return rc;
    if (r->pc != saved_pc) return 0;

L_0704D2:
    push_long(m, r, 0x000704D8u);                   /* 0x0704D2 jsr $132948.l (ROM data table) */
    r->pc = 0x00132948u;
    return 0;

L_0704D8:
    push_long(m, r, 0x000704DEu);                   /* 0x0704D8 jsr $6ef0.l (mid-insn at $6ef0) */
    r->pc = 0x00006EF0u;
    return 0;

L_0704DE:
    push_long(m, r, 0x00000001u);                   /* 0x0704DE move.l #$1, -(a7) */
    r->sr &= ~0x000Fu;                              /* move.l #imm,-(a7) clears N,Z,V,C */
    push_long(m, r, 0x000A5104u);                   /* 0x0704E4 pea.l $a5104.l */
    push_word(m, r, 0x0084u);                       /* 0x0704EA trap #$1 */
    push_long(m, r, 0x000704ECu);
    push_word(m, r, r->sr);
    if ((rc = Pb_001006(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x0704EC addq.l #$8, a7 */

    wr8(m, a5 - 0x7EB0u, rd8(m, a5 - 0x7F31u));     /* 0x0704EE move.b -$7f31(a5), -$7eb0(a5) */

L_0704F4:
    r->pc = 0x000704F4u;                            /* 0x0704F4 trap #$5 */
    return 0;

L_0704F6:
    saved_pc = r->pc;
    push_long(m, r, 0x000704FAu);                   /* 0x0704F6 bsr.w $7058c */
    if ((rc = Pb_07058C(m, r)) < 0) return rc;
    if (r->pc != saved_pc) return 0;

L_0704FA:
    push_long(m, r, 0x00070500u);                   /* 0x0704FA jsr $a2f4c.l */
    if ((rc = Pb_0A2F4C(m, r)) < 0) return rc;

    if (rd8(m, a5 - 0x7F2Du) == 0u) {               /* 0x070500..0x070504 tst.b -$7f2d(a5) ; beq.w $7051e */
        push_long(m, r, 0x00070524u);               /* 0x07051E jsr $acc.l (mid-insn at $acc) */
        r->pc = 0x00000ACCu;
        return 0;

    L_070524:
        if ((int8_t)r->d[0] < 0) {                  /* 0x070524..0x070526 tst.b d0 ; blt.b $704f4 */
            goto L_0704F4;
        }
    } else {
        if ((rd8(m, a5 - 0x7F47u) & 0x80u) == 0u && /* 0x070508..0x07050E btst #$7, -$7f47(a5) ; bne.w $70528 */
            (rd8(m, a5 - 0x7F43u) & 0x80u) == 0u) { /* 0x070512..0x070518 btst #$7, -$7f43(a5) ; bne.w $70528 */
            goto L_0704F4;                            /* 0x07051C bra.b $704f4 */
        }
    }

    push_long(m, r, 0x00003FFEu);                   /* 0x070528 move.l #$3ffe, -(a7) */
    r->sr &= ~0x000Fu;                              /* move.l #imm,-(a7) clears N,Z,V,C */
    trap2_07048C(m, r, 0x00070530u);                /* 0x07052E trap #$2 */
    r->a[7] += 4u;                                  /* 0x070530 addq.l #$4, a7 */

    push_long(m, r, 0x00070538u);                   /* 0x070532 jsr $32be.l (ROM zero/data) */
    r->pc = 0x000032BEu;
    return 0;

L_070538:
    saved_pc = r->pc;
    push_long(m, r, 0x0007053Cu);                   /* 0x070538 jsr $4f34.w */
    if ((rc = Pb_004F34(m, r)) < 0) return rc;
    if (r->pc != saved_pc) return 0;

L_07053C:
    push_long(m, r, 0x00070542u);                   /* 0x07053C jsr $132948.l (ROM data table) */
    r->pc = 0x00132948u;
    return 0;

L_070542:
    {
        uint32_t sp = r->a[7];                      /* 0x070542 trap #$5 -> 0x001108 */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x00070544u);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }

L_070544:
    push_long(m, r, 0x00070548u);                   /* 0x070544 jsr $6ef0.w (mid-insn at $6ef0) */
    r->pc = 0x00006EF0u;
    return 0;

L_070548:
    push_long(m, r, 0x0007054Eu);                   /* 0x070548 jsr $d2e.l (mid-insn at $d2e) */
    r->pc = 0x00000D2Eu;
    return 0;

L_07054E:
    wr8(m, a5 - 0x7854u, rd8(m, a5 - 0x7854u) | 1u); /* 0x07054E bset.b #$0, -$7854(a5) */
    push_long(m, r, 0x00000001u);                   /* 0x070554 move.l #$1, -(a7) */
    r->sr &= ~0x000Fu;                              /* move.l #imm,-(a7) clears N,Z,V,C */
    push_long(m, r, 0x000A3F58u);                   /* 0x07055A pea.l $a3f58.l */
    push_word(m, r, 0x0084u);                       /* 0x070560 trap #$1 */
    push_long(m, r, 0x00070562u);
    push_word(m, r, r->sr);
    if ((rc = Pb_001006(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x070562 addq.l #$8, a7 */

    wr8(m, a5 - 0x7EB0u, 0u);                       /* 0x070564 move.b #$0, -$7eb0(a5) */

L_07056A:
    r->pc = 0x0007056Au;                            /* 0x07056A trap #$5 */
    return 0;

L_07056C:
    saved_pc = r->pc;
    push_long(m, r, 0x00070570u);                   /* 0x07056C bsr.w $7058c */
    if ((rc = Pb_07058C(m, r)) < 0) return rc;
    if (r->pc != saved_pc) return 0;

L_070570:
    push_long(m, r, 0x00070576u);                   /* 0x070570 jsr $a2f4c.l */
    if ((rc = Pb_0A2F4C(m, r)) < 0) return rc;

    if ((rd8(m, a5 - 0x7854u) & 4u) == 0u) {        /* 0x070576..0x07057C btst #$2, -$7854(a5) ; beq.b $7056a */
        goto L_07056A;
    }

    push_long(m, r, 0x00003FFEu);                   /* 0x07057E move.l #$3ffe, -(a7) */
    r->sr &= ~0x000Fu;                              /* move.l #imm,-(a7) clears N,Z,V,C */
    trap2_07048C(m, r, 0x00070586u);                /* 0x070584 trap #$2 */
    r->a[7] += 4u;                                  /* 0x070586 addq.l #$4, a7 */
    goto L_0704C2;                                  /* 0x070588 bra.w $704c2 */
}
