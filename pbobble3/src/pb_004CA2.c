/* ROM 0x004CA2: printf %x formatter handler (004CA2..004CF0 -> 00504E) using lowercase hex table $4cf4 and prefix $4d04. */
#include "pb_auto.h"

int Pb_004CA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1 = r->d[1], d2;
    uint32_t d3 = r->d[3];
    uint32_t d5 = r->d[5];
    uint32_t a0, a1;
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];

    if ((int8_t)(d3 & 0xFFu) < 0) {                 /* 0x004CA2 tst.b d3 ; 0x004CA4 bpl.b $4cae */
        d1 = rd32(m, a4);                           /* 0x004CA6 move.l (a4)+, d1 */
        a4 += 4u;
        d2 = (uint16_t)d1;                          /* 0x004CA8 moveq #$0, d2 ; 0x004CAA move.w d1, d2 */
        r->d[1] = d1;                               /* 0x004CAC bra.b $4cb0 */
    } else {
        d2 = rd32(m, a4);                           /* 0x004CAE move.l (a4)+, d2 */
        a4 += 4u;
    }
    r->a[4] = a4;

    if (d2 == 0u) {                                 /* 0x004CB0 bne.b $4cc4 */
        d1 = 8u;                                    /* 0x004CB2 moveq #$8, d1 */
        d1 = (uint16_t)(d1 & (uint16_t)d3);         /* 0x004CB4 and.w d3, d1 */
        if (d1 != 0u && (uint16_t)d5 == 0u) {       /* 0x004CB6 beq.b $4cc4 ; 0x004CB8 tst.w d5 ; 0x004CBA bne.b $4cc4 */
            d0 = 0u;                                /* 0x004CBC moveq #$0, d0 */
            d1 = d0;                                /* 0x004CBE move.l d0, d1 */
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->pc = 0x0000504Eu;                    /* 0x004CC0 bra.w $504e */
            return 0;
        }
    }

    a1 = d2;                                        /* 0x004CC4 movea.l d2, a1 */
    a0 = a6 - 2u;                                   /* 0x004CC6 lea.l -$2(a6), a0 */
    d0 = a0;                                        /* 0x004CCA move.l a0, d0 */
    do {
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d2 & 0x000Fu); /* 0x004CCC move.w d2, d1 ; 0x004CCE andi.w #$f, d1 */
        a0 -= 1u;                                   /* 0x004CD2 move.b $4cf4(pc, d1.w), -(a0) */
        wr8(m, a0, rd8(m, 0x00004CF4u + (uint32_t)(uint16_t)d1));
        d2 >>= 4;                                   /* 0x004CD6 lsr.l #$4, d2 */
    } while (d2 != 0u);                             /* 0x004CD8 bne.b $4ccc */
    d0 -= a0;                                       /* 0x004CDA sub.l a0, d0 */

    d1 = 0x40u;                                     /* 0x004CDC moveq #$40, d1 */
    d1 = (uint16_t)(d1 & (uint16_t)d3);             /* 0x004CDE and.w d3, d1 */
    if (d1 == 0u) {                                 /* 0x004CE0 beq.w $504e */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        r->a[1] = a1;
        r->pc = 0x0000504Eu;
        return 0;
    }

    d1 = a1;                                        /* 0x004CE4 move.l a1, d1 */
    if (d1 == 0u) {                                 /* 0x004CE6 beq.w $504e */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        r->a[1] = a1;
        r->pc = 0x0000504Eu;
        return 0;
    }

    d1 = 2u;                                        /* 0x004CEA moveq #$2, d1 */
    a1 = 0x00004D04u;                               /* 0x004CEC lea.l $4d04(pc), a1 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->pc = 0x0000504Eu;                            /* 0x004CF0 bra.w $504e */
    return 0;
}
