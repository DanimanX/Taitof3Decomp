/* ROM 0x06743A: lowercase hex table data and %X formatter handler (06744C..06749A -> 067794). */
#include "pb_auto.h"

int Pb_06743A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1 = r->d[1], d2;
    uint32_t d3 = r->d[3];
    uint32_t d5 = r->d[5];
    uint32_t a0, a1;
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];

    /* DATA 0x06743A-0x06744B: lowercase hex digit table "0123456789abcdef" (read by 067418) and "0x" prefix (read by 067432). */

    if ((int8_t)(d3 & 0xFFu) < 0) {                 /* 0x06744C tst.b d3 ; 0x06744E bpl.b $67458 */
        d1 = rd32(m, a4);                           /* 0x067450 move.l (a4)+, d1 */
        a4 += 4u;
        d2 = (uint16_t)d1;                          /* 0x067452 moveq #$0, d2 ; 0x067454 move.w d1, d2 */
        r->d[1] = d1;                               /* 0x067456 bra.b $6745a */
    } else {
        d2 = rd32(m, a4);                           /* 0x067458 move.l (a4)+, d2 */
        a4 += 4u;
    }
    r->a[4] = a4;

    if (d2 == 0u) {                                 /* 0x06745A bne.b $6746e */
        d1 = 8u;                                    /* 0x06745C moveq #$8, d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 & (uint16_t)d3); /* 0x06745E and.w d3, d1 */
        if (d1 != 0u && (uint16_t)d5 == 0u) {       /* 0x067460 beq.b $6746e ; 0x067462 tst.w d5 ; 0x067464 bne.b $6746e */
            d0 = 0u;                                /* 0x067466 moveq #$0, d0 */
            d1 = d0;                                /* 0x067468 move.l d0, d1 */
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->pc = 0x00067794u;                    /* 0x06746A bra.w $67794 */
            return 0;
        }
    }

    a1 = d2;                                        /* 0x06746E movea.l d2, a1 */
    a0 = a6 - 2u;                                   /* 0x067470 lea.l -$2(a6), a0 */
    d0 = a0;                                        /* 0x067474 move.l a0, d0 */
    do {
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d2 & 0x000Fu); /* 0x067476 move.w d2, d1 ; 0x067478 andi.w #$f, d1 */
        a0 -= 1u;                                   /* 0x06747C move.b $6749e(pc, d1.w), -(a0) */
        wr8(m, a0, rd8(m, 0x0006749Eu + (uint32_t)(uint16_t)d1));
        d2 >>= 4;                                   /* 0x067480 lsr.l #$4, d2 */
    } while (d2 != 0u);                             /* 0x067482 bne.b $67476 */
    d0 -= a0;                                       /* 0x067484 sub.l a0, d0 */

    d1 = 0x40u;                                     /* 0x067486 moveq #$40, d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 & (uint16_t)d3); /* 0x067488 and.w d3, d1 */
    if (d1 == 0u) {                                 /* 0x06748A beq.w $67794 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        r->a[1] = a1;
        r->pc = 0x00067794u;
        return 0;
    }

    d1 = a1;                                        /* 0x06748E move.l a1, d1 */
    if (d1 == 0u) {                                 /* 0x067490 beq.w $67794 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        r->a[1] = a1;
        r->pc = 0x00067794u;
        return 0;
    }

    d1 = 2u;                                        /* 0x067494 moveq #$2, d1 */
    a1 = 0x000674AEu;                               /* 0x067496 lea.l $674ae(pc), a1 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->pc = 0x00067794u;                            /* 0x06749A bra.w $67794 */
    return 0;
}
