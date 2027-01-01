/* ROM 0x004F64: printf %D fixed-point formatter handler (004F64..005044 -> 00504E). */
#include "pb_auto.h"

int Pb_004F64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d5 = r->d[5];
    uint32_t a0, a1 = r->a[1];
    uint32_t a4 = r->a[4], a6 = r->a[6];
    uint16_t shift;
    int skip_int = 0;

    a0 = a6 - 0x12u;                                /* 0x004F64 lea.l -$12(a6), a0 */

    if ((d3 & (1u << 3)) == 0u) {                   /* 0x004F68 bclr.b #$3, d3 ; 0x004F6C bne.b $4f72 */
        d3 &= ~(1u << 3);
        d5 = 6u;                                    /* 0x004F6E moveq #$6, d5 */
        d0 = 0x0Fu;                                 /* 0x004F70 bra.b $4f78 ; 0x004F78 moveq #$f, d0 */
        goto L_004F88;                              /* 0x004F7A bra.b $4f88 */
    }
    d3 &= ~(1u << 3);

    if ((d3 & (1u << 15)) == 0u) {                  /* 0x004F72 bclr.b #$f, d3 ; 0x004F76 bne.b $4f7c */
        d3 &= ~(1u << 15);
        d0 = 0x0Fu;                                 /* 0x004F78 moveq #$f, d0 */
        goto L_004F88;                              /* 0x004F7A bra.b $4f88 */
    }
    d3 &= ~(1u << 15);

    d0 = set_word(d0, rd16(m, a6 - 2u));            /* 0x004F7C move.w -$2(a6), d0 */
    if ((int16_t)(uint16_t)d0 > 0x1C) {             /* 0x004F80 cmpi.w #$1c, d0 ; 0x004F84 ble.b $4f88 */
        d0 = 0x1Cu;                                 /* 0x004F86 moveq #$1c, d0 */
    }

L_004F88:
    d2 = rd32(m, a4);                               /* 0x004F88 move.l (a4), d2 */
    if ((int32_t)d2 < 0) {                          /* 0x004F8A bpl.b $4fa8 */
        d1 = 1u;                                    /* 0x004F8C moveq #$1, d1 */
        a1 = 0x00004E72u;                           /* 0x004F8E lea.l $4e72(pc), a1 */
        d2 = 0u - d2;                               /* 0x004F92 neg.l d2 */
        if ((int32_t)d2 < 0) {                      /* 0x004F94 bpl.b $4fc2 */
            if ((uint16_t)d0 == 0u) {               /* 0x004F96 tst.w d0 ; 0x004F98 bne.b $4fc2 */
                uint16_t k;
                a1 = 0x00004E72u;                   /* 0x004F9A lea.l $4e72(pc), a1 */
                k = 9u;                             /* 0x004F9E moveq #$9, d1 */
                do {
                    a1 -= 1u;                       /* 0x004FA0 move.b -(a1), -(a0) */
                    a0 -= 1u;
                    wr8(m, a0, rd8(m, a1));
                    k = (uint16_t)(k - 1u);         /* 0x004FA2 dbra d1, $4fa0 */
                } while (k != 0xFFFFu);
                d1 = 0x0000FFFFu;
                skip_int = 1;                       /* 0x004FA6 bra.b $4ff6 */
            }
        }
    } else {
        d1 = 0x10u;                                 /* 0x004FA8 moveq #$10, d1 */
        d1 = set_word(d1, (uint16_t)d1 & (uint16_t)d3); /* 0x004FAA and.w d3, d1 */
        if ((uint16_t)d1 != 0u) {                   /* 0x004FAC beq.b $4fb6 */
            d1 = 1u;                                /* 0x004FAE moveq #$1, d1 */
            a1 = 0x00004E73u;                       /* 0x004FB0 lea.l $4e73(pc), a1 */
            goto L_004FC2;                          /* 0x004FB4 bra.b $4fc2 */
        }
        d1 = 0x20u;                                 /* 0x004FB6 moveq #$20, d1 */
        d1 = set_word(d1, (uint16_t)d1 & (uint16_t)d3); /* 0x004FB8 and.w d3, d1 */
        if ((uint16_t)d1 != 0u) {                   /* 0x004FBA beq.b $4fc2 */
            d1 = 2u;                                /* 0x004FBC moveq #$2, d1 */
            a1 = 0x00004E74u;                       /* 0x004FBE lea.l $4e74(pc), a1 */
        }
    }

L_004FC2:
    if (!skip_int) {
        shift = (uint16_t)d0 & 0x3Fu;               /* 0x004FC2 lsr.l d0, d2 */
        d2 = (shift >= 32u) ? 0u : (d2 >> shift);
        d1 = (d1 >> 16) | (d1 << 16);               /* 0x004FC4 swap d1 */
        goto L_004FE8;                              /* 0x004FC6 bra.b $4fe8 */

        for (;;) {
            uint32_t hi_val, lo_val;
            uint16_t hi_q, hi_r, lo_q, lo_r;

            d0 = d2;                                /* 0x004FC8 move.l d2, d0 */
            d0 &= 0xFFFF0000u;                      /* 0x004FCA clr.w d0 */
            d0 = (d0 >> 16) | (d0 << 16);           /* 0x004FCC swap d0 */
            hi_q = (uint16_t)(d0 / 10u);            /* 0x004FCE divu.w #$a, d0 */
            hi_r = (uint16_t)(d0 % 10u);
            d0 = ((uint32_t)hi_r << 16) | hi_q;
            d1 = set_word(d1, hi_q);                /* 0x004FD2 move.w d0, d1 */
            d0 = set_word(d0, (uint16_t)d2);        /* 0x004FD4 move.w d2, d0 */
            lo_val = d0;
            lo_q = (uint16_t)(lo_val / 10u);        /* 0x004FD6 divu.w #$a, d0 */
            lo_r = (uint16_t)(lo_val % 10u);
            d0 = ((uint32_t)lo_q << 16) | lo_r;     /* 0x004FDA swap d0 */
            d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0x30u); /* 0x004FDC addi.b #$30, d0 */
            a0 -= 1u;                               /* 0x004FE0 move.b d0, -(a0) */
            wr8(m, a0, (uint8_t)d0);
            d0 = set_word(d0, (uint16_t)d1);        /* 0x004FE2 move.w d1, d0 */
            d0 = (d0 >> 16) | (d0 << 16);           /* 0x004FE4 swap d0 */
            d2 = d0;                                /* 0x004FE6 move.l d0, d2 */
            (void)hi_val;

        L_004FE8:
            d0 = 9u;                                /* 0x004FE8 moveq #$9, d0 */
            if ((int32_t)d2 <= (int32_t)d0) {       /* 0x004FEA cmp.l d0, d2 ; 0x004FEC bgt.b $4fc8 */
                break;
            }
        }
        d2 = (d2 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d2 + 0x30u); /* 0x004FEE addi.b #$30, d2 */
        a0 -= 1u;                                   /* 0x004FF2 move.b d2, -(a0) */
        wr8(m, a0, (uint8_t)d2);
        d1 = (d1 >> 16) | (d1 << 16);               /* 0x004FF4 swap d1 */
    }

    push_long(m, r, a0);                            /* 0x004FF6 move.l a0, -(a7) */
    a0 = a6 - 0x12u;                                /* 0x004FF8 lea.l -$12(a6), a0 */
    wr8(m, a0++, 0x2Eu);                            /* 0x004FFC move.b #$2e, (a0)+ */
    d0 = 0x1Cu;                                     /* 0x005000 moveq #$1c, d0 */
    d0 = set_word(d0, (uint16_t)(0x1Cu - rd16(m, a6 - 2u))); /* 0x005002 sub.w -$2(a6), d0 */
    d2 = rd32(m, a4);                               /* 0x005006 move.l (a4)+, d2 */
    a4 += 4u;
    if ((int32_t)d2 < 0) {                          /* 0x005008 bpl.b $500c */
        d2 = 0u - d2;                               /* 0x00500A neg.l d2 */
    }
    shift = (uint16_t)d0 & 0x3Fu;                   /* 0x00500C asl.l d0, d2 */
    d2 = (shift >= 32u) ? 0u : (d2 << shift);
    goto L_005028;                                  /* 0x00500E bra.b $5028 */

    for (;;) {
        d2 += d2;                                   /* 0x005010 add.l d2, d2 */
        d0 = d2;                                    /* 0x005012 move.l d2, d0 */
        d2 += d2;                                   /* 0x005014 add.l d2, d2 */
        d2 += d2;                                   /* 0x005016 add.l d2, d2 */
        d2 += d0;                                   /* 0x005018 add.l d0, d2 */
        d0 = d2;                                    /* 0x00501A move.l d2, d0 */
        d0 = (d0 << 4) | (d0 >> 28);                /* 0x00501C rol.l #$4, d0 */
        d0 = set_word(d0, (uint16_t)d0 & 0x000Fu);  /* 0x00501E andi.w #$f, d0 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0x30u); /* 0x005022 addi.b #$30, d0 */
        wr8(m, a0++, (uint8_t)d0);                  /* 0x005026 move.b d0, (a0)+ */
    L_005028:
        d2 &= 0x0FFFFFFFu;                          /* 0x005028 andi.l #$fffffff, d2 */
        if (d2 == 0u) {                             /* 0x00502E dbeq d5, $5010 */
            break;
        }
        d5 = set_word(d5, (uint16_t)(d5 - 1u));
        if ((uint16_t)d5 == 0xFFFFu) {
            break;
        }
    }

    d5 = set_word(d5, (uint16_t)(d5 - 1u));         /* 0x005032 subq.w #$1, d5 */
    if ((int16_t)(uint16_t)d5 >= 0) {               /* 0x005034 bmi.b $503e */
        d0 = 0x30u;                                 /* 0x005036 moveq #$30, d0 */
        do {
            wr8(m, a0++, (uint8_t)d0);              /* 0x005038 move.b d0, (a0)+ */
            d5 = set_word(d5, (uint16_t)(d5 - 1u)); /* 0x00503A dbra d5, $5038 */
        } while ((uint16_t)d5 != 0xFFFFu);
    }

    d0 = a0;                                        /* 0x00503E move.l a0, d0 */
    a0 = rd32(m, r->a[7]);                          /* 0x005040 movea.l (a7)+, a0 */
    r->a[7] += 4u;
    d0 -= a0;                                       /* 0x005042 sub.l a0, d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[4] = a4;
    r->pc = 0x0000504Eu;                            /* 0x005044 bra.w $504e */
    return 0;
}
