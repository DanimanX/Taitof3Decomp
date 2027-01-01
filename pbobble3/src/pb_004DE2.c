/* ROM 0x004DE2: printf %d/%i signed decimal formatter handler (004DE2..004E64 -> 00504E). */
#include "pb_auto.h"

int Pb_004DE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2;
    uint32_t d3 = r->d[3];
    uint32_t d5 = r->d[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];

    d2 = rd32(m, a4);                               /* 0x004DE2 move.l (a4)+, d2 */
    a4 += 4u;
    r->a[4] = a4;

    if ((int32_t)d2 < 0) {                          /* 0x004DE4 bpl.b $4dfa */
        d1 = 1u;                                    /* 0x004DE6 moveq #$1, d1 */
        a1 = 0x00004E72u;                           /* 0x004DE8 lea.l $4e72(pc), a1 */
        d2 = 0u - d2;                               /* 0x004DEC neg.l d2 */
        if ((int32_t)d2 < 0) {                      /* 0x004DEE bpl.b $4e28 */
            d0 = 0x0Au;                             /* 0x004DF0 moveq #$a, d0 */
            a0 = 0x00004E68u;                       /* 0x004DF2 lea.l $4e68(pc), a0 */
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->a[0] = a0;
            r->a[1] = a1;
            r->pc = 0x0000504Eu;                    /* 0x004DF6 bra.w $504e */
            return 0;
        }
        goto L_004E28;
    }

    if (d2 == 0u) {                                 /* 0x004DFA bne.b $4e0e */
        d1 = 8u;                                    /* 0x004DFC moveq #$8, d1 */
        d1 = set_word(d1, (uint16_t)(d1 & d3));     /* 0x004DFE and.w d3, d1 */
        if ((uint16_t)d1 != 0u) {                   /* 0x004E00 beq.b $4e0e */
            if ((uint16_t)d5 == 0u) {               /* 0x004E02 tst.w d5 ; 0x004E04 bne.b $4e0e */
                d0 = 0u;                            /* 0x004E06 moveq #$0, d0 */
                d1 = d0;                            /* 0x004E08 move.l d0, d1 */
                r->d[0] = d0;
                r->d[1] = d1;
                r->d[2] = d2;
                r->pc = 0x0000504Eu;                /* 0x004E0A bra.w $504e */
                return 0;
            }
        }
    }

    d1 = 0x10u;                                     /* 0x004E0E moveq #$10, d1 */
    d1 = set_word(d1, (uint16_t)(d1 & d3));         /* 0x004E10 and.w d3, d1 */
    if ((uint16_t)d1 != 0u) {                       /* 0x004E12 beq.b $4e1c */
        d1 = 1u;                                    /* 0x004E14 moveq #$1, d1 */
        a1 = 0x00004E73u;                           /* 0x004E16 lea.l $4e73(pc), a1 ; 0x004E1A bra.b $4e28 */
    } else {
        d1 = 0x20u;                                 /* 0x004E1C moveq #$20, d1 */
        d1 = set_word(d1, (uint16_t)(d1 & d3));     /* 0x004E1E and.w d3, d1 */
        if ((uint16_t)d1 != 0u) {                   /* 0x004E20 beq.b $4e28 */
            d1 = 2u;                                /* 0x004E22 moveq #$2, d1 */
            a1 = 0x00004E74u;                       /* 0x004E24 lea.l $4e74(pc), a1 */
        }
    }

L_004E28:
    a0 = a6 - 2u;                                   /* 0x004E28 lea.l -$2(a6), a0 */
    push_long(m, r, a0);                            /* 0x004E2C move.l a0, -(a7) */
    d1 = (d1 >> 16) | (d1 << 16);                   /* 0x004E2E swap d1 */
    goto L_004E52;                                  /* 0x004E30 bra.b $4e52 */

L_004E32:
    {
        uint32_t hi_div, hi_rem, lo_val, lo_q, lo_rem;
        d0 = d2;                                    /* 0x004E32 move.l d2, d0 */
        d0 &= 0xFFFF0000u;                          /* 0x004E34 clr.w d0 */
        d0 = (d0 >> 16) | (d0 << 16);               /* 0x004E36 swap d0 */
        hi_div = d0 / 10u;                          /* 0x004E38 divu.w #$a, d0 */
        hi_rem = d0 % 10u;
        d0 = (hi_rem << 16) | (uint16_t)hi_div;
        d1 = set_word(d1, (uint16_t)d0);            /* 0x004E3C move.w d0, d1 */
        d0 = set_word(d0, (uint16_t)d2);            /* 0x004E3E move.w d2, d0 */
        lo_val = d0;
        lo_q = lo_val / 10u;                        /* 0x004E40 divu.w #$a, d0 */
        lo_rem = lo_val % 10u;
        d0 = (lo_rem << 16) | (uint16_t)lo_q;
        d0 = (d0 >> 16) | (d0 << 16);               /* 0x004E44 swap d0 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((d0 & 0xFFu) + 0x30u); /* 0x004E46 addi.b #$30, d0 */
        a0 -= 1u;                                   /* 0x004E4A move.b d0, -(a0) */
        wr8(m, a0, (uint8_t)d0);
        d0 = set_word(d0, (uint16_t)d1);            /* 0x004E4C move.w d1, d0 */
        d0 = (d0 >> 16) | (d0 << 16);               /* 0x004E4E swap d0 */
        d2 = d0;                                    /* 0x004E50 move.l d0, d2 */
    }

L_004E52:
    d0 = 9u;                                        /* 0x004E52 moveq #$9, d0 */
    if ((int32_t)d2 > (int32_t)d0) {                /* 0x004E54 cmp.l d0, d2 ; 0x004E56 bgt.b $4e32 */
        goto L_004E32;
    }

    d2 = (d2 & 0xFFFFFF00u) | (uint8_t)((d2 & 0xFFu) + 0x30u); /* 0x004E58 addi.b #$30, d2 */
    a0 -= 1u;                                       /* 0x004E5C move.b d2, -(a0) */
    wr8(m, a0, (uint8_t)d2);
    d1 = (d1 >> 16) | (d1 << 16);                   /* 0x004E5E swap d1 */
    d0 = rd32(m, r->a[7]);                          /* 0x004E60 move.l (a7)+, d0 */
    r->a[7] += 4u;
    d0 -= a0;                                       /* 0x004E62 sub.l a0, d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->pc = 0x0000504Eu;                            /* 0x004E64 bra.w $504e */
    return 0;
}
