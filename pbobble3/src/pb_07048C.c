/* ROM 0x07048C: UNVERIFIED (no callers in unver_ok.tsv; 0x07048C falls inside 0x07048A pea.l $1096c.l of test-mode task starting at 0x0703F8; calls mid-insn 0x006F1C, 0x0067C0, 0x006B44, 0x006EF0, 0x000ACC, 0x000D2E and data 0x170CBC, 0x003362, 0x0A513A, 0x132948, 0x0032BE, and yields via trap #$5): test-mode memory edit/display task loop. */
#include "pb_auto.h"

/* helper 0x001006: TRAP #1 handler (allocate task slot and initialize task stack frame). */
static int trap1_07048C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint32_t a1 = a5 - 0x29B8u;
    uint32_t d6 = rd32(m, a1);
    uint32_t d0 = rd32(m, save_sp + 0x1Cu);
    int ok = 1;

    r->sr |= 0x0700u;
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[6]);
    wr32(m, save_sp + 4u, r->d[7]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    if (d0 == 0u) {
        ok = 0;
        while ((uint16_t)d0 < 0x0010u) {
            if ((d6 & (1u << (d0 & 31u))) == 0u) {
                ok = 1;
                break;
            }
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));
        }
    } else if ((uint16_t)d0 >= 0x0010u) {
        uint16_t cnt = 0x000Fu;
        ok = 0;
        for (;;) {
            if ((d6 & (1u << (cnt & 31u))) == 0u) {
                d0 = (uint32_t)cnt;
                ok = 1;
                break;
            }
            if (cnt == 0u) {
                break;
            }
            cnt--;
        }
    }

    if (ok) {
        uint16_t d7w = (uint16_t)d0;
        uint32_t bit = 1u << (d7w & 31u);
        if ((d6 & bit) != 0u) {
            d0 = 0u;
        } else {
            uint32_t a0 = a5 - 0x292Cu;
            uint32_t tstack;

            d6 |= bit;
            wr32(m, a1, d6);
            d7w = (uint16_t)(d7w + d7w);
            if (d7w < 0x0020u) {
                wr16(m, a0 + (uint32_t)(int32_t)(int16_t)d7w, 0xFFFFu);
            }
            d7w = (uint16_t)(d7w + d7w);
            d6 = (uint32_t)rd16(m, a5 - 0x29BAu) << 16;
            wr32(m, a1 + 0x0Cu + (uint32_t)(int32_t)(int16_t)d7w, d6);

            tstack = rd32(m, 0x000014F2u + (uint32_t)(int32_t)(int16_t)d7w);
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x20u));
            tstack -= 4u; wr32(m, tstack, 0x00000FD8u);
            tstack -= 2u; wr16(m, tstack, 0u);
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x18u));
            tstack -= 2u; wr16(m, tstack, 0x2000u);
            tstack -= 20u;
            wr32(m, tstack + 0u, r->a[2]);
            wr32(m, tstack + 4u, r->a[3]);
            wr32(m, tstack + 8u, r->a[4]);
            wr32(m, tstack + 12u, r->a[5]);
            wr32(m, tstack + 16u, r->a[6]);
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x0Cu));
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x08u));
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x04u));
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x00u));
            tstack -= 24u;
            wr32(m, tstack + 0u, d0);
            wr32(m, tstack + 4u, r->d[1]);
            wr32(m, tstack + 8u, r->d[2]);
            wr32(m, tstack + 12u, r->d[3]);
            wr32(m, tstack + 16u, r->d[4]);
            wr32(m, tstack + 20u, r->d[5]);

            a0 = a5 - 0x29FCu;
            wr32(m, a0 + (uint32_t)(int32_t)(int16_t)d7w, tstack);
        }
    } else {
        d0 = 0u;
    }

    r->d[0] = d0;
    r->d[6] = rd32(m, save_sp + 0u);
    r->d[7] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->sr = rd16(m, sp);
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}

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

/* helper 0x0705BA: print test-mode status text to VRAM 0x61CE3C/0x61CE4A via mid-instruction 0x006B44/0x006B6E. */
static int sub_0705BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7F2Du) != 0u) {              /* 0x0705BA..0x0705BE tst.b -$7f2d(a5) ; bne.w $7063c */
        r->d[0] = set_word(r->d[0], 0x0002u);       /* 0x07063C..0x070640 move.w #$8, d0 ; move.w #$2, d0 */
        push_word(m, r, 0x0002u);                   /* 0x070644 move.w d0, -(a7) */
        push_long(m, r, 0x0061CE3Cu);               /* 0x070646 pea.l $61ce3c.l */
        push_long(m, r, 0x0007065Eu);               /* 0x07064C..0x070650 pea.l $7065e(pc) ; nop */
        push_long(m, r, 0x00070658u);               /* 0x070652 jsr $6b44.l (mid-insn of 0x006B42) */
        r->pc = 0x00006B44u;
        return 0;
    }
    if (rd16(m, a5 - 0x7850u) == 0u) {              /* 0x0705C2..0x0705C6 tst.w -$7850(a5) ; bne.b $70604 */
        push_word(m, r, 0x0008u);                   /* 0x0705C8 move.w #$8, -(a7) */
        push_long(m, r, 0x0061CE3Cu);               /* 0x0705CC pea.l $61ce3c.l */
        push_long(m, r, 0x00070668u);               /* 0x0705D2..0x0705D6 pea.l $70668(pc) ; nop */
        push_long(m, r, 0x000705DEu);               /* 0x0705D8 jsr $6b44.l (mid-insn of 0x006B42) */
        r->pc = 0x00006B44u;
        return 0;
    }
    push_word(m, r, 0x0008u);                       /* 0x070604 move.w #$8, -(a7) */
    push_long(m, r, 0x0061CE3Cu);                   /* 0x070608 pea.l $61ce3c.l */
    push_long(m, r, 0x00070679u);                   /* 0x07060E..0x070612 pea.l $70679(pc) ; nop */
    push_long(m, r, 0x0007061Au);                   /* 0x070614 jsr $6b44.l (mid-insn of 0x006B42) */
    r->pc = 0x00006B44u;
    return 0;
}

/* helper 0x07058C: update test-mode display (0x0706E8, 0x0705BA, Pb_070680, 0x006BF8). */
static int sub_07058C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    /* 0x07058C bsr.w $706e8 */
    if ((rd8(m, a5 - 0x7F4Fu) & 0x18u) != 0u) {
        push_long(m, r, 0x00070590u);
        push_long(m, r, 0x00070700u);               /* 0x0706FA jsr $d2e.l (mid-insn of 0x000D2A) */
        r->pc = 0x00000D2Eu;
        return 0;
    }

    push_long(m, r, 0x00070594u);                   /* 0x070590 bsr.w $705ba */
    rc = sub_0705BA(m, r);
    if (rc == 0 && r->pc == 0x00006B44u) {
        return 0;
    }

    push_long(m, r, 0x00070598u);                   /* 0x070594 bsr.w $70684 */
    {
        uint32_t ca0 = r->a[0];
        uint32_t ca1 = r->a[1] - 2u;
        uint32_t tbl;
        uint16_t cnt;
        wr16(m, ca1, (uint16_t)(rd16(m, ca1) | 0xE020u)); /* 0x070686 ori.w #$e020, -(a1) */
        tbl = 0x000706A8u + (uint32_t)((rd16(m, a5 - 0x7EBEu) & 1u) << 5); /* 0x07068A..0x07069A */
        for (cnt = 7u; ; cnt--) {                   /* 0x07069C..0x0706A2 */
            wr32(m, ca0, rd32(m, tbl));
            tbl += 4u;
            ca0 += 4u;
            if (cnt == 0u) break;
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0000FFFFu;
        r->a[0] = ca0;
        r->a[1] = tbl;
        r->a[7] += 4u;                              /* 0x0706A6 rts */
    }

    r->d[0] = (uint32_t)rd16(m, a5 - 0x7EBAu);      /* 0x070598..0x07059A moveq #0, d0 ; move.w -$7eba(a5), d0 */
    push_word(m, r, 0x0005u);                       /* 0x07059E move.w #$5, -(a7) */
    push_long(m, r, 0x0061CE12u);                   /* 0x0705A2 pea.l $61ce12.l */
    push_word(m, r, 0x0003u);                       /* 0x0705A8 move.w #$3, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x0705AC move.l d0, -(a7) */
    push_long(m, r, 0x000705B4u);                   /* 0x0705AE jsr $6bf8.l (mid-routine of 0x006BDC) */
    r->pc = 0x00006BF8u;
    return 0;
}

/* helper 0x07074C: test task menu screen (calls mid-insn 0x006B44). */
static int sub_07074C(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x0005u);                       /* 0x07074C move.w #$5, -(a7) */
    push_long(m, r, 0x0061C214u);                   /* 0x070750 pea.l $61c214.l */
    push_long(m, r, 0x000708F0u);                   /* 0x070756..0x07075A pea.l $708f0(pc) ; nop */
    push_long(m, r, 0x00070762u);                   /* 0x07075C jsr $6b44.l (mid-insn of 0x006B42) */
    r->pc = 0x00006B44u;
    return 0;
}

int Pb_07048C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    int rc;

    switch (r->pc) {
    case 0x0007040Cu: goto L_07040C;
    case 0x000704B8u: goto L_0704B8;
    case 0x000704CAu: goto L_0704CA;
    case 0x000704F6u: goto L_0704F6;
    case 0x00070544u: goto L_070544;
    case 0x0007056Cu: goto L_07056C;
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

    r->a[7] += 8u;                                  /* 0x070482 addq.w #$8, a7 */
    push_long(m, r, 0x0000000Fu);                   /* 0x070484 move.l #$f, -(a7) */
    push_long(m, r, 0x0001096Cu);                   /* 0x07048A pea.l $1096c.l (0x07048C is operand word 0001 096C) */
    push_word(m, r, 0x0084u);                       /* 0x070490 trap #$1 */
    push_long(m, r, 0x00070492u);
    push_word(m, r, r->sr);
    trap1_07048C(m, r);
    r->a[7] += 8u;                                  /* 0x070492 addq.l #$8, a7 */

    push_long(m, r, 0x0000000Eu);                   /* 0x070494 move.l #$e, -(a7) */
    push_long(m, r, 0x000051FCu);                   /* 0x07049A pea.l $51fc.l */
    push_word(m, r, 0x0084u);                       /* 0x0704A0 trap #$1 */
    push_long(m, r, 0x000704A2u);
    push_word(m, r, r->sr);
    trap1_07048C(m, r);
    r->a[7] += 8u;                                  /* 0x0704A2 addq.l #$8, a7 */

    push_long(m, r, 0x000704AAu);                   /* 0x0704A4 jsr $6f1c.l (mid-insn of 0x006F1A) */
    r->pc = 0x00006F1Cu;
    return 0;

    push_long(m, r, 0x000704B0u);                   /* 0x0704AA jsr $a513a.l (ROM data table) */
    r->pc = 0x000A513Au;
    return 0;

    push_long(m, r, 0x000704B6u);                   /* 0x0704B0 jsr $6f1c.l (mid-insn of 0x006F1A) */
    r->pc = 0x00006F1Cu;
    return 0;

    r->pc = 0x000704B6u;                            /* 0x0704B6 trap #$5 */
    return 0;

L_0704B8:
    push_long(m, r, 0x000704BEu);                   /* 0x0704B8 jsr $6ef0.l (mid-insn of 0x006EEE) */
    r->pc = 0x00006EF0u;
    return 0;

    push_long(m, r, 0x000704C2u);                   /* 0x0704BE bsr.w $7074c */
    sub_07074C(m, r);
    return 0;

L_0704C2:
    push_long(m, r, 0x000704C8u);                   /* 0x0704C2 jsr $6f1c.l (mid-insn of 0x006F1A) */
    r->pc = 0x00006F1Cu;
    return 0;

    r->pc = 0x000704C8u;                            /* 0x0704C8 trap #$5 */
    return 0;

L_0704CA:
    wr32(m, a5 - 0x7854u, 0u);                      /* 0x0704CA clr.l -$7854(a5) */
    push_long(m, r, 0x000704D2u);                   /* 0x0704CE jsr $4f34.w */
    if ((rc = Pb_004F34(m, r)) < 0) return rc;

    push_long(m, r, 0x000704D8u);                   /* 0x0704D2 jsr $132948.l (ROM data table) */
    r->pc = 0x00132948u;
    return 0;

    push_long(m, r, 0x000704DEu);                   /* 0x0704D8 jsr $6ef0.l (mid-insn of 0x006EEE) */
    r->pc = 0x00006EF0u;
    return 0;

    push_long(m, r, 0x00000001u);                   /* 0x0704DE move.l #$1, -(a7) */
    push_long(m, r, 0x000A5104u);                   /* 0x0704E4 pea.l $a5104.l */
    push_word(m, r, 0x0084u);                       /* 0x0704EA trap #$1 */
    push_long(m, r, 0x000704ECu);
    push_word(m, r, r->sr);
    trap1_07048C(m, r);
    r->a[7] += 8u;                                  /* 0x0704EC addq.l #$8, a7 */

    wr8(m, a5 - 0x7EB0u, rd8(m, a5 - 0x7F31u));     /* 0x0704EE move.b -$7f31(a5), -$7eb0(a5) */

L_0704F4:
    r->pc = 0x000704F4u;                            /* 0x0704F4 trap #$5 */
    return 0;

L_0704F6:
    push_long(m, r, 0x000704FAu);                   /* 0x0704F6 bsr.w $7058c */
    sub_07058C(m, r);
    return 0;

    push_long(m, r, 0x00070500u);                   /* 0x0704FA jsr $a2f4c.l */
    if ((rc = Pb_0A2F4C(m, r)) < 0) return rc;

    if (rd8(m, a5 - 0x7F2Du) == 0u) {               /* 0x070500..0x070504 tst.b -$7f2d(a5) ; beq.w $7051e */
        push_long(m, r, 0x00070524u);               /* 0x07051E jsr $acc.l (mid-insn of 0x000ACA) */
        r->pc = 0x00000ACCu;
        return 0;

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
    trap2_07048C(m, r, 0x00070530u);                /* 0x07052E trap #$2 */
    r->a[7] += 4u;                                  /* 0x070530 addq.l #$4, a7 */

    push_long(m, r, 0x00070538u);                   /* 0x070532 jsr $32be.l (ROM zero/data) */
    r->pc = 0x000032BEu;
    return 0;

    push_long(m, r, 0x0007053Cu);                   /* 0x070538 jsr $4f34.w */
    if ((rc = Pb_004F34(m, r)) < 0) return rc;

    push_long(m, r, 0x00070542u);                   /* 0x07053C jsr $132948.l (ROM data table) */
    r->pc = 0x00132948u;
    return 0;

    r->pc = 0x00070542u;                            /* 0x070542 trap #$5 */
    return 0;

L_070544:
    push_long(m, r, 0x00070548u);                   /* 0x070544 jsr $6ef0.w (mid-insn of 0x006EEE) */
    r->pc = 0x00006EF0u;
    return 0;

    push_long(m, r, 0x0007054Eu);                   /* 0x070548 jsr $d2e.l (mid-insn of 0x000D2A) */
    r->pc = 0x00000D2Eu;
    return 0;

    wr8(m, a5 - 0x7854u, rd8(m, a5 - 0x7854u) | 1u); /* 0x07054E bset.b #$0, -$7854(a5) */
    push_long(m, r, 0x00000001u);                   /* 0x070554 move.l #$1, -(a7) */
    push_long(m, r, 0x000A3F58u);                   /* 0x07055A pea.l $a3f58.l */
    push_word(m, r, 0x0084u);                       /* 0x070560 trap #$1 */
    push_long(m, r, 0x00070562u);
    push_word(m, r, r->sr);
    trap1_07048C(m, r);
    r->a[7] += 8u;                                  /* 0x070562 addq.l #$8, a7 */

    wr8(m, a5 - 0x7EB0u, 0u);                       /* 0x070564 move.b #$0, -$7eb0(a5) */

L_07056A:
    r->pc = 0x0007056Au;                            /* 0x07056A trap #$5 */
    return 0;

L_07056C:
    push_long(m, r, 0x00070570u);                   /* 0x07056C bsr.w $7058c */
    sub_07058C(m, r);
    return 0;

    push_long(m, r, 0x00070576u);                   /* 0x070570 jsr $a2f4c.l */
    if ((rc = Pb_0A2F4C(m, r)) < 0) return rc;

    if ((rd8(m, a5 - 0x7854u) & 4u) == 0u) {        /* 0x070576..0x07057C btst #$2, -$7854(a5) ; beq.b $7056a */
        goto L_07056A;
    }

    push_long(m, r, 0x00003FFEu);                   /* 0x07057E move.l #$3ffe, -(a7) */
    trap2_07048C(m, r, 0x00070586u);                /* 0x070584 trap #$2 */
    r->a[7] += 4u;                                  /* 0x070586 addq.l #$4, a7 */
    goto L_0704C2;                                  /* 0x070588 bra.w $704c2 */
}
