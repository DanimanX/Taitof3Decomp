/* ROM 0x16B928: object state step that probes the floor the object stands on
 * and either climbs onto a step (handler 0x16C38A) or free-falls into the
 * 0x16C268 state. It first runs the "step up/down" probe 0x16BB88 and, if the
 * handler became 0x16C56E, returns; then the slide probe 0x16BB16 and, if the
 * handler became 0x16C38A, returns. Otherwise it divides the A4+0xCC counter by
 * (A4+0xEE & 0x3F) + 0x3C and only acts when the remainder is 0, calls the
 * ground sensor 0x5924 and branches on its D0 (-1/0/>0):
 *
 *   16B928  bsr 0x16BB88 ; if l[A4+0x1C] == 0x16C56E -> rts
 *   16B938  bsr 0x16BB16 ; if l[A4+0x1C] == 0x16C38A -> rts
 *   16B946  d0 = (w[A4+0xCC] / ((w[A4+0xEE]&0x3F)+0x3C)) remainder; if != 0 -> rts
 *   16B960  w[A4+0xCC] += 1 ; bsr 0x5924
 *   16B968  if a0 == 0 or d0 < 0 -> rts
 *   16B970  d0 == 0: l[A4+0x1C] = 0x16C268 ; l[A4+0x20] = A4+0x34 ; bsr 0x5C16
 *   16B98C  d0 > 0: copy the box longs to +0xD4.., push A3 on the +0x20 list,
 *           A3 = 0x16C38A, l[A4+0x1C] = A3, bsr 0x5C16
 *   16B9C0  rts
 */
#include "ea_auto.h"

/* Memory bit fields number from the MSB of the first byte. */
static unsigned bit1_get(const f3mem_t *m, uint32_t ea, unsigned off)
{
    return (unsigned)((rd8(m, ea + (off >> 3)) >> (7u - (off & 7u))) & 1u);
}

/* ROM 0x00005C16: refresh the sprite record and load the +0xEE timer from
 * A5-0x785E. */
static void s_5C16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];

    push_long(m, r, 0x00005C1Au);                 /* 0x005C16 jsr $1338.w */
    Ea_001338(m, r);
    wr16(m, a4 + 0xEEu, rd16(m, a5 - 0x785Eu));   /* 0x005C1A */
    r->a[7] += 4u;                                /* 0x005C20 rts */
}

/* ROM 0x00005986: D0 = ((ground(D0,D1) > w[A4+0x46]) ? 1 : 0) ^ w[A4+0xAC]. */
static void s_5986(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x0000598Au);                 /* 0x005986 jsr $471a.w */
    Ea_00471A(m, r);
    /* 0x00598A cmp.w $46(a4),d0 ; 0x00598E sgt.b d0 ; 0x005990 andi.w #$1,d0 */
    {
        uint16_t t = ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x46u))
                         ? 0x00FFu : 0x0000u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | t;
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 1u));
    }
    /* 0x005994 move.w $ac(a4),d1 ; 0x005998 eor.w d1,d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0xACu));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] ^ (uint16_t)r->d[1]));
    r->a[7] += 4u;                                /* 0x00599A rts */
}

/* ROM 0x000BD5B6: walk the odd-row tile list at l[A5+0x984], D0 = column*?,
 * D1 = row; returns D0 = the tile height word (or 0x8000 + A0 = 0xBD5AE when
 * the coordinates are off the map, or the list-walk result). D2 is preserved
 * through the stack. */
static void s_BD5B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t sp = (uint16_t)r->a[7];

    /* 0x0BD5B6 move.w d2,-(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], (uint16_t)r->d[2]);

    /* 0x0BD5B8 sub.w $99a(a5),d0 ; 0x0BD5BC asr.w #$1,d0 ;
     * 0x0BD5BE cmp.w $99e(a5),d0 ; 0x0BD5C2 bcc.b $bd612 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x99Au)));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(uint16_t)r->d[0] >> 1));
    if ((uint16_t)r->d[0] >= rd16(m, a5 + 0x99Eu))
        goto L612;
    /* 0x0BD5C4 move.w d1,d2 ; 0x0BD5C6 sub.w $998(a5),d2 ;
     * 0x0BD5CA asr.w #$2,d2 ; 0x0BD5CC cmp.w $99c(a5),d2 ;
     * 0x0BD5D0 bcc.b $bd612 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[1]);
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 + 0x998u)));
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)(uint16_t)r->d[2] >> 2));
    if ((uint16_t)r->d[2] >= rd16(m, a5 + 0x99Cu))
        goto L612;

    a0 = rd32(m, a5 + 0x98Cu);                    /* 0x0BD5D2 movea.l $98c(a5),a0 */
    /* 0x0BD5D6 bra.b $bd5f8 */
    r->a[0] = a0;
    /* 0x0BD5F8 move.w (a0,d0.w*2),d0 ; 0x0BD5FC neg.w d0 ;
     * 0x0BD5FE adda.w -$2(a0,d0.w*2),a0 ; 0x0BD602 subq.w #$4,a0 ;
     * 0x0BD604 addq.w #$4,a0 */
    r->d[0] = set_word(r->d[0],
        (uint16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 2)));
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));
    a0 = a0 - 2u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 2);
    a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    a0 -= 4u;
    a0 += 4u;

    for (;;) {
        /* 0x0BD606 cmp.w (a0),d1 ; 0x0BD608 blt.b $bd604 */
        if ((int16_t)rd16(m, a0) <= (int16_t)(uint16_t)r->d[1])
            break;
        a0 += 4u;                                 /* 0x0BD604 addq.w #$4,a0 */
    }
    /* 0x0BD60A move.w (a0)+,d0 ; 0x0BD60C adda.w (a0),a0 ;
     * 0x0BD60E move.w (a7)+,d2 ; 0x0BD610 rts */
    r->d[0] = set_word(r->d[0], rd16(m, a0));
    a0 += 2u;
    a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    r->a[0] = a0;
    r->d[2] = set_word(r->d[2] & 0xFFFF0000u, rd16(m, r->a[7]));
    r->a[7] = (uint32_t)sp + 4u;
    return;

L612:
    /* 0x0BD612 move.w #$8000,d0 ; 0x0BD616 movea.l #$bd5ae,a0 ;
     * 0x0BD61C move.w (a7)+,d2 ; 0x0BD61E rts */
    r->d[0] = set_word(r->d[0], 0x8000u);
    r->a[0] = 0x000BD5AEu;
    r->d[2] = set_word(r->d[2] & 0xFFFF0000u, rd16(m, r->a[7]));
    r->a[7] = (uint32_t)sp + 4u;
}

/* ROM 0x000BD620: the even-row twin of 0xBD5B6 (list at l[A5+0x990], the
 * failed lookup returns 0x7FFF instead of 0x8000). */
static void s_BD620(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t sp = (uint16_t)r->a[7];

    /* 0x0BD620 move.w d2,-(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], (uint16_t)r->d[2]);

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x99Au)));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(uint16_t)r->d[0] >> 1));
    if ((uint16_t)r->d[0] >= rd16(m, a5 + 0x99Eu))
        goto L67C;
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[1]);
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 + 0x998u)));
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)(uint16_t)r->d[2] >> 2));
    if ((uint16_t)r->d[2] >= rd16(m, a5 + 0x99Cu))
        goto L67C;

    a0 = rd32(m, a5 + 0x990u);                    /* 0x0BD63C movea.l $990(a5),a0 */
    r->a[0] = a0;
    /* 0x0BD662 move.w (a0,d0.w*2),d0 ; 0x0BD666 neg.w d0 ;
     * 0x0BD668 adda.w -$2(a0,d0.w*2),a0 ; 0x0BD66C subq.w #$4,a0 ;
     * 0x0BD66E addq.w #$4,a0 */
    r->d[0] = set_word(r->d[0],
        (uint16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 2)));
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));
    a0 = a0 - 2u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 2);
    a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    a0 -= 4u;
    a0 += 4u;

    for (;;) {
        /* 0x0BD670 cmp.w (a0),d1 ; 0x0BD672 bgt.b $bd66e */
        if ((int16_t)rd16(m, a0) >= (int16_t)(uint16_t)r->d[1])
            break;
        a0 += 4u;                                 /* 0x0BD66E addq.w #$4,a0 */
    }
    /* 0x0BD674 move.w (a0)+,d0 ; 0x0BD676 adda.w (a0),a0 ;
     * 0x0BD678 move.w (a7)+,d2 ; 0x0BD67A rts */
    r->d[0] = set_word(r->d[0], rd16(m, a0));
    a0 += 2u;
    a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    r->a[0] = a0;
    r->d[2] = set_word(r->d[2] & 0xFFFF0000u, rd16(m, r->a[7]));
    r->a[7] = (uint32_t)sp + 4u;
    return;

L67C:
    /* 0x0BD67C move.w #$7fff,d0 ; 0x0BD680 movea.l #$bd5ae,a0 ;
     * 0x0BD686 move.w (a7)+,d2 ; 0x0BD688 rts */
    r->d[0] = set_word(r->d[0], 0x7FFFu);
    r->a[0] = 0x000BD5AEu;
    r->d[2] = set_word(r->d[2] & 0xFFFF0000u, rd16(m, r->a[7]));
    r->a[7] = (uint32_t)sp + 4u;
}

/* ROM 0x00005924: ground sensor. D0 = -1 when the target row is too far from
 * w[A4+0x4A], 0 when the floor under the object matches, 1 when the object has
 * to step. The ROM's epilogue pops D1/D2 while the prologue pushed D0/D1, so
 * D1 ends up holding the saved D0 and D2 the saved D1 (kept as in the ROM). */
static void s_5924(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t d7 = 4u;

    r->d[7] = 4u;                                 /* 0x005924 moveq #$4,d7 */
    /* 0x005926 bra.b $592a ; 0x005928 (alternate entry: moveq #$20,d7) */
    push_long(m, r, 0x0000592Eu);                 /* 0x00592A jsr $471a.w */
    Ea_00471A(m, r);

    /* 0x00592E movem.l d0-d1,-(a7) */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    /* 0x005932 sub.w $4a(a4),d1 ; 0x005936 tst.w d1 ; 0x005938 bge.b $593c ;
     * 0x00593A neg.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a4 + 0x4Au)));
    if ((int16_t)r->d[1] < 0)
        r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));
    /* 0x00593C cmp.w d7,d1 ; 0x00593E bls.b $5944 */
    if ((uint16_t)r->d[1] > d7) {
        r->d[0] = 0xFFFFFFFFu;                    /* 0x005940 moveq #$ff,d0 */
        goto L5980;                               /* 0x005942 bra.b $5980 */
    }

    /* 0x005944 move.w d0,d2 ; 0x005946 move.w $4a(a4),d3 ;
     * 0x00594A subi.w #$10,d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);
    r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a4 + 0x4Au) - 0x10u));

    /* 0x00594E cmp.w $46(a4),d2 ; 0x005952 blt.b $5968 */
    if ((int16_t)(uint16_t)r->d[2] >= (int16_t)rd16(m, a4 + 0x46u)) {
        /* 0x005954 move.w d3,d0 ; 0x005956 move.w $46(a4),d1 ;
         * 0x00595A jsr $bd620.l */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x46u));
        push_long(m, r, 0x00005960u);
        s_BD620(m, r);
        /* 0x005960 cmp.w d2,d0 ; 0x005962 bgt.b $597c */
        if ((int16_t)(uint16_t)r->d[0] <= (int16_t)(uint16_t)r->d[2]) {
            r->d[0] = 0xFFFFFFFFu;                /* 0x005964 moveq #$ff,d0 */
            goto L5980;
        }
    } else {
        /* 0x005968 move.w d3,d0 ; 0x00596A move.w $46(a4),d1 ;
         * 0x00596E jsr $bd5b6.l */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x46u));
        push_long(m, r, 0x00005974u);
        s_BD5B6(m, r);
        /* 0x005974 cmp.w d2,d0 ; 0x005976 blt.b $597c */
        if ((int16_t)(uint16_t)r->d[0] >= (int16_t)(uint16_t)r->d[2]) {
            r->d[0] = 0xFFFFFFFFu;                /* 0x005978 moveq #$ff,d0 */
            goto L5980;
        }
    }

    /* 0x00597C bsr.w $5986 */
    push_long(m, r, 0x00005980u);
    s_5986(m, r);

L5980:
    /* 0x005980 movem.l (a7)+,d1-d2 — mask 0x0006: D1 from the saved D0 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                            /* 0x005984 rts */
}

/* ROM 0x0016BB88: "step up" probe - when the object is not already climbing
 * (bits 2/4 of +0x5E) and the ground sensor finds the partner standing on the
 * same side, one row below and within 0x40 units, switch to the step handler
 * 0x16C56E. */
static void s_16BB88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (bit1_get(m, a4 + 0x5Eu, 2u) != 0u)        /* 0x16BB88 bftst {2:1} */
        goto LFC;
    if (bit1_get(m, a4 + 0x5Eu, 4u) != 0u)        /* 0x16BB90 bftst {4:1} */
        goto LFC;

    push_long(m, r, 0x00016BB9Cu);                /* 0x16BB98 jsr $5924.w */
    s_5924(m, r);
    if (r->a[0] == 0u)                            /* 0x16BB9C tst.l a0 */
        goto LFC;
    if ((uint16_t)r->d[0] != 0u)                  /* 0x16BBA0 tst.w d0 */
        goto LFC;

    /* 0x16BBA4 move.w $6a(a0),d0 ; 0x16BBA8 move.w $ac(a4),d1 ;
     * 0x16BBAC eor.w d0,d1 ; 0x16BBAE andi.w #$1,d1 ; 0x16BBB2 bne.b $16bbfc */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x6Au));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0xACu));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] ^ (uint16_t)r->d[0]));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 1u));
    if ((uint16_t)r->d[1] != 0u)
        goto LFC;

    if (rd16(m, r->a[0] + 0x38u) != 0u)           /* 0x16BBB4 tst.w $38(a0) */
        goto LFC;
    if ((int16_t)rd16(m, r->a[0] + 0x3Au) >= 0)   /* 0x16BBBA tst.w $3a(a0) */
        goto LFC;
    if ((int16_t)rd16(m, r->a[0] + 0x32u) <= 0)   /* 0x16BBC0 tst.w $32(a0) */
        goto LFC;

    /* 0x16BBC6 tst.w $ac(a4) ; 0x16BBCA beq.b $16bbd6 */
    if (rd16(m, a4 + 0xACu) != 0u) {
        /* 0x16BBCC move.w $c2(a4),d0 ; 0x16BBD0 sub.w $46(a4),d0 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0xC2u));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x46u)));
    } else {
        /* 0x16BBD6 move.w $46(a4),d0 ; 0x16BBDA sub.w $c0(a4),d0 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0xC0u)));
    }
    /* 0x16BBDE cmpi.w #$40,d0 ; 0x16BBE2 ble.b $16bbfc */
    if ((int16_t)(uint16_t)r->d[0] <= 0x0040)
        goto LFC;

    wr32(m, a4 + 0x1Cu, 0x0016C56Eu);             /* 0x16BBE4 move.l #$16c56e */
    r->a[0] = a4 + 0x34u;                         /* 0x16BBEC lea.l $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                 /* 0x16BBF0 */
    push_long(m, r, 0x00016BBF8u);                /* 0x16BBF4 jsr $5c16.w */
    s_5C16(m, r);
    wr16(m, a4 + 0x44u, 0u);                      /* 0x16BBF8 clr.w $44(a4) */
LFC:
    r->a[7] += 4u;                                /* 0x16BBFC rts */
}

/* ROM 0x0016BB16: "slide" probe - when the object stands within 8 units of
 * the step edge, snap it to the edge (w[A4+0x46]), bookmark the box longs and
 * switch to the 0x16C38A handler. */
static void s_16BB16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0, d1;

    if (bit1_get(m, a4 + 0x5Eu, 2u) != 0u)        /* 0x16BB16 bftst {2:1} */
        goto LEND;
    if (bit1_get(m, a4 + 0x5Eu, 4u) != 0u)        /* 0x16BB1E bftst {4:1} */
        goto LEND;

    /* 0x16BB26 tst.w $ac(a4) ; 0x16BB2A beq.b $16bb3a */
    if (rd16(m, a4 + 0xACu) != 0u) {
        /* 0x16BB2C move.w $c2(a4),d0 ; 0x16BB30 move.w d0,d1 ;
         * 0x16BB32 subq.w #$8,d1 ; 0x16BB34 sub.w $46(a4),d0 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0xC2u));
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 8u));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x46u)));
    } else {
        /* 0x16BB3A move.w $c0(a4),d1 ; 0x16BB3E addq.w #$8,d1 ;
         * 0x16BB40 move.w $46(a4),d0 ; 0x16BB44 sub.w $c0(a4),d0 */
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0xC0u) + 8u));
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0xC0u)));
    }
    d0 = (uint16_t)r->d[0];
    d1 = (uint16_t)r->d[1];

    /* 0x16BB48 cmpi.w #$8,d0 ; 0x16BB4C bgt.b $16bb86 */
    if ((int16_t)d0 > (int16_t)0x0008)
        goto LEND;

    wr16(m, a4 + 0x46u, d1);                      /* 0x16BB4E move.w d1,$46(a4) */
    wr32(m, a4 + 0xD4u, rd32(m, a4 + 0x0Cu));     /* 0x16BB52 */
    wr32(m, a4 + 0xD8u, rd32(m, a4 + 0x10u));     /* 0x16BB58 */
    wr32(m, a4 + 0xDCu, rd32(m, a4 + 0x14u));     /* 0x16BB5E */
    wr32(m, a4 + 0xE0u, rd32(m, a4 + 0x18u));     /* 0x16BB64 */
    r->a[0] = rd32(m, a4 + 0x20u);                /* 0x16BB6A movea.l $20(a4),a0 */
    r->a[0] -= 4u;
    wr32(m, r->a[0], r->a[3]);                    /* 0x16BB6E move.l a3,-(a0) */
    wr32(m, a4 + 0x20u, r->a[0]);                 /* 0x16BB70 */
    r->a[3] = 0x0016C38Au;                        /* 0x16BB74 movea.l #$16c38a,a3 */
    wr32(m, a4 + 0x1Cu, r->a[3]);                 /* 0x16BB7A move.l a3,$1c(a4) */
    push_long(m, r, 0x00016BB82u);                /* 0x16BB7E jsr $5c16.w */
    s_5C16(m, r);
    wr16(m, a4 + 0x44u, 0u);                      /* 0x16BB82 clr.w $44(a4) */
LEND:
    r->a[7] += 4u;                                /* 0x16BB86 rts */
}

int Ea_16B928(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x00016B92Cu);                /* 0x16B928 bsr.w $16bb88 */
    s_16BB88(m, r);

    /* 0x16B92C cmpi.l #$16c56e,$1c(a4) ; 0x16B934 beq.w $16b9c0 */
    if (rd32(m, a4 + 0x1Cu) != 0x0016C56Eu) {
        push_long(m, r, 0x00016B93Cu);            /* 0x16B938 bsr.w $16bb16 */
        s_16BB16(m, r);
        /* 0x16B93C cmpi.l #$16c38a,$1c(a4) ; 0x16B944 beq.b $16b9c0 */
        if (rd32(m, a4 + 0x1Cu) != 0x0016C38Au) {
            /* 0x16B946 move.w $ee(a4),d1 ; 0x16B94A andi.w #$3f,d1 ;
             * 0x16B94E addi.w #$3c,d1 */
            r->d[1] = set_word(r->d[1], rd16(m, a4 + 0xEEu));
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x3Fu));
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x3Cu));
            /* 0x16B952 moveq #$0,d0 ; 0x16B954 move.w $cc(a4),d0 ;
             * 0x16B958 divu.w d1,d0 ; 0x16B95A swap d0 ;
             * 0x16B95C tst.w d0 ; 0x16B95E bne.b $16b9c0 */
            r->d[0] = 0u;
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0xCCu));
            {
                uint32_t dv = r->d[0];
                uint16_t ds = (uint16_t)r->d[1];
                if (ds != 0u && dv / ds <= 0xFFFFu) {
                    r->d[0] = ((dv % ds) << 16) | (dv / ds);
                } else if (ds == 0u) {
                    r->d[0] = dv;                 /* divide by zero: trap in ROM */
                }
            }
            r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);      /* 0x16B95A swap */
            if ((uint16_t)r->d[0] == 0u) {
                /* 0x16B960 addq.w #$1,$cc(a4) */
                wr16(m, a4 + 0xCCu, (uint16_t)(rd16(m, a4 + 0xCCu) + 1u));
                push_long(m, r, 0x00016B968u);        /* 0x16B964 jsr $5924.w */
                s_5924(m, r);
                /* 0x16B968 tst.l a0 ; 0x16B96A beq.b $16b9c0 ;
                 * 0x16B96C tst.w d0 ; 0x16B96E blt.b $16b9c0 */
                if (r->a[0] != 0u && (int16_t)(uint16_t)r->d[0] >= 0) {
                    if ((int16_t)(uint16_t)r->d[0] == 0) {
                        /* 0x16B970 move.l #$16c268,$1c(a4) ;
                         * 0x16B97A lea.l $34(a4),a0 ; 0x16B97E move.l a0,$20(a4) ;
                         * 0x16B982 jsr $5c16.w ; 0x16B986 clr.w $44(a4) */
                        wr32(m, a4 + 0x1Cu, 0x0016C268u);
                        r->a[0] = a4 + 0x34u;
                        wr32(m, a4 + 0x20u, r->a[0]);
                        push_long(m, r, 0x00016B986u);
                        s_5C16(m, r);
                        wr16(m, a4 + 0x44u, 0u);
                    } else {
                        /* 0x16B98C..0x16B9A0 copy the box longs */
                        wr32(m, a4 + 0xD4u, rd32(m, a4 + 0x0Cu));
                        wr32(m, a4 + 0xD8u, rd32(m, a4 + 0x10u));
                        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0x14u));
                        wr32(m, a4 + 0xE0u, rd32(m, a4 + 0x18u));
                        /* 0x16B9A4 movea.l $20(a4),a0 ; 0x16B9A8 move.l a3,-(a0) ;
                         * 0x16B9AA move.l a0,$20(a4) ;
                         * 0x16B9AE movea.l #$16c38a,a3 ; 0x16B9B4 move.l a3,$1c(a4) */
                        r->a[0] = rd32(m, a4 + 0x20u);
                        r->a[0] -= 4u;
                        wr32(m, r->a[0], r->a[3]);
                        wr32(m, a4 + 0x20u, r->a[0]);
                        r->a[3] = 0x0016C38Au;
                        wr32(m, a4 + 0x1Cu, r->a[3]);
                        /* 0x16B9B8 jsr $5c16.w ; 0x16B9BC clr.w $44(a4) */
                        push_long(m, r, 0x00016B9BCu);
                        s_5C16(m, r);
                        wr16(m, a4 + 0x44u, 0u);
                    }
                }
            }
        }
    }

    r->a[7] += 4u;                                /* 0x16B9C0 rts */
    return 0;
}
