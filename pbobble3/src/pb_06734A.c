/* ROM 0x06734A: %o octal formatter handler (06734A..06739C -> 067794). */
#include "pb_auto.h"

int Pb_06734A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2;
    uint32_t d3 = r->d[3];
    uint32_t d5 = r->d[5];
    uint32_t a0, a1;
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];

    if ((int8_t)(d3 & 0xFFu) < 0) {                 /* 0x06734A tst.b d3 ; 0x06734C bpl.b $67356 */
        d1 = rd32(m, a4);                           /* 0x06734E move.l (a4)+, d1 */
        a4 += 4u;
        d2 = 0u;                                    /* 0x067350 moveq #$0, d2 */
        d2 = (uint16_t)d1;                          /* 0x067352 move.w d1, d2 */
        r->d[1] = d1;                               /* 0x067354 bra.b $67358 */
    } else {
        d2 = rd32(m, a4);                           /* 0x067356 move.l (a4)+, d2 */
        a4 += 4u;
    }
    r->a[4] = a4;

    if (d2 == 0u) {                                 /* 0x067358 bne.b $6736c */
        d1 = 8u;                                    /* 0x06735A moveq #$8, d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 & (uint16_t)d3); /* 0x06735C and.w d3, d1 */
        if (d1 != 0u) {                             /* 0x06735E beq.b $6736c */
            if ((uint16_t)d5 == 0u) {               /* 0x067360 tst.w d5 ; 0x067362 bne.b $6736c */
                d0 = 0u;                            /* 0x067364 moveq #$0, d0 */
                d1 = d0;                            /* 0x067366 move.l d0, d1 */
                r->d[0] = d0;
                r->d[1] = d1;
                r->d[2] = d2;
                r->pc = 0x00067794u;                /* 0x067368 bra.w $67794 */
                return 0;
            }
        }
    }

    a1 = d2;                                        /* 0x06736C movea.l d2, a1 */
    a0 = a6 - 2u;                                   /* 0x06736E lea.l -$2(a6), a0 */
    d0 = a0;                                        /* 0x067372 move.l a0, d0 */
    do {
        uint8_t dig = (uint8_t)(d2 & 0xFFu);        /* 0x067374 move.b d2, d1 */
        dig &= 0x07u;                               /* 0x067376 andi.b #$7, d1 */
        dig = (uint8_t)(dig + 0x30u);               /* 0x06737A addi.b #$30, d1 */
        d1 = (d1 & 0xFFFFFF00u) | dig;
        a0 -= 1u;                                   /* 0x06737E move.b d1, -(a0) */
        wr8(m, a0, dig);
        d2 >>= 3;                                   /* 0x067380 lsr.l #$3, d2 */
    } while (d2 != 0u);                             /* 0x067382 bne.b $67374 */
    d0 -= a0;                                       /* 0x067384 sub.l a0, d0 */

    d1 = 0x40u;                                     /* 0x067386 moveq #$40, d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 & (uint16_t)d3); /* 0x067388 and.w d3, d1 */
    if (d1 == 0u) {                                 /* 0x06738A beq.w $67794 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        r->a[1] = a1;
        r->pc = 0x00067794u;
        return 0;
    }

    d1 = a1;                                        /* 0x06738E move.l a1, d1 */
    if (d1 == 0u) {                                 /* 0x067390 beq.w $67794 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        r->a[1] = a1;
        r->pc = 0x00067794u;
        return 0;
    }

    a0 -= 1u;                                       /* 0x067394 move.b #$30, -(a0) */
    wr8(m, a0, 0x30u);
    d0 = set_word(d0, (uint16_t)(d0 + 1u));         /* 0x067398 addq.w #$1, d0 */
    d1 = 0u;                                        /* 0x06739A moveq #$0, d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->pc = 0x00067794u;                            /* 0x06739C bra.w $67794 */
    return 0;
}
