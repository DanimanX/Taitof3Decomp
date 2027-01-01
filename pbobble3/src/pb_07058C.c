/* ROM 0x07058C: UNVERIFIED (dead code in unver_ok.tsv, inj.py gives 0 pairs; 0x070590->0x0705BA calls mid-instruction 0x006B44, and 0x0705AE calls mid-routine 0x006BF8): update test-mode status text, copy palette/tile block, and draw value at A5-0x7EBA. */
#include "pb_auto.h"

/* helper 0x0705BA: draw test-mode status text at 0x61CE3C/0x61CE4A via mid-instruction 0x006B44/0x006B6E. */
static int sub_0705BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7F2Du) != 0u) {                   /* 0x0705BA..0x0705BE tst.b -$7f2d(a5) ; bne.w $7063c */
        r->d[0] = set_word(r->d[0], 0x0008u);           /* 0x07063C move.w #$8, d0 */
        r->d[0] = set_word(r->d[0], 0x0002u);           /* 0x070640 move.w #$2, d0 */
        push_word(m, r, 0x0002u);                       /* 0x070644 move.w d0, -(a7) */
        push_long(m, r, 0x0061CE3Cu);                   /* 0x070646 pea.l $61ce3c.l */
        push_long(m, r, 0x0007065Eu);                   /* 0x07064C..0x070650 pea.l $7065e(pc) ; nop */
        push_long(m, r, 0x00070658u);                   /* 0x070652 jsr $6b44.l (mid-insn 0x01CE of 0x006B42) */
        r->pc = 0x00006B44u;
        return 0;
        r->a[7] += 10u;                                 /* 0x070658 lea.l $a(a7), a7 */
        r->a[7] += 4u;                                  /* 0x07065C rts */
        return 0;
    }

    if (rd16(m, a5 - 0x7850u) == 0u) {                  /* 0x0705C2..0x0705C6 tst.w -$7850(a5) ; bne.b $70604 */
        uint16_t d0w;
        push_word(m, r, 0x0008u);                       /* 0x0705C8 move.w #$8, -(a7) */
        push_long(m, r, 0x0061CE3Cu);                   /* 0x0705CC pea.l $61ce3c.l */
        push_long(m, r, 0x00070668u);                   /* 0x0705D2..0x0705D6 pea.l $70668(pc) ; nop */
        push_long(m, r, 0x000705DEu);                   /* 0x0705D8 jsr $6b44.l (mid-insn 0x01CE of 0x006B42) */
        r->pc = 0x00006B44u;
        return 0;
        r->a[7] += 10u;                                 /* 0x0705DE lea.l $a(a7), a7 */
        d0w = rd16(m, a5 - 0x7F70u);                    /* 0x0705E2 move.w -$7f70(a5), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        push_word(m, r, 0x0008u);                       /* 0x0705E6 move.w #$8, -(a7) */
        push_long(m, r, 0x0061CE4Au);                   /* 0x0705EA pea.l $61ce4a.l */
        push_word(m, r, 0x0001u);                       /* 0x0705F0 move.w #$1, -(a7) */
        push_long(m, r, r->d[0]);                       /* 0x0705F4 move.l d0, -(a7) */
        push_long(m, r, 0x000705FCu);                   /* 0x0705F6 jsr $6b6e.l (mid-insn 0x01FE of 0x006B6C) */
        r->pc = 0x00006B6Eu;
        return 0;
        r->a[7] += 12u;                                 /* 0x0705FC lea.l $c(a7), a7 */
        r->a[7] += 4u;                                  /* 0x070600..0x07065C bra.w $7065c ; rts */
        return 0;
    }

    push_word(m, r, 0x0008u);                           /* 0x070604 move.w #$8, -(a7) */
    push_long(m, r, 0x0061CE3Cu);                       /* 0x070608 pea.l $61ce3c.l */
    push_long(m, r, 0x00070679u);                       /* 0x07060E..0x070612 pea.l $70679(pc) ; nop */
    push_long(m, r, 0x0007061Au);                       /* 0x070614 jsr $6b44.l (mid-insn 0x01CE of 0x006B42) */
    r->pc = 0x00006B44u;
    return 0;
    r->a[7] += 10u;                                     /* 0x07061A lea.l $a(a7), a7 */
    push_word(m, r, 0x0008u);                           /* 0x07061E move.w #$8, -(a7) */
    push_long(m, r, 0x0061CE3Cu);                       /* 0x070622 pea.l $61ce3c.l */
    push_long(m, r, 0x0007066Fu);                       /* 0x070628..0x07062C pea.l $7066f(pc) ; nop */
    push_long(m, r, 0x00070634u);                       /* 0x07062E jsr $6b44.l (mid-insn 0x01CE of 0x006B42) */
    r->pc = 0x00006B44u;
    return 0;
    r->a[7] += 10u;                                     /* 0x070634 lea.l $a(a7), a7 */
    r->a[7] += 4u;                                      /* 0x070638..0x07065C bra.w $7065c ; rts */
    return 0;
}

/* helper 0x070684 (real entry inside Pb_070680): copy 8 longs from 0x0706A8[A5-0x7EBE & 1] to 0x61E020. */
static int sub_070684(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x0061E020u;                          /* 0x070684 lea.l $61e020.l, a0 */
    uint32_t a1 = 0x000706A8u;                          /* 0x07068A..0x07068E lea.l $706a8(pc), a1 ; nop */
    uint16_t d0w = (uint16_t)((rd16(m, a5 - 0x7EBEu) & 1u) << 5); /* 0x070690..0x070698 */
    uint16_t cnt;

    a1 += (uint32_t)(int32_t)(int16_t)d0w;              /* 0x07069A adda.w d0, a1 */
    cnt = 7u;                                           /* 0x07069C move.w #$7, d0 */
    for (;;) {
        wr32(m, a0, rd32(m, a1));                       /* 0x0706A0 move.l (a1)+, (a0)+ */
        a1 += 4u;
        a0 += 4u;
        if (cnt == 0u) {                                /* 0x0706A2 dbra d0, $706a0 */
            break;
        }
        cnt--;
    }

    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                      /* 0x0706A6 rts */
    return 0;
}

int Pb_07058C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved_pc = r->pc;
    uint16_t d0w;
    int rc;

    r->pc = 0x000706E8u;
    push_long(m, r, 0x00070590u);                       /* 0x07058C bsr.w $706e8 */
    if ((rc = Pb_0706E8(m, r)) < 0) {
        return rc;
    }
    if (r->pc == 0x00000D2Eu) {
        return 0;
    }
    r->pc = saved_pc;

    push_long(m, r, 0x00070594u);                       /* 0x070590 bsr.w $705ba */
    sub_0705BA(m, r);
    return 0;

    push_long(m, r, 0x00070598u);                       /* 0x070594 bsr.w $70684 */
    sub_070684(m, r);

    d0w = rd16(m, a5 - 0x7EBAu);                        /* 0x070598..0x07059A moveq #$0, d0 ; move.w -$7eba(a5), d0 */
    r->d[0] = (uint32_t)d0w;
    push_word(m, r, 0x0005u);                           /* 0x07059E move.w #$5, -(a7) */
    push_long(m, r, 0x0061CE12u);                       /* 0x0705A2 pea.l $61ce12.l */
    push_word(m, r, 0x0003u);                           /* 0x0705A8 move.w #$3, -(a7) */
    push_long(m, r, r->d[0]);                           /* 0x0705AC move.l d0, -(a7) */
    push_long(m, r, 0x000705B4u);                       /* 0x0705AE jsr $6bf8.l (mid-routine of 0x006BDC) */
    r->pc = 0x00006BF8u;
    return 0;

    r->a[7] += 12u;                                     /* 0x0705B4 lea.l $c(a7), a7 */
    r->a[7] += 4u;                                      /* 0x0705B8 rts */
    return 0;
}
