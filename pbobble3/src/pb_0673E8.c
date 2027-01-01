/* ROM 0x0673E8: %x lowercase hex formatter handler (0673E8..067436 -> 067794). */
#include "pb_auto.h"

int Pb_0673E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1 = r->d[1], d2;
    uint32_t d3 = r->d[3];
    uint32_t d5 = r->d[5];
    uint32_t a0, a1;
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];

    if ((int8_t)(d3 & 0xFFu) < 0) {                 /* 0x0673E8 tst.b d3 ; 0x0673EA bpl.b $673f4 */
        d1 = rd32(m, a4);                           /* 0x0673EC move.l (a4)+, d1 */
        a4 += 4u;
        d2 = (uint16_t)d1;                          /* 0x0673EE moveq #$0, d2 ; 0x0673F0 move.w d1, d2 */
        r->d[1] = d1;                               /* 0x0673F2 bra.b $673f6 */
    } else {
        d2 = rd32(m, a4);                           /* 0x0673F4 move.l (a4)+, d2 */
        a4 += 4u;
    }
    r->a[4] = a4;

    if (d2 == 0u) {                                 /* 0x0673F6 bne.b $6740a */
        d1 = 8u;                                    /* 0x0673F8 moveq #$8, d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 & (uint16_t)d3); /* 0x0673FA and.w d3, d1 */
        if (d1 != 0u && (uint16_t)d5 == 0u) {       /* 0x0673FC beq.b $6740a ; 0x0673FE tst.w d5 ; 0x067400 bne.b $6740a */
            d0 = 0u;                                /* 0x067402 moveq #$0, d0 */
            d1 = d0;                                /* 0x067404 move.l d0, d1 */
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->pc = 0x00067794u;                    /* 0x067406 bra.w $67794 */
            return 0;
        }
    }

    a1 = d2;                                        /* 0x06740A movea.l d2, a1 */
    a0 = a6 - 2u;                                   /* 0x06740C lea.l -$2(a6), a0 */
    d0 = a0;                                        /* 0x067410 move.l a0, d0 */
    do {
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d2 & 0x000Fu); /* 0x067412 move.w d2, d1 ; 0x067414 andi.w #$f, d1 */
        a0 -= 1u;                                   /* 0x067418 move.b $6743a(pc, d1.w), -(a0) */
        wr8(m, a0, rd8(m, 0x0006743Au + (uint32_t)(uint16_t)d1));
        d2 >>= 4;                                   /* 0x06741C lsr.l #$4, d2 */
    } while (d2 != 0u);                             /* 0x06741E bne.b $67412 */
    d0 -= a0;                                       /* 0x067420 sub.l a0, d0 */

    d1 = 0x40u;                                     /* 0x067422 moveq #$40, d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 & (uint16_t)d3); /* 0x067424 and.w d3, d1 */
    if (d1 == 0u) {                                 /* 0x067426 beq.w $67794 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        r->a[1] = a1;
        r->pc = 0x00067794u;
        return 0;
    }

    d1 = a1;                                        /* 0x06742A move.l a1, d1 */
    if (d1 == 0u) {                                 /* 0x06742C beq.w $67794 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        r->a[1] = a1;
        r->pc = 0x00067794u;
        return 0;
    }

    d1 = 2u;                                        /* 0x067430 moveq #$2, d1 */
    a1 = 0x0006744Au;                               /* 0x067432 lea.l $6744a(pc), a1 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->pc = 0x00067794u;                            /* 0x067436 bra.w $67794 */
    return 0;
}
