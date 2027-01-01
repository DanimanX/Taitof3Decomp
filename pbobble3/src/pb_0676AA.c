/* ROM 0x0676AA: %D fixed-point decimal formatter branch of 0x06710E, exiting to 0x067794. */
#include "pb_auto.h"

int Pb_0676AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d5 = r->d[5];
    uint32_t a0;
    uint32_t a1 = r->a[1];
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint16_t cnt;

    a0 = a6 - 0x12u;                                /* 0x0676AA lea.l -$12(a6), a0 */
    if ((d3 & 0x08u) == 0u) {                       /* 0x0676AE..0x0676B2 bclr.b #$3, d3 ; bne.b $676b8 */
        d5 = 6u;                                    /* 0x0676B4 moveq #$6, d5 */
        goto L_0676BE;                              /* 0x0676B6 bra.b $676be */
    }
    d3 &= ~0x08u;
    if ((d3 & 0x8000u) == 0u) {                     /* 0x0676B8..0x0676BC bclr.b #$f, d3 ; bne.b $676c2 */
L_0676BE:
        d0 = 0x0Fu;                                 /* 0x0676BE moveq #$f, d0 */
        goto L_0676CE;                              /* 0x0676C0 bra.b $676ce */
    }
    d3 &= ~0x8000u;
    d0 = set_word(d0, rd16(m, a6 - 2u));            /* 0x0676C2 move.w -$2(a6), d0 */
    if ((int16_t)(uint16_t)d0 > 0x1C) {             /* 0x0676C6..0x0676CA cmpi.w #$1c, d0 ; ble.b $676ce */
        d0 = 0x1Cu;                                 /* 0x0676CC moveq #$1c, d0 */
    }

L_0676CE:
    d2 = rd32(m, a4);                               /* 0x0676CE move.l (a4), d2 */
    if ((int32_t)d2 < 0) {                          /* 0x0676D0 bpl.b $676ee */
        d1 = 1u;                                    /* 0x0676D2 moveq #$1, d1 */
        a1 = 0x000675B8u;                           /* 0x0676D4 lea.l $675b8(pc), a1 */
        d2 = 0u - d2;                               /* 0x0676D8 neg.l d2 */
        if ((int32_t)d2 < 0) {                      /* 0x0676DA bpl.b $67708 */
            if ((uint16_t)d0 == 0u) {               /* 0x0676DC..0x0676DE tst.w d0 ; bne.b $67708 */
                a1 = 0x000675B8u;                   /* 0x0676E0 lea.l $675b8(pc), a1 */
                d1 = 9u;                            /* 0x0676E4 moveq #$9, d1 */
                do {
                    a1 -= 1u;
                    a0 -= 1u;
                    wr8(m, a0, rd8(m, a1));         /* 0x0676E6 move.b -(a1), -(a0) */
                    cnt = (uint16_t)(d1 - 1u);
                    d1 = set_word(d1, cnt);
                } while (cnt != 0xFFFFu);           /* 0x0676E8 dbra d1, $676e6 */
                goto L_06773C;                      /* 0x0676EC bra.b $6773c */
            }
        }
    } else {
        d1 = 0x10u;                                 /* 0x0676EE moveq #$10, d1 */
        d1 = set_word(d1, (uint16_t)d1 & (uint16_t)d3); /* 0x0676F0 and.w d3, d1 */
        if ((uint16_t)d1 != 0u) {                   /* 0x0676F2 beq.b $676fc */
            d1 = 1u;                                /* 0x0676F4 moveq #$1, d1 */
            a1 = 0x000675B9u;                       /* 0x0676F6 lea.l $675b9(pc), a1 */
            goto L_067708;                          /* 0x0676FA bra.b $67708 */
        }
        d1 = 0x20u;                                 /* 0x0676FC moveq #$20, d1 */
        d1 = set_word(d1, (uint16_t)d1 & (uint16_t)d3); /* 0x0676FE and.w d3, d1 */
        if ((uint16_t)d1 != 0u) {                   /* 0x067700 beq.b $67708 */
            d1 = 2u;                                /* 0x067702 moveq #$2, d1 */
            a1 = 0x000675BAu;                       /* 0x067704 lea.l $675ba(pc), a1 */
        }
    }

L_067708:
    d2 >>= ((uint16_t)d0 & 0x3Fu);                  /* 0x067708 lsr.l d0, d2 */
    d1 = (d1 >> 16) | (d1 << 16);                   /* 0x06770A swap d1 */
    goto L_06772E;                                  /* 0x06770C bra.b $6772e */

L_06770E:
    {
        uint32_t hi, lo_val;
        uint16_t q_hi, rem_hi, q_lo, rem_lo;

        d0 = d2;                                    /* 0x06770E move.l d2, d0 */
        d0 &= 0xFFFF0000u;                          /* 0x067710 clr.w d0 */
        d0 = (d0 >> 16) | (d0 << 16);               /* 0x067712 swap d0 */
        hi = (uint16_t)d0;
        q_hi = (uint16_t)(hi / 10u);                /* 0x067714 divu.w #$a, d0 */
        rem_hi = (uint16_t)(hi % 10u);
        d0 = ((uint32_t)rem_hi << 16) | q_hi;
        d1 = set_word(d1, q_hi);                    /* 0x067718 move.w d0, d1 */
        d0 = set_word(d0, (uint16_t)d2);            /* 0x06771A move.w d2, d0 */
        lo_val = d0;
        q_lo = (uint16_t)(lo_val / 10u);            /* 0x06771C divu.w #$a, d0 */
        rem_lo = (uint16_t)(lo_val % 10u);
        d0 = ((uint32_t)rem_lo << 16) | q_lo;
        d0 = (d0 >> 16) | (d0 << 16);               /* 0x067720 swap d0 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 + 0x30u); /* 0x067722 addi.b #$30, d0 */
        a0 -= 1u;
        wr8(m, a0, (uint8_t)d0);                    /* 0x067726 move.b d0, -(a0) */
        d0 = set_word(d0, (uint16_t)d1);            /* 0x067728 move.w d1, d0 */
        d0 = (d0 >> 16) | (d0 << 16);               /* 0x06772A swap d0 */
        d2 = d0;                                    /* 0x06772C move.l d0, d2 */
    }
L_06772E:
    d0 = 9u;                                        /* 0x06772E moveq #$9, d0 */
    if ((int32_t)d2 > (int32_t)d0) {                /* 0x067730..0x067732 cmp.l d0, d2 ; bgt.b $6770e */
        goto L_06770E;
    }
    d2 = (d2 & 0xFFFFFF00u) | (uint8_t)(d2 + 0x30u); /* 0x067734 addi.b #$30, d2 */
    a0 -= 1u;
    wr8(m, a0, (uint8_t)d2);                        /* 0x067738 move.b d2, -(a0) */
    d1 = (d1 >> 16) | (d1 << 16);                   /* 0x06773A swap d1 */

L_06773C:
    push_long(m, r, a0);                            /* 0x06773C move.l a0, -(a7) */
    a0 = a6 - 0x12u;                                /* 0x06773E lea.l -$12(a6), a0 */
    wr8(m, a0++, 0x2Eu);                            /* 0x067742 move.b #$2e, (a0)+ */
    d0 = 0x1Cu;                                     /* 0x067746 moveq #$1c, d0 */
    d0 = set_word(d0, (uint16_t)(d0 - rd16(m, a6 - 2u))); /* 0x067748 sub.w -$2(a6), d0 */
    d2 = rd32(m, a4);                               /* 0x06774C move.l (a4)+, d2 */
    a4 += 4u;
    if ((int32_t)d2 < 0) {                          /* 0x06774E bpl.b $67752 */
        d2 = 0u - d2;                               /* 0x067750 neg.l d2 */
    }
    d2 <<= ((uint16_t)d0 & 0x3Fu);                  /* 0x067752 asl.l d0, d2 */
    goto L_06776E;                                  /* 0x067754 bra.b $6776e */

L_067756:
    d2 += d2;                                       /* 0x067756 add.l d2, d2 */
    d0 = d2;                                        /* 0x067758 move.l d2, d0 */
    d2 += d2;                                       /* 0x06775A add.l d2, d2 */
    d2 += d2;                                       /* 0x06775C add.l d2, d2 */
    d2 += d0;                                       /* 0x06775E add.l d0, d2 */
    d0 = d2;                                        /* 0x067760 move.l d2, d0 */
    d0 = (d0 << 4) | (d0 >> 28);                    /* 0x067762 rol.l #$4, d0 */
    d0 = set_word(d0, (uint16_t)(d0 & 0x0Fu));      /* 0x067764 andi.w #$f, d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 + 0x30u); /* 0x067768 addi.b #$30, d0 */
    wr8(m, a0++, (uint8_t)d0);                      /* 0x06776C move.b d0, (a0)+ */
L_06776E:
    d2 &= 0x0FFFFFFFu;                              /* 0x06776E andi.l #$fffffff, d2 */
    if (d2 != 0u) {                                 /* 0x067774 dbeq d5, $67756 */
        cnt = (uint16_t)(d5 - 1u);
        d5 = set_word(d5, cnt);
        if (cnt != 0xFFFFu) {
            goto L_067756;
        }
    }
    d5 = set_word(d5, (uint16_t)(d5 - 1u));         /* 0x067778 subq.w #$1, d5 */
    if ((int16_t)(uint16_t)d5 >= 0) {               /* 0x06777A bmi.b $67784 */
        d0 = 0x30u;                                 /* 0x06777C moveq #$30, d0 */
        do {
            wr8(m, a0++, (uint8_t)d0);              /* 0x06777E move.b d0, (a0)+ */
            cnt = (uint16_t)(d5 - 1u);
            d5 = set_word(d5, cnt);
        } while (cnt != 0xFFFFu);                   /* 0x067780 dbra d5, $6777e */
    }
    d0 = a0;                                        /* 0x067784 move.l a0, d0 */
    a0 = rd32(m, r->a[7]);                          /* 0x067786 movea.l (a7)+, a0 */
    r->a[7] += 4u;
    d0 -= a0;                                       /* 0x067788 sub.l a0, d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[4] = a4;
    r->pc = 0x00067794u;                            /* 0x06778A bra.w $67794 */
    return 0;
}
