/* ROM 0x0BD8A4: locate the script/row record for the point (D0.w, D1.w): pick
 * the plane table at A5+0x98C, binary-search its rows for D1.w (signed, walking
 * up in 4-byte steps), take the row id from the row head, then scan the object
 * pointers at 0x41B81C (count at 0x41B818) for the first object whose two box
 * ranges contain the point; D0.w becomes the box coordinate and A0 the box. */
#include "ea_auto.h"

/* CMP2.W: the carry flag (and so 'bcs') is set when the register value is
 * outside the unsigned range [ (EA), (EA)+2 ]. */
static int s_cmp2_w_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    uint16_t lo = rd16(m, ea);
    uint16_t hi = rd16(m, ea + 2u);
    return (v < lo) || (v > hi);
}

int Ea_0BD8A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t a0, a2;
    uint32_t a1;
    uint16_t w, cnt;

    r->a[7] = sp - 20u;                                /* 0x0BD8A4 movem.l d2-d4/a1-a2,-(a7) */
    wr32(m, r->a[7] + 0u, d2);
    wr32(m, r->a[7] + 4u, d3);
    wr32(m, r->a[7] + 8u, d4);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    d3 = 0u;                                           /* 0x0BD8A8 moveq #$0,d3 */
    d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu);          /* 0x0BD8AA move.w d0,d2 */
    d4 = (d4 & 0xFFFF0000u) | (d1 & 0xFFFFu);          /* 0x0BD8AC move.w d1,d4 */

    /* 0x0BD8AE..0x0BD8B8: (D1.w - A5+0x998) asr 2 must stay under A5+0x99C */
    d4 = (d4 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d4 - rd16(m, a5 + 0x0998u));
    d4 = (d4 & 0xFFFF0000u) |
         (uint16_t)(((int32_t)(int16_t)(uint16_t)d4) >> 2);
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Cu)) {
        /* 0x0BD896 move.w #$8000,d0 ; movea.l #$bd5ae,a0 ; bra $bd90c */
        d0 = (d0 & 0xFFFF0000u) | 0x8000u;
        a0 = 0x000BD5AEu;
        goto scan;
    }

    /* 0x0BD8BA..0x0BD8C6: (D0.w - A5+0x99A) asr 1 must stay under A5+0x99E */
    d4 = (d4 & 0xFFFF0000u) | (d0 & 0xFFFFu);          /* 0x0BD8BA move.w d0,d4 */
    d4 = (d4 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d4 - rd16(m, a5 + 0x099Au));
    d4 = (d4 & 0xFFFF0000u) |
         (uint16_t)(((int32_t)(int16_t)(uint16_t)d4) >> 1);
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Eu)) {
        d0 = (d0 & 0xFFFF0000u) | 0x8000u;             /* 0x0BD896 */
        a0 = 0x000BD5AEu;
        goto scan;
    }

    a0 = rd32(m, a5 + 0x098Cu);                        /* 0x0BD8C8 movea.l $98c(a5),a0 */

    /* 0x0BD8F6 move.w (a0,d4.w*2),d4 ; neg.w d4 ; adda.w -2(a0,d4.w),a0 */
    {
        uint32_t off = (uint32_t)(((int32_t)(int16_t)(uint16_t)d4) * 2);
        w = rd16(m, a0 + off);
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)(0u - w);
        /* the index of -2(a0,d4.w*2) is scaled by 2 (capstone drops the scale) */
        a0 = a0 + (uint32_t)(int32_t)(int16_t)
             rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4 * 2u - 2u);
    }

    /* 0x0BD900..0x0BD906: a0 -= 4 ; a0 += 4 ; while (D1.w < (A0)) a0 += 4 */
    a0 -= 4u;
    a0 += 4u;
    while ((int16_t)d1 < (int16_t)rd16(m, a0)) {       /* 0x0BD904 cmp.w (a0),d1 ; blt */
        a0 += 4u;                                      /* 0x0BD902 addq.w #$4,a0 */
    }

    w = rd16(m, a0);                                   /* 0x0BD908 move.w (a0)+,d0 */
    d0 = (d0 & 0xFFFF0000u) | w;
    a0 += 2u;
    a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x0BD90A adda.w (a0),a0 */

scan:
    a2 = 0x0041B81Cu;                                  /* 0x0BD90C lea.l $41b81c.l,a2 */
    /* 0x0BD912 tst.w d3 ; bne $bd96a -- d3 is zero on this entry, so the
     * 0x0BD96A half of the loop (the 0x0BD8CE entry) is unreachable here. */

    cnt = rd16(m, 0x0041B818u);                        /* 0x0BD916 move.w $41b818.l,d3 */
    if ((int16_t)cnt >= 0) {                           /* 0x0BD91C bmi $bd9b6 */
        d3 = (d3 & 0xFFFF0000u) | cnt;
        for (;;) {
            a1 = rd32(m, a2);                          /* 0x0BD920 movea.l (a2)+,a1 */
            a2 += 4u;
            if (rd32(m, a1 + 0x0024u) != 0u) {         /* 0x0BD922 tst.l $24(a1) ; beq */
                if (!s_cmp2_w_out(m, a1 + 0x002Cu, (uint16_t)d2) &&  /* 0x0BD928 */
                    (int16_t)d0 < (int16_t)rd16(m, a1 + 0x0026u) &&  /* 0x0BD930 bge */
                    (int16_t)d1 >= (int16_t)rd16(m, a1 + 0x0026u)) { /* 0x0BD934 blt */
                    d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x0026u); /* 0x0BD93C */
                    a0 = a1 + 0x002Cu;                      /* 0x0BD940 lea.l $2c(a1),a0 */
                }
            }
            if (!s_cmp2_w_out(m, a1 + 0x003Cu, (uint16_t)d2) &&      /* 0x0BD944 */
                (int16_t)d0 < (int16_t)rd16(m, a1 + 0x0036u) &&      /* 0x0BD94C bge */
                (int16_t)d1 >= (int16_t)rd16(m, a1 + 0x0036u)) {     /* 0x0BD952 blt */
                d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x0036u);     /* 0x0BD958 */
                a0 = a1 + 0x003Cu;                            /* 0x0BD95C lea.l $3c(a1),a0 */
            }
            if (--cnt == 0xFFFFu)                          /* 0x0BD960 dbra d3 */
                break;
        }
        d3 = (d3 & 0xFFFF0000u) | cnt;
    }

    /* 0x0BD964 movem.l (a7)+,d2-d4/a1-a2 ; 0x0BD968 rts */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] = sp + 4u;
    return 0;
}
