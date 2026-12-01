/* ROM 0x0C2776: platform hit-test for the object at A4.  Build a probe point
 * from the object's fields (w(A4+0xE2) plus a PC-relative word from the table
 * at 0x0C2770 indexed by w(A4+0x4E), then w(A4+0xA0)/w(A4+0xA4) offsets, with
 * d3 clamped up to w(A4+0xE0)) and check the three points (y-1, y, y+2) with
 * the map probe 0x0BD546:
 *
 *   0C2776  d2 = w($E2,A4) ; d3 = w($4E,A4) ; d3 = tbl_pc[d3.w]
 *   0C2782  d2 += d3 ; if (w($6A,A4)) d2 -= 2*d3
 *   0C278E  d3 = max(w($DC,A4), w($E0,A4)) + w($A4,A4) - 1
 *   0C279C  d2 += w($A0,A4)
 *   0C27AC/0C27B8/0C27CE  jsr $BD546 with (d2,d3-1), (d2,d3), (d2,d3+2)
 *   any probe whose Z is clear -> D0 = 0xFFFF (miss)
 *   0C27DC  all three hit -> D0 = 0
 */
#include "ea_auto.h"

/* CMP2.W (ea),Dn: the signed bounds pair sits at ea (lower) and ea+2 (upper).
 * C is set when Dn is outside the inclusive [lower, upper] window; the ROM
 * branches on bcs (out) / bcc (in). */
static int cmp2_w_out(int16_t v, int16_t lo, int16_t hi)
{
    return (v < lo) || (v > hi);
}

/* 0x0BD516: convert (D0.w, D1.w) into a grid probe.  D0 = (D0 - w(A5+0x998))
 * >> 2 must stay below w(A5+0x99C), D1 = (D1 - w(A5+0x99A)) >> 1 below
 * w(A5+0x99E); outside either range it returns 0 with Z set.  Inside, it
 * indexes the word map at long(A5+0x994) by D1.w*2, adds that signed word to
 * the base and leaves 0xFFFF in D0.w when the map byte's bit {0:1} (bit 7) is
 * set, else 0.  Returns 1 when Z is set (D0.w zero), 0 when it is clear. */
static int s_bd516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)));
    uint32_t d1, a0;
    uint16_t w;

    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2)); /* 0x0BD51A asr.w #2 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {       /* 0x0BD51C cmp.w ; bcc */
        r->d[0] = 0u;                                  /* 0x0BD542 moveq #$0,d0 */
        r->a[7] += 4u;                                 /* 0x0BD544 rts */
        return 1;
    }

    d1 = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)));
    d1 = set_word(d1, (uint16_t)((int16_t)(uint16_t)d1 >> 1)); /* 0x0BD526 asr.w #1 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {       /* 0x0BD528 cmp.w ; bcc */
        r->d[0] = 0u;
        r->a[7] += 4u;                                 /* 0x0BD542/0x0BD544 rts */
        return 1;
    }

    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;     /* 0x0BD52E ext.l d0 */
    a0 = rd32(m, a5 + 0x0994u);                        /* 0x0BD530 movea.l $994(a5),a0 */
    /* 0x0BD534 adda.w (a0,d1.w*2),a0: the word at base + D1.w*2 is a signed
     * row offset and is ADDED to the base (a0 becomes the row start). */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 2));
    /* 0x0BD538 bftst (a0){D0:1}: the extension word 0x0801 has Do=1, so the
     * bit offset is the long in D0 (the tile column, ext.l'd above), counted
     * MSB-first from the byte at a0 + D0/8; width 1.  Z=1 when the bit is 0.
     * (The captured columns are 0x27, so this is *a0+4 bit 7 here; a0 itself
     * is the row base and is not advanced.) */
    {   int32_t off = (int32_t)d0;
        uint32_t ea = a0 + (uint32_t)(off / 8);
        int32_t bit = off % 8;
        if (bit < 0) { bit += 8; ea -= 1u; }
        w = (uint16_t)(int16_t)(int8_t)(((rd8(m, ea) & (uint8_t)(0x80u >> bit)) != 0u)
                                       ? 0xFF : 0x00); /* sne.b + ext.w */
    }

    r->d[0] = (d0 & 0xFFFF0000u) | w;                  /* 0x0BD53C/0x0BD53E */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                     /* 0x0BD540 rts */
    return (uint16_t)w == 0u;                          /* Z from 0x0BD53E */
}

/* 0x0BD546: probe the grid for (D0.w, D1.w).  When 0x0BD516 leaves Z clear the
 * primitive returns at once (0x0BD550 bne -> rts).  Otherwise walk the D2 =
 * word list at 0x41B81C of records (A0): the outer box +0x34/+0x36 (X) with
 * +0x3C/+0x3E (Y) selects result 1, and when the long at +0x24 is non-zero the
 * inner box +0x24/+0x26 (X) with +0x2C/+0x2E (Y) selects result 2.  No match in
 * any record gives 0.  Returns -1 for the early rts, else 0, 1 or 2; the
 * caller only looks at Z, which is cleared exactly when the result is not 0. */
static int s_bd546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d2, a1, a0;
    int16_t d0w, d1w;
    int z;

    r->a[7] = sp - 4u;                                 /* 0x0BD546 movem.w d0-d1,-(a7) */
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);
    push_long(m, r, 0x0BD54Cu);                        /* 0x0BD54A bsr.b $bd516 */
    z = s_bd516(m, r);

    /* 0x0BD54C movem.w (a7)+,d0-d1: memory -> register sign-extends the word. */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    if (!z) {                                          /* 0x0BD550 bne.b $bd59c */
        r->a[7] += 4u;                                 /* 0x0BD59C rts */
        return -1;
    }

    if ((int16_t)rd16(m, 0x41B818u) < 0) {             /* 0x0BD552 tst.w / bmi */
        r->d[0] = 0u;                                  /* 0x0BD59A moveq #$0,d0 */
        r->a[7] += 4u;
        return 0;
    }

    r->a[7] -= 8u;                                     /* 0x0BD55A movem.l d2/a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    d2 = set_word(r->d[2], rd16(m, 0x41B818u));        /* 0x0BD55E move.w $41b818.l,d2 */
    r->d[2] = d2;
    a1 = 0x0041B81Cu;                                  /* 0x0BD564 lea.l $41b81c.l,a1 */

    for (;;) {
        a0 = rd32(m, a1);                              /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        r->a[0] = a0;
        r->a[1] = a1;
        d0w = (int16_t)(uint16_t)r->d[0];
        d1w = (int16_t)(uint16_t)r->d[1];

        /* 0x0BD56C cmp2.w $34(a0),d0 ; bcs.b $bd57c */
        if (!cmp2_w_out(d0w, (int16_t)rd16(m, a0 + 0x34u), (int16_t)rd16(m, a0 + 0x36u))) {
            /* 0x0BD574 cmp2.w $3c(a0),d1 ; bcc.b $bd5a6 */
            if (!cmp2_w_out(d1w, (int16_t)rd16(m, a0 + 0x3Cu), (int16_t)rd16(m, a0 + 0x3Eu)))
                goto ret1;
        }
        if (rd32(m, a0 + 0x24u) == 0u)                 /* 0x0BD57C tst.l $24(a0) ; beq */
            goto next;
        /* 0x0BD582 cmp2.w $24(a0),d0 ; bcs.b $bd592 */
        if (cmp2_w_out(d0w, (int16_t)rd16(m, a0 + 0x24u), (int16_t)rd16(m, a0 + 0x26u)))
            goto next;
        /* 0x0BD58A cmp2.w $2c(a0),d1 ; bcc.b $bd59e */
        if (!cmp2_w_out(d1w, (int16_t)rd16(m, a0 + 0x2Cu), (int16_t)rd16(m, a0 + 0x2Eu)))
            goto ret2;
    next:
        /* 0x0BD592 dbra d2,$bd56a */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 - 1u);
        r->d[2] = d2;
        if ((uint16_t)d2 == 0xFFFFu)
            break;
    }

    r->d[2] = rd32(m, r->a[7] + 0u);                   /* 0x0BD596 movem.l (a7)+,d2/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 0u;                                      /* 0x0BD59A moveq #$0,d0 */
    r->a[7] += 4u;                                     /* 0x0BD59C rts */
    return 0;

ret1:
    r->d[2] = rd32(m, r->a[7] + 0u);                   /* 0x0BD5A6 movem.l (a7)+,d2/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 1u;                                      /* 0x0BD5AA moveq #$1,d0 */
    r->a[7] += 4u;                                     /* 0x0BD5AC rts */
    return 1;

ret2:
    r->d[2] = rd32(m, r->a[7] + 0u);                   /* 0x0BD59E movem.l (a7)+,d2/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 2u;                                      /* 0x0BD5A2 moveq #$2,d0 */
    r->a[7] += 4u;                                     /* 0x0BD5A4 rts */
    return 2;
}

int Ea_0C2776(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int res;

    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x00E2u)); /* 0x0C2776 move.w $e2(a4),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x004Eu)); /* 0x0C277A move.w $4e(a4),d3 */

    /* 0x0C277E move.w $c2770(pc,d3.w),d3 - brief extension word 0x32F0 is
     * D3.w*2 with scale 2 and signed disp -16 from the extension word at
     * 0x0C2780, so the table base is 0x0C2770 (words 0x000A,0x0006,0x000A). */
    {
        int32_t idx = (int16_t)(uint16_t)r->d[3];
        uint32_t addr = 0x0C2770u + (uint32_t)(idx * 2);
        r->d[3] = set_word(r->d[3], rd16(m, addr));
    }

    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x0C2782 add.w d3,d2 */
    if (rd16(m, a4 + 0x006Au) != 0u) {                 /* 0x0C2784 tst.w $6a(a4) ; beq */
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[3])); /* 0x0C278A */
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[3])); /* 0x0C278C */
    }

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x00DCu)); /* 0x0C278E move.w $dc(a4),d3 */
    /* 0x0C2792 cmp.w $e0(a4),d3 ; bge.b $c279c (signed) */
    if ((int16_t)(uint16_t)r->d[3] < (int16_t)rd16(m, a4 + 0x00E0u))
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x00E0u)); /* 0x0C2798 move.w $e0(a4),d3 */

    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a4 + 0x00A0u))); /* 0x0C279C */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, a4 + 0x00A4u))); /* 0x0C27A0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - 1u)); /* 0x0C27A4 subq.w #1,d3 */

    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);    /* 0x0C27A6 move.w d3,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);    /* 0x0C27A8 move.w d2,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u)); /* 0x0C27AA subq.w #1,d1 */

    push_long(m, r, 0x0C27B2u);                        /* 0x0C27AC jsr $bd546.l */
    res = s_bd546(m, r);
    if (res != 0) {                                    /* 0x0C27B2 bne.b $c27c4 */
        r->d[0] = 0xFFFFFFFFu;                         /* 0x0C27C4 moveq #$ff,d0 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0008u);
        r->a[7] += 4u;                                 /* 0x0C27C6 rts */
        return 0;
    }

    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);    /* 0x0C27B4 move.w d3,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);    /* 0x0C27B6 move.w d2,d0 */
    push_long(m, r, 0x0C27BEu);                        /* 0x0C27B8 jsr $bd546.l */
    res = s_bd546(m, r);
    if (res != 0) {                                    /* 0x0C27BE beq.b $c27c8 */
        r->d[0] = 0xFFFFFFFFu;                         /* 0x0C27C0 moveq #$ff,d0 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0008u);
        r->a[7] += 4u;                                 /* 0x0C27C2 rts */
        return 0;
    }

    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);    /* 0x0C27C8 move.w d3,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);    /* 0x0C27CA move.w d2,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 2u)); /* 0x0C27CC addq.w #2,d1 */
    push_long(m, r, 0x0C27D4u);                        /* 0x0C27CE jsr $bd546.l */
    res = s_bd546(m, r);
    if (res != 0) {                                    /* 0x0C27D4 beq.w $c27dc */
        r->d[0] = 0xFFFFFFFFu;                         /* 0x0C27D8 moveq #$ff,d0 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0008u);
        r->a[7] += 4u;                                 /* 0x0C27DA rts */
        return 0;
    }

    r->d[0] = 0u;                                      /* 0x0C27DC moveq #$0,d0 */
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
    r->a[7] += 4u;                                     /* 0x0C27DE rts */
    return 0;
}
