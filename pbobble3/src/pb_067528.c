/* ROM 0x067528: vsprintf signed decimal ('%d'/'%i') formatter segment (formats 32-bit arg at (A4)+ into -$2(A6) and exits to 0x067794). */
#include "pb_auto.h"

int Pb_067528(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2;
    uint32_t d3 = r->d[3];
    uint32_t d5 = r->d[5];

    d2 = rd32(m, a4);                               /* 0x067528 move.l (a4)+, d2 */
    a4 += 4u;
    if ((int32_t)d2 < 0) {                          /* 0x06752A bpl.b $67540 */
        d1 = 1u;                                    /* 0x06752C moveq #$1, d1 */
        a1 = 0x000675B8u;                           /* 0x06752E lea.l $675b8(pc), a1 */
        d2 = 0u - d2;                               /* 0x067532 neg.l d2 */
        if ((int32_t)d2 < 0) {                      /* 0x067534 bpl.b $6756e */
            d0 = 0x0Au;                             /* 0x067536 moveq #$a, d0 */
            /* DATA 0x0675AE-0x0675BB: ASCII "2147483648-+ \0" read by 0x067538, 0x06752E, 0x06755C, 0x06756A */
            a0 = 0x000675AEu;                       /* 0x067538 lea.l $675ae(pc), a0 */
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[4] = a4;
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->pc = 0x00067794u;                    /* 0x06753C bra.w $67794 */
            return 0;
        }
    } else {
        if (d2 == 0u) {                             /* 0x067540 bne.b $67554 */
            d1 = 8u;                                /* 0x067542 moveq #$8, d1 */
            d1 = set_word(d1, (uint16_t)(d1 & (uint16_t)d3)); /* 0x067544 and.w d3, d1 */
            if ((uint16_t)d1 != 0u) {               /* 0x067546 beq.b $67554 */
                if ((uint16_t)d5 == 0u) {           /* 0x067548 tst.w d5 ; 0x06754A bne.b $67554 */
                    d0 = 0u;                        /* 0x06754C moveq #$0, d0 */
                    d1 = d0;                        /* 0x06754E move.l d0, d1 */
                    r->a[4] = a4;
                    r->d[0] = d0;
                    r->d[1] = d1;
                    r->d[2] = d2;
                    r->pc = 0x00067794u;            /* 0x067550 bra.w $67794 */
                    return 0;
                }
            }
        }
        d1 = 0x10u;                                 /* 0x067554 moveq #$10, d1 */
        d1 = set_word(d1, (uint16_t)(d1 & (uint16_t)d3)); /* 0x067556 and.w d3, d1 */
        if ((uint16_t)d1 != 0u) {                   /* 0x067558 beq.b $67562 */
            d1 = 1u;                                /* 0x06755A moveq #$1, d1 */
            a1 = 0x000675B9u;                       /* 0x06755C lea.l $675b9(pc), a1 */
            goto L_06756E;                          /* 0x067560 bra.b $6756e */
        }
        d1 = 0x20u;                                 /* 0x067562 moveq #$20, d1 */
        d1 = set_word(d1, (uint16_t)(d1 & (uint16_t)d3)); /* 0x067564 and.w d3, d1 */
        if ((uint16_t)d1 != 0u) {                   /* 0x067566 beq.b $6756e */
            d1 = 2u;                                /* 0x067568 moveq #$2, d1 */
            a1 = 0x000675BAu;                       /* 0x06756A lea.l $675ba(pc), a1 */
        }
    }

L_06756E:
    a0 = a6 - 2u;                                   /* 0x06756E lea.l -$2(a6), a0 */
    push_long(m, r, a0);                            /* 0x067572 move.l a0, -(a7) */
    d1 = (d1 >> 16) | (d1 << 16);                   /* 0x067574 swap d1 */
    goto L_067598;                                  /* 0x067576 bra.b $67598 */

L_067578:
    d0 = d2;                                        /* 0x067578 move.l d2, d0 */
    d0 &= 0xFFFF0000u;                              /* 0x06757A clr.w d0 */
    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x06757C swap d0 */
    {
        uint16_t q_hi = (uint16_t)(d0 / 10u);       /* 0x06757E divu.w #$a, d0 */
        uint16_t rem_hi = (uint16_t)(d0 % 10u);
        d0 = ((uint32_t)rem_hi << 16) | q_hi;
    }
    d1 = set_word(d1, (uint16_t)d0);                /* 0x067582 move.w d0, d1 */
    d0 = set_word(d0, (uint16_t)d2);                /* 0x067584 move.w d2, d0 */
    {
        uint16_t q_lo = (uint16_t)(d0 / 10u);       /* 0x067586 divu.w #$a, d0 */
        uint16_t rem_lo = (uint16_t)(d0 % 10u);
        d0 = ((uint32_t)rem_lo << 16) | q_lo;
    }
    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x06758A swap d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 + 0x30u); /* 0x06758C addi.b #$30, d0 */
    a0 -= 1u;
    wr8(m, a0, (uint8_t)d0);                        /* 0x067590 move.b d0, -(a0) */
    d0 = set_word(d0, (uint16_t)d1);                /* 0x067592 move.w d1, d0 */
    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x067594 swap d0 */
    d2 = d0;                                        /* 0x067596 move.l d0, d2 */

L_067598:
    d0 = 9u;                                        /* 0x067598 moveq #$9, d0 */
    if ((int32_t)d2 > (int32_t)d0) {                /* 0x06759A cmp.l d0, d2 ; 0x06759C bgt.b $67578 */
        goto L_067578;
    }

    d2 = (d2 & 0xFFFFFF00u) | (uint8_t)(d2 + 0x30u); /* 0x06759E addi.b #$30, d2 */
    a0 -= 1u;
    wr8(m, a0, (uint8_t)d2);                        /* 0x0675A2 move.b d2, -(a0) */
    d1 = (d1 >> 16) | (d1 << 16);                   /* 0x0675A4 swap d1 */
    d0 = rd32(m, r->a[7]);                          /* 0x0675A6 move.l (a7)+, d0 */
    r->a[7] += 4u;
    d0 -= a0;                                       /* 0x0675A8 sub.l a0, d0 */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[4] = a4;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->pc = 0x00067794u;                            /* 0x0675AA bra.w $67794 */
    return 0;
}
