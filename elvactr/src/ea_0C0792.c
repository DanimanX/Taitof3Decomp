/* ROM 0x0C0792: probe two collision points of the object at A4 against the
 * stage solidity map (0x0BD546); if the first probe misses, rts. On a hit
 * check the "blocked ahead" bit in [0x0AE(A4)]+0x0C: either stop the object
 * (state 0) or advance it along its vector and re-arm (state 0xFFFF). */
#include "ea_auto.h"

/* 0x0BD516: solidity-map bit test for pixel probe (D0.w, D1.w).
 *   0BD516  sub.w A5+0x998,D0 ; asr.w #2,D0 ; cmp.w A5+0x99C,D0 ; bcc out
 *   0BD522  sub.w A5+0x99A,D1 ; asr.w #1,D1 ; cmp.w A5+0x99E,D1 ; bcc out
 *   0BD52E  ext.l D0 ; A0 = A5+0x994 ; adda.w (A0,D1.w*2),A0
 *   0BD538  bftst (A0){D0:1}           ; ext word 0x0801: DOFF (bit 11) set,
 *                                      ; offset = D0 (x cell), width 1; bits
 *                                      ; count from the MSB of the byte at A0
 *   0BD53C  sne.b D0 ; ext.w D0                       (0xFFFF / 0 when solid)
 *   0BD542  moveq #0,D0 ; rts                         (out of map)
 * Returns non-zero (Z clear) when the cell bit is set. Leaves A0 at the row
 * cell; D0.w ends 0xFFFF/0, D1.w the shifted row index. */
static int bd516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t x = (uint16_t)r->d[0];
    uint16_t y = (uint16_t)r->d[1];
    uint16_t off;
    int solid;

    x = (uint16_t)(x - rd16(m, a5 + 0x0998u));        /* 0x0BD516 sub.w */
    x = (uint16_t)((int16_t)x >> 2);                  /* 0x0BD51A asr.w #2 */
    if (x >= rd16(m, a5 + 0x099Cu)) {                 /* 0x0BD51C cmp/bcc */
        r->d[0] = 0;                                  /* 0x0BD542 moveq #0 */
        r->a[7] = sp + 4u;                            /* rts */
        return 0;
    }
    y = (uint16_t)(y - rd16(m, a5 + 0x099Au));        /* 0x0BD522 sub.w */
    y = (uint16_t)((int16_t)y >> 1);                  /* 0x0BD526 asr.w #1 */
    if (y >= rd16(m, a5 + 0x099Eu)) {                 /* 0x0BD528 cmp/bcc */
        r->d[0] = 0;                                  /* 0x0BD542 moveq #0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | y;
        r->a[7] = sp + 4u;                            /* rts */
        return 0;
    }

    r->d[0] = (uint32_t)(int32_t)(int16_t)x;          /* 0x0BD52E ext.l */
    a0 = rd32(m, a5 + 0x0994u);                       /* 0x0BD530 movea.l */
    a0 += (uint32_t)(int32_t)(int16_t)                /* 0x0BD534 adda.w */
          rd16(m, a0 + (uint32_t)((int32_t)(int16_t)y * 2));
    r->a[0] = a0;
    off = x;                                          /* bit offset = D0 cell */
    solid = (rd8(m, a0 + (uint32_t)(off >> 3)) &      /* 0x0BD538 bftst (A0){D0:1} */
             (0x80u >> (off & 7u))) != 0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) |               /* 0x0BD53C sne.b */
              (solid ? 0xFFFFu : 0u);                 /* 0x0BD53E ext.w */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | y;
    r->a[7] = sp + 4u;                                /* 0x0BD540 rts */
    return solid;
}

/* cmp2.w (ea),Dn: 1 when the signed word v is outside the [lo,hi] pair. */
static int cmp2_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* 0x0BD546: does probe (D0.w, D1.w) hit a solid map cell or a stage object box?
 *   0BD546  movem.w D0-D1,-(SP) ; bsr 0x0BD516 ; movem.w (SP)+,D0-D1
 *   0BD550  bne hit            ; solid map cell
 *   0BD552  tst.w 0x41B818 ; bmi none
 *   0BD55A  movem.l D2/A1,-(SP) ; D2.w = count ; A1 = 0x41B81C
 *   0BD56A  A0 = (A1)+ ; cmp2.w 0x34(A0),D0 ; bcs next
 *   0BD574           cmp2.w 0x3C(A0),D1 ; bcc ret1
 *   0BD57C  tst.l 0x24(A0) ; beq next ; cmp2.w 0x24(A0),D0 ; bcs next
 *   0BD58A           cmp2.w 0x2C(A0),D1 ; bcc ret2
 *   0BD592  dbra D2,0x0BD56A ; movem.l (SP)+,D2/A1 ; moveq #0,D0 ; rts
 * Returns 1 (map cell or first box), 2 (second box) or 0. On 1/2 A0 = the hit
 * object; on 0 A0 = the last object tested. D0-D2 and A1 are preserved. */
static int bd546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t x = (uint16_t)r->d[0];
    uint16_t y = (uint16_t)r->d[1];
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint16_t cnt;
    int hit;

    r->a[7] = sp - 4u;                                /* 0x0BD546 movem.w D0-D1,-(SP) */
    wr16(m, sp - 4u, x);
    wr16(m, sp - 2u, y);

    push_long(m, r, 0x000BD54Cu);                     /* 0x0BD54A bsr 0x0BD516 */
    hit = bd516(m, r);

    x = rd16(m, r->a[7] + 0u);                        /* 0x0BD54C movem.w (SP)+ */
    y = rd16(m, r->a[7] + 2u);
    r->a[7] = sp;
    r->d[0] = (uint32_t)(int32_t)(int16_t)x;
    r->d[1] = (uint32_t)(int32_t)(int16_t)y;
    if (hit) {                                        /* 0x0BD550 bne 0x0BD59C */
        r->a[7] = sp + 4u;                            /* rts */
        return 1;
    }
    if ((int16_t)rd16(m, 0x41B818u) < 0) {            /* 0x0BD552 / 0x0BD558 bmi */
        r->d[0] = 0;                                  /* 0x0BD59A moveq #0 */
        r->a[7] = sp + 4u;                            /* rts */
        return 0;
    }

    r->a[7] = sp - 8u;                                /* 0x0BD55A movem.l D2/A1,-(SP) */
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[1]);
    cnt = rd16(m, 0x41B818u);                         /* 0x0BD55E move.w */
    a1 = 0x41B81Cu;                                   /* 0x0BD564 lea */

    for (;;) {
        a0 = rd32(m, a1);                             /* 0x0BD56A movea.l (A1)+,A0 */
        a1 += 4u;
        if (!cmp2_out(m, a0 + 0x0034u, x)) {          /* 0x0BD56C cmp2.w / bcs */
            if (!cmp2_out(m, a0 + 0x003Cu, y)) {      /* 0x0BD574 cmp2.w / bcc */
                r->d[2] = rd32(m, sp - 8u);           /* 0x0BD5A6 movem.l (SP)+ */
                r->a[1] = rd32(m, sp - 4u);
                r->a[0] = a0;
                r->d[0] = 1;                          /* 0x0BD5AA moveq #1 */
                r->a[7] = sp + 4u;                    /* rts */
                return 1;
            }
        }
        if (rd32(m, a0 + 0x0024u) != 0u &&            /* 0x0BD57C tst.l */
            !cmp2_out(m, a0 + 0x0024u, x) &&          /* 0x0BD582 cmp2.w / bcs */
            !cmp2_out(m, a0 + 0x002Cu, y)) {          /* 0x0BD58A cmp2.w / bcc */
            r->d[2] = rd32(m, sp - 8u);               /* 0x0BD59E movem.l (SP)+ */
            r->a[1] = rd32(m, sp - 4u);
            r->a[0] = a0;
            r->d[0] = 2;                              /* 0x0BD5A2 moveq #2 */
            r->a[7] = sp + 4u;                        /* rts */
            return 2;
        }
        cnt = (uint16_t)(cnt - 1u);                   /* 0x0BD592 dbra D2 */
        if (cnt == 0xFFFFu)
            break;
    }

    r->d[2] = rd32(m, sp - 8u);                       /* 0x0BD596 movem.l (SP)+ */
    r->a[1] = rd32(m, sp - 4u);
    r->a[0] = a0;
    r->d[0] = 0;                                      /* 0x0BD59A moveq #0 */
    r->a[7] = sp + 4u;                                /* rts */
    return 0;
}

int Ea_0C0792(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t ea;
    uint16_t v;

    wr16(m, a4 + 0x0086u, 1u);                        /* 0x0C0792 move.w #1,$86(A4) */

    /* 0x0C079E: first probe = long position at 0xA0/0xA4 plus the 0x92/0x94
     * offset, y biased by -6 (D3 = 0xFFFA). */
    r->d[3] = 0xFFFFFFFAu;                            /* 0x0C079E moveq #$FA,D3 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a4 + 0x00A0u); /* 0x0C07A0 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) |               /* 0x0C07A4 add.w $A4(A4),D3 */
              (uint16_t)(r->d[3] + rd16(m, a4 + 0x00A4u));
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x0094u); /* 0x0C07A8 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0092u); /* 0x0C07AC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |               /* 0x0C07B0 add.w D2,D0 */
              (uint16_t)(r->d[0] + r->d[2]);
    r->d[1] = (r->d[1] & 0xFFFF0000u) |               /* 0x0C07B2 add.w D3,D1 */
              (uint16_t)(r->d[1] + r->d[3]);

    push_long(m, r, 0x000C07BAu);                     /* 0x0C07B4 jsr 0x0BD546 */
    if (!bd546(m, r))
        goto rts;                                     /* 0x0C07BA beq.w 0x0C07D4 */

    /* 0x0C07BE: second probe at the 0x8E/0x90 offsets, y+2. */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x0090u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x008Eu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)(r->d[0] + r->d[2]);          /* 0x0C07C6 add.w D2,D0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint16_t)(r->d[1] + r->d[3]);          /* 0x0C07C8 add.w D3,D1 */

    push_long(m, r, 0x000C07D0u);                     /* 0x0C07CA jsr 0x0BD546 */
    if (!bd546(m, r))
        goto rts;                                     /* 0x0C07D0 bne.w 0x0C071A */

    /* 0x0C071A: "blocked ahead" flag = long at [[0x0AE(A4)]+0x0C], bit 0x400. */
    r->d[0] = rd32(m, rd32(m, a4 + 0x00AEu) + 0x0Cu);
    r->d[0] &= 0x00000400u;                           /* 0x0C0722 andi.l */
    if (r->d[0] != 0u) {
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a4 + 0x00A0u); /* 0x0C072A */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x00A4u); /* 0x0C072E */
        r->d[2] = (r->d[2] & 0xFFFF0000u) |
                  (uint16_t)(r->d[2] + rd16(m, a4 + 0x008Eu));     /* 0x0C0732 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) |
                  (uint16_t)(r->d[3] + rd16(m, a4 + 0x0090u));     /* 0x0C0736 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[3];     /* 0x0C073A */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[2];     /* 0x0C073C */
        r->d[1] = (r->d[1] & 0xFFFF0000u) |
                  (uint16_t)(r->d[1] + 2u);                        /* 0x0C073E addq.w */
        push_long(m, r, 0x000C0746u);                 /* 0x0C0740 jsr 0x0BD546 */
        if (bd546(m, r))
            goto clr;                                 /* 0x0C0746 bne 0x0C0760 */

        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a4 + 0x00A0u); /* 0x0C0748 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) |
                  (uint16_t)(r->d[2] + rd16(m, a4 + 0x0092u));     /* 0x0C074C */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[3];     /* 0x0C0750 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[2];     /* 0x0C0752 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) |
                  (uint16_t)(r->d[1] + 2u);                        /* 0x0C0754 addq.w */
        push_long(m, r, 0x000C075Cu);                 /* 0x0C0756 jsr 0x0BD546 */
        if (bd546(m, r))
            goto clr;                                 /* 0x0C075C bne 0x0C0760 */
        /* 0x0C075E beq 0x0C0766 is always taken here (D0 = 0). */
    }

    /* 0x0C0766: bftst [[0x9C(A4)]+0x20]{15:1} = bit 0 of the word there. */
    ea = rd32(m, a4 + 0x009Cu) + 0x20u;
    v = rd8(m, ea + 1u);
    if (!(v & 0x01u)) {
        r->d[0] = rd32(m, a4 + 0x00C2u);              /* 0x0C0772 move.l $C2(A4),D0 */
        wr32(m, a4 + 0x00A0u,                         /* 0x0C0776 add.l D0,$A0(A4) */
             rd32(m, a4 + 0x00A0u) + r->d[0]);
        wr32(m, a4 + 0x00C6u,                         /* 0x0C077A addi.l #0x2000,$C6(A4) */
             rd32(m, a4 + 0x00C6u) + 0x2000u);
        r->d[0] = rd32(m, a4 + 0x00C6u);              /* 0x0C0782 move.l $C6(A4),D0 */
        wr32(m, a4 + 0x00A4u,                         /* 0x0C0786 add.l D0,$A4(A4) */
             rd32(m, a4 + 0x00A4u) + r->d[0]);
    }
    wr16(m, a4 + 0x0086u, 0xFFFFu);                   /* 0x0C078A move.w #$FFFF,$86(A4) */
    goto rts;

clr:
    wr16(m, a4 + 0x0086u, 0u);                        /* 0x0C0760 clr.w $86(A4) */
rts:                                                  /* 0x0C07D4 / 0x0C0764 / 0x0C0790 */
    r->a[7] = sp + 4u;
    return 0;
}
