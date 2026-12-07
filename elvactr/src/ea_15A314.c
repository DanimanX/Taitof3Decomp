/* ROM 0x15A314: cell-stepping helper for a stage actor (A0 = record, A4 =
 * global object table). It probes the 2x1 pixel plane (0x0BD516) at the
 * actor's current cell, returns early (clearing the +0x20 word) when the cell
 * is solid, then integrates the +0x18/+0x1C velocities into the +2/+6
 * coordinates and drags them back onto the strip table row / column borders
 * through 0x0BD5B6/0x0BD5D8 (going up) or 0x0BD620/0x0BD642 (going down).
 * When both residual speeds are at most 6 it hands the actor to the
 * controller refresh 0x0A66EC (0x15A452). */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* Low word of a data register: .w operations leave the upper half alone. */
static uint16_t w_of(uint32_t v)
{
    return (uint16_t)v;
}

/* cmp2.w (addr),Dn: signed bounds {lo.w at addr, hi.w at addr+2}; 1 = inside. */
static int in_bounds(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr);
    int16_t hi = (int16_t)rd16(m, addr + 2u);
    return (int16_t)v >= lo && (int16_t)v <= hi;
}

/* 0x0BD516: 2x1 pixel-plane probe. D0.W = x, D1.W = y; D0.W becomes 0xFFFF
 * when the bit at (x,y) is set, else 0. A0 = the plane pointer. */
static void s_bd516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) - rd16(m, a5 + 0x0998u)));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)w_of(r->d[0]) >> 2)); /* 0x0BD51A asr.w */
    if (w_of(r->d[0]) >= rd16(m, a5 + 0x099Cu))          /* 0x0BD51C bcc.b $bd542 */
        goto L_BD542;
    r->d[1] = set_word(r->d[1], (uint16_t)(w_of(r->d[1]) - rd16(m, a5 + 0x099Au)));
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)w_of(r->d[1]) >> 1)); /* 0x0BD526 asr.w */
    if (w_of(r->d[1]) >= rd16(m, a5 + 0x099Eu))          /* 0x0BD528 bcc.b $bd542 */
        goto L_BD542;
    {
        /* 0x0BD52E ext.l d0 ; 0x0BD530 movea.l $994(a5),a0 ;
         * 0x0BD534 adda.w (a0,d1.w*2),a0 */
        uint32_t a0 = rd32(m, a5 + 0x0994u);

        r->d[0] = (uint32_t)(int32_t)(int16_t)w_of(r->d[0]);
        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0
              + (uint32_t)(int32_t)(int16_t)w_of(r->d[1]) * 2u);
        r->a[0] = a0;
        /* 0x0BD538 bftst (a0){0:1} ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)((EA_MAP_BIT(m, a0, r->d[0])) ? 0xFFFFu : 0x0000u));
    }
    r->a[7] += 4u;                                       /* 0x0BD540 rts */
    return;

L_BD542:
    r->d[0] = 0u;                                        /* 0x0BD542 moveq #$0,d0 */
    r->a[7] += 4u;                                       /* 0x0BD544 rts */
}

/* 0x0BD5F8: descend the strip table in A0 with the D0.W row index, stepping
 * forward while the record key is above D1.W (blt loop). Leaves D0.W = the row
 * key and A0 = the row record. */
static void bd_walk_below(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint16_t d0w = (uint16_t)(0u - rd16(m, a0 + (uint32_t)(int32_t)(int16_t)w_of(r->d[0]) * 2u));

    r->d[0] = set_word(r->d[0], d0w);                    /* 0x0BD5F8 move.w ; neg.w */
    /* 0x0BD5FE adda.w -$2(a0,d0.w),a0 ; 0x0BD602 subq.w #$4,a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0
          + (uint32_t)(int32_t)(int16_t)d0w * 2u - 2u);
    a0 -= 4u;
    do {                                                 /* 0x0BD604 addq.w #$4,a0 */
        a0 += 4u;
    } while ((int16_t)w_of(r->d[1]) < (int16_t)rd16(m, a0)); /* 0x0BD606 blt.b */
    r->d[0] = set_word(r->d[0], rd16(m, a0));            /* 0x0BD60A move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);       /* 0x0BD60C adda.w (a0),a0 */
    r->a[0] = a0;
}

/* 0x0BD662: the same walk with the "position above" (bgt) loop. */
static void bd_walk_above(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint16_t d0w = (uint16_t)(0u - rd16(m, a0 + (uint32_t)(int32_t)(int16_t)w_of(r->d[0]) * 2u));

    r->d[0] = set_word(r->d[0], d0w);                    /* 0x0BD662 move.w ; neg.w */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0
          + (uint32_t)(int32_t)(int16_t)d0w * 2u - 2u);  /* 0x0BD668 */
    a0 -= 4u;                                            /* 0x0BD66C subq.w #$4,a0 */
    do {                                                 /* 0x0BD66E addq.w #$4,a0 */
        a0 += 4u;
    } while ((int16_t)w_of(r->d[1]) > (int16_t)rd16(m, a0)); /* 0x0BD670 bgt.b */
    r->d[0] = set_word(r->d[0], rd16(m, a0));            /* 0x0BD674 move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);       /* 0x0BD676 adda.w (a0),a0 */
    r->a[0] = a0;
}

/* 0x0BD60E / 0x0BD678: pop the saved D2 word and return from the probe. */
static void bd_exit_pop(const f3mem_t *m, f3regs_t *r)
{
    r->d[2] = (r->d[2] & 0xFFFF0000u) | w_of(rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;                                       /* rts */
}

/* 0x0BD5B6: strip table A5+0x98C, D0.W = depth index, D1.W = position. */
static void s_bd5b6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_word(m, r, w_of(r->d[2]));                      /* 0x0BD5B6 move.w d2,-(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) - rd16(m, a5 + 0x099Au)));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)w_of(r->d[0]) >> 1));
    if (w_of(r->d[0]) >= rd16(m, a5 + 0x099Eu))          /* 0x0BD5BE bcc.b $bd612 */
        goto L_BD612;
    r->d[2] = set_word(r->d[2], w_of(r->d[1]));          /* 0x0BD5C4 move.w d1,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(w_of(r->d[2]) - rd16(m, a5 + 0x0998u)));
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)w_of(r->d[2]) >> 2));
    if (w_of(r->d[2]) >= rd16(m, a5 + 0x099Cu))          /* 0x0BD5CC bcc.b $bd612 */
        goto L_BD612;
    bd_walk_below(m, r, rd32(m, a5 + 0x098Cu));          /* 0x0BD5D2 movea.l $98c(a5),a0 */
    bd_exit_pop(m, r);                                   /* 0x0BD60E */
    return;

L_BD612:
    r->d[0] = set_word(r->d[0], 0x8000u);                /* 0x0BD612 move.w #$8000,d0 */
    r->a[0] = 0x000BD5AEu;                               /* 0x0BD616 movea.l #$bd5ae,a0 */
    bd_exit_pop(m, r);                                   /* 0x0BD60E */
}

/* 0x0BD5D8: the swapped probe against strip table A5+0x984. */
static void s_bd5d8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_word(m, r, w_of(r->d[2]));                      /* 0x0BD5D8 move.w d2,-(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) - rd16(m, a5 + 0x0998u)));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)w_of(r->d[0]) >> 2));
    if (w_of(r->d[0]) >= rd16(m, a5 + 0x099Cu))
        goto L_BD612;
    r->d[2] = set_word(r->d[2], w_of(r->d[1]));          /* 0x0BD5E6 move.w d1,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(w_of(r->d[2]) - rd16(m, a5 + 0x099Au)));
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)w_of(r->d[2]) >> 1));
    if (w_of(r->d[2]) >= rd16(m, a5 + 0x099Eu))
        goto L_BD612;
    bd_walk_below(m, r, rd32(m, a5 + 0x0984u));          /* 0x0BD5F4 movea.l $984(a5),a0 */
    bd_exit_pop(m, r);                                   /* 0x0BD60E */
    return;

L_BD612:
    r->d[0] = set_word(r->d[0], 0x8000u);                /* 0x0BD612 move.w #$8000,d0 */
    r->a[0] = 0x000BD5AEu;                               /* 0x0BD616 */
    bd_exit_pop(m, r);                                   /* 0x0BD60E */
}

/* 0x0BD620: strip table A5+0x990, "keep going while above" walk; a miss
 * returns the key 0x7FFF. */
static void s_bd620(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_word(m, r, w_of(r->d[2]));                      /* 0x0BD620 move.w d2,-(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) - rd16(m, a5 + 0x099Au)));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)w_of(r->d[0]) >> 1));
    if (w_of(r->d[0]) >= rd16(m, a5 + 0x099Eu))          /* 0x0BD628 bcc.b $bd67c */
        goto L_BD67C;
    r->d[2] = set_word(r->d[2], w_of(r->d[1]));          /* 0x0BD62E move.w d1,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(w_of(r->d[2]) - rd16(m, a5 + 0x0998u)));
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)w_of(r->d[2]) >> 2));
    if (w_of(r->d[2]) >= rd16(m, a5 + 0x099Cu))          /* 0x0BD636 bcc.b $bd67c */
        goto L_BD67C;
    bd_walk_above(m, r, rd32(m, a5 + 0x0990u));          /* 0x0BD63C movea.l $990(a5),a0 */
    bd_exit_pop(m, r);                                   /* 0x0BD678 */
    return;

L_BD67C:
    r->d[0] = set_word(r->d[0], 0x7FFFu);                /* 0x0BD67C move.w #$7fff,d0 */
    r->a[0] = 0x000BD5AEu;                               /* 0x0BD680 */
    bd_exit_pop(m, r);                                   /* 0x0BD678 */
}

/* 0x0BD642: the swapped probe against strip table A5+0x988. */
static void s_bd642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_word(m, r, w_of(r->d[2]));                      /* 0x0BD642 move.w d2,-(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) - rd16(m, a5 + 0x0998u)));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)w_of(r->d[0]) >> 2));
    if (w_of(r->d[0]) >= rd16(m, a5 + 0x099Cu))
        goto L_BD67C;
    r->d[2] = set_word(r->d[2], w_of(r->d[1]));          /* 0x0BD650 move.w d1,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(w_of(r->d[2]) - rd16(m, a5 + 0x099Au)));
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)w_of(r->d[2]) >> 1));
    if (w_of(r->d[2]) >= rd16(m, a5 + 0x099Eu))
        goto L_BD67C;
    bd_walk_above(m, r, rd32(m, a5 + 0x0988u));          /* 0x0BD65E movea.l $988(a5),a0 */
    bd_exit_pop(m, r);                                   /* 0x0BD678 */
    return;

L_BD67C:
    r->d[0] = set_word(r->d[0], 0x7FFFu);                /* 0x0BD67C move.w #$7fff,d0 */
    r->a[0] = 0x000BD5AEu;                               /* 0x0BD680 */
    bd_exit_pop(m, r);                                   /* 0x0BD678 */
}

/* 0x0A67CC: hit test of one 0x18-byte controller record in A0 against the probe
 * point (D0.W, D1.W): sets the record flags at $10(A0), copies $12(A0) into
 * $1C(A2) and leaves D2.W = -1 on a hit. */
static void s_a67cc(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];

    r->d[2] = set_word(r->d[2], 0u);                     /* 0x0A67CC clr.w d2 */
    if (!in_bounds(m, a0, w_of(r->d[0])))                /* 0x0A67CE bcs.b $a6810 */
        goto L_A6810;
    if (!in_bounds(m, a0 + 0x04u, w_of(r->d[1])))        /* 0x0A67D4 bcs.b $a6810 */
        goto L_A6810;
    /* 0x0A67DC bset.b #$2 ; bclr.b #$0 ; bclr.b #$1 */
    wr8(m, a0 + 0x10u, (uint8_t)((rd8(m, a0 + 0x10u) | 0x04u) & (uint8_t)~0x03u));
    if (w_of(r->d[4]) != 0u)                             /* 0x0A67EE tst.w ; bset.b #$3 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u));
    wr8(m, a2 + 0x1Cu, rd8(m, a0 + 0x12u));              /* 0x0A67F8 move.b $12(a0),$1c(a2) */
    r->d[2] = set_word(r->d[2], 0xFFFFu);                /* 0x0A67FE move.w #$ffff,d2 */
    if (rd8(m, a2 + 0x01u) != 0u)                        /* 0x0A6802 tst.b ; bset.b #$1 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x02u));
    r->a[7] += 4u;                                       /* 0x0A680E rts */
    return;

L_A6810:
    if (!in_bounds(m, a0 + 0x08u, w_of(r->d[0])))        /* 0x0A6810 bcs.b $a6852 */
        goto L_A6852;
    if (!in_bounds(m, a0 + 0x0Cu, w_of(r->d[1])))        /* 0x0A6818 bcs.b $a6852 */
        goto L_A6852;
    /* 0x0A6820 bset.b #$2 ; bset.b #$0 ; bclr.b #$1 */
    wr8(m, a0 + 0x10u, (uint8_t)((rd8(m, a0 + 0x10u) | 0x05u) & (uint8_t)~0x02u));
    if (w_of(r->d[4]) != 0u)                             /* 0x0A6832 tst.w ; bset.b #$3 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u));
    wr8(m, a2 + 0x1Cu, rd8(m, a0 + 0x12u));              /* 0x0A683C */
    r->d[2] = set_word(r->d[2], 0xFFFFu);                /* 0x0A6842 */
    if (rd8(m, a2 + 0x01u) != 0u)                        /* 0x0A6846 tst.b ; bset.b #$1 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x02u));
L_A6852:
    r->a[7] += 4u;                                       /* 0x0A6852 rts */
}

/* 0x0A6746: walk the 96 controller records at -0x1568(A5) (0x18 bytes each) and
 * probe them with 0x0A67CC, skipping the object in D3; the first hit (D2.W < 0)
 * latches the probe point into $14/$16(A0) and returns. */
static void s_a6746(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[5] - 0x1568u;                         /* 0x0A6746 lea.l -$1568(a5),a0 */
    r->d[7] = 0x005Fu;                                   /* 0x0A674A moveq #$5f,d7 */
    for (;;) {
        if (rd8(m, r->a[0] + 0x13u) != 0u) {             /* 0x0A674C tst.b $13(a0) */
            if (r->d[3] != r->a[0]) {                    /* 0x0A6754 cmp.l a0,d3 ; beq */
                push_long(m, r, 0x0A675Eu);              /* 0x0A675A bsr.w $a67cc */
                s_a67cc(m, r);
                if ((int16_t)w_of(r->d[2]) < 0) {        /* 0x0A675E tst.w ; blt */
                    wr16(m, r->a[0] + 0x14u, w_of(r->d[0])); /* 0x0A676C */
                    wr16(m, r->a[0] + 0x16u, w_of(r->d[1])); /* 0x0A6770 */
                    r->a[7] += 4u;                       /* 0x0A6774 rts */
                    return;
                }
            }
        }
        r->a[0] += 0x18u;                                /* 0x0A6762 lea.l $18(a0),a0 */
        r->d[7] = set_word(r->d[7], (uint16_t)(w_of(r->d[7]) - 1u)); /* 0x0A6766 dbra */
        if (w_of(r->d[7]) == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                                       /* 0x0A676A rts */
}

/* 0x0A66EC: refresh every controller record against the probe point (D0.W,
 * D1.W), skipping the object at $4(A4) (D3); D4 = the "force" flag.
 * D2/D3/D7 are saved: only D0, D1, A0 and A2 survive. */
static void s_a66ec(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0A66EC movem.l d2-d3/d7,-(a7) */
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    r->d[3] = rd32(m, r->a[4] + 0x04u);                  /* 0x0A66F0 move.l $4(a4),d3 */
    push_long(m, r, 0x0A66F8u);                          /* 0x0A66F4 bsr.w $a6746 */
    s_a6746(m, r);
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;           /* 0x0A66F8 movem.l (a7)+ */
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                       /* 0x0A66FC rts */
}

/* 0x15A452: publish the actor's vertical sign into the byte at A5+0x3795 and
 * hand its x/y (D0/D1) plus the A4+0xCC force flag (D4) to 0x0A66EC. */
static void s_15a452(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0 = 0u;

    r->a[0] = a0;                                        /* 0x15A452 movea.l a2,a0 */
    r->a[2] = a5 + 0x3794u;                              /* 0x15A454 lea.l $3794(a5),a2 */
    if ((int16_t)rd16(m, a0 + 0x18u) < 0)                /* 0x15A45A tst.w ; smi.b d0 */
        d0 = 0x00FFu;
    r->d[0] = d0;                                        /* 0x15A458 moveq #$0,d0 clears the long */
    wr8(m, a5 + 0x3795u, (uint8_t)d0);                   /* 0x15A460 move.b d0,$1(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x02u));    /* 0x15A464 move.w $2(a0),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x06u));    /* 0x15A468 move.w $6(a0),d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x00CCu)); /* 0x15A46C move.w $cc(a4),d4 */
    push_long(m, r, 0x15A476u);                          /* 0x15A470 jsr $a66ec.l */
    s_a66ec(m, r);
    r->a[7] += 4u;                                       /* 0x15A476 rts */
}

int Ea_15A314(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2;
    uint16_t d2w, d3w, d4w, d5w;

    /* 0x15A314 movem.l d5/a0/a2,-(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[5]);

    a2 = r->a[0];                                        /* 0x15A318 movea.l a0,a2 */
    r->a[2] = a2;
    d2w = rd16(m, a2 + 0x02u);                           /* 0x15A31A move.w $2(a2),d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = rd16(m, a2 + 0x06u);                           /* 0x15A31E move.w $6(a2),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[1] = set_word(r->d[1], d3w);                    /* 0x15A322 */
    r->d[0] = set_word(r->d[0], d2w);                    /* 0x15A324 */
    push_long(m, r, 0x15A32Cu);                          /* 0x15A326 jsr $bd516.l */
    s_bd516(m, r);
    if (w_of(r->d[0]) != 0u)                             /* 0x15A32C bne.w $15a446 */
        goto L_A446;

    /* 0x15A330: integrate the +0x18/+0x1C velocities into +2/+6 */
    r->d[0] = rd32(m, a2 + 0x18u);
    wr32(m, a2 + 0x02u, rd32(m, a2 + 0x02u) + r->d[0]);
    wr32(m, a2 + 0x1Cu, rd32(m, a2 + 0x1Cu) + 0x2000u);  /* 0x15A338 addi.l #$2000 */
    r->d[0] = rd32(m, a2 + 0x1Cu);
    wr32(m, a2 + 0x06u, rd32(m, a2 + 0x06u) + r->d[0]);
    d4w = rd16(m, a2 + 0x02u);                           /* 0x15A348 move.w $2(a2),d4 */
    r->d[4] = set_word(r->d[4], d4w);
    d5w = rd16(m, a2 + 0x06u);                           /* 0x15A34C move.w $6(a2),d5 */
    r->d[5] = set_word(r->d[5], d5w);
    r->d[1] = set_word(r->d[1], d5w);                    /* 0x15A350 */
    r->d[0] = set_word(r->d[0], d4w);                    /* 0x15A352 */
    push_long(m, r, 0x15A35Au);                          /* 0x15A354 jsr $bd516.l */
    s_bd516(m, r);
    if (w_of(r->d[0]) == 0u)                             /* 0x15A35A beq.w $15a434 */
        goto L_A434;
    r->d[1] = set_word(r->d[1], d3w);                    /* 0x15A35E */
    r->d[0] = set_word(r->d[0], d4w);                    /* 0x15A360 */
    push_long(m, r, 0x15A368u);                          /* 0x15A362 jsr $bd516.l */
    s_bd516(m, r);
    if (w_of(r->d[0]) == 0u)                             /* 0x15A368 beq.b $15a3ba */
        goto L_A3BA;

    /* 0x15A36A tst.l $18(a2) ; bpl.b $15a380 */
    if ((int32_t)rd32(m, a2 + 0x18u) >= 0) {
        r->d[0] = set_word(r->d[0], d3w);                /* 0x15A380 */
        r->d[1] = set_word(r->d[1], d2w);                /* 0x15A382 */
        push_long(m, r, 0x15A38Au);                      /* 0x15A384 jsr $bd620.l */
        s_bd620(m, r);
        r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) - 1u)); /* 0x15A38A subq.w #1 */
    } else {
        r->d[0] = set_word(r->d[0], d3w);                /* 0x15A370 */
        r->d[1] = set_word(r->d[1], d2w);                /* 0x15A372 */
        push_long(m, r, 0x15A37Au);                      /* 0x15A374 jsr $bd5b6.l */
        s_bd5b6(m, r);
        r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) + 1u)); /* 0x15A37A addq.w #1 */
    }
    /* 0x15A37C/0x15A38C add.w d0,d0 ; 0x15A38E swap d0 ; 0x15A390 clr.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) * 2u));
    r->d[0] = (uint32_t)w_of(r->d[0]) << 16;

    /* 0x15A392 neg.l $2(a2) ; 0x15A396 add.l d0,$2(a2) */
    wr32(m, a2 + 0x02u, 0u - rd32(m, a2 + 0x02u));
    wr32(m, a2 + 0x02u, rd32(m, a2 + 0x02u) + r->d[0]);
    /* 0x15A39A neg.l $18(a2) ; 0x15A39E..0x15A3A4 sub.l (v>>1),$18(a2) */
    wr32(m, a2 + 0x18u, 0u - rd32(m, a2 + 0x18u));
    r->d[0] = rd32(m, a2 + 0x18u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 1);         /* 0x15A3A2 asr.l #1 */
    wr32(m, a2 + 0x18u, rd32(m, a2 + 0x18u) - r->d[0]);

    r->d[1] = set_word(r->d[1], d5w);                    /* 0x15A3A8 */
    r->d[0] = set_word(r->d[0], d2w);                    /* 0x15A3AA */
    push_long(m, r, 0x15A3B2u);                          /* 0x15A3AC jsr $bd516.l */
    s_bd516(m, r);
    if (w_of(r->d[0]) == 0u)                             /* 0x15A3B2 beq.w $15a434 */
        goto L_A434;
    d4w = rd16(m, a2 + 0x02u);                           /* 0x15A3B6 move.w $2(a2),d4 */
    r->d[4] = set_word(r->d[4], d4w);

L_A3BA:
    /* 0x15A3BA tst.l $1c(a2) ; bpl.b $15a3d0 */
    if ((int32_t)rd32(m, a2 + 0x1Cu) >= 0) {
        r->d[1] = set_word(r->d[1], d3w);                /* 0x15A3D0 */
        r->d[0] = set_word(r->d[0], d4w);                /* 0x15A3D2 */
        push_long(m, r, 0x15A3DAu);                      /* 0x15A3D4 jsr $bd642.l */
        s_bd642(m, r);
        r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) - 1u)); /* 0x15A3DA subq.w #1 */
    } else {
        r->d[1] = set_word(r->d[1], d3w);                /* 0x15A3C0 */
        r->d[0] = set_word(r->d[0], d4w);                /* 0x15A3C2 */
        push_long(m, r, 0x15A3CAu);                      /* 0x15A3C4 jsr $bd5d8.l */
        s_bd5d8(m, r);
        r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) + 1u)); /* 0x15A3CA addq.w #1 */
    }
    /* 0x15A3CC/0x15A3DC add.w d0,d0 ; 0x15A3DE swap d0 ; 0x15A3E0 clr.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) * 2u));
    r->d[0] = (uint32_t)w_of(r->d[0]) << 16;

    /* 0x15A3E2 neg.l $6(a2) ; 0x15A3E6 add.l d0,$6(a2) */
    wr32(m, a2 + 0x06u, 0u - rd32(m, a2 + 0x06u));
    wr32(m, a2 + 0x06u, rd32(m, a2 + 0x06u) + r->d[0]);
    /* 0x15A3EA move.w $1c(a2),d0 ; asr.w #2 ; sub.w d0,$1c(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x1Cu));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)w_of(r->d[0]) >> 2));
    wr16(m, a2 + 0x1Cu, (uint16_t)(rd16(m, a2 + 0x1Cu) - w_of(r->d[0])));
    /* 0x15A3F4 neg.w $1c(a2) */
    wr16(m, a2 + 0x1Cu, (uint16_t)(0u - rd16(m, a2 + 0x1Cu)));
    /* 0x15A3F8 move.w $18(a2),d0 ; asr.w #2 ; sub.w d0,$1c(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x18u));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)w_of(r->d[0]) >> 2));
    wr16(m, a2 + 0x1Cu, (uint16_t)(rd16(m, a2 + 0x1Cu) - w_of(r->d[0])));

    /* 0x15A402 bftst -$785e(a5){2:2} ; bne.b $15a40e */
    if ((rd8(m, r->a[5] - 0x785Eu) & 0x30u) == 0u)
        wr32(m, a2 + 0x18u, 0u - rd32(m, a2 + 0x18u));   /* 0x15A40A neg.l $18(a2) */

    /* 0x15A40E: both residual speeds at most 6 -> hand off */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x18u));
    if ((int16_t)w_of(r->d[0]) < 0)                      /* 0x15A414 bge.b */
        r->d[0] = set_word(r->d[0], (uint16_t)(0u - w_of(r->d[0])));
    if ((int16_t)w_of(r->d[0]) > 6)                      /* 0x15A418 bgt.w $15a434 */
        goto L_A434;
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x1Cu));    /* 0x15A420 */
    if ((int16_t)w_of(r->d[0]) < 0)                      /* 0x15A426 bge.b */
        r->d[0] = set_word(r->d[0], (uint16_t)(0u - w_of(r->d[0])));
    if ((int16_t)w_of(r->d[0]) > 6)                      /* 0x15A42A bgt.w $15a434 */
        goto L_A434;
    goto L_A446;                                         /* 0x15A432 bra.b */

L_A434:
    if (rd16(m, a2 + 0x22u) != 0u)                       /* 0x15A434 tst.w $22(a2) ; bne */
        goto L_A440;
    push_long(m, r, 0x15A440u);                          /* 0x15A43C bsr.w $15a452 */
    s_15a452(m, r);

L_A440:
    /* 0x15A440 movem.l (a7)+,d5/a0/a2 ; 0x15A444 rts */
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;

L_A446:
    wr16(m, a2 + 0x20u, 0u);                             /* 0x15A446 move.w #$0,$20(a2) */
    goto L_A440;
}
